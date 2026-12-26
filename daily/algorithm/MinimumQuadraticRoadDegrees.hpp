#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumQuadraticRoadDegrees.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumQuadraticRoadDegrees.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct QuadraticRoadDegreeResult{std::uint64_t cost;std::vector<int>degree;};
inline QuadraticRoadDegreeResult minimum_quadratic_road_degrees(const std::vector<std::uint32_t>&weight){
    using namespace transport_detail;int n=size(weight.size());QuadraticRoadDegreeResult a{0,std::vector<int>(n,n>1?1:0)};if(n<=1)return a;
    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;for(int i=0;i<n;++i){a.cost=add(a.cost,weight[i]);q.emplace(3*U(weight[i]),i);}
    for(int step=0;step<n-2;++step){auto [delta,v]=q.top();q.pop();a.cost=add(a.cost,delta);++a.degree[v];
        q.emplace((2*U(a.degree[v])+1)*weight[v],v);}
    return a;
}
} // namespace eez::daily
