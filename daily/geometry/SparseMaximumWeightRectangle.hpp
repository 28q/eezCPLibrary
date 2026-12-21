#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SparseMaximumWeightRectangle.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SparseMaximumWeightRectangle.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct RectangleWeightPoint {
    std::int64_t x,y,weight;
};
struct SparseMaximumWeightRectangle {
    std::int64_t sum,xmin,ymin,xmax,ymax;
};
enum class RectangleEmptyPolicy { require_point, allow_empty };

inline std::optional<SparseMaximumWeightRectangle> sparse_maximum_weight_rectangle(
    std::span<const RectangleWeightPoint> points,
    RectangleEmptyPolicy policy=RectangleEmptyPolicy::require_point) {
    using I=std::int64_t;
    using U=std::uint64_t;
    if (points.empty()) return std::nullopt;
    std::vector<I> xs,ys;
    xs.reserve(points.size()); ys.reserve(points.size());
    U pos=0,neg=0;
    for (auto [x,y,w]:points) {
        xs.push_back(x); ys.push_back(y);
        constexpr auto max=U(std::numeric_limits<I>::max());
        if (w>=0) {
            if (U(w)>max-pos) throw std::overflow_error("rectangle positive weight sum");
            pos+=U(w);
        } else {
            const U abs=0-U(w);
            if (abs>max+1-neg) throw std::overflow_error("rectangle negative weight sum");
            neg+=abs;
        }
    }
    auto compress=[](auto& a) {
        std::sort(a.begin(),a.end());
        a.erase(std::unique(a.begin(),a.end()),a.end());
    };
    compress(xs); compress(ys);
    const bool transpose=xs.size()>ys.size();
    if (transpose) std::swap(xs,ys);
    std::vector<std::vector<std::pair<std::size_t,I>>> columns(xs.size());
    for (auto [x,y,w]:points) {
        if (transpose) std::swap(x,y);
        auto i=std::lower_bound(xs.begin(),xs.end(),x)-xs.begin();
        auto j=std::lower_bound(ys.begin(),ys.end(),y)-ys.begin();
        columns[i].emplace_back(j,w);
    }
    struct Segment { I sum=0; std::size_t lo=0,hi=0; };
    struct Node { bool used=false; Segment all,prefix,suffix,best; };
    auto join=[](Segment a,Segment b){return Segment{a.sum+b.sum,a.lo,b.hi};};
    auto better=[](Segment a,Segment b){return a.sum>=b.sum?a:b;};
    auto combine=[&](Node a,Node b) -> Node {
        if (!a.used) return b;
        if (!b.used) return a;
        return {true,join(a.all,b.all),
            better(a.prefix,join(a.all,b.prefix)),
            better(b.suffix,join(a.suffix,b.all)),
            better(better(a.best,b.best),join(a.suffix,b.prefix))};
    };
    std::vector<Node> tree;
    std::size_t base=1;
    while (base<ys.size()) {
        if (base>tree.max_size()/2) throw std::length_error("rectangle index too large");
        base*=2;
    }
    if (base>tree.max_size()/2) throw std::length_error("rectangle index too large");
    tree.resize(2*base);
    std::optional<SparseMaximumWeightRectangle> answer;
    for (std::size_t l=0;l<xs.size();++l) {
        std::fill(tree.begin(),tree.end(),Node{});
        for (std::size_t r=l;r<xs.size();++r) {
            for (auto [j,w]:columns[r]) {
                auto v=base+j;
                const Segment s{tree[v].all.sum+w,j,j};
                tree[v]={true,s,s,s,s};
                for (v/=2;v;v/=2) tree[v]=combine(tree[2*v],tree[2*v+1]);
            }
            const auto [s,lo,hi]=tree[1].best;
            if (!answer || s>answer->sum) {
                if (transpose) answer=SparseMaximumWeightRectangle{s,ys[lo],xs[l],ys[hi],xs[r]};
                else answer=SparseMaximumWeightRectangle{s,xs[l],ys[lo],xs[r],ys[hi]};
            }
        }
    }
    if (policy==RectangleEmptyPolicy::allow_empty && answer->sum<0) return std::nullopt;
    return answer;
}

} // namespace eez::daily
