// FitTrack - Member 1: Intelligent Fitness Recommendation Manager
// Win32 GUI entry point: window, painting, owner-drawn buttons and page navigation.
#include <windows.h>
#ifndef CLEARTYPE_QUALITY
#define CLEARTYPE_QUALITY 5
#endif
#include <cstring>
#include <string>

#include "gui/App.h"
#include "gui/HomePage.h"
#include "gui/LoginPage.h"
#include "gui/OnboardingPage.h"
#include "gui/Page.h"
#include "gui/ResultPage.h"
#include "gui/TreePage.h"

using namespace ft;

static App* g_app = nullptr;
static HBRUSH g_bgBrush = nullptr, g_whiteBrush = nullptr;
static const int kClientW = 1000, kClientH = 680, kHeaderH = 70;

static HFONT makeFont(int height, bool bold) {
    return CreateFontA(height, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
}

static void paintWindow(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);
    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);

    FillRect(mem, &rc, g_bgBrush);
    RECT header = {0, 0, rc.right, kHeaderH};
    HBRUSH hb = CreateSolidBrush(theme::HEADER);
    FillRect(mem, &header, hb);
    DeleteObject(hb);

    RECT logo = {24, 17, 60, 53};
    ui::fillRound(mem, logo, 12, theme::LIME, theme::LIME);
    ui::drawText(mem, "F", logo, g_app->fontBig, theme::HEADER, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    RECT name = {72, 14, 300, 56};
    ui::drawText(mem, "FitTrack", name, g_app->fontTitle, RGB(255, 255, 255), DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    if (g_app->current >= 0) {
        RECT t = {500, 14, rc.right - 30, 56};
        ui::drawText(mem, g_app->pages[g_app->current]->title(), t, g_app->fontNormal, theme::LIME,
                     DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        g_app->pages[g_app->current]->onPaint(mem, rc);
    }

    BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

static void drawButton(DRAWITEMSTRUCT* d) {
    LONG_PTR kind = GetWindowLongPtr(d->hwndItem, GWLP_USERDATA);
    bool pressed = (d->itemState & ODS_SELECTED) != 0;
    bool disabled = (d->itemState & ODS_DISABLED) != 0;
    FillRect(d->hDC, &d->rcItem, g_bgBrush);

    COLORREF fill = kind == 1 ? (pressed ? theme::LIME_DARK : theme::LIME) : (pressed ? theme::PALE : theme::WHITE);
    COLORREF border = kind == 1 ? theme::LIME_DARK : theme::BORDER;
    COLORREF text = theme::TEXT;
    if (disabled) { fill = RGB(236, 240, 233); border = RGB(220, 226, 216); text = RGB(160, 170, 160); }
    RECT r = d->rcItem;
    InflateRect(&r, -1, -1);
    ui::fillRound(d->hDC, r, 14, fill, border);

    char buf[128];
    GetWindowTextA(d->hwndItem, buf, sizeof buf);
    HFONT f = (HFONT)SendMessage(d->hwndItem, WM_GETFONT, 0, 0);
    ui::drawText(d->hDC, buf, r, f, text, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    if (d->itemState & ODS_FOCUS) {
        RECT fr = r;
        InflateRect(&fr, -4, -4);
        DrawFocusRect(d->hDC, &fr);
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_COMMAND:
        if (g_app && g_app->current >= 0 && (HIWORD(wp) == BN_CLICKED || HIWORD(wp) == 0))
            g_app->pages[g_app->current]->onCommand(LOWORD(wp));
        return 0;
    case WM_ERASEBKGND: {
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect((HDC)wp, &rc, g_bgBrush);
        return 1;
    }
    case WM_PAINT:
        paintWindow(hwnd);
        return 0;
    case WM_DRAWITEM:
        drawButton((DRAWITEMSTRUCT*)lp);
        return TRUE;
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN: {
        HDC dc = (HDC)wp;
        HWND ctl = (HWND)lp;
        char cls[16] = {0};
        GetClassNameA(ctl, cls, sizeof cls);
        if (std::strcmp(cls, "Edit") == 0) {  // read-only text box
            SetBkColor(dc, theme::WHITE);
            SetTextColor(dc, theme::TEXT);
            return (LRESULT)g_whiteBrush;
        }
        LONG_PTR c = GetWindowLongPtr(ctl, GWLP_USERDATA);
        SetTextColor(dc, c ? (COLORREF)c : theme::TEXT);
        SetBkColor(dc, theme::BG);
        return (LRESULT)g_bgBrush;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {
    g_bgBrush = CreateSolidBrush(theme::BG);
    g_whiteBrush = CreateSolidBrush(theme::WHITE);

    App app;
    g_app = &app;
    app.fontSmall = makeFont(-14, false);
    app.fontNormal = makeFont(-16, false);
    app.fontBig = makeFont(-19, true);
    app.fontHeading = makeFont(-30, true);
    app.fontTitle = makeFont(-28, true);

    // ---- load data files that sit next to the .exe ----
    char path[MAX_PATH];
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    std::string dir = path;
    dir = dir.substr(0, dir.find_last_of("\\/"));
    storage::init(dir + "/data");

    std::vector<DecisionRule> rules;
    if (!storage::loadTemplates(app.templates) || !storage::loadRules(rules)) {
        MessageBoxA(nullptr, "Could not load data/workout_templates.txt or data/decision_rules.txt.\n"
                             "Keep the 'data' folder next to FitTrack.exe.", "FitTrack", MB_OK | MB_ICONERROR);
        return 1;
    }
    for (const DecisionRule& r : rules) app.tree.insertRule(r);

    // ---- window ----
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.lpszClassName = "FitTrackWindow";
    RegisterClassA(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    RECT wr = {0, 0, kClientW, kClientH};
    AdjustWindowRect(&wr, style, FALSE);
    int w = wr.right - wr.left, h = wr.bottom - wr.top;
    int x = (GetSystemMetrics(SM_CXSCREEN) - w) / 2, y = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;
    app.hwnd = CreateWindowA("FitTrackWindow", "FitTrack", style, x, y < 0 ? 0 : y, w, h, nullptr, nullptr, hInst, nullptr);

    app.pages[PG_LOGIN] = new LoginPage(app);
    app.pages[PG_HOME] = new HomePage(app);
    app.pages[PG_ONBOARD] = new OnboardingPage(app);
    app.pages[PG_RESULT] = new ResultPage(app);
    app.pages[PG_TREE] = new TreePage(app);
    for (Page* p : app.pages) { p->create(); p->show(false); }

    ShowWindow(app.hwnd, nShow);
    UpdateWindow(app.hwnd);
    app.goTo(PG_LOGIN);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        if (!IsDialogMessage(app.hwnd, &msg)) {  // gives Tab / arrow-key navigation
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    for (Page* p : app.pages) delete p;
    return (int)msg.wParam;
}
