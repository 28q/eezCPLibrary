#include "../daily/graph/LabeledBoardingRoute.hpp"
#include <cassert>
#include <random>
#include <sstream>

using namespace eez::daily;
static void sample(const char* input,long long expect) {
    std::istringstream in(input);
    int n,m;
    in>>n>>m;
    std::vector<LabeledRideArc> edges;
    while(m--) {
        int u,v,c; in>>u>>v>>c;
        edges.push_back({--u,--v,c,0}); edges.push_back({v,u,c,0});
    }
    const auto x=minimum_labeled_boarding_route(n,edges,0,n-1,[](int,long long){return 1;});
    assert((x?x->cost:-1)==expect);
}
int main() {
    std::mt19937 rng(9875);
    for (int trial=0;trial<5800;++trial) {
        const int n=1+rng()%7, s=rng()%n,t=rng()%n;
        std::vector<std::vector<int>> fare(n,std::vector<int>(5));
        std::vector<LabeledRideArc> rides;
        for (auto& row:fare) for (int& f:row) f=static_cast<int>(rng()%9)-1;
        for (int m=rng()%51;m;--m) rides.push_back({
            static_cast<int>(rng()%n),static_cast<int>(rng()%n),
            static_cast<long long>(rng()%5),static_cast<long long>(rng()%11)});
        auto fee=[&](int v,long long c)->std::optional<long long>{
            return fare[v][c]<0?std::nullopt:std::optional<long long>{fare[v][c]};
        };
        // Independently relax each direct transition from previous ride label.
        constexpr int inf=999999;
        std::vector<std::vector<int>> d(n,std::vector<int>(6,inf));
        d[s][5]=0;
        for (int round=0;round<6*n;++round) {
            for (const auto [u,v,c,w]:rides) for (int prev=0;prev<6;++prev) {
                if (c!=prev && fare[u][c]<0) continue;
                const auto next=d[u][prev]+w+(c==prev?0:fare[u][c]);
                if (next<d[v][c]) d[v][c]=static_cast<int>(next);
            }
        }
        int expected=*std::min_element(d[t].begin(),d[t].end());
        const auto a=minimum_labeled_boarding_route(n,rides,s,t,fee);
        assert(bool(a)==(expected<inf));
        if (!a) continue;
        int p=s;
        long long cost=0, previous=-1;
        std::size_t b=0;
        for (std::size_t i=0;i<a->arc_ids.size();++i) {
            assert(a->arc_ids[i]<rides.size());
            const auto [u,v,c,w]=rides[a->arc_ids[i]];
            assert(u==p);
            if (previous!=c) {
                assert(b<a->boardings.size());
                const auto pos=a->boardings[b++];
                assert(pos.vertex==u && pos.label==c && pos.first_arc==i && fee(u,c));
                cost+=*fee(u,c);
            }
            cost+=w; previous=c; p=v;
        }
        assert(b==a->boardings.size() && p==t && cost==expected && a->cost==expected);
    }
    sample("3 3 1 2 1 2 3 1 3 1 2",1);
    sample("8 11 1 3 1 1 4 2 2 3 1 2 5 1 3 4 3 3 6 3 3 7 3 4 8 4 5 6 1 6 7 5 7 8 5",2);
    sample("2 0",-1);
    constexpr int n=100000;
    std::vector<LabeledRideArc> line;
    for(int v=1;v<n;++v) line.push_back({v-1,v,123,2});
    const auto a=minimum_labeled_boarding_route(n,line,0,n-1,[](int v,long long)->std::optional<long long>{
        if(v==0) return 10;
        return std::nullopt;
    });
    assert(a && a->cost==2LL*(n-1)+10 && a->arc_ids.size()==n-1 && a->boardings.size()==1);
    const auto max=std::numeric_limits<long long>::max();
    const std::vector<LabeledRideArc> wide{ {0,1,1,max} };
    assert(minimum_labeled_boarding_route(2,wide,0,1,[](int,long long){return 0;})->cost==max);
    try {
        (void)minimum_labeled_boarding_route(2,wide,0,1,[](int,long long){return 1;});
        assert(false);
    } catch(const std::overflow_error&) {}
}
