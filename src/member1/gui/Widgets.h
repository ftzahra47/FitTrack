// Widgets.h - helpers that create Win32 controls and draw the modern card-style UI with GDI
#pragma once
#include <windows.h>
#include <cmath>
#include <string>
#include "Theme.h"

namespace ft {
namespace ui {

// How an owner-drawn button looks (stored in GWLP_USERDATA, painted in main.cpp)
enum ButtonKind { BTN_PRIMARY = 1, BTN_SECONDARY = 2, BTN_NAV = 3, BTN_CARD = 4, BTN_CHIP = 5, BTN_LINK = 6 };

inline HINSTANCE inst() { return GetModuleHandle(nullptr); }
inline void setFont(HWND h, HFONT f) { SendMessage(h, WM_SETFONT, (WPARAM)f, TRUE); }

// Borderless edit box - the page draws a rounded frame behind it.
inline HWND edit(HWND parent, int id, int x, int y, int w, int h, HFONT font, bool password = false) {
    HWND c = CreateWindowExA(0, "EDIT", "",
                             WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | (password ? ES_PASSWORD : 0),
                             x, y, w, h, parent, (HMENU)(INT_PTR)id, inst(), nullptr);
    setFont(c, font);
    return c;
}

// (Rounded corners are painted in main.cpp drawButton using the page backdrop - no window regions.)
inline void roundRegion(HWND) {}

inline HWND button(HWND parent, int id, const char* label, int x, int y, int w, int h, HFONT font, int kind) {
    HWND c = CreateWindowExA(0, "BUTTON", label, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, x, y, w, h,
                             parent, (HMENU)(INT_PTR)id, inst(), nullptr);
    setFont(c, font);
    SetWindowLongPtr(c, GWLP_USERDATA, kind);
    roundRegion(c);
    return c;
}

inline void place(HWND h, int x, int y, int w, int hh) {
    MoveWindow(h, x, y, w, hh, TRUE);
    roundRegion(h);
}

inline void setSelected(HWND h, bool s) {
    if (s) SetPropA(h, "sel", (HANDLE)1);
    else RemovePropA(h, "sel");
    InvalidateRect(h, nullptr, FALSE);
}
inline bool isSelected(HWND h) { return GetPropA(h, "sel") != nullptr; }

inline std::string text(HWND h) {
    int n = GetWindowTextLengthA(h);
    std::string s(n + 1, '\0');
    GetWindowTextA(h, &s[0], n + 1);
    s.resize(n);
    return s;
}

// ---------------- drawing ----------------
inline COLORREF mix(COLORREF a, COLORREF b, double t) {
    return RGB((int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t),
               (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t),
               (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t));
}

inline void fillSolid(HDC dc, const RECT& r, COLORREF c) {
    HBRUSH b = CreateSolidBrush(c);
    FillRect(dc, &r, b);
    DeleteObject(b);
}

inline void gradientV(HDC dc, RECT r, COLORREF top, COLORREF bottom) {
    int h = r.bottom - r.top;
    for (int y = 0; y < h; y += 3) {
        RECT s = {r.left, r.top + y, r.right, r.top + y + 3 > r.bottom ? r.bottom : r.top + y + 3};
        fillSolid(dc, s, mix(top, bottom, (double)y / (h > 0 ? h : 1)));
    }
}

// Clip drawing to a rounded rectangle (so decorations cannot spill outside a card). Pair with endClip.
inline int beginClip(HDC dc, RECT r, int radius) {
    int saved = SaveDC(dc);
    HRGN rg = CreateRoundRectRgn(r.left, r.top, r.right + 1, r.bottom + 1, radius, radius);
    SelectClipRgn(dc, rg);
    DeleteObject(rg);
    return saved;
}
inline void endClip(HDC dc, int saved) { RestoreDC(dc, saved); }

inline void fillRound(HDC dc, RECT r, int radius, COLORREF fill, COLORREF border, int borderWidth = 1) {
    HBRUSH b = CreateSolidBrush(fill);
    HPEN p = CreatePen(PS_SOLID, borderWidth, border);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, p);
    RoundRect(dc, r.left, r.top, r.right, r.bottom, radius, radius);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(b);
    DeleteObject(p);
}

// White card with a soft shadow
inline void card(HDC dc, RECT r, int radius = 26) {
    RECT sh = r;
    OffsetRect(&sh, 0, 4);
    fillRound(dc, sh, radius, RGB(214, 231, 209), RGB(214, 231, 209));
    fillRound(dc, r, radius, theme::WHITE, RGB(226, 236, 222));
}

inline void drawText(HDC dc, const std::string& s, RECT r, HFONT font, COLORREF color, UINT flags) {
    HGDIOBJ old = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    DrawTextA(dc, s.c_str(), -1, &r, flags);
    SelectObject(dc, old);
}

inline void drawLine(HDC dc, const std::string& s, int x, int y, HFONT font, COLORREF color) {
    RECT r = {x, y, x + 900, y + 60};
    drawText(dc, s, r, font, color, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_NOCLIP);
}

inline void drawWrapped(HDC dc, const std::string& s, RECT r, HFONT font, COLORREF color) {
    drawText(dc, s, r, font, color, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_END_ELLIPSIS);
}

inline void circle(HDC dc, int cx, int cy, int radius, COLORREF fill, COLORREF border, int bw = 1) {
    RECT r = {cx - radius, cy - radius, cx + radius, cy + radius};
    fillRound(dc, r, radius * 2, fill, border, bw);
}

inline void badge(HDC dc, int cx, int cy, int radius, COLORREF fill, const std::string& s, HFONT font, COLORREF color) {
    circle(dc, cx, cy, radius, fill, fill);
    RECT r = {cx - radius, cy - radius, cx + radius, cy + radius};
    drawText(dc, s, r, font, color, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

inline void tick(HDC dc, int cx, int cy, COLORREF color) {
    HPEN p = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ op = SelectObject(dc, p);
    MoveToEx(dc, cx - 5, cy, nullptr);
    LineTo(dc, cx - 1, cy + 4);
    LineTo(dc, cx + 6, cy - 4);
    SelectObject(dc, op);
    DeleteObject(p);
}

// Circular progress gauge (starts at 12 o'clock, clockwise)
inline void ring(HDC dc, int cx, int cy, int radius, int thickness, double frac, COLORREF track, COLORREF color) {
    const double kPi = 3.14159265358979;
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
    HPEN pt = CreatePen(PS_SOLID, thickness, track);
    HGDIOBJ op = SelectObject(dc, pt);
    Ellipse(dc, cx - radius, cy - radius, cx + radius, cy + radius);
    SelectObject(dc, op);
    DeleteObject(pt);
    if (frac > 0) {
        HPEN pc = CreatePen(PS_SOLID, thickness, color);
        op = SelectObject(dc, pc);
        if (frac >= 0.999) {
            Ellipse(dc, cx - radius, cy - radius, cx + radius, cy + radius);
        } else {
            SetArcDirection(dc, AD_CLOCKWISE);
            double a = -kPi / 2 + 2 * kPi * frac;
            int ex = cx + (int)(radius * std::cos(a)), ey = cy + (int)(radius * std::sin(a));
            Arc(dc, cx - radius, cy - radius, cx + radius, cy + radius, cx, cy - radius, ex, ey);
        }
        SelectObject(dc, op);
        DeleteObject(pc);
    }
    SelectObject(dc, oldBrush);
}

}  // namespace ui
}  // namespace ft