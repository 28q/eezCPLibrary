#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TiedInterviewServerPossibilities.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TiedInterviewServerPossibilities.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct InterviewServerSet{std::uint64_t start;std::vector<int> servers;};
inline InterviewServerSet tied_interview_server_possibilities(const std::vector<std::uint32_t>& duration,int k){
    using namespace transport_detail;int n=size(duration.size());check(k>0 && k<=n);for(auto d:duration)check(d>0);
    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>> q;for(int i=0;i<k;++i)q.emplace(duration[i],i);
    std::vector<std::vector<int>> ties;int next=k;U end=0;std::vector<bool> can(k);
    for(;;){auto t=q.top().first;std::vector<int> group;while(!q.empty() && q.top().first==t){group.push_back(q.top().second);q.pop();}
        if(group.size()>static_cast<std::size_t>(n-next)){end=t;for(int i:group)can[i]=true;break;}
        for(int i:group)q.emplace(t+duration[next++],i);
        if(group.size()>1)ties.push_back(std::move(group));}
    for(auto it=ties.rbegin();it!=ties.rend();++it)if(std::any_of(it->begin(),it->end(),[&](int v){return can[v];}))for(int v:*it)can[v]=true;
    std::vector<int> possible;for(int i=0;i<k;++i)if(can[i])possible.push_back(i);return {end,std::move(possible)};
}
} // namespace eez::daily
