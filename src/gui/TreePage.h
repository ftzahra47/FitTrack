// TreePage.h - Decision Tree Visualizer (GDI drawing; the path followed is highlighted)
#pragma once
#include <set>
#include "Page.h"

namespace ft {

class TreePage : public Page {
    std::map<const DecisionNode*, std::pair<int, double>> pos_;  // node -> (column, row)

public:
    using Page::Page;
    void create() override {}

    void onPaint(HDC dc, const RECT&) override {
        using namespace layout;
        ui::drawLine(dc, "Decision tree", CX, 18, app.fontHeading, theme::TEXT);
        ui::drawLine(dc, app.haveRec ? "The green boxes and lines show the path your answers followed."
                                     : "Complete the assessment to see your path highlighted.",
                     CX, 62, app.fontNormal, theme::MUTED);

        RECT cardR = {CX, 96, RIGHT, 674};
        ui::card(dc, cardR);

        const DecisionNode* root = app.tree.root();
        pos_.clear();
        double nextRow = 0;
        layout_(root, 0, nextRow);
        double rows = nextRow < 1 ? 1 : nextRow;

        std::set<const DecisionNode*> onPath;
        if (app.haveRec) onPath.insert(app.rec.pathNodes.begin(), app.rec.pathNodes.end());

        const int left = CX + 28, right = RIGHT - 28, top = 150, bottom = 626, cols = 5;
        int colW = (right - left) / cols, boxW = colW - 34, boxH = 26;
        double rowH = (bottom - top) / rows;
        if (rowH > 40) rowH = 40;

        for (int d = 0; d < cols; ++d) {
            RECT h = {left + d * colW, 112, left + d * colW + boxW, 136};
            ui::fillRound(dc, h, 24, theme::PALE, theme::PALE);
            ui::drawText(dc, d == 0 ? "Start" : DecisionTree::attributeName(d - 1), h, app.fontSmall, theme::TEXT,
                         DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }

        // edges: grey first, then the highlighted ones on top
        HPEN grey = CreatePen(PS_SOLID, 1, RGB(190, 205, 185));
        HPEN green = CreatePen(PS_SOLID, 3, theme::LIME_DARK);
        for (int pass = 0; pass < 2; ++pass) {
            HGDIOBJ old = SelectObject(dc, pass == 0 ? grey : green);
            for (auto& kv : pos_) {
                for (const DecisionNode* c : kv.first->children) {
                    bool hot = onPath.count(kv.first) && onPath.count(c);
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

        for (auto& kv : pos_) {
            const DecisionNode* n = kv.first;
            int cx = left + kv.second.first * colW;
            int cy = top + (int)((kv.second.second + 0.5) * rowH);
            RECT r = {cx, cy - boxH / 2, cx + boxW, cy + boxH / 2};
            bool hot = onPath.count(n) > 0;
            bool plan = !n->templateId.empty();
            ui::fillRound(dc, r, boxH, hot ? theme::LIME : (plan ? theme::PALE : theme::WHITE),
                          hot ? theme::LIME_DARK : theme::BORDER, hot ? 2 : 1);
            std::string label = n->label == "*" ? "Any" : n->label;
            if (plan) label += "  > " + n->templateId;
            ui::drawText(dc, label, r, app.fontSmall, theme::TEXT, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }

        // legend
        int ly = 644;
        ui::fillRound(dc, RECT{left, ly, left + 28, ly + 16}, 16, theme::LIME, theme::LIME_DARK, 2);
        ui::drawLine(dc, "Your path", left + 36, ly - 1, app.fontSmall, theme::MUTED);
        ui::fillRound(dc, RECT{left + 140, ly, left + 168, ly + 16}, 16, theme::PALE, theme::BORDER);
        ui::drawLine(dc, "Ends in a plan (> T01 = template id)", left + 176, ly - 1, app.fontSmall, theme::MUTED);
        ui::drawLine(dc, "Any = rule ignores that answer", left + 470, ly - 1, app.fontSmall, theme::MUTED);
    }

private:
    // Leaves get consecutive rows; a parent sits at the average row of its children.
    double layout_(const DecisionNode* n, int depth, double& nextRow) {
        double y;
        if (n->children.empty()) y = nextRow++;
        else {
            double sum = 0;
            for (const DecisionNode* c : n->children) sum += layout_(c, depth + 1, nextRow);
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