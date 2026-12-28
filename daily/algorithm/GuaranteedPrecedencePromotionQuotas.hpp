#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct GuaranteedPrecedencePromotionQuotas {
    struct Result{std::vector<int> earliest,latest,certain,impossible;};
    static Result analyze(int n,const std::vector<std::pair<int,int>>& rules){
        using transport_detail::check;check(n>=0);std::vector<std::vector<int>> g(n);
        for(auto[u,v]:rules){check(u>=0&&u<n&&v>=0&&v<n&&u!=v);g[u].push_back(v);}
        Result r{std::vector<int>(n,1),std::vector<int>(n,n),std::vector<int>(std::size_t(n)+1),std::vector<int>(std::size_t(n)+1)};
        std::vector<int> seen(n,-1);
        for(int s=0;s<n;++s){std::vector<int> q{s};seen[s]=s;
            for(std::size_t j=0;j<q.size();++j)for(int v:g[q[j]]){check(v!=s);if(seen[v]!=s){seen[v]=s;++r.earliest[v];--r.latest[s];q.push_back(v);}}}
        for(int v=0;v<n;++v){++r.certain[r.latest[v]];++r.impossible[r.earliest[v]];}
        int possible=0;for(std::size_t k=0;k<=std::size_t(n);++k){if(k)r.certain[k]+=r.certain[k-1];possible+=r.impossible[k];r.impossible[k]=n-possible;}
        return r;
    }
};
} // namespace eez::daily
