#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeadlineChickOvertakeAssists.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DeadlineChickOvertakeAssists.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <algorithm>

namespace eez::daily {
struct ChickOvertakePlan{std::uint64_t assists=0;std::vector<int> selected;};
inline std::optional<ChickOvertakePlan> deadline_chick_overtake_assists(const std::vector<std::uint64_t>& x,const std::vector<std::uint64_t>& speed,std::uint64_t barn,std::uint64_t time,int k){
    using namespace transport_detail;int n=size(x.size());check(x.size()==speed.size() && k>=0 && k<=n);
    for(int i=0;i<n;++i)check(x[i]<=barn && (i==0 || x[i-1]<x[i]));
    U blockers=0;ChickOvertakePlan ans;
    for(int i=n-1;i>=0 && static_cast<int>(ans.selected.size())<k;--i){U dist=barn-x[i];
        bool ok=time?speed[i]>=dist/time+(dist%time!=0):dist==0;
        if(ok){ans.assists+=blockers;ans.selected.push_back(i);}else ++blockers;
    }
    if(static_cast<int>(ans.selected.size())!=k)return std::nullopt;
    std::reverse(ans.selected.begin(),ans.selected.end());return ans;
}
} // namespace eez::daily
