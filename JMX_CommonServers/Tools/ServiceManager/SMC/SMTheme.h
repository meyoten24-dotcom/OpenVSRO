#pragma once

#include <windows.h>

// Commercial-grade Dark Operations visual design system for the native Win32 OpenVSRO SMC.
// Pure GDI + standard Win32 controls — zero external dependencies, 64-bit clean.
namespace SMCTheme
{

// Slate Navy & Cobalt operational palette
enum Color : COLORREF
{
    CLR_BG_APP          = RGB(15, 23, 42),      // #0F172A Deep shell background
    CLR_BG_SIDEBAR      = RGB(17, 24, 39),      // #111827 Sidebar rail
    CLR_BG_TOOLBAR      = RGB(22, 31, 48),      // #161F30 Top header bar
    CLR_BG_CARD         = RGB(30, 41, 59),      // #1E293B Elevated card / panel
    CLR_BG_SURFACE      = RGB(24, 34, 52),      // #182234 Table / input surface
    CLR_BG_HOVER        = RGB(41, 55, 78),      // #29374E Hover state
    CLR_BG_ACTIVE       = RGB(30, 58, 108),     // #1E3A6C Selected item surface
    CLR_BORDER          = RGB(51, 65, 85),      // #334155 Crisp 1px separator
    CLR_BORDER_BRIGHT   = RGB(71, 85, 105),     // #475569 Emphasized border

    CLR_ACCENT          = RGB(59, 130, 246),    // #3B82F6 Brand cobalt accent
    CLR_ACCENT_HOVER    = RGB(37, 99, 235),     // #2563EB Hover cobalt
    CLR_SUCCESS         = RGB(34, 197, 94),     // #22C55E Running / Online / Granted
    CLR_SUCCESS_BG      = RGB(20, 62, 43),      // #143E2B Emerald pill bg
    CLR_WARNING         = RGB(245, 158, 11),    // #F59E0B Standby / Examine / Warning
    CLR_WARNING_BG      = RGB(74, 49, 16),      // #4A3110 Amber pill bg
    CLR_DANGER          = RGB(239, 68, 68),     // #EF4444 Offline / Fatal / Denied
    CLR_DANGER_BG       = RGB(79, 24, 32),      // #4F1820 Crimson pill bg
    CLR_INFO            = RGB(56, 189, 248),    // #38BDF8 Info / Relay / Telemetry
    CLR_INFO_BG         = RGB(18, 56, 78),      // #12384E Sky pill bg

    CLR_TEXT_PRIMARY    = RGB(248, 250, 252),   // #F8FAFC Primary readable text
    CLR_TEXT_SECONDARY  = RGB(148, 163, 184),   // #94A3B8 Labels / subtitles
    CLR_TEXT_MUTED      = RGB(100, 116, 139),   // #64748B Muted metadata
};

class CSMTheme
{
public:
    CSMTheme();
    ~CSMTheme();

    void Initialize();
    void Shutdown();

    HFONT   m_hFontTitle;       // 18px SemiBold — page headers
    HFONT   m_hFontSection;     // 14px Bold — card / category titles
    HFONT   m_hFontBody;        // 13px Regular — standard UI controls & tables
    HFONT   m_hFontBodyBold;    // 13px Bold — active nav items & values
    HFONT   m_hFontSmall;       // 11px Regular — badges, breadcrumbs, subtitles
    HFONT   m_hFontKpi;         // 24px Bold — KPI primary numbers
    HFONT   m_hFontMono;        // 12px Consolas — logs, opcodes, IPs

    HBRUSH  m_hBrApp;
    HBRUSH  m_hBrSidebar;
    HBRUSH  m_hBrToolbar;
    HBRUSH  m_hBrCard;
    HBRUSH  m_hBrSurface;
    HBRUSH  m_hBrHover;
    HBRUSH  m_hBrActive;

    HPEN    m_hPenBorder;
    HPEN    m_hPenAccent;

private:
    bool    m_bInitialized;
};

extern CSMTheme g_SMTheme;

// Reusable GDI drawing helpers for crisp native rendering.
void FillSolidRect(HDC hdc, const RECT& rc, COLORREF clr);
void DrawRoundedCard(HDC hdc, const RECT& rc, COLORREF clrBg, COLORREF clrBorder, int nRadius = 6);
void DrawStatusPill(HDC hdc, const RECT& rc, const char* pszText, COLORREF clrBg, COLORREF clrFg, HFONT hFont);
void DrawKpiCard(HDC hdc, const RECT& rc, const char* pszLabel, const char* pszValue,
                 const char* pszSubtext, COLORREF clrAccent);
void StyleDarkListView(HWND hList);

} // namespace SMCTheme
