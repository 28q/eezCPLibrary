#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalInducedForestComponentTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalInducedForestComponentTotal.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
struct IntervalInducedForestComponentTotal {
    struct Result{std::uint64_t total=0;std::vector<std::uint64_t> by_right;};
    static Result solve(int n,std::span<const std::pair<int,int>> e){
        using namespace transport_detail;check(n>=0);UnionFind d(n);std::vector<U> loss(n);for(auto [a,b]:e){
            check(0<=a&&a<n&&0<=b&&b<n&&d.merge(a,b));if(b<a)std::swap(a,b);loss[b]+=U(a)+1;}
        Result r;U current=0;for(int i=0;i<n;++i){current=(current+U(i)+1)-loss[i];r.by_right.push_back(current);r.total=add(r.total,current);}return r;
    }
};
} // namespace eez::daily
