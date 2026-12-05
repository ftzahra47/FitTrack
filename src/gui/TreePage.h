// TreePage.h - Decision Tree Visualizer (GDI drawing; the path followed is highlighted)
#pragma once
#include <cmath>
#include <set>
#include "Page.h"

namespace ft {

class TreePage : public Page {
    std::map<const DecisionNode*, std::pair<int, double>> pos_;  // node -> (column, row)

public:
    using Page::Page;
    const char* title() const override { return "Decision tree"; }

    void create() override {
        add(ui::button(app.hwnd, ID_TREE_BACK, "< Back", 40, 82, 110, 38, app.fontNormal, false));
    }

    bool onCommand(int id) override {
        if (id == ID_TREE_BACK) { app.goTo(app.treeReturnPage); return true; }
        return false;
    }

    void onPaint(HDC dc, const RECT&) override {
        const DecisionNode* root = app.tree.root();
        pos_.clear();
        double nextRow = 0;
        layout(root, 0, nextRow);
        double rows = nextRow < 1 ? 1 : nextRow;

        std::set<const DecisionNode*> onPath;
        if (app.haveRec) onPath.insert(app.rec.pathNodes.begin(), app.rec.pathNodes.end());

        const int left = 40, right = 960, top = 175, bottom = 640, cols = 5;
        int colW = (right - left) / cols, boxW = colW - 40, boxH = 26;
        double rowH = (bottom - top) / rows;
        if (rowH > 40) rowH = 40;

        RECT info = {170, 90, 960, 125};
        ui::drawText(dc, app.haveRec ? "Green boxes and lines show the path your answers followed."
                                      : "Complete the assessment to see your path highlighted.",
                     info, app.fontNormal, theme::MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

        // column headers
        for (int d = 0; d < cols; ++d) {
            RECT h = {left + d * colW, 138, left + d * colW + boxW, 162};
            ui::drawText(dc, d == 0 ? "Start" : DecisionTree::attributeName(d - 1), h, app.fontSmall, theme::MUTED,
                         DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }

        // edges: grey first, then highlighted ones on top
        HPEN grey = CreatePen(PS_SOLID, 1, RGB(190, 205, 185));
        HPEN green = CreatePen(PS_SOLID, 3, theme::LIME_DARK);
        for (int pass = 0; pass < 2; ++pass) {
            HGDIOBJ old = SelectObject(dc, pass == 0 ? grey : green);
            for (auto& kv : pos_) {
                const DecisionNode* parent = kv.first;
                for (const DecisionNode* c : parent->children) {
                    bool hot = onPath.count(parent) && onPath.count(c);
                    if ((pass == 1) != hot) continue;
                    POINT a = anchor(kv.second, left, colW, top, rowH, boxW);
                    POINT b = anchor(pos_[c], left, colW, top, rowH, 0);
                    MoveToEx(dc, a.x, a.y, nullptr);
                    LineTo(dc, b.x, b.y);
                }
            }
            SelectObject(dc, old);
        }
        DeleteObject(grey);
        DeleteObject(green);

        // nodes
        for (auto& kv : pos_) {
            const DecisionNode* n = kv.first;
            int cx = left + kv.second.first * colW;
            int cy = top + (int)((kv.second.second + 0.5) * rowH);
            RECT r = {cx, cy - boxH / 2, cx + boxW, cy + boxH / 2};
            bool hot = onPath.count(n) > 0;
            bool plan = !n->templateId.empty();
            ui::fillRound(dc, r, 10, hot ? theme::LIME : (plan ? theme::PALE : theme::WHITE),
                          hot ? theme::LIME_DARK : theme::BORDER, hot ? 2 : 1);
            std::string label = n->label == "*" ? "Any" : n->label;
            if (plan) label += "  > " + n->templateId;
            ui::drawText(dc, label, r, app.fontSmall, theme::TEXT, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }

        RECT leg = {left, 648, right, 672};
        ui::drawText(dc, "Pale boxes end in a workout plan (> T01 = template id). 'Any' means the rule ignores that answer.",
                     leg, app.fontSmall, theme::MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }

private:
    // Leaves get consecutive rows; a parent sits at the average row of its children.
    double layout(const DecisionNode* n, int depth, double& nextRow) {
        double y;
        if (n->children.empty()) y = nextRow++;
        else {
            double sum = 0;
            for (const DecisionNode* c : n->children) sum += layout(c, depth + 1, nextRow);
            y = sum / n->children.size();
        }
        pos_[n] = std::make_pair(depth, y);
        return y;
    }
    static POINT anchor(const std::pair<int, double>& p, int left, int colW, int top, double rowH, int offsetX) {
        POINT pt;
        pt.x = left + p.first * colW + offsetX;
        pt.y = top + (int)((p.second + 0.5) * rowH);
        return pt;
    }
};

}  // namespace ft
