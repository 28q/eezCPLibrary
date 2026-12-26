#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BranchDivisibleServerPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BranchDivisibleServerPairs.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>
#include <utility>

namespace eez::daily {
inline std::vector<std::uint64_t> branch_divisible_server_pairs(const std::vector<int>& p,const std::vector<std::uint32_t>& length,std::uint32_t period){
    using namespace transport_detail;Tree t(p);check(p.size()==length.size() && !length[t.root] && period);
    std::vector<std::vector<std::pair<int,std::uint32_t>>> g(t.n);
    for(int v:t.order)if(v!=t.root){check(length[v]>0);g[v].emplace_back(p[v],length[v]);g[p[v]].emplace_back(v,length[v]);}
    std::vector<U> answer(t.n);
    for(int r=0;r<t.n;++r){U prior=0;
        for(auto [u,w]:g[r]){std::vector<std::tuple<int,int,U>> st{{u,r,w%period}};U count=0;
            while(!st.empty()){auto [v,prev,z]=st.back();st.pop_back();count+=z==0;for(auto [j,len]:g[v])if(j!=prev)st.emplace_back(j,v,(z+len)%period);}
            answer[r]+=prior*count;prior+=count;
        }
    }
    return answer;
}
} // namespace eez::daily
