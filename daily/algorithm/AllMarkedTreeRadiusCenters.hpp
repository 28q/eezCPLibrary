#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllMarkedTreeRadiusCenters.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AllMarkedTreeRadiusCenters.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>

namespace eez::daily {
inline std::vector<int> all_marked_tree_radius_centers(const std::vector<int>&parent,const std::vector<int>&marked,int radius){
    using namespace transport_detail;check(radius>=0);if(parent.empty()){check(marked.empty());return {};}Tree t(parent);for(int v:marked)check(v>=0&&v<t.n);
    if(marked.empty()){std::vector<int>all(t.n);std::iota(all.begin(),all.end(),0);return all;}
    auto distances=[&](int src){std::vector<int>d(t.n,-1),todo{src};d[src]=0;for(std::size_t i=0;i<todo.size();++i){int v=todo[i];auto go=[&](int u){
                if(u>=0&&d[u]<0){d[u]=d[v]+1;todo.push_back(u);}};go(parent[v]);for(int u:t.child[v])go(u);}return d;};
    auto far=[&](const std::vector<int>&d){int a=marked[0];for(int v:marked)if(d[v]>d[a])a=v;return a;};
    int a=far(distances(marked[0]));auto da=distances(a),db=distances(far(da));std::vector<int>answer;
    for(int v=0;v<t.n;++v)if(std::max(da[v],db[v])<=radius)answer.push_back(v);
    return answer;
}
} // namespace eez::daily
