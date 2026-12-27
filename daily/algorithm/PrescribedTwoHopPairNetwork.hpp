#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedTwoHopPairNetwork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedTwoHopPairNetwork.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct PrescribedTwoHopPairNetwork {
    static std::optional<std::vector<std::pair<int,int>>> solve(int n,std::uint64_t k){
        using namespace transport_detail;check(n>=1);U cap=n<3?0:U(n-1)*(n-2)/2;if(k>cap)return {};
        std::vector<std::pair<int,int>> ans;for(int i=1;i<n;++i)ans.emplace_back(0,i);
        U extra=cap-k;for(int i=1;i<n&&extra;++i)for(int j=i+1;j<n&&extra;++j){ans.emplace_back(i,j);--extra;}
        return ans;
    }
};
} // namespace eez::daily
