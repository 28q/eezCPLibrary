#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedSlopeTrick.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedSlopeTrick.hpp.html

#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>

namespace eez::daily {

class WeightedSlopeTrick {
public:
    using Coord = long long;
    using Mass = long long;
    using Wide = __int128_t;
private:
    struct Node;
    using Tree = std::unique_ptr<Node>;
    struct Node {
        Wide x, lo, hi, sum, lazy=0;
        Mass mass, weight;
        std::uint64_t priority;
        Tree l,r;
        Node(Wide key,Mass w,std::uint64_t p)
            : x(key),lo(key),hi(key),sum(key*w),mass(w),weight(w),priority(p) {}
    };
    Tree left,right;
    Wide best=0;
    Mass used=0;
    std::mt19937_64 rng;

    static Mass mass(const Tree& t) { return t?t->mass:0; }
    static Wide sum(const Tree& t) { return t?t->sum:0; }
    static void shift_tree(Tree& t,Wide d) {
        if (!t) return;
        t->x+=d; t->lo+=d; t->hi+=d;
        t->sum+=d*t->mass; t->lazy+=d;
    }
    static void push(Node* n) {
        shift_tree(n->l,n->lazy); shift_tree(n->r,n->lazy);
        n->lazy=0;
    }
    static void pull(Tree& t) {
        t->mass=t->weight+mass(t->l)+mass(t->r);
        t->sum=t->x*t->weight+sum(t->l)+sum(t->r);
        t->lo=t->l?t->l->lo:t->x;
        t->hi=t->r?t->r->hi:t->x;
    }
    static Tree merge(Tree a,Tree b) {
        if (!a) return b;
        if (!b) return a;
        if (a->priority>b->priority) {
            push(a.get()); a->r=merge(std::move(a->r),std::move(b)); pull(a);
            return a;
        }
        push(b.get()); b->l=merge(std::move(a),std::move(b->l)); pull(b);
        return b;
    }
    void put(Tree& t,Wide x,Mass w) {
        if (!w) return;
        if (!t) { t=std::make_unique<Node>(x,w,rng()); return; }
        push(t.get());
        if (x==t->x) t->weight+=w;
        else if (x<t->x) {
            put(t->l,x,w);
            if (t->l->priority>t->priority) {
                auto p=std::move(t->l);
                t->l=std::move(p->r); pull(t);
                p->r=std::move(t); t=std::move(p);
            }
        } else {
            put(t->r,x,w);
            if (t->r->priority>t->priority) {
                auto p=std::move(t->r);
                t->r=std::move(p->l); pull(t);
                p->l=std::move(t); t=std::move(p);
            }
        }
        pull(t);
    }
    static std::pair<Tree,Tree> split_key(Tree t,Wide x,bool inclusive) {
        if (!t) return {};
        push(t.get());
        if (t->x<x || (inclusive && t->x==x)) {
            auto [a,b]=split_key(std::move(t->r),x,inclusive);
            t->r=std::move(a); pull(t);
            return {std::move(t),std::move(b)};
        }
        auto [a,b]=split_key(std::move(t->l),x,inclusive);
        t->l=std::move(b); pull(t);
        return {std::move(a),std::move(t)};
    }
    // Cut after the first k copies by mass. The boundary key may be split.
    std::pair<Tree,Tree> split(Tree t,Mass k) {
        if (k==0) return {nullptr,std::move(t)};
        if (k==mass(t)) return {std::move(t),nullptr};
        Node* p=t.get();
        for (;;) {
            push(p);
            const Wide x=p->x;
            const Mass l=mass(p->l), w=p->weight;
            if (k<l) p=p->l.get();
            else if (k>l+w) { k-=l+w; p=p->r.get(); }
            else {
                if (k==l) return split_key(std::move(t),x,false);
                if (k==l+w) return split_key(std::move(t),x,true);
                auto [a,rest]=split_key(std::move(t),x,false);
                auto [old,b]=split_key(std::move(rest),x,true);
                auto first=std::make_unique<Node>(x,k-l,rng());
                auto last=std::make_unique<Node>(x,w-(k-l),rng());
                return {merge(std::move(a),std::move(first)),
                        merge(std::move(last),std::move(b))};
            }
        }
    }
    using Aggregate=std::pair<Mass,Wide>;
    static Aggregate prefix(const Tree& t,Wide x,bool inclusive,Wide offset=0) {
        if (!t) return {0,0};
        const Wide key=t->x+offset, child_offset=offset+t->lazy;
        if (key>x || (!inclusive && key==x))
            return prefix(t->l,x,inclusive,child_offset);
        auto [m,s]=prefix(t->r,x,inclusive,child_offset);
        const Mass lm=mass(t->l);
        return {m+lm+t->weight,s+(sum(t->l)+child_offset*lm)+key*t->weight};
    }
    Tree join(Tree a,Tree b) {
        if (!a || !b || a->hi<b->lo) return merge(std::move(a),std::move(b));
        const Wide x=a->hi; // equality at the boundary
        const Mass before=prefix(a,x,false).first, first=prefix(b,x,true).first;
        auto [al,ar]=split(std::move(a),before);
        auto [bl,br]=split(std::move(b),first);
        ar->weight+=bl->weight;
        ar->priority=rng(); pull(ar);
        return merge(merge(std::move(al),std::move(ar)),std::move(br));
    }
    void reserve_mass(Mass w,Mass times) {
        if (w<0) throw std::invalid_argument("negative hinge mass");
        if (w>(std::numeric_limits<Mass>::max()-used)/times)
            throw std::overflow_error("cumulative hinge mass");
        used+=w*times;
    }
    void add_left_impl(Coord a,Mass w) {
        const Mass taken=std::min(w,prefix(right,a,false).first);
        auto [moved,remain]=split(std::move(right),taken);
        best+=Wide(a)*taken-sum(moved);
        right=std::move(remain);
        left=join(std::move(left),std::move(moved));
        put(left,a,w-taken); put(right,a,taken);
    }
    void add_right_impl(Coord a,Mass w) {
        const Mass taken=std::min(w,mass(left)-prefix(left,a,true).first);
        const Mass kept=mass(left)-taken;
        auto [remain,moved]=split(std::move(left),kept);
        best+=sum(moved)-Wide(a)*taken;
        left=std::move(remain);
        right=join(std::move(moved),std::move(right));
        put(right,a,w-taken); put(left,a,taken);
    }
    static void check_shift(const Tree& t,Coord dx) {
        if (t && (t->lo+dx<std::numeric_limits<Coord>::min() ||
                  t->hi+dx>std::numeric_limits<Coord>::max()))
            throw std::overflow_error("breakpoint coordinate");
    }
public:
    explicit WeightedSlopeTrick(std::uint64_t seed=std::random_device{}()) : rng(seed) {}
    void add_left(Coord a,Mass w=1) { reserve_mass(w,1); add_left_impl(a,w); }
    void add_right(Coord a,Mass w=1) { reserve_mass(w,1); add_right_impl(a,w); }
    void add_abs(Coord a,Mass w=1) {
        reserve_mass(w,2); add_left_impl(a,w); add_right_impl(a,w);
    }
    // f_new(x)=min f(y) on [x-hi,x-lo].
    void shift(Coord lo,Coord hi) {
        if (lo>hi) throw std::invalid_argument("inverted shift");
        check_shift(left,lo); check_shift(right,hi);
        shift_tree(left,lo); shift_tree(right,hi);
    }
    void clear_left() { left.reset(); }
    void clear_right() { right.reset(); }
    Wide minimum() const { return best; }
    std::pair<std::optional<Coord>,std::optional<Coord>> minimizers() const {
        std::optional<Coord> lo,hi;
        if (left) lo=Coord(left->hi);
        if (right) hi=Coord(right->lo);
        return {lo,hi};
    }
    Wide evaluate(Coord x) const {
        auto [ml,sl]=prefix(left,x,true);
        auto [mr,sr]=prefix(right,x,false);
        const Wide a=(sum(left)-sl)-Wide(x)*(mass(left)-ml), b=Wide(x)*mr-sr;
        Wide value;
        if (__builtin_add_overflow(best,a,&value) ||
            __builtin_add_overflow(value,b,&value))
            throw std::overflow_error("evaluated slope trick value");
        return value;
    }
};

} // namespace eez::daily
