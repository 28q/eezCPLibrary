#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MeldableHeap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableHeap.hpp.html
#include <cassert>
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>

namespace eez::daily {

template<class T, class Compare = std::less<T>>
class MeldableHeap {
    struct Node {
        T value;
        Node *left = nullptr, *right = nullptr;
        unsigned rank = 1;
    };

    [[no_unique_address]] Compare cmp_;
    Node* root_ = nullptr;
    std::size_t size_ = 0;

    static unsigned rank(Node* n) { return n ? n->rank : 0; }

    Node* join(Node* a, Node* b) {
        if (!a) return b;
        if (!b) return a;
        if (cmp_(b->value, a->value)) std::swap(a, b);
        a->right = join(a->right, b);
        if (rank(a->left) < rank(a->right)) std::swap(a->left, a->right);
        a->rank = rank(a->right) + 1;
        return a;
    }

public:
    explicit MeldableHeap(Compare cmp = Compare{}) : cmp_(std::move(cmp)) {}
    MeldableHeap(const MeldableHeap&) = delete;
    MeldableHeap& operator=(const MeldableHeap&) = delete;
    MeldableHeap(MeldableHeap&& other)
        : cmp_(std::move(other.cmp_)), root_(std::exchange(other.root_, nullptr)),
          size_(std::exchange(other.size_, 0)) {}
    ~MeldableHeap() { clear(); }

    bool empty() const { return root_ == nullptr; }
    std::size_t size() const { return size_; }
    const T& top() const { assert(root_); return root_->value; }

    void push(T value) {
        auto node = std::unique_ptr<Node>(new Node{std::move(value)});
        root_ = join(root_, node.get());
        node.release();
        ++size_;
    }

    void meld(MeldableHeap& other) {
        if (this == &other) return;
        root_ = join(root_, other.root_);
        other.root_ = nullptr;
        size_ += std::exchange(other.size_, 0);
    }

    T pop() {
        assert(root_);
        Node* old = root_;
        T value = std::move(old->value);
        root_ = join(old->left, old->right);
        delete old;
        --size_;
        return value;
    }

    void clear() {
        // Rotate away left links to destroy even a long left spine iteratively.
        while (root_) {
            Node* next = root_->left;
            if (next) {
                root_->left = next->right;
                next->right = root_;
            } else {
                next = root_->right;
                delete root_;
            }
            root_ = next;
        }
        size_ = 0;
    }
};

} // namespace eez::daily
