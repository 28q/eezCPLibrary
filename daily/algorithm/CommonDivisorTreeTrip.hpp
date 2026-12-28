#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonDivisorTreeTrip.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonDivisorTreeTrip.hpp.html
#include "detail/TransportTree.hpp"
#include "../math/PrimeSieve.hpp"

namespace eez::daily {
struct CommonDivisorTreeTrip {
    static int longest(const std::vector<int>& p,const std::vector<std::uint32_t>& a){
        transport_detail::Tree t(p);transport_detail::check(p.size()==a.size());for(auto x:a)transport_detail::check(x>0);
        PrimeSieve sieve(*std::max_element(a.begin(),a.end()));struct State{std::uint32_t prime;int len;};
        std::vector<std::vector<State>> ends(t.n);int best=0;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it;for(auto f:sieve.factorize(a[u]))ends[u].push_back({f.first,1});
            if(!ends[u].empty())best=std::max(best,1);
            for(int v:t.child[u]){std::size_t i=0,j=0;while(i<ends[u].size()&&j<ends[v].size()){auto& x=ends[u][i];auto y=ends[v][j];
                if(x.prime<y.prime)++i;else if(y.prime<x.prime)++j;else{best=std::max(best,x.len+y.len);x.len=std::max(x.len,y.len+1);++i;++j;}}}}
        return best;
    }
};
} // namespace eez::daily
