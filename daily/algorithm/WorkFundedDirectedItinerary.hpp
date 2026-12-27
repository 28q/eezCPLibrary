#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WorkFundedDirectedItinerary.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WorkFundedDirectedItinerary.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <tuple>
#include <functional>

namespace eez::daily {
struct WorkFundedDirectedItinerary {
    using I=std::int64_t;struct Flight{int from,to;std::uint32_t fare;};
    static std::optional<I> minimum(std::span<const std::uint32_t> pay,std::span<const Flight> flights,int s,int t,std::uint32_t initial){
        using namespace transport_detail;int n=size(pay.size());check(0<=s&&s<n&&0<=t&&t<n);for(auto w:pay)check(w>0);std::vector<std::vector<Flight>>g(n);
        for(auto f:flights){check(0<=f.from&&f.from<n&&0<=f.to&&f.to<n);g[f.from].push_back(f);}
        using Label=std::pair<I,I>;using Item=std::tuple<I,I,int,int>;const Label inf{std::numeric_limits<I>::max(),0};
        std::vector<std::vector<Label>>dist(n,std::vector<Label>(n,inf));std::priority_queue<Item,std::vector<Item>,std::greater<Item>>q;
        dist[s][s]={0,-I(initial)};q.emplace(0,-I(initial),s,s);
        while(!q.empty()){auto[worked,neg,u,rich]=q.top();q.pop();if(dist[u][rich]!=Label{worked,neg})continue;if(u==t)return worked;
            I rate=pay[rich],money=-neg;for(auto f:g[u]){I need=std::max<I>(0,I(f.fare)-money),extra=need/rate+(need%rate!=0);int h=pay[f.to]>pay[rich]?f.to:rich;
                Label alt{worked+extra,-(money+extra*rate-f.fare)};if(alt<dist[f.to][h]){dist[f.to][h]=alt;q.emplace(alt.first,alt.second,f.to,h);}}}
        return {};
    }
};
} // namespace eez::daily
