#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronousLeafClosureRounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousLeafClosureRounds.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
class SynchronousLeafClosureRounds{
    std::vector<int> surviving_;
public:
    std::vector<int> round;
    explicit SynchronousLeafClosureRounds(const std::vector<int>& p){
        using namespace transport_detail;Tree t(p);std::vector<int> deg(t.n),q;round.assign(t.n,0);surviving_.assign(static_cast<std::size_t>(t.n)+1,0);surviving_[0]=t.n;
        for(int v=0;v<t.n;++v){deg[v]=size(t.child[v].size())+(p[v]>=0);if(deg[v]<=1){round[v]=1;q.push_back(v);}}
        for(std::size_t i=0;i<q.size();++i){int v=q[i];++surviving_[round[v]];auto cut=[&](int u){if(u>=0 && !round[u] && --deg[u]<=1){round[u]=round[v]+1;q.push_back(u);}};
            cut(p[v]);for(int u:t.child[v])cut(u);}
        for(std::size_t i=1;i<surviving_.size();++i)surviving_[i]=surviving_[i-1]-surviving_[i];
    }
    int remaining(std::uint64_t k) const{return k>=surviving_.size()?0:surviving_[static_cast<std::size_t>(k)];}
};
} // namespace eez::daily
