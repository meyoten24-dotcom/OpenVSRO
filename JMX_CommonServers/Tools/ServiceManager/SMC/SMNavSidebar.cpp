#include "SMNavSidebar.h"

#include <algorithm>
#include <cctype>
#include <stdio.h>
#include <string.h>

#include "SMTheme.h"

using namespace SMCTheme;

enum
{
    IDC_NAV_SEARCH      = 5101,
    NAV_SEARCH_HEIGHT   = 26,
    NAV_HEADER_TOP      = 44,
    NAV_CAT_HEIGHT      = 28,
    NAV_ITEM_HEIGHT     = 32,
};

static const char s_szNavClass[] = "OpenVSRO_SMC_NavSidebar";

static bool ContainsNoCase(const std::string& strHaystack, const std::string& strNeedle)
{
    if (strNeedle.empty())
        return true;
    std::string a = strHaystack;
    std::string b = strNeedle;
    for (size_t i = 0; i < a.size(); ++i) a[i] = (char)tolower((unsigned char)a[i]);
    for (size_t i = 0; i < b.size(); ++i) b[i] = (char)tolower((unsigned char)b[i]);
    return a.find(b) != std::string::npos;
}

CSMNavSidebar::CSMNavSidebar()
    : m_hWnd(NULL),
      m_hParent(NULL),
      m_hSearchEdit(NULL),
      m_hInstance(NULL),
      m_nActiveId(SM_PAGE_DASHBOARD),
      m_nHoverIndex(-1),
      m_nScrollY(0),
      m_bTrackingMouse(false)
{
    m_abCatCollapsed[0] = false;
    m_abCatCollapsed[1] = false;
    m_abCatCollapsed[2] = false;
}

CSMNavSidebar::~CSMNavSidebar()
{
    Destroy();
}

bool CSMNavSidebar::Create(HWND hParent, HINSTANCE hInstance, RECT rc)
{
    m_hParent = hParent;
    m_hInstance = hInstance;

    WNDCLASSA wc;
    memset(&wc, 0, sizeof(wc));
    if (!GetClassInfoA(hInstance, s_szNavClass, &wc))
    {
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = CSMNavSidebar::WndProc;
        wc.hInstance = hInstance;
        wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
        wc.hbrBackground = NULL;
        wc.lpszClassName = s_szNavClass;
        if (!RegisterClassA(&wc))
            return false;
    }

    m_hWnd = CreateWindowExA(0, s_szNavClass, "",
                             WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
                             rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
                             hParent, NULL, hInstance, this);
    if (!m_hWnd)
        return false;

    m_hSearchEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                    WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                    10, 10, (rc.right - rc.left) - 20, NAV_SEARCH_HEIGHT,
                                    m_hWnd, (HMENU)(INT_PTR)IDC_NAV_SEARCH, hInstance, NULL);
    SendMessageA(m_hSearchEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hSearchEdit, 0x1501 /*EM_SETCUEBANNER*/, FALSE, (LPARAM)L"Search modules...");

    RebuildItems();
    return true;
}

void CSMNavSidebar::Destroy()
{
    if (IsWindow(m_hWnd))
        DestroyWindow(m_hWnd);
    m_hWnd = NULL;
    m_hSearchEdit = NULL;
}

void CSMNavSidebar::SetActiveItem(int nId)
{
    m_nActiveId = nId;
    if (IsWindow(m_hWnd))
        InvalidateRect(m_hWnd, NULL, FALSE);
}

void CSMNavSidebar::SetPluginNames(const std::vector<std::string>& vecNames)
{
    m_vecPlugins = vecNames;
    RebuildItems();
    if (IsWindow(m_hWnd))
        InvalidateRect(m_hWnd, NULL, FALSE);
}

void CSMNavSidebar::SetStatusBadges(const char* pszServerBadge, const char* pszShardBadge,
                                    const char* pszPluginBadge)
{
    m_strServerBadge = pszServerBadge ? pszServerBadge : "";
    m_strShardBadge  = pszShardBadge  ? pszShardBadge  : "";
    m_strPluginBadge = pszPluginBadge ? pszPluginBadge : "";
    RebuildItems();
    if (IsWindow(m_hWnd))
        InvalidateRect(m_hWnd, NULL, FALSE);
}

const char* CSMNavSidebar::GetItemLabel(int nId) const
{
    for (size_t i = 0; i < m_vecAllItems.size(); ++i)
    {
        if (!m_vecAllItems[i].bIsCategory && m_vecAllItems[i].nId == nId)
            return m_vecAllItems[i].strLabel.c_str();
    }
    return "Dashboard";
}

const char* CSMNavSidebar::GetItemBreadcrumb(int nId, char* pszOut, size_t cbOut) const
{
    const char* pszCat = "Infrastructure";
    if (nId >= SM_PAGE_PLUGIN_BASE)
        pszCat = "Native Plugins";
    else if (nId >= SM_PAGE_NOTICE)
        pszCat = "Operations & Security";
    sprintf_s(pszOut, cbOut, "%s  >  %s", pszCat, GetItemLabel(nId));
    return pszOut;
}

void CSMNavSidebar::RebuildItems()
{
    m_vecAllItems.clear();

    auto addCat = [&](int nCat, const char* pszTitle, const char* pszBadge)
    {
        SM_NAV_ITEM item;
        item.nId = -1;
        item.nCategoryIdx = nCat;
        item.bIsCategory = true;
        item.bCollapsed = m_abCatCollapsed[nCat];
        item.strLabel = pszTitle;
        item.strBadge = pszBadge ? pszBadge : "";
        memset(&item.rcItem, 0, sizeof(item.rcItem));
        m_vecAllItems.push_back(item);
    };

    auto addItem = [&](int nCat, int nId, const char* pszTitle, const char* pszBadge)
    {
        SM_NAV_ITEM item;
        item.nId = nId;
        item.nCategoryIdx = nCat;
        item.bIsCategory = false;
        item.bCollapsed = false;
        item.strLabel = pszTitle;
        item.strBadge = pszBadge ? pszBadge : "";
        memset(&item.rcItem, 0, sizeof(item.rcItem));
        m_vecAllItems.push_back(item);
    };

    // Category 0: Infrastructure & Telemetry
    addCat(0, "INFRASTRUCTURE", NULL);
    addItem(0, SM_PAGE_DASHBOARD, "Live Dashboard",     NULL);
    addItem(0, SM_PAGE_SERVERS,   "Server Processes",   m_strServerBadge.c_str());
    addItem(0, SM_PAGE_SHARDS,    "Shards & Config",    m_strShardBadge.c_str());
    addItem(0, SM_PAGE_MACHINES,  "Machines Telemetry", NULL);

    // Category 1: Operations & Security
    addCat(1, "OPERATIONS & ADMIN", NULL);
    addItem(1, SM_PAGE_NOTICE,    "Broadcast Notice",   NULL);
    addItem(1, SM_PAGE_SECURITY,  "Security & Roles",   NULL);
    addItem(1, SM_PAGE_CONFIG,    "Configuration",      NULL);
    addItem(1, SM_PAGE_AUDIT,     "Audit History",      NULL);

    // Category 2: Native SMPlugins/*.dll
    addCat(2, "NATIVE PLUGINS", m_strPluginBadge.c_str());
    for (size_t i = 0; i < m_vecPlugins.size(); ++i)
    {
        addItem(2, SM_PAGE_PLUGIN_BASE + (int)i, m_vecPlugins[i].c_str(), "DLL");
    }

    ComputeVisibleLayout();
}

void CSMNavSidebar::ComputeVisibleLayout()
{
    m_vecVisibleIdx.clear();
    RECT rcClient = { 0, 0, 220, 600 };
    if (IsWindow(m_hWnd))
        GetClientRect(m_hWnd, &rcClient);
    int nWidth = rcClient.right - rcClient.left;
    int y = NAV_HEADER_TOP - m_nScrollY;

    for (size_t i = 0; i < m_vecAllItems.size(); ++i)
    {
        SM_NAV_ITEM& it = m_vecAllItems[i];
        if (it.bIsCategory)
        {
            y += 6;
            it.rcItem.left = 0;
            it.rcItem.top = y;
            it.rcItem.right = nWidth;
            it.rcItem.bottom = y + NAV_CAT_HEIGHT;
            y += NAV_CAT_HEIGHT;
            m_vecVisibleIdx.push_back(i);
            continue;
        }
        if (m_strFilter.empty() && m_abCatCollapsed[it.nCategoryIdx])
            continue;
        if (!ContainsNoCase(it.strLabel, m_strFilter))
            continue;

        it.rcItem.left = 6;
        it.rcItem.top = y;
        it.rcItem.right = nWidth - 6;
        it.rcItem.bottom = y + NAV_ITEM_HEIGHT;
        y += NAV_ITEM_HEIGHT + 2;
        m_vecVisibleIdx.push_back(i);
    }
}

int CSMNavSidebar::HitTest(POINT pt) const
{
    if (pt.y < NAV_HEADER_TOP)
        return -1;
    for (size_t i = 0; i < m_vecVisibleIdx.size(); ++i)
    {
        const SM_NAV_ITEM& it = m_vecAllItems[m_vecVisibleIdx[i]];
        if (PtInRect(&it.rcItem, pt))
            return (int)i;
    }
    return -1;
}

void CSMNavSidebar::HandleClick(POINT pt)
{
    int nVisIdx = HitTest(pt);
    if (nVisIdx < 0 || (size_t)nVisIdx >= m_vecVisibleIdx.size())
        return;

    const SM_NAV_ITEM& it = m_vecAllItems[m_vecVisibleIdx[nVisIdx]];
    if (it.bIsCategory)
    {
        m_abCatCollapsed[it.nCategoryIdx] = !m_abCatCollapsed[it.nCategoryIdx];
        RebuildItems();
        InvalidateRect(m_hWnd, NULL, FALSE);
        return;
    }

    m_nActiveId = it.nId;
    InvalidateRect(m_hWnd, NULL, FALSE);
    if (IsWindow(m_hParent))
        PostMessageA(m_hParent, WM_SM_NAV_SELECT, (WPARAM)it.nId, 0);
}

void CSMNavSidebar::Paint(HDC hdc)
{
    RECT rc;
    GetClientRect(m_hWnd, &rc);
    int nW = rc.right - rc.left;
    int nH = rc.bottom - rc.top;
    if (nW <= 0 || nH <= 0)
        return;

    HDC hMemDC = CreateCompatibleDC(hdc);
    HBITMAP hBmp = CreateCompatibleBitmap(hdc, nW, nH);
    HGDIOBJ hOldBmp = SelectObject(hMemDC, hBmp);

    FillSolidRect(hMemDC, rc, CLR_BG_SIDEBAR);

    // Right border divider
    RECT rcBorder = { nW - 1, 0, nW, nH };
    FillSolidRect(hMemDC, rcBorder, CLR_BORDER);

    // Clip nav list below search box
    HRGN hClip = CreateRectRgn(0, NAV_HEADER_TOP, nW - 1, nH);
    SelectClipRgn(hMemDC, hClip);

    SetBkMode(hMemDC, TRANSPARENT);
    HGDIOBJ hOldFont = SelectObject(hMemDC, g_SMTheme.m_hFontBody);

    for (size_t i = 0; i < m_vecVisibleIdx.size(); ++i)
    {
        const SM_NAV_ITEM& it = m_vecAllItems[m_vecVisibleIdx[i]];
        if (it.rcItem.bottom < NAV_HEADER_TOP || it.rcItem.top > nH)
            continue;

        if (it.bIsCategory)
        {
            SelectObject(hMemDC, g_SMTheme.m_hFontSmall);
            SetTextColor(hMemDC, CLR_TEXT_MUTED);
            char szHeader[128];
            sprintf_s(szHeader, sizeof(szHeader), "%s  %s",
                      m_abCatCollapsed[it.nCategoryIdx] ? "+" : "-", it.strLabel.c_str());
            RECT rcTxt = { it.rcItem.left + 12, it.rcItem.top, it.rcItem.right - 44, it.rcItem.bottom };
            DrawTextA(hMemDC, szHeader, -1, &rcTxt, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

            if (!it.strBadge.empty())
            {
                RECT rcB = { it.rcItem.right - 46, it.rcItem.top + 6, it.rcItem.right - 10, it.rcItem.bottom - 6 };
                DrawStatusPill(hMemDC, rcB, it.strBadge.c_str(), CLR_BG_CARD, CLR_TEXT_SECONDARY, g_SMTheme.m_hFontSmall);
            }
            continue;
        }

        bool bActive = (it.nId == m_nActiveId);
        bool bHover  = ((int)i == m_nHoverIndex);

        if (bActive)
        {
            DrawRoundedCard(hMemDC, it.rcItem, CLR_BG_ACTIVE, CLR_ACCENT, 6);
            RECT rcBar = { it.rcItem.left + 1, it.rcItem.top + 5, it.rcItem.left + 4, it.rcItem.bottom - 5 };
            FillSolidRect(hMemDC, rcBar, CLR_ACCENT);
        }
        else if (bHover)
        {
            DrawRoundedCard(hMemDC, it.rcItem, CLR_BG_HOVER, CLR_BG_HOVER, 6);
        }

        SelectObject(hMemDC, bActive ? g_SMTheme.m_hFontBodyBold : g_SMTheme.m_hFontBody);
        SetTextColor(hMemDC, bActive ? CLR_TEXT_PRIMARY : CLR_TEXT_SECONDARY);
        RECT rcLabel = { it.rcItem.left + 14, it.rcItem.top, it.rcItem.right - (it.strBadge.empty() ? 10 : 54), it.rcItem.bottom };
        DrawTextA(hMemDC, it.strLabel.c_str(), -1, &rcLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

        if (!it.strBadge.empty())
        {
            RECT rcBadge = { it.rcItem.right - 50, it.rcItem.top + 7, it.rcItem.right - 8, it.rcItem.bottom - 7 };
            COLORREF clrBg = (it.strBadge == "DLL") ? CLR_INFO_BG : CLR_BG_CARD;
            COLORREF clrFg = (it.strBadge == "DLL") ? CLR_INFO : CLR_TEXT_PRIMARY;
            DrawStatusPill(hMemDC, rcBadge, it.strBadge.c_str(), clrBg, clrFg, g_SMTheme.m_hFontSmall);
        }
    }

    if (m_vecPlugins.empty() && !m_abCatCollapsed[2] && m_strFilter.empty())
    {
        SelectObject(hMemDC, g_SMTheme.m_hFontSmall);
        SetTextColor(hMemDC, CLR_TEXT_MUTED);
        int nHintY = m_vecVisibleIdx.empty() ? NAV_HEADER_TOP + 20 : m_vecAllItems[m_vecVisibleIdx.back()].rcItem.bottom + 8;
        RECT rcHint = { 16, nHintY, nW - 12, nHintY + 32 };
        DrawTextA(hMemDC, "No authorized SMPlugins loaded yet.", -1, &rcHint, DT_LEFT | DT_WORDBREAK);
    }

    SelectObject(hMemDC, hOldFont);
    SelectClipRgn(hMemDC, NULL);
    DeleteObject(hClip);

    BitBlt(hdc, 0, 0, nW, nH, hMemDC, 0, 0, SRCCOPY);
    SelectObject(hMemDC, hOldBmp);
    DeleteObject(hBmp);
    DeleteDC(hMemDC);
}

LRESULT CALLBACK CSMNavSidebar::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CSMNavSidebar* pThis = NULL;
    if (uMsg == WM_NCCREATE)
    {
        CREATESTRUCTA* pCs = (CREATESTRUCTA*)lParam;
        pThis = (CSMNavSidebar*)pCs->lpCreateParams;
        SetWindowLongPtrA(hWnd, GWLP_USERDATA, (LONG_PTR)pThis);
        pThis->m_hWnd = hWnd;
    }
    else
    {
        pThis = (CSMNavSidebar*)GetWindowLongPtrA(hWnd, GWLP_USERDATA);
    }
    if (pThis)
        return pThis->HandleMessage(uMsg, wParam, lParam);
    return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

LRESULT CSMNavSidebar::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_SIZE:
    {
        int nW = LOWORD(lParam);
        if (IsWindow(m_hSearchEdit))
            MoveWindow(m_hSearchEdit, 10, 10, (nW > 24) ? nW - 20 : 10, NAV_SEARCH_HEIGHT, TRUE);
        ComputeVisibleLayout();
        InvalidateRect(m_hWnd, NULL, FALSE);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_NAV_SEARCH && HIWORD(wParam) == EN_CHANGE)
        {
            char szBuf[128];
            GetWindowTextA(m_hSearchEdit, szBuf, sizeof(szBuf));
            m_strFilter = szBuf;
            m_nScrollY = 0;
            ComputeVisibleLayout();
            InvalidateRect(m_hWnd, NULL, FALSE);
            return 0;
        }
        break;
    case WM_CTLCOLOREDIT:
    {
        HDC hdcEdit = (HDC)wParam;
        SetTextColor(hdcEdit, CLR_TEXT_PRIMARY);
        SetBkColor(hdcEdit, CLR_BG_SURFACE);
        return (LRESULT)g_SMTheme.m_hBrSurface;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(m_hWnd, &ps);
        Paint(hdc);
        EndPaint(m_hWnd, &ps);
        return 0;
    }
    case WM_MOUSEMOVE:
    {
        if (!m_bTrackingMouse)
        {
            TRACKMOUSEEVENT tme;
            tme.cbSize = sizeof(tme);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = m_hWnd;
            tme.dwHoverTime = 0;
            TrackMouseEvent(&tme);
            m_bTrackingMouse = true;
        }
        POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
        int nHit = HitTest(pt);
        if (nHit != m_nHoverIndex)
        {
            m_nHoverIndex = nHit;
            InvalidateRect(m_hWnd, NULL, FALSE);
        }
        return 0;
    }
    case WM_MOUSELEAVE:
        m_bTrackingMouse = false;
        if (m_nHoverIndex != -1)
        {
            m_nHoverIndex = -1;
            InvalidateRect(m_hWnd, NULL, FALSE);
        }
        return 0;
    case WM_LBUTTONDOWN:
    {
        POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
        HandleClick(pt);
        return 0;
    }
    case WM_MOUSEWHEEL:
    {
        short zDelta = GET_WHEEL_DELTA_WPARAM(wParam);
        m_nScrollY -= (zDelta > 0) ? 32 : -32;
        if (m_nScrollY < 0)
            m_nScrollY = 0;
        ComputeVisibleLayout();
        InvalidateRect(m_hWnd, NULL, FALSE);
        return 0;
    }
    }
    return DefWindowProcA(m_hWnd, uMsg, wParam, lParam);
}
