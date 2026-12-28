#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CurvedHighwayLaneDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CurvedHighwayLaneDistance.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <optional>
#include <utility>

namespace eez::daily {
struct CurvedHighwayLaneDistance {
    struct Curve{int stretch,slope;};
    static std::optional<std::int64_t> minimum(int m,const std::vector<int>& length,const std::vector<Curve>& curve,
                                               int k,int r,int first,int last){
        using transport_detail::check;using I=std::int64_t;const I inf=std::numeric_limits<I>::max()/4;
        int n=transport_detail::size(length.size());check(n>0&&n<=100000&&m>0&&m<=100000&&first>=0&&first<m&&last>=0&&last<m);
        check(curve.size()+1==length.size()&&k>0&&k<=1000000&&r>=0&&r<=1000000);
        std::vector<I> dp(m,inf),next(m);dp[first]=0;
        for(int h=0;h<n;++h){int len=length[h];check(len>=0&&len<=1000000);int reach=std::min(len/k,m-1);
            std::fill(next.begin(),next.end(),inf);
            for(int sign:{1,-1}){std::deque<std::pair<int,I>> q;
                for(int i=0;i<m;++i){int v=sign==1?i:m-1-i;while(!q.empty()&&q.front().first<i-reach)q.pop_front();
                    if(dp[v]!=inf){I x=dp[v]-I(r)*i;while(!q.empty()&&q.back().second>=x)q.pop_back();q.emplace_back(i,x);}
                    if(!q.empty())next[v]=std::min(next[v],q.front().second+I(r)*i+len);
                }}
            if(h+1<n){auto [s,c]=curve[h];check(s>=-1000000&&s<=1000000&&c>=-1000000&&c<=1000000);
                for(int v=0;v<m;++v){I price=s+I(c)*(v+1);check(price>=0);if(next[v]!=inf)next[v]+=price;}}
            dp.swap(next);
        }
        if(dp[last]==inf)return std::nullopt;
        return dp[last];
    }
};
} // namespace eez::daily
