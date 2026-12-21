#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathSubpathExtrema.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreePathSubpathExtrema.hpp.html
#include "HeavyLightDecomposition.hpp"
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct SubpathExtremum { long long sum; int first,last; };
struct TreePathSubpathResult { long long total; SubpathExtremum minimum,maximum; };

class TreePathSubpathExtrema {
    using I = long long;
    struct Interval { I sum; int l,r; }; // half-open offsets
    struct Tri { Interval prefix,suffix,inside; };
    struct Summary { int len = 0; I sum = 0; Tri lo{},hi{}; };
    struct Action { std::optional<I> assignment; bool negate = false; };

    static Interval shifted(Interval x,int n) { return {x.sum,x.l+n,x.r+n}; }
    static Interval choose(Interval a,Interval b,bool max) {
        if (a.sum != b.sum) return ((a.sum > b.sum) == max) ? a : b;
        const auto ka = std::pair{a.r-a.l,a.l}, kb = std::pair{b.r-b.l,b.l};
        return ka <= kb ? a : b;
    }
    static Tri merge_tri(const Summary& a,const Summary& b,Tri x,Tri y,bool max) {
        return {
            choose(x.prefix,{a.sum+y.prefix.sum,0,a.len+y.prefix.r},max),
            choose(shifted(y.suffix,a.len),{x.suffix.sum+b.sum,x.suffix.l,a.len+b.len},max),
            choose(choose(x.inside,shifted(y.inside,a.len),max),
                   {x.suffix.sum+y.prefix.sum,x.suffix.l,a.len+y.prefix.r},max)
        };
    }
    struct Op {
        Summary operator()(const Summary& a,const Summary& b) const {
            if (!a.len) return b;
            if (!b.len) return a;
            return {a.len+b.len,a.sum+b.sum,merge_tri(a,b,a.lo,b.lo,false),merge_tri(a,b,a.hi,b.hi,true)};
        }
    };
    static Summary constant(int n,I w) {
        if (!n) return {};
        const Interval whole{n*w,0,n}, front{w,0,1}, back{w,n-1,n};
        const Tri one{front,back,front}, all{whole,whole,whole};
        return {n,n*w,w < 0 ? all : one,w > 0 ? all : one};
    }
    static Tri negative(Tri x) {
        x.prefix.sum = -x.prefix.sum; x.suffix.sum = -x.suffix.sum; x.inside.sum = -x.inside.sum;
        return x;
    }
    static Interval reverse_interval(Interval x,int len) { return {x.sum,len-x.r,len-x.l}; }
    static Tri reverse_tri(Tri x,int len) {
        return {reverse_interval(x.suffix,len),reverse_interval(x.prefix,len),reverse_interval(x.inside,len)};
    }
    struct Mapping {
        Summary operator()(const Action& a,Summary x) const {
            if (a.assignment) return constant(x.len,*a.assignment);
            if (a.negate) return {x.len,-x.sum,negative(x.hi),negative(x.lo)};
            return x;
        }
    };
    struct Compose {
        Action operator()(Action newer,Action older) const {
            if (newer.assignment) return newer;
            if (!newer.negate) return older;
            if (older.assignment) *older.assignment = -*older.assignment;
            else older.negate = !older.negate;
            return older;
        }
    };

    HeavyLightDecomposition tree;
    I bound;
    LazySegmentTree<Summary,Action,Op,Mapping,Compose> data;

    static int checked(std::size_t n) {
        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("tree subpath size");
        return static_cast<int>(n);
    }
    void check_weight(I x) const {
        if (x < -bound || x > bound) throw std::overflow_error("tree subpath value outside safe bound");
    }
    std::vector<Summary> initial(std::span<const I> values) const {
        std::vector<Summary> ordered(values.size());
        for (int v = 0; v < tree.size(); ++v) {
            check_weight(values[v]);
            ordered[tree.position(v)] = constant(1,values[v]);
        }
        return ordered;
    }
    void edit(int u,int v,const Action& a) {
        tree.for_each_path(u,v,[&](auto s) { data.apply(s.l,s.r,a); });
    }

public:
    TreePathSubpathExtrema(std::span<const I> values,std::span<const std::pair<int,int>> edges,int root = 0)
        : tree(checked(values.size()),edges,root), bound(std::numeric_limits<I>::max()/std::max(1,tree.size())),
          data(initial(values),Summary{},Op{},Mapping{},Compose{}) {}
    I value_bound() const { return bound; }
    void assign(int u,int v,I value) { check_weight(value); edit(u,v,{value,false}); }
    void negate(int u,int v) { edit(u,v,{std::nullopt,true}); }
    TreePathSubpathResult query(int u,int v) {
        Summary state;
        tree.for_each_path(u,v,[&](auto s) {
            auto piece = data.fold(s.l,s.r);
            if (s.reversed) {
                piece.lo = reverse_tri(piece.lo,piece.len);
                piece.hi = reverse_tri(piece.hi,piece.len);
            }
            state = Op{}(state,piece);
        });
        auto hit = [&](Interval x) {
            return SubpathExtremum{x.sum,tree.kth_on_path(u,v,x.l),tree.kth_on_path(u,v,x.r-1)};
        };
        return {state.sum,hit(state.lo.inside),hit(state.hi.inside)};
    }
};

} // namespace eez::daily
