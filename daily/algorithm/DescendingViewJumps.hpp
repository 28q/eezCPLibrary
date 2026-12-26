#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingViewJumps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingViewJumps.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>

namespace eez::daily {
inline std::vector<int> descending_view_jumps(std::span<const int>a,int limit){
    using namespace transport_detail;int n=size(a.size());check(limit>=0);std::vector<int>left(n),right(n),stack,ids(n),dp(n);
    for(int i=0;i<n;++i){while(!stack.empty()&&a[stack.back()]<a[i])stack.pop_back();left[i]=stack.empty()?0:stack.back()+1;stack.push_back(i);}
    stack.clear();for(int i=n-1;i>=0;--i){while(!stack.empty()&&a[stack.back()]<a[i])stack.pop_back();right[i]=stack.empty()?n:stack.back();stack.push_back(i);}
    std::iota(ids.begin(),ids.end(),0);std::sort(ids.begin(),ids.end(),[&](int x,int y){return a[x]<a[y];});
    std::vector<int>st(std::size_t(n)*2);auto query=[&](int l,int r){int best=0;std::size_t x=std::size_t(n)+l,y=std::size_t(n)+r;
        while(x<y){if(x&1)best=std::max(best,st[x++]);if(y&1)best=std::max(best,st[--y]);x/=2;y/=2;}return best;};
    auto put=[&](int i,int val){std::size_t x=std::size_t(n)+i;st[x]=val;while(x>1){x/=2;st[x]=std::max(st[2*x],st[2*x+1]);}};
    for(int j=0;j<n;){int end=j+1;while(end<n&&a[ids[end]]==a[ids[j]])++end;for(int k=j;k<end;++k){int i=ids[k];
            int lo=std::max(left[i],i-limit),hi=int(std::min<std::int64_t>(right[i],std::int64_t(i)+limit+1));dp[i]=1+query(lo,hi);}
        for(int k=j;k<end;++k)put(ids[k],dp[ids[k]]);
        j=end;}
    return dp;
}
} // namespace eez::daily
