#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerminalOnlyStationNetwork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TerminalOnlyStationNetwork.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <optional>
#include <numeric>

namespace eez::daily {
struct TerminalOnlyStationNetwork {
    struct Link{int a,b;std::uint32_t cost;};struct Result{std::uint64_t cost;std::vector<int> edges;};
    static std::optional<Result> minimum(const std::vector<int>& leaf,const std::vector<Link>& links){
        int n=transport_detail::size(leaf.size()),m=transport_detail::size(links.size());transport_detail::bits(leaf);
        auto legal=[n](int v){return v>=0&&v<n;};for(auto e:links)transport_detail::check(legal(e.a)&&legal(e.b)&&e.a!=e.b);
        Result r{0,{}};if(n<=1)return r;
        std::vector<int> order(m);std::iota(order.begin(),order.end(),0);
        std::stable_sort(order.begin(),order.end(),[&](int a,int b){return links[a].cost<links[b].cost;});
        UnionFind uf(n);std::vector<bool> used(n);
        auto take=[&](int i){r.edges.push_back(i);r.cost+=links[i].cost;};
        if(n==2){if(order.empty())return std::nullopt;take(order.front());return r;}
        for(int i:order){auto[a,b,w]=links[i];(void)w;
            if(!leaf[a]&&!leaf[b]){if(uf.merge(a,b))take(i);}
            else if(leaf[a]!=leaf[b]){int l=leaf[a]?a:b;if(!used[l]){used[l]=true;take(i);}}}
        if(r.edges.size()!=std::size_t(n-1))return std::nullopt;
        return r;
    }
};
} // namespace eez::daily
