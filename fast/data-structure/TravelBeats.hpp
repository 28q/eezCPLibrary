#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/TravelBeats.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/TravelBeats.hpp.html
#include <algorithm>
#include <array>
#include <climits>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::fast {

// Current statistics and total L1 travel of the same indices throughout
// the edit history. Only add, chmin, chmax; no assignment shortcut.
class TravelBeats {
    using Int = std::int64_t;
    using Wide = __int128_t;

public:
    struct Stats {
        int count = 0, low_count = 0, high_count = 0;
        Int low = 0, high = 0;
        Wide sum = 0, travel = 0;
    };

private:
    struct Node {
        Stats s;
        // Next distinct values above low and below high (same if uniform).
        Int next, prev;
    };
    struct Shift {
        Wide net = 0, distance = 0;
        void append(Shift d) { net += d.net; distance += d.distance; }
    };
    using Action = std::array<Shift,3>; // old minimum, middle, maximum
    enum class Op { add, cap, floor };
    int n_ = 0;
    std::uint32_t edits_ = 0;
    std::vector<Node> node_;
    std::vector<Action> pending_;

    static Stats join(const Stats& a, const Stats& b) {
        if (!a.count) return b;
        if (!b.count) return a;
        Stats t;
        t.count = a.count + b.count;
        t.low = std::min(a.low, b.low);
        t.high = std::max(a.high, b.high);
        t.low_count = (a.low == t.low ? a.low_count : 0) + (b.low == t.low ? b.low_count : 0);
        t.high_count = (a.high == t.high ? a.high_count : 0) + (b.high == t.high ? b.high_count : 0);
        t.sum = a.sum+b.sum;
        t.travel = a.travel+b.travel;
        return t;
    }
    void pull(int i, int j) {
        auto& t = node_[i];
        const auto& a = node_[i+1];
        const auto& b = node_[j];
        t.s = join(a.s,b.s);
        t.next = t.s.high;
        t.prev = t.s.low;
        for (const auto* p : {&a,&b}) {
            Int x = p->s.low > t.s.low ? p->s.low : p->next;
            Int y = p->s.high < t.s.high ? p->s.high : p->prev;
            if (x > t.s.low) t.next = std::min(t.next,x);
            if (y < t.s.high) t.prev = std::max(t.prev,y);
        }
    }
    void build(int i, int l, int r, const std::vector<Int>& a) {
        if (l+1 == r) {
            node_[i] = {{1,1,1,a[l],a[l],a[l],0}, a[l],a[l]};
            return;
        }
        const int m = (l+r)/2, j = i+2*(m-l);
        build(i+1,l,m,a); build(j,m,r,a);
        pull(i,j);
    }

    // Lazy actions never merge distinct ranks. A child's middle values
    // must also be strictly between the parent's extrema.
    void apply(int i, int p, const Action& a) {
        auto& t = node_[i];
        auto& s = t.s;
        int high = s.low == s.high ? 0 : s.high_count;
        const int num[3] = {s.low_count,s.count-s.low_count-high,high};
        for (int k = 0; k < 3; ++k) if (num[k]) {
            s.sum += a[k].net*num[k];
            s.travel += a[k].distance*num[k];
            if (s.count > 1) pending_[p][k].append(a[k]);
        }
        auto move = [&](Int x) {
            int k = x == s.low ? 0 : x == s.high ? 2 : 1;
            return Int(Wide(x)+a[k].net);
        };
        t.next = move(t.next);
        t.prev = move(t.prev);
        const Int high_value = move(s.high);
        s.low = move(s.low);
        s.high = high_value;
    }
    // Compact preorder: internal nodes have their own array without leaves.
    void push(int i, int p, int j, int q) {
        auto& a = pending_[p];
        if (!(a[0].distance || a[1].distance || a[2].distance)) return;
        const Int lo = std::min(node_[i+1].s.low,node_[j].s.low);
        const Int hi = std::max(node_[i+1].s.high,node_[j].s.high);
        auto sub = [&](Int x) { return a[x == lo ? 0 : x == hi ? 2 : 1]; };
        auto send = [&](int child, int tag) {
            const auto& s = node_[child].s;
            Action z{sub(s.low),a[1],sub(s.high)};
            apply(child,tag,z);
        };
        send(i+1,p+1);
        send(j,q);
        a = {};
    }
    void change(int i,int p,int l,int r,int u,int v,Op op,Int x) {
        const auto& t = node_[i];
        const auto& s = t.s;
        if ((op == Op::cap && x >= s.high) || (op == Op::floor && x <= s.low)) return;
        if (u <= l && r <= v) {
            Action a{};
            if (op == Op::add) {
                a.fill({x, x < 0 ? -Wide(x) : Wide(x)});
            } else if (op == Op::cap && (s.low == s.high || x > t.prev)) {
                a[s.low == s.high ? 0 : 2] = {Wide(x)-s.high, Wide(s.high)-x};
            } else if (op == Op::floor && (s.low == s.high || x < t.next)) {
                a[0] = {Wide(x)-s.low, Wide(x)-s.low};
            } else {
                descend(i,p,l,r,u,v,op,x);
                return;
            }
            apply(i,p,a);
            return;
        }
        descend(i,p,l,r,u,v,op,x);
    }
    void descend(int i,int p,int l,int r,int u,int v,Op op,Int x) {
        int m = (l+r)/2, j = i+2*(m-l), q = p+(m-l);
        push(i,p,j,q);
        if (u < m) change(i+1,p+1,l,m,u,v,op,x);
        if (m < v) change(j,q,m,r,u,v,op,x);
        pull(i,j);
    }
    Stats read(int i,int p,int l,int r,int u,int v) {
        if (u <= l && r <= v) return node_[i].s;
        int m = (l+r)/2, j = i+2*(m-l), q = p+(m-l);
        push(i,p,j,q);
        if (v <= m) return read(i+1,p+1,l,m,u,v);
        if (m <= u) return read(j,q,m,r,u,v);
        return join(read(i+1,p+1,l,m,u,v),read(j,q,m,r,u,v));
    }
    void bounds(int l, int r) const {
        if (l < 0 || l > r || r > n_) throw std::out_of_range("TravelBeats range");
    }
    void update(int l,int r,Op op,Int x) {
        bounds(l,r);
        if (l == r) return;
        if (edits_ == std::numeric_limits<std::uint32_t>::max())
            throw std::length_error("TravelBeats edit count");
        if (op == Op::add) {
            auto s = read(0,0,0,n_,l,r);
            if (Wide(s.high)+x > std::numeric_limits<Int>::max() ||
                Wide(s.low)+x < std::numeric_limits<Int>::min())
                throw std::overflow_error("TravelBeats addition");
        }
        change(0,0,0,n_,l,r,op,x);
        ++edits_;
    }

public:
    explicit TravelBeats(const std::vector<Int>& a) {
        if (a.size() > INT_MAX/2) throw std::length_error("TravelBeats size");
        n_ = int(a.size());
        if (n_) {
            node_.resize(2*n_-1);
            pending_.resize(n_-1);
            build(0,0,n_,a);
        }
    }
    int size() const { return n_; }
    void add(int l,int r,Int x) { update(l,r,Op::add,x); }
    void chmin(int l,int r,Int x) { update(l,r,Op::cap,x); }
    void chmax(int l,int r,Int x) { update(l,r,Op::floor,x); }
    Stats stats(int l,int r) {
        bounds(l,r);
        return l == r ? Stats{} : read(0,0,0,n_,l,r);
    }
};
} // namespace eez::fast
