#include "SMTheme.h"

#include <commctrl.h>
#include <string.h>

// targets.py compiles with /D_WIN32_WINNT=0x0500; guard XP+ Win32 constants cleanly.
#ifndef LVS_EX_DOUBLEBUFFER
#define LVS_EX_DOUBLEBUFFER 0x00010000
#endif
#ifndef CLEARTYPE_QUALITY
#define CLEARTYPE_QUALITY 5
#endif

namespace SMCTheme
{

CSMTheme g_SMTheme;

static HFONT CreateUiFont(int nHeight, int nWeight, const char* pszFace)
{
    LOGFONTA lf;
    memset(&lf, 0, sizeof(lf));
    lf.lfHeight = -nHeight;
    lf.lfWeight = nWeight;
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfOutPrecision = OUT_DEFAULT_PRECIS;
    lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
    lf.lfQuality = CLEARTYPE_QUALITY;
    lf.lfPitchAndFamily = DEFAULT_PITCH | FF_SWISS;
    strcpy_s(lf.lfFaceName, sizeof(lf.lfFaceName), pszFace);
    return CreateFontIndirectA(&lf);
}

CSMTheme::CSMTheme()
    : m_hFontTitle(NULL),
      m_hFontSection(NULL),
      m_hFontBody(NULL),
      m_hFontBodyBold(NULL),
      m_hFontSmall(NULL),
      m_hFontKpi(NULL),
      m_hFontMono(NULL),
      m_hBrApp(NULL),
      m_hBrSidebar(NULL),
      m_hBrToolbar(NULL),
      m_hBrCard(NULL),
      m_hBrSurface(NULL),
      m_hBrHover(NULL),
      m_hBrActive(NULL),
      m_hPenBorder(NULL),
      m_hPenAccent(NULL),
      m_bInitialized(false)
{
}

CSMTheme::~CSMTheme()
{
    Shutdown();
}

void CSMTheme::Initialize()
{
    if (m_bInitialized)
        return;

    m_hFontTitle    = CreateUiFont(18, FW_SEMIBOLD, "Segoe UI");
    m_hFontSection  = CreateUiFont(13, FW_BOLD,     "Segoe UI");
    m_hFontBody     = CreateUiFont(13, FW_NORMAL,   "Segoe UI");
    m_hFontBodyBold = CreateUiFont(13, FW_SEMIBOLD, "Segoe UI");
    m_hFontSmall    = CreateUiFont(11, FW_NORMAL,   "Segoe UI");
    m_hFontKpi      = CreateUiFont(24, FW_BOLD,     "Segoe UI");
    m_hFontMono     = CreateUiFont(12, FW_NORMAL,   "Consolas");

    m_hBrApp        = CreateSolidBrush(CLR_BG_APP);
    m_hBrSidebar    = CreateSolidBrush(CLR_BG_SIDEBAR);
    m_hBrToolbar    = CreateSolidBrush(CLR_BG_TOOLBAR);
    m_hBrCard       = CreateSolidBrush(CLR_BG_CARD);
    m_hBrSurface    = CreateSolidBrush(CLR_BG_SURFACE);
    m_hBrHover      = CreateSolidBrush(CLR_BG_HOVER);
    m_hBrActive     = CreateSolidBrush(CLR_BG_ACTIVE);

    m_hPenBorder    = CreatePen(PS_SOLID, 1, CLR_BORDER);
    m_hPenAccent    = CreatePen(PS_SOLID, 2, CLR_ACCENT);
    m_bInitialized  = true;
}

void CSMTheme::Shutdown()
{
    if (!m_bInitialized)
        return;

    HGDIOBJ aObjs[] = {
        m_hFontTitle, m_hFontSection, m_hFontBody, m_hFontBodyBold, m_hFontSmall,
        m_hFontKpi, m_hFontMono, m_hBrApp, m_hBrSidebar, m_hBrToolbar, m_hBrCard,
        m_hBrSurface, m_hBrHover, m_hBrActive, m_hPenBorder, m_hPenAccent
    };
    for (size_t i = 0; i < sizeof(aObjs) / sizeof(aObjs[0]); ++i)
    {
        if (aObjs[i])
            DeleteObject(aObjs[i]);
    }
    m_hFontTitle = m_hFontSection = m_hFontBody = m_hFontBodyBold = NULL;
    m_hFontSmall = m_hFontKpi = m_hFontMono = NULL;
    m_hBrApp = m_hBrSidebar = m_hBrToolbar = m_hBrCard = m_hBrSurface = NULL;
    m_hBrHover = m_hBrActive = NULL;
    m_hPenBorder = m_hPenAccent = NULL;
    m_bInitialized = false;
}

void FillSolidRect(HDC hdc, const RECT& rc, COLORREF clr)
{
    COLORREF clrPrev = SetBkColor(hdc, clr);
    ExtTextOutA(hdc, 0, 0, ETO_OPAQUE, &rc, NULL, 0, NULL);
    SetBkColor(hdc, clrPrev);
}

void DrawRoundedCard(HDC hdc, const RECT& rc, COLORREF clrBg, COLORREF clrBorder, int nRadius)
{
    HBRUSH hBr = CreateSolidBrush(clrBg);
    HPEN hPen = CreatePen(PS_SOLID, 1, clrBorder);
    HGDIOBJ hOldBr = SelectObject(hdc, hBr);
    HGDIOBJ hOldPen = SelectObject(hdc, hPen);
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, nRadius, nRadius);
    SelectObject(hdc, hOldPen);
    SelectObject(hdc, hOldBr);
    DeleteObject(hPen);
    DeleteObject(hBr);
}

void DrawStatusPill(HDC hdc, const RECT& rc, const char* pszText, COLORREF clrBg, COLORREF clrFg, HFONT hFont)
{
    DrawRoundedCard(hdc, rc, clrBg, clrFg, 10);
    HGDIOBJ hOldFont = SelectObject(hdc, hFont ? hFont : g_SMTheme.m_hFontSmall);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, clrFg);
    RECT rcText = rc;
    DrawTextA(hdc, pszText ? pszText : "", -1, &rcText, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, hOldFont);
}

void DrawKpiCard(HDC hdc, const RECT& rc, const char* pszLabel, const char* pszValue,
                 const char* pszSubtext, COLORREF clrAccent)
{
    DrawRoundedCard(hdc, rc, CLR_BG_CARD, CLR_BORDER, 8);

    // Top 3px semantic accent bar inside the card
    RECT rcBar = { rc.left + 1, rc.top + 1, rc.right - 1, rc.top + 4 };
    FillSolidRect(hdc, rcBar, clrAccent);

    SetBkMode(hdc, TRANSPARENT);

    // Label
    HGDIOBJ hOldFont = SelectObject(hdc, g_SMTheme.m_hFontSmall);
    SetTextColor(hdc, CLR_TEXT_SECONDARY);
    RECT rcLabel = { rc.left + 12, rc.top + 11, rc.right - 12, rc.top + 26 };
    DrawTextA(hdc, pszLabel ? pszLabel : "", -1, &rcLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Main KPI Value
    SelectObject(hdc, g_SMTheme.m_hFontKpi);
    SetTextColor(hdc, CLR_TEXT_PRIMARY);
    RECT rcVal = { rc.left + 12, rc.top + 28, rc.right - 12, rc.top + 58 };
    DrawTextA(hdc, pszValue ? pszValue : "--", -1, &rcVal, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Subtext
    SelectObject(hdc, g_SMTheme.m_hFontSmall);
    SetTextColor(hdc, CLR_TEXT_MUTED);
    RECT rcSub = { rc.left + 12, rc.bottom - 20, rc.right - 12, rc.bottom - 5 };
    DrawTextA(hdc, pszSubtext ? pszSubtext : "", -1, &rcSub, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    SelectObject(hdc, hOldFont);
}

void StyleDarkListView(HWND hList)
{
    if (!IsWindow(hList))
        return;
    SendMessageA(hList, LVM_SETEXTENDEDLISTVIEWSTYLE, 0,
                 LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_HEADERDRAGDROP | LVS_EX_GRIDLINES);
    ListView_SetBkColor(hList, CLR_BG_SURFACE);
    ListView_SetTextBkColor(hList, CLR_BG_SURFACE);
    ListView_SetTextColor(hList, CLR_TEXT_PRIMARY);
    SendMessageA(hList, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
}

} // namespace SMCTheme
