#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicLiteralRepaint.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicLiteralRepaint.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DyadicRepaintStroke{std::size_t node;int color;};
struct DyadicRepaintAnswer{std::int64_t cost;std::vector<DyadicRepaintStroke> strokes;};
// Paint any non-disabled dyadic tree node in a single literal color for its listed fee.
inline std::optional<DyadicRepaintAnswer> dyadic_literal_repaint(
        std::span<const int> p,std::span<const int> q,std::span<const int> price,std::size_t cell_budget=4'000'000){
    const auto n=p.size();if(n!=q.size() || (n && (n&(n-1))))return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max())/2)throw std::length_error("sequence too long");
    if(price.size()!=2*n)return std::nullopt;
    if(!n)return DyadicRepaintAnswer{0,{}};
    std::vector<int> colors(q.begin(),q.end());std::sort(colors.begin(),colors.end());
    colors.erase(std::unique(colors.begin(),colors.end()),colors.end());const auto c=colors.size(),w=c+1;
    if(w>cell_budget/(2*n))throw std::length_error("dyadic color DP budget");
    constexpr auto inf=std::numeric_limits<std::int64_t>::max();
    std::vector<std::int64_t> d(2*n*w,inf);std::vector<bool> paint(2*n*w);
    std::vector<std::size_t> best(2*n,c);
    for(std::size_t v=2*n;--v;){
        if(price[v]<-1)return std::nullopt;
        auto get=[&](std::size_t col)->std::int64_t{
            if(v>=n)return (col==c?p[v-n]:colors[col])==q[v-n]?0:inf;
            auto a=d[2*v*w+col],b=d[(2*v+1)*w+col];return a==inf || b==inf?inf:a+b;
        };
        std::int64_t cheapest=inf;
        if(price[v]>=0)for(std::size_t j=0;j<c;++j){
            auto base=get(j);if(base!=inf && base+price[v]<cheapest){cheapest=base+price[v];best[v]=j;}
        }
        for(std::size_t j=0;j<w;++j){auto same=get(j);paint[v*w+j]=cheapest<same;d[v*w+j]=std::min(same,cheapest);}
    }
    if(d[w+c]==inf)return std::nullopt;
    DyadicRepaintAnswer a{d[w+c],{}};std::vector<std::pair<std::size_t,std::size_t>> todo;todo.emplace_back(1,c);
    while(!todo.empty()){
        auto [v,state]=todo.back();todo.pop_back();
        if(paint[v*w+state]){state=best[v];a.strokes.push_back({v,colors[state]});}
        if(v<n){todo.emplace_back(2*v+1,state);todo.emplace_back(2*v,state);}
    }
    return a;
}
}  // namespace eez::daily
