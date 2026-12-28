#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingJumpTollProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingJumpTollProfile.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct AlternatingJumpTollProfile {
    static std::vector<std::optional<std::uint64_t>> totals(const std::vector<std::uint32_t>& tail) {
        using namespace transport_detail;
        int m=size(tail.size());check(m<=(std::numeric_limits<int>::max()-2)/2);
        for(auto x:tail)check(x>0);
        int n=m+1;std::vector<int> mark(2*n),end(2*n),path;
        std::vector<U> sum(2*n);std::vector<std::optional<U>> out(m);
        for(int i=1;i<n;++i) {
            path.clear();int s=2*i+1,term=0;U cost=0;
            for(;;) {
                if(mark[s]){if(mark[s]==1)term=-1;else{term=end[s];cost=sum[s];}break;}
                mark[s]=1;path.push_back(s);int v=s/2;bool left=s%2;
                std::int64_t w=tail[v-1],next=left?v-w:v+w;
                if(next<0||next>=n)break;
                if(next==0){term=left?-1:1;break;}
                s=int(2*next)+!left;
            }
            for(auto j=path.rbegin();j!=path.rend();++j){int u=*j;cost=add(cost,tail[u/2-1]);sum[u]=cost;end[u]=term;mark[u]=2;}
            if(term!=-1)out[i-1]=add(cost,U(i)*(term?2:1));
        }
        return out;
    }
};
} // namespace eez::daily
