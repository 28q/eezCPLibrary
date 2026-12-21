#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ScheduledEarliestArrival.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ScheduledEarliestArrival.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct ScheduledTrip { int from,to; std::int64_t departure,arrival; };

class ScheduledEarliestArrival {
    using I=std::int64_t;
    using Id=std::size_t;
    struct Link { int to; std::vector<Id> ordered,suffix_best; };
    int n_;
    std::vector<ScheduledTrip> trips_;
    std::vector<std::vector<Link>> links_;

    void check(int v) const {
        if(v<0 || v>=n_) throw std::out_of_range("scheduled route vertex");
    }

public:
    class Paths {
        friend class ScheduledEarliestArrival;
        int source_;
        std::vector<std::optional<I>> times_;
        std::vector<int> parent_;
        std::vector<Id> trip_;

        Paths(int n,int s):source_(s),times_(n),parent_(n,-1),trip_(n) {}

    public:
        std::optional<I> arrival(int target) const {return times_.at(target);}
        const std::vector<std::optional<I>>& arrivals() const {return times_;}
        std::optional<std::vector<Id>> itinerary(int target) const {
            if(!arrival(target)) return std::nullopt;
            std::vector<Id> route;
            for(int v=target;v!=source_;v=parent_[v]) route.push_back(trip_[v]);
            std::reverse(route.begin(),route.end());
            return route;
        }
    };

    ScheduledEarliestArrival(int n,std::span<const ScheduledTrip> trips):n_(n),trips_(trips.begin(),trips.end()) {
        if(n<0) throw std::invalid_argument("negative scheduled route size");
        for(auto [u,v,d,a]:trips_) {
            check(u);check(v);
            if(a<d) throw std::invalid_argument("arrival precedes departure");
        }
        links_.resize(n);
        std::vector<Id> order(trips_.size());std::iota(order.begin(),order.end(),Id{0});
        std::sort(order.begin(),order.end(),[&](Id i,Id j) {
            const auto& a=trips_[i];const auto& b=trips_[j];
            return std::tuple{a.from,a.to,a.departure,i}<std::tuple{b.from,b.to,b.departure,j};
        });
        for(Id i:order) {
            const auto& t=trips_[i];
            auto& row=links_[t.from];
            if(row.empty() || row.back().to!=t.to) row.push_back({t.to,{},{}});
            row.back().ordered.push_back(i);
        }
        for(auto& row:links_) for(auto& link:row) {
            link.suffix_best.resize(link.ordered.size());
            Id best=link.ordered.back();
            for(Id j=link.ordered.size();j-->0;) {
                const Id a=link.ordered[j];
                if(std::pair{trips_[a].arrival,a}<std::pair{trips_[best].arrival,best}) best=a;
                link.suffix_best[j]=best;
            }
        }
    }

    Paths earliest_from(int source,I start_time) const {
        check(source);
        Paths out(n_,source);
        out.times_[source]=start_time;
        using Item=std::pair<I,int>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;
        queue.emplace(start_time,source);
        while(!queue.empty()) {
            const auto [time,u]=queue.top();queue.pop();
            if(*out.times_[u]!=time) continue;
            for(const Link& link:links_[u]) {
                const auto it=std::lower_bound(link.ordered.begin(),link.ordered.end(),time,
                    [&](Id j,I t){return trips_[j].departure<t;});
                if(it==link.ordered.end()) continue;
                const Id id=link.suffix_best[it-link.ordered.begin()];
                const auto arrive=trips_[id].arrival;
                if(!out.times_[link.to] || arrive<*out.times_[link.to]) {
                    out.times_[link.to]=arrive;out.parent_[link.to]=u;out.trip_[link.to]=id;
                    queue.emplace(arrive,link.to);
                }
            }
        }
        return out;
    }
};

}  // namespace eez::daily
