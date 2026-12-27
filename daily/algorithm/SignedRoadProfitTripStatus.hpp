#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedRoadProfitTripStatus.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedRoadProfitTripStatus.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
enum class SignedTripState{unreachable,finite,unbounded};
struct SignedTripProfit{SignedTripState state;std::int64_t profit;};
struct SignedProfitRoad{int from,to;std::int32_t amount;};
class SignedRoadProfitTrips{
    std::vector<int> group_;std::vector<std::int64_t> value_;std::vector<unsigned char> unbounded_;
public:
    SignedRoadProfitTrips(int n,const std::vector<SignedProfitRoad>& roads){
        using namespace transport_detail;check(n>=0);group_.assign(n,-1);value_.assign(n,0);unbounded_.assign(n,0);
        std::vector<std::vector<std::pair<int,std::int64_t>>> adj(n);
        for(auto [a,b,c]:roads){check(a>=0 && a<n && b>=0 && b<n);adj[a].emplace_back(b,c);adj[b].emplace_back(a,-static_cast<std::int64_t>(c));}
        for(int s=0;s<n;++s)if(group_[s]<0){group_[s]=s;std::vector<int> stack{s};
            while(!stack.empty()){int v=stack.back();stack.pop_back();for(auto [u,c]:adj[v]){
                auto next=value_[v]+c;if(group_[u]<0){group_[u]=s;value_[u]=next;stack.push_back(u);}
                else if(value_[u]!=next)unbounded_[s]=1;}}}
    }
    SignedTripProfit query(int s,int t) const{
        int n=static_cast<int>(group_.size());transport_detail::check(s>=0 && s<n && t>=0 && t<n);
        if(group_[s]!=group_[t])return {SignedTripState::unreachable,0};
        if(unbounded_[group_[s]])return {SignedTripState::unbounded,0};
        return {SignedTripState::finite,value_[t]-value_[s]};
    }
};
} // namespace eez::daily
