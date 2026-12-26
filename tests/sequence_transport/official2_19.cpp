#include "daily/algorithm/IsolatedStationRoadUpdates.hpp"
#include "daily/algorithm/MinimumRingJumpRoadCost.hpp"
#include "daily/algorithm/ShortestParityVisitProfile.hpp"
#include "daily/algorithm/EvenBoundaryStationMarkings.hpp"
#include "daily/algorithm/OneRoadCubicCycleAdditions.hpp"
#include "daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp"
#include "daily/algorithm/SharedTwoOriginRoadSubgraph.hpp"
#include "daily/algorithm/NoWaitBrewingLineStarts.hpp"
#include "daily/algorithm/FewestFullBinaryTreePrunings.hpp"
#include "daily/algorithm/EnduranceLimitedRelayHorses.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m,k;
    auto edges=[&](int count){vector<P> e(count);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return e;};
    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V p(n,-1),q{0};
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return p;};
    if(key=="abc302_e"){cin>>n>>m;IsolatedStationRoadUpdates z(n);while(m--){int t,a;cin>>t>>a;--a;
            if(t==1){int b;cin>>b;cout<<z.add(a,b-1)<<"\n";}else cout<<z.isolate(a)<<"\n";}}
    else if(key=="abc210_e"){uint32_t size;cin>>size>>m;vector<pair<uint32_t,uint32_t>> opt(m);for(auto&[a,c]:opt)cin>>a>>c;auto x=minimum_ring_jump_road_cost(size,opt);
        if(x)cout<<x->cost;else cout<<-1;}
    else if(key=="abc244_f"){cin>>n>>m;auto e=edges(m);auto v=shortest_parity_visit_profile(n,e);assert(*min_element(v.begin(),v.end())>=0);
        cout<<accumulate(v.begin(),v.end(),int64_t(0));}
    else if(key=="abc262_e"){cin>>n>>m>>k;auto e=edges(m);cout<<even_boundary_station_markings(n,e,k);}
    else if(key=="abc378_f"){cin>>n;auto p=root(edges(n-1));cout<<one_road_cubic_cycle_additions(p);}
    else if(key=="abc246_g"){cin>>n;vector<uint32_t>prize(n);for(int j=1;j<n;++j)cin>>prize[j];auto p=root(edges(n-1));cout<<adversarial_prize_erasure_tree_descent(p,prize);}
    else if(key=="lc2203"){int s,t,d;cin>>n>>m>>s>>t>>d;vector<PurchasedRouteArc>e(m);for(auto&[a,b,w]:e)cin>>a>>b>>w;
        auto z=shared_two_origin_road_subgraph(n,e,s,t,d);if(z)cout<<z->first;else cout<<-1;}
    else if(key=="lc3494"){cin>>n>>m;vector<uint32_t>skill(n),w(m);for(auto&x:skill)cin>>x;for(auto&x:w)cin>>x;cout<<no_wait_brewing_line_starts(skill,w).finish;}
    else if(key=="gcjfull"){int test;cin>>test;for(int tt=1;tt<=test;++tt){cin>>n;auto p=root(edges(n-1));auto plan=fewest_full_binary_tree_prunings(p);cout<<"Case #"<<tt<<": "<<plan.removed<<"\n";}}
    else if(key=="gcjpony"){int test;cin>>test;cout<<setprecision(16);for(int tt=1;tt<=test;++tt){cin>>n>>k;vector<RelayHorse>h(n);for(auto&[d,s]:h)cin>>d>>s;
            vector<HorseRoad>roads;for(int i=0;i<n;++i)for(int j=0;j<n;++j){int64_t w;cin>>w;if(w>=0)roads.push_back({i,j,uint32_t(w)});}
            EnduranceLimitedRelayHorses index(h,roads);cout<<"Case #"<<tt<<":";for(auto[a,b]:edges(k))cout<<" "<<*index.time(a,b);cout<<"\n";}}
    else return 1;
}
