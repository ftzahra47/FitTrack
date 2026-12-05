// Widgets.h - small helpers that create Win32 controls and draw rounded shapes
#pragma once
#include <windows.h>
#include <initializer_list>
#include <string>
#include "Theme.h"

namespace ft {
namespace ui {

inline HINSTANCE inst() { return GetModuleHandle(nullptr); }

inline void setFont(HWND h, HFONT f) { SendMessage(h, WM_SETFONT, (WPARAM)f, TRUE); }

// Static text. The colour is kept in GWLP_USERDATA and applied in WM_CTLCOLORSTATIC.
inline HWND label(HWND parent, const char* text, int x, int y, int w, int h, HFONT font,
                  COLORREF color = theme::TEXT) {
    HWND c = CreateWindowExA(0, "STATIC", text, WS_CHILD | WS_VISIBLE | SS_LEFT, x, y, w, h, parent,
                             nullptr, inst(), nullptr);
    setFont(c, font);
    SetWindowLongPtr(c, GWLP_USERDATA, (LONG_PTR)color);
    return c;
}

inline void setLabel(HWND lbl, const std::string& text, COLORREF color) {
    SetWindowLongPtr(lbl, GWLP_USERDATA, (LONG_PTR)color);
    SetWindowTextA(lbl, text.c_str());
}

inline HWND edit(HWND parent, int id, int x, int y, int w, int h, HFONT font, bool password = false) {
    HWND c = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                             WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | (password ? ES_PASSWORD : 0),
                             x, y, w, h, parent, (HMENU)(INT_PTR)id, inst(), nullptr);
    setFont(c, font);
    return c;
}

inline HWND textBox(HWND parent, int x, int y, int w, int h, HFONT font) {  // read-only, multi-line
    HWND c = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                             WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL,
                             x, y, w, h, parent, nullptr, inst(), nullptr);
    setFont(c, font);
    return c;
}

// Owner-drawn rounded button. primary = lime, otherwise white with a border.
inline HWND button(HWND parent, int id, const char* text, int x, int y, int w, int h, HFONT font,
                   bool primary) {
    HWND c = CreateWindowExA(0, "BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, x, y, w, h,
                             parent, (HMENU)(INT_PTR)id, inst(), nullptr);
    setFont(c, font);
    SetWindowLongPtr(c, GWLP_USERDATA, primary ? 1 : 2);
    return c;
}

inline HWND radio(HWND parent, int id, int x, int y, int w, int h, HFONT font, bool first) {
    HWND c = CreateWindowExA(0, "BUTTON", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTORADIOBUTTON |
                             (first ? WS_GROUP : 0), x, y, w, h, parent, (HMENU)(INT_PTR)id, inst(), nullptr);
    setFont(c, font);
    return c;
}

inline HWND check(HWND parent, int id, const char* text, int x, int y, int w, int h, HFONT font) {
    HWND c = CreateWindowExA(0, "BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, x, y, w, h,
                             parent, (HMENU)(INT_PTR)id, inst(), nullptr);
    setFont(c, font);
    return c;
}

inline HWND combo(HWND parent, int id, int x, int y, int w, HFONT font,
                  std::initializer_list<const char*> items) {
    HWND c = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                             x, y, w, 220, parent, (HMENU)(INT_PTR)id, inst(), nullptr);
    setFont(c, font);
    for (const char* s : items) SendMessageA(c, CB_ADDSTRING, 0, (LPARAM)s);
    return c;
}

inline std::string text(HWND h) {
    int n = GetWindowTextLengthA(h);
    std::string s(n + 1, '\0');
    GetWindowTextA(h, &s[0], n + 1);
    s.resize(n);
    return s;
}

// ---- drawing helpers ----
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

inline void drawText(HDC dc, const std::string& s, RECT r, HFONT font, COLORREF color, UINT flags) {
    HGDIOBJ old = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    DrawTextA(dc, s.c_str(), -1, &r, flags);
    SelectObject(dc, old);
}

}  // namespace ui
}  // namespace ft
