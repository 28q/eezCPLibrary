#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreePathMedianGame.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreePathMedianGame.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::int32_t alternating_tree_path_median_game(const std::vector<int>& p,const std::vector<std::int32_t>& value){
    using namespace transport_detail;Tree t(p);check(p.size()==value.size());auto levels=value;std::sort(levels.begin(),levels.end());levels.erase(std::unique(levels.begin(),levels.end()),levels.end());
    std::size_t n=levels.size();std::vector<int> bit(n+1);std::vector<std::int32_t> pay(t.n);
    auto add=[&](std::size_t at,int v){for(++at;at<=n;at+=at&-at)bit[at]+=v;};
    auto kth=[&](int rank){std::size_t pos=0,k=1;while(k<=n/2)k*=2;
        for(;k;k/=2)if(k<=n-pos && bit[pos+k]<rank){rank-=bit[pos+k];pos+=k;}
        return levels[pos];};
    std::vector<std::pair<int,bool>> stack{{t.root,false}};
    while(!stack.empty()){auto [v,exit]=stack.back();stack.pop_back();auto id=std::size_t(std::lower_bound(levels.begin(),levels.end(),value[v])-levels.begin());
        if(!exit){add(id,1);stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}
        else{if(t.child[v].empty()){int cnt=t.depth[v]+1;auto sum=std::int64_t(kth(cnt/2+cnt%2))+kth(cnt/2+1);
                pay[v]=static_cast<std::int32_t>(sum>=0?sum/2:-((-sum+1)/2));}
            else{pay[v]=pay[t.child[v][0]];for(int u:t.child[v])pay[v]=t.depth[v]%2?std::min(pay[v],pay[u]):std::max(pay[v],pay[u]);}
            add(id,-1);}
    }
    return pay[t.root];
}
} // namespace eez::daily
