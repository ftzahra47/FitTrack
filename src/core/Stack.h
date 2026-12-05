// Stack.h - generic stack built from scratch on a singly linked list (Member 1)
#pragma once
#include <cstddef>

namespace ft {

template <typename T>
class Stack {
    struct Node {
        T value;
        Node* next;
        Node(const T& v, Node* n) : value(v), next(n) {}
    };
    Node* head_ = nullptr;
    std::size_t size_ = 0;

public:
    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    ~Stack() { clear(); }

    void push(const T& v) { head_ = new Node(v, head_); ++size_; }

    bool pop(T& out) {
        if (!head_) return false;
        Node* n = head_;
        out = n->value;
        head_ = n->next;
        delete n;
        --size_;
        return true;
    }
    bool peek(T& out) const {
        if (!head_) return false;
        out = head_->value;
        return true;
    }
    bool empty() const { return head_ == nullptr; }
    std::size_t size() const { return size_; }
    void clear() { T tmp; while (pop(tmp)) {} }
};

}  // namespace ft
