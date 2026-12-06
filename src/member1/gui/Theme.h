// Theme.h - FitTrack colours and window layout (fresh green / lime look)
#pragma once
#include <windows.h>

namespace ft {
namespace theme {
const COLORREF BG_TOP     = RGB(243, 251, 238);
const COLORREF BG_BOTTOM  = RGB(227, 245, 219);
const COLORREF HEADER     = RGB(22, 62, 37);     // dark green (sidebar, hero cards)
const COLORREF HEADER_DARK= RGB(12, 40, 24);
const COLORREF LIME       = RGB(184, 242, 122);
const COLORREF LIME_DARK  = RGB(46, 160, 67);
const COLORREF PALE       = RGB(230, 246, 215);
const COLORREF TEXT       = RGB(28, 58, 34);
const COLORREF MUTED      = RGB(105, 125, 105);
const COLORREF SOFT_WHITE = RGB(205, 228, 205);  // light text on dark green
const COLORREF DANGER     = RGB(200, 50, 50);
const COLORREF BORDER     = RGB(208, 222, 203);
const COLORREF WHITE      = RGB(255, 255, 255);
}  // namespace theme

namespace layout {
const int W = 1180, H = 690;       // client area
const int SIDE = 230;              // sidebar width
const int CX = 266;                // content left
const int CW = 878;                // content width
const int RIGHT = CX + CW;         // content right edge
}  // namespace layout
}  // namespace ft