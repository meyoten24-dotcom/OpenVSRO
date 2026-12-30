#pragma once

#include <windows.h>
#include <string>
#include <vector>

// Built-in native management pages hosted by CSMDashboardView.
enum SM_NAV_PAGE
{
    SM_PAGE_DASHBOARD       = 0,
    SM_PAGE_SERVERS         = 1,
    SM_PAGE_SHARDS          = 2,
    SM_PAGE_MACHINES        = 3,
    SM_PAGE_NOTICE          = 4,
    SM_PAGE_SECURITY        = 5,
    SM_PAGE_CONFIG          = 6,
    SM_PAGE_AUDIT           = 7,
    SM_PAGE_TOPOLOGY        = 8,
    SM_PAGE_USERS           = 9,
    SM_PAGE_PLUGINS         = 10,
    SM_PAGE_EVENTS          = 11,
    SM_PAGE_PLUGIN_BASE     = 100,  // SM_PAGE_PLUGIN_BASE + plugin index
};

enum
{
    // Sent to parent frame window when operator selects a sidebar item:
    // wParam = SM_NAV_PAGE (built-in or SM_PAGE_PLUGIN_BASE + index), lParam = 0.
    WM_SM_NAV_SELECT        = WM_APP + 0x40,
};

struct SM_NAV_ITEM
{
    int         nId;            // SM_NAV_PAGE or -1 for category header
    int         nCategoryIdx;   // 0..5
    bool        bIsCategory;
    bool        bCollapsed;
    std::string strLabel;
    std::string strBadge;
    RECT        rcItem;
};

// Modern dark collapsible navigation sidebar with live search filter and
// domain-grouped native SMPlugins\*.dll discovery. Pure Win32 + double-buffered GDI.
class CSMNavSidebar
{
public:
    CSMNavSidebar();
    ~CSMNavSidebar();

    bool Create(HWND hParent, HINSTANCE hInstance, RECT rc);
    void Destroy();
    HWND GetHWnd() const { return m_hWnd; }

    void SetActiveItem(int nId);
    int  GetActiveItem() const { return m_nActiveId; }

    // Synchronizes loaded SMPlugins\*.dll entries into their matching operational categories.
    void SetPluginNames(const std::vector<std::string>& vecNames);
    // Updates live operational badges on sidebar items.
    void SetStatusBadges(const char* pszServerBadge, const char* pszShardBadge,
                         const char* pszCordBadge, const char* pszPluginBadge);

    const char* GetItemLabel(int nId) const;
    const char* GetItemBreadcrumb(int nId, char* pszOut, size_t cbOut) const;

private:
    static int ClassifyPluginCategory(const std::string& strName);
    void RebuildItems();
    void ComputeVisibleLayout();
    void Paint(HDC hdc);
    int  HitTest(POINT pt) const;
    void HandleClick(POINT pt);

    static LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

private:
    enum { NAV_CAT_COUNT = 6 };

    HWND                        m_hWnd;
    HWND                        m_hParent;
    HWND                        m_hSearchEdit;
    HINSTANCE                   m_hInstance;
    int                         m_nActiveId;
    int                         m_nHoverIndex;
    int                         m_nScrollY;
    bool                        m_bTrackingMouse;
    bool                        m_abCatCollapsed[NAV_CAT_COUNT];
    std::string                 m_strFilter;
    std::string                 m_strServerBadge;
    std::string                 m_strShardBadge;
    std::string                 m_strCordBadge;
    std::string                 m_strPluginBadge;
    std::vector<std::string>    m_vecPlugins;
    std::vector<SM_NAV_ITEM>    m_vecAllItems;
    std::vector<size_t>         m_vecVisibleIdx;
};
