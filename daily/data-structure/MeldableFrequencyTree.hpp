#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MeldableFrequencyTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableFrequencyTree.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// Sparse segment tree. All bags involved in a meld must have the same domain.
class MeldableFrequencyTree {
public:
    using Count = std::uint64_t;
    using Key = std::uint64_t;
    struct Mode { Key key; Count count; };

private:
    struct Node {
        std::unique_ptr<Node> left, right;
        Count mass = 0, peak = 0;
    };
    using Ptr = std::unique_ptr<Node>;
    Key max_key_;
    Ptr root_;
    static constexpr Count cap = std::numeric_limits<Count>::max();

    static Count mass(const Ptr& p) { return p ? p->mass : 0; }
    static Count peak(const Ptr& p) { return p ? p->peak : 0; }
    static void pull(Ptr& p) {
        p->mass = mass(p->left) + mass(p->right);
        p->peak = std::max(peak(p->left),peak(p->right));
        if (!p->mass) p.reset();
    }
    static void assign(Ptr& p, Key l, Key r, Key k, Count v) {
        if (!p) {
            if (!v) return;
            auto next = std::make_unique<Node>();
            if (l == r) next->mass = next->peak = v;
            else {
                const auto m = std::midpoint(l,r);
                if (k <= m) assign(next->left,l,m,k,v);
                else assign(next->right,m+1,r,k,v);
                pull(next);
            }
            p = std::move(next);
        } else if (l == r) {
            if (v) p->mass = p->peak = v;
            else p.reset();
        } else {
            const auto m = std::midpoint(l,r);
            if (k <= m) assign(p->left,l,m,k,v);
            else assign(p->right,m+1,r,k,v);
            pull(p);
        }
    }
    static void meld(Ptr& a, Ptr& b) {
        if (!a) { a = std::move(b); return; }
        if (!b) return;
        if (!a->left && !a->right) {
            a->mass += b->mass;
            a->peak = a->mass;
        } else {
            meld(a->left,b->left);
            meld(a->right,b->right);
            pull(a);
        }
        b.reset();
    }
    static Ptr split(Ptr& p, Count first) {
        if (!first) return std::move(p);
        if (first == mass(p)) return {};
        auto upper = std::make_unique<Node>();
        if (!p->left && !p->right) {
            upper->mass = upper->peak = p->mass-first;
            p->mass = p->peak = first;
        } else {
            const auto left = mass(p->left);
            if (first < left) {
                upper->left = split(p->left,first);
                upper->right = std::move(p->right);
            } else upper->right = split(p->right,first-left);
            pull(p);
            pull(upper);
        }
        return upper;
    }

public:
    explicit MeldableFrequencyTree(Key max_key = std::numeric_limits<Key>::max())
        : max_key_(max_key) {}
    Key max_key() const { return max_key_; }
    Count size() const { return mass(root_); }

    Count count(Key x) const { return x > max_key_ ? 0 : count_leq(x)-count_lt(x); }
    Count count_leq(Key x) const {
        Key l = 0, r = max_key_;
        Count ans = 0;
        const auto* p = root_.get();
        while (p) {
            if (x >= r) return ans+p->mass;
            const auto m = std::midpoint(l,r);
            if (x <= m) { p = p->left.get(); r = m; }
            else { ans += mass(p->left); p = p->right.get(); l = m+1; }
        }
        return ans;
    }
    Count count_lt(Key x) const { return x ? count_leq(x-1) : 0; }
    Count count_range(Key l, Key r) const { return l <= r ? count_leq(r)-count_lt(l) : 0; }

    std::optional<Key> kth(Count k) const {
        if (k >= size()) return std::nullopt;
        Key l = 0, r = max_key_;
        const auto* p = root_.get();
        while (l < r) {
            const auto m = std::midpoint(l,r), left = mass(p->left);
            if (k < left) { p = p->left.get(); r = m; }
            else { k -= left; p = p->right.get(); l = m+1; }
        }
        return l;
    }
    std::optional<Mode> mode() const {
        if (!root_) return std::nullopt;
        Key l = 0, r = max_key_;
        const auto* p = root_.get();
        while (l < r) {
            const auto m = std::midpoint(l,r);
            if (peak(p->left) >= peak(p->right)) { p = p->left.get(); r = m; }
            else { p = p->right.get(); l = m+1; }
        }
        return Mode{l,p->mass};
    }
    bool set(Key x, Count v) {
        if (x > max_key_) throw std::out_of_range("frequency tree key");
        if (v > cap-(size()-count(x))) return false;
        assign(root_,0,max_key_,x,v);
        return true;
    }

    bool merge(MeldableFrequencyTree& other) {
        if (this == &other || max_key_ != other.max_key_) return false;
        if (other.size() > cap-size()) return false;
        meld(root_,other.root_);
        return true;
    }
    MeldableFrequencyTree split_off(Count first) {
        if (first > size()) throw std::out_of_range("frequency tree rank");
        MeldableFrequencyTree result(max_key_);
        result.root_ = split(root_,first);
        return result;
    }
    MeldableFrequencyTree split_at(Key x) { return split_off(count_lt(x)); }
};

}  // namespace eez::daily
