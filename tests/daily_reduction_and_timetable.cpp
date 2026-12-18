#include "../daily/graph/DAGTransitiveReduction.hpp"
#include "../daily/graph/ScheduledEarliestArrival.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 gen(128467);
    auto draw=[&](unsigned x){return static_cast<int>(gen()%x);};
    for(int it=0;it<2900;++it) {
        const int n=draw(18);
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::shuffle(order.begin(),order.end(),gen);
        std::vector<std::pair<int,int>> edges;
        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(!draw(4)) {
            edges.emplace_back(order[i],order[j]);
            if(!draw(3)) edges.push_back(edges.back());
        }
        std::shuffle(edges.begin(),edges.end(),gen);
        std::vector<std::size_t> expected;
        for(std::size_t i=0;i<edges.size();++i) {
            const auto [s,t]=edges[i];
            if(std::find(edges.begin(),edges.end(),edges[i])!=edges.begin()+i) continue;
            std::vector<bool> seen(n);
            seen[s]=true;
            for(int u:order) if(seen[u]) for(auto [a,b]:edges)
                if(a==u && std::pair{a,b}!=std::pair{s,t}) seen[b]=true;
            if(!seen[t]) expected.push_back(i);
        }
        assert(dag_transitive_reduction(n,edges)==expected);
    }
    const std::vector<std::pair<int,int>> cycle{ {0,1}, {1,2}, {2,0} },loop{ {0,0} };
    assert(!dag_transitive_reduction(3,cycle));
    assert(!dag_transitive_reduction(1,loop));
    {
        // Over 64 tested targets and over 64 essential target bits across blocks.
        std::vector<std::pair<int,int>> edges;
        for(int v=1;v<150;++v) edges.emplace_back(0,v);
        for(int v=1;v<149;++v) edges.emplace_back(v,v+1);
        const auto x=dag_transitive_reduction(150,edges);
        assert(x->size()==149 && x->front()==0 && x->at(1)==149);
    }
    for(int it=0;it<2600;++it) {
        const int n=1+draw(12),m=draw(45);
        std::vector<ScheduledTrip> trips;
        for(int i=0;i<m;++i) {
            const int time=draw(41)-20;
            trips.push_back({draw(n),draw(n),time,time+draw(9)});
        }
        ScheduledEarliestArrival schedule(n,trips);
        for(int j=0;j<4;++j) {
            const int s=draw(n),start=draw(47)-23;
            std::vector<std::optional<std::int64_t>> expected(n);
            expected[s]=start;
            for(int k=0;k<n;++k) for(auto t:trips)
                if(expected[t.from] && *expected[t.from]<=t.departure &&
                    (!expected[t.to] || t.arrival<*expected[t.to])) expected[t.to]=t.arrival;
            const auto x=schedule.earliest_from(s,start);
            assert(x.arrivals()==expected);
            for(int v=0;v<n;++v) {
                const auto ids=x.itinerary(v);
                assert(bool(ids)==bool(expected[v]));
                if(ids) {
                    int u=s;std::int64_t time=start;
                    for(auto i:*ids) {
                        const auto tr=trips.at(i);
                        assert(tr.from==u && tr.departure>=time);
                        time=tr.arrival;u=tr.to;
                    }
                    assert(u==v && time==expected[v]);
                }
            }
        }
    }
    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();
    const std::vector<ScheduledTrip> trips{ {0,1,lo,hi}, {0,1,0,0}, {1,2,0,hi}, {2,1,hi,hi} };
    const ScheduledEarliestArrival schedule(3,trips);
    auto x=schedule.earliest_from(0,lo);
    const std::vector<std::size_t> optimal{1,2};
    assert(x.arrival(2)==hi && x.itinerary(2)==optimal);
}
