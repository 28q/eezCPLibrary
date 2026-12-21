#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CyclicGapIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/CyclicGapIndex.hpp.html
#include <compare>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>

namespace eez::daily {

class CyclicGapIndex {
public:
    using Index=std::uint64_t;
    struct Gap {
        Index length,from,to;
        auto operator<=>(const Gap&) const=default;
    };
private:
    struct Node;
    using Ptr=std::unique_ptr<Node>;
    struct Node {
        Gap gap;
        Index priority;
        std::size_t size=1;
        Ptr left,right;
        Node(Gap x,Index p):gap(x),priority(p) {}
    };
    Index period_,rng_;
    std::set<Index> points_;
    Ptr root_;
    static std::size_t size(const Ptr& p) { return p?p->size:0; }
    static void pull(Node& p) { p.size=1+size(p.left)+size(p.right); }
    Index random() {
        auto x=(rng_+=0x9e3779b97f4a7c15ULL);
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    Gap gap(Index a,Index b) const { return {a<b?b-a:period_-(a-b),a,b}; }
    static void rotate(Ptr& p,bool right) {
        auto x=std::move(right?p->left:p->right);
        if (right) { p->left=std::move(x->right); pull(*p); x->right=std::move(p); }
        else { p->right=std::move(x->left); pull(*p); x->left=std::move(p); }
        pull(*x); p=std::move(x);
    }
    static void add(Ptr& p,Ptr x) {
        if (!p) { p=std::move(x); return; }
        const bool left=x->gap<p->gap;
        auto& q=left?p->left:p->right;
        add(q,std::move(x));
        if (q->priority>p->priority) rotate(p,left);
        else pull(*p);
    }
    static Ptr join(Ptr a,Ptr b) {
        if (!a || !b) return a?std::move(a):std::move(b);
        if (a->priority>b->priority) {
            a->right=join(std::move(a->right),std::move(b));
            pull(*a);
            return a;
        }
        b->left=join(std::move(a),std::move(b->left));
        pull(*b);
        return b;
    }
    static void remove(Ptr& p,Gap x) {
        if (p->gap==x) { p=join(std::move(p->left),std::move(p->right)); return; }
        remove(x<p->gap?p->left:p->right,x);
        pull(*p);
    }
    void check(Index x) const { if (x>=period_) throw std::out_of_range("cyclic point"); }
    void add_gap(Index a,Index b) { add(root_,std::make_unique<Node>(gap(a,b),random())); }
public:
    explicit CyclicGapIndex(Index period,Index seed=0xbbf1b17dcd033750ULL):period_(period),rng_(seed) {
        if (!period_) throw std::invalid_argument("cyclic period");
    }
    std::size_t size() const { return points_.size(); }
    bool contains(Index x) const { check(x); return points_.contains(x); }
    bool insert(Index x) {
        check(x);
        auto b=points_.lower_bound(x);
        if (b!=points_.end() && *b==x) return false;
        if (points_.empty()) add_gap(x,x);
        else {
            auto a=b==points_.begin()?*points_.rbegin():*std::prev(b);
            auto z=b==points_.end()?*points_.begin():*b;
            remove(root_,gap(a,z));
            add_gap(a,x); add_gap(x,z);
        }
        points_.emplace_hint(b,x);
        return true;
    }
    bool erase(Index x) {
        check(x);
        auto i=points_.find(x);
        if (i==points_.end()) return false;
        if (points_.size()==1) remove(root_,gap(x,x));
        else {
            auto a=i==points_.begin()?*points_.rbegin():*std::prev(i);
            auto b=std::next(i);
            auto z=b==points_.end()?*points_.begin():*b;
            remove(root_,gap(a,x)); remove(root_,gap(x,z));
            add_gap(a,z);
        }
        points_.erase(i);
        return true;
    }
    std::optional<Gap> kth(std::size_t k) const {
        if (k>=size()) return std::nullopt;
        const auto* p=root_.get();
        while (p) {
            auto a=size(p->left);
            if (k==a) return p->gap;
            if (k<a) p=p->left.get();
            else { k-=a+1; p=p->right.get(); }
        }
        return std::nullopt;
    }
    std::optional<Gap> minimum() const { return kth(0); }
    // Both extrema use the same lexicographic (length,from,to) order.
    std::optional<Gap> maximum() const { return size()?kth(size()-1):std::nullopt; }
    std::size_t count_shorter(Index len) const {
        std::size_t total=0;
        const auto* p=root_.get();
        while (p) {
            if (p->gap.length>=len) p=p->left.get();
            else { total+=size(p->left)+1; p=p->right.get(); }
        }
        return total;
    }
};

} // namespace eez::daily
