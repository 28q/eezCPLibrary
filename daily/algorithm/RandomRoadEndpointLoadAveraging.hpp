#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomRoadEndpointLoadAveraging.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RandomRoadEndpointLoadAveraging.hpp.html
#include "detail/TransportTree.hpp"
#include "../linear-algebra/DenseMatrix.hpp"
#include "../math/ModInt.hpp"
#include <utility>

namespace eez::daily {
struct RandomRoadEndpointLoadAveraging {
    template<std::uint32_t P=1000000007>static std::vector<std::uint32_t> solve(std::span<const std::int64_t> a,std::span<const std::pair<int,int>> e,std::uint64_t k){
        using namespace transport_detail;int n=size(a.size());using M=ModInt<P>;for(auto[u,v]:e)check(0<=u&&u<n&&0<=v&&v<n);
        std::vector<std::uint32_t> ans;if(!k){for(auto x:a)ans.push_back(M(x).value());return ans;}
        check(!e.empty());M inv=(M(2)*M(e.size())).inv();DenseMatrix<M> step(n,n),x(n,1);
        for(int i=0;i<n;++i){step(i,i)=1;x(i,0)=M(a[i]);}
        for(auto[u,v]:e){step(u,u)-=inv;step(v,v)-=inv;step(u,v)+=inv;step(v,u)+=inv;}
        while(k){if(k&1)x=matrix_product(step,x);k>>=1;if(k)step=matrix_product(step,step);}
        for(int i=0;i<n;++i)ans.push_back(x(i,0).value());
        return ans;
    }
};
} // namespace eez::daily
