#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactSlidingRouteCountNetwork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactSlidingRouteCountNetwork.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct ExactSlidingRouteCountNetwork {
    static std::optional<std::vector<std::pair<int,int>>> build(int n,std::uint64_t m) {
        using namespace transport_detail;check(2<=n&&n<=66);int bits=n-2;bool full=false;
        if(bits<64){U cap=U{1}<<bits;if(m>cap)return std::nullopt;full=m==cap;}
        std::vector<std::pair<int,int>>edges;for(int i=1;i<n;++i)for(int j=i+1;j<n;++j)edges.emplace_back(i,j);
        if(full){for(int j=1;j<n;++j)edges.emplace_back(0,j);}
        else for(int bit=0;bit<bits;++bit)if((m>>bit)&1U)edges.emplace_back(0,n-2-bit);
        return edges;
    }
};
} // namespace eez::daily
