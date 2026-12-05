// Page.h - base class for every screen. A page owns a list of child controls that are
// shown / hidden when the user navigates.
#pragma once
#include <vector>
#include "App.h"
#include "Ids.h"
#include "Widgets.h"

namespace ft {

class Page {
public:
    explicit Page(App& a) : app(a) {}
    virtual ~Page() {}

    virtual void create() = 0;                       // build the controls once
    virtual const char* title() const = 0;           // shown in the header bar
    virtual void onEnter() {}                        // called every time the page is shown
    virtual bool onCommand(int id) { (void)id; return false; }
    virtual void onPaint(HDC dc, const RECT& client) { (void)dc; (void)client; }

    void show(bool visible) {
        for (HWND h : ctrls_) ShowWindow(h, visible ? SW_SHOW : SW_HIDE);
    }

protected:
    App& app;
    std::vector<HWND> ctrls_;
    HWND add(HWND h) { ctrls_.push_back(h); return h; }
};

inline void App::goTo(int page) {
    if (current >= 0 && pages[current]) pages[current]->show(false);
    current = page;
    pages[page]->show(true);
    pages[page]->onEnter();
    InvalidateRect(hwnd, nullptr, TRUE);
}

}  // namespace ft
