#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/PalindromeDeque.hpp
// https://28q.github.io/eezCPLibrary/fast/string/PalindromeDeque.hpp.html

#include <algorithm>
#include <array>
#include <climits>
#include <deque>
#include <stdexcept>

namespace eez::fast {

// Double-ended palindromic tree. End 0 reads from the back, 1 from the front.
// A surface is not a proper prefix or suffix of any longer palindrome occurrence.
template<int Sigma = 26>
class PalindromeDeque {
    static_assert(1 <= Sigma && Sigma <= 256);

    struct Node {
        std::array<int, Sigma> child{}, quick{};
        int length = 0, link = 0, inner = 0, depth = 0;
        int heads = 0, incoming = 0;
    };
    struct Cell {
        int c;
        int surface[2]{};
    };

    // 0 = empty, 1 = imaginary root, also the fallback for quick links.
    std::deque<Node> tree_;
    std::deque<Cell> text_;
    std::deque<int> freq_{0};
    long long occurrences_ = 0;
    int free_ = 0, distinct_ = 0, longest_ = 0;

    Cell& at(int i, int end) { return text_[end ? i : size()-1-i]; }
    int outer(int end) const {
        if (text_.empty()) return 0;
        return (end ? text_.front() : text_.back()).surface[end];
    }
    int allocate() {
        if (!free_) {
            tree_.emplace_back();
            return int(tree_.size())-1;
        }
        int x = free_;
        free_ = tree_[x].inner;
        tree_[x] = Node{};
        return x;
    }

    void push(int c, int end) {
        if (c < 0 || c >= Sigma) throw std::out_of_range("PalindromeDeque character");
        if (size() >= INT_MAX-2) throw std::length_error("PalindromeDeque size");
        int t = outer(end);
        int k = tree_[t].length;
        if (k == size() || at(k,end).c != c) t = tree_[t].quick[c];
        if (size()+1 == int(freq_.size())) freq_.push_back(0);
        if (end) text_.push_front(Cell{c});
        else text_.push_back(Cell{c});
        int x = tree_[t].child[c];
        if (!x) {
            try {
                x = allocate();
            } catch (...) {
                if (end) text_.pop_front();
                else text_.pop_back();
                throw;
            }
            Node& q = tree_[x];
            tree_[t].child[c] = x;
            q.inner = t;
            q.length = tree_[t].length + 2;
            int p = q.length == 1 ? 0 : tree_[tree_[t].quick[c]].child[c];
            q.link = p;
            q.depth = tree_[p].depth + 1;
            // Longest proper palindromic suffix with predecessor c, for each c.
            q.quick = tree_[p].quick;
            q.quick[at(tree_[p].length,end).c] = p;
            ++tree_[p].incoming;
            ++distinct_;
            ++freq_[q.length];
            longest_ = std::max(longest_, q.length);
        }
        Node& q = tree_[x];
        ++q.heads;
        occurrences_ += q.depth;
        int p = q.link, l = tree_[p].length;
        // Only the longest proper border at the far end can lose surface status.
        if (l && at(q.length-l,end).surface[end] == p)
            at(q.length-l,end).surface[end] = 0;
        at(q.length-1,end).surface[1-end] = x;
        at(0,end).surface[end] = x;
    }
    void pop(int end) {
        if (text_.empty()) throw std::out_of_range("PalindromeDeque empty");
        int x = outer(end), c = at(0,end).c;
        Node& q = tree_[x];
        int p = q.link, l = tree_[p].length;
        int& far = at(q.length-1,end).surface[1-end];
        if (l && !at(q.length-l,end).surface[end]) {
            far = p;
            at(q.length-l,end).surface[end] = p;
        } else far = 0;
        if (end) text_.pop_front();
        else text_.pop_back();
        occurrences_ -= q.depth;
        // Occurrences = sum of heads in the suffix-link subtree, in either direction.
        if (--q.heads == 0 && !q.incoming) {
            --tree_[p].incoming;
            tree_[q.inner].child[c] = 0;
            --distinct_;
            --freq_[q.length];
            while (longest_ && !freq_[longest_]) --longest_; // interior survives
            q.inner = free_;
            free_ = x;
        }
    }

public:
    PalindromeDeque() : tree_(2) {
        tree_[1].length = -1;
        tree_[0].quick.fill(1);
        tree_[1].quick.fill(1);
    }
    void push_back(int c) { push(c,0); }
    void push_front(int c) { push(c,1); }
    void pop_back() { pop(0); }
    void pop_front() { pop(1); }
    int size() const { return int(text_.size()); }
    int distinct() const { return distinct_; }
    int longest() const { return longest_; }
    int prefix() const { return tree_[outer(1)].length; }
    int suffix() const { return tree_[outer(0)].length; }
    int prefix_count() const { return tree_[outer(1)].depth; }
    int suffix_count() const { return tree_[outer(0)].depth; }
    long long occurrences() const { return occurrences_; }
};

} // namespace eez::fast
