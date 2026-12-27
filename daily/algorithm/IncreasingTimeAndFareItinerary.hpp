#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingTimeAndFareItinerary.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTimeAndFareItinerary.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
#include <iterator>

namespace eez::daily {
struct IncreasingTimeAndFareItinerary {
    struct Road{int from,to;std::int64_t weight;};
    static std::vector<int> solve(int n,std::span<const Road> e) {
        using namespace transport_detail;check(n>=0);int m=size(e.size()),best=-1;
        std::vector<std::map<std::int64_t,int>> frontier(n);std::vector<int> len(m,1),prev(m,-1);
        for(int i=0;i<m;++i){
            auto [u,v,w]=e[i];check(0<=u&&u<n&&0<=v&&v<n);
            auto p=frontier[u].lower_bound(w);
            if(p!=frontier[u].begin()){prev[i]=std::prev(p)->second;len[i]=len[prev[i]]+1;}
            if(best<0||len[best]<len[i])best=i;
            auto &f=frontier[v];auto j=f.lower_bound(w);
            if(j!=f.begin()&&len[std::prev(j)->second]>=len[i])continue;
            if(j!=f.end()&&j->first==w&&len[j->second]>=len[i])continue;
            while(j!=f.end()&&len[j->second]<=len[i])j=f.erase(j);
            f.emplace_hint(j,w,i);
        }
        std::vector<int> ans;while(best>=0){ans.push_back(best);best=prev[best];}
        std::reverse(ans.begin(),ans.end());return ans;
    }
};
} // namespace eez::daily
