#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinomialPrefixQueries.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BinomialPrefixQueries.hpp.html
#include "PrimeCombinatorics.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

// For each (n,k) compute sum_{j=0}^{min(n,k)} C(n,j) mod prime.
inline std::vector<std::uint32_t> binomial_prefix_queries(
    std::span<const std::pair<std::uint32_t,std::uint32_t>> queries,std::uint32_t prime) {
    using U=std::uint32_t;
    using W=std::uint64_t;
    struct Query{U n,k;std::size_t index;W block;};
    U limit=0;
    for(auto [n,k]:queries){(void)k;limit=std::max(limit,n);}
    const PrimeCombinatorics fact(prime,limit);
    const auto sq=std::max<std::size_t>(1,std::size_t(std::sqrt(static_cast<long double>(queries.size()))));
    const W width=std::max<W>(1,(W(limit)+1)/sq);
    std::vector<Query> order;
    order.reserve(queries.size());
    for(std::size_t i=0;i<queries.size();++i){
        auto [n,k]=queries[i];k=std::min(n,k);
        order.push_back({n,k,i,k/width});
    }
    std::sort(order.begin(),order.end(),[](const Query& a,const Query& b){
        if(a.block!=b.block)return a.block<b.block;
        if(a.n!=b.n)return a.n<b.n;
        return a.k<b.k;
    });
    const auto add=[&](U a,U b){const W s=W(a)+b;return U(s>=prime?s-prime:s);};
    const auto sub=[&](U a,U b){return a>=b?a-b:a+(prime-b);};
    W block=~W{0};
    U n=0,k=0,s=1;
    std::vector<U> ans(queries.size());
    for(const auto& q:order){
        if(q.block!=block){block=q.block;n=k=0;s=1;}
        // Traverse n only upwards inside a block; no inverse of 2 is required.
        while(n<q.n){s=sub(add(s,s),fact.choose(n,k));++n;}
        while(k<q.k){++k;s=add(s,fact.choose(n,k));}
        while(k>q.k){s=sub(s,fact.choose(n,k));--k;}
        ans[q.index]=s;
    }
    return ans;
}

} // namespace eez::daily
