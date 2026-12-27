#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryTwoStopEndpointPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryTwoStopEndpointPairs.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct MandatoryTwoStopEndpointPairs {
    std::vector<int> left,right;
    std::uint64_t count() const {return std::uint64_t(left.size())*right.size();}
    static MandatoryTwoStopEndpointPairs solve(int n,std::span<const std::pair<int,int>> e,int a,int b) {
        using transport_detail::check;
        check(0<=a&&a<n&&0<=b&&b<n&&a!=b); std::vector<std::vector<int>> g(n);
        for(auto [u,v]:e){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}
        auto visit=[&](int start,int skip){
            std::vector<char> used(n);std::vector<int> q{start};used[start]=1;
            for(std::size_t i=0;i<q.size();++i) for(int v:g[q[i]]) if(v!=skip&&!used[v]){used[v]=1;q.push_back(v);}
            return used;
        };
        auto all=visit(a,-1);check(std::find(all.begin(),all.end(),0)==all.end());
        auto x=visit(b,a),y=visit(a,b);MandatoryTwoStopEndpointPairs out;
        for(int v=0;v<n;++v) if(v!=a&&v!=b){if(!x[v])out.left.push_back(v);if(!y[v])out.right.push_back(v);}
        return out;
    }
};
} // namespace eez::daily
