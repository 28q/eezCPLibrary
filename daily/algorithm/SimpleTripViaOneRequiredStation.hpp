#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimpleTripViaOneRequiredStation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SimpleTripViaOneRequiredStation.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/MaxFlow.hpp"
#include <utility>

namespace eez::daily {
struct SimpleTripViaOneRequiredStation {
    static bool exists(int n,const std::vector<std::pair<int,int>>& edges,int a,int b,int c){
        using transport_detail::check;auto legal=[n](int x){return x>=0&&x<n;};check(legal(a)&&legal(b)&&legal(c)&&a!=b&&a!=c&&b!=c&&n<(std::numeric_limits<int>::max()-1)/2);
        int sink=2*n;MaxFlow flow(sink+1);
        for(int i=0;i<n;++i)if(i!=b)flow.add_edge(2*i,2*i+1,1);
        for(auto[u,v]:edges){check(legal(u)&&legal(v));flow.add_edge(2*u+1,2*v,1);flow.add_edge(2*v+1,2*u,1);}
        flow.add_edge(2*a+1,sink,1);flow.add_edge(2*c+1,sink,1);return flow.flow(2*b+1,sink,2)==2;
    }
};
} // namespace eez::daily
