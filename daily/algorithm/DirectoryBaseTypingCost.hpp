#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectoryBaseTypingCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectoryBaseTypingCost.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct DirectoryTypingResult {std::uint64_t cost;int directory;};
inline DirectoryTypingResult directory_base_typing_cost(const std::vector<int>& parent,
    const std::vector<std::uint32_t>& name_length,std::uint32_t up=3){
    using namespace transport_detail;check(parent.size()==name_length.size());Tree t(parent);
    if(t.n==1)return {0,t.root};
    std::vector<U>cnt(t.n),total(t.n);auto mul=[](U x,U y){
        if(y&&x>std::numeric_limits<U>::max()/y)throw std::overflow_error("directory cost");
        return x*y;};
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;
        if(t.child[v].empty())cnt[v]=1;
        for(int w:t.child[v]){cnt[v]+=cnt[w];U down=U(name_length[w])+!t.child[w].empty();
            total[v]=add(total[v],add(total[w],mul(down,cnt[w])));}}
    DirectoryTypingResult best{total[t.root],t.root};
    for(int v:t.order)if(!t.child[v].empty()){
        if(v!=t.root)total[v]=add(total[parent[v]]-mul(cnt[v],U(name_length[v])+1),mul(cnt[t.root]-cnt[v],up));
        if(total[v]<best.cost||(total[v]==best.cost&&v<best.directory))best={total[v],v};}
    return best;
}
} // namespace eez::daily
