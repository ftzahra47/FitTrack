// AssessmentHistory.h - undo / redo of onboarding answers using two Stacks (Member 1)
#pragma once
#include "Models.h"
#include "Stack.h"

namespace ft {

// One answered question: which step, and the profile before / after the answer.
struct AnswerEntry {
    int step = 0;
    UserProfile before;
    UserProfile after;
};

class AssessmentHistory {
    Stack<AnswerEntry> undo_, redo_;

public:
    // User completed a question -> push answer (a new answer invalidates redo)
    void recordAnswer(int step, const UserProfile& before, const UserProfile& after) {
        AnswerEntry e; e.step = step; e.before = before; e.after = after;
        undo_.push(e);
        redo_.clear();
    }
    // Undo: pop from undo stack, push onto redo stack
    bool undoLast(AnswerEntry& out) {
        if (!undo_.pop(out)) return false;
        redo_.push(out);
        return true;
    }
    // Redo: pop from redo stack, push back onto undo stack
    bool redoLast(AnswerEntry& out) {
        if (!redo_.pop(out)) return false;
        undo_.push(out);
        return true;
    }
    bool canUndo() const { return !undo_.empty(); }
    bool canRedo() const { return !redo_.empty(); }
    void clear() { undo_.clear(); redo_.clear(); }  // restart onboarding
};

}  // namespace ft
