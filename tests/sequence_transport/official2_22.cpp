#include "daily/algorithm/IndustryCapitalAncestorRewards.hpp"
#include "daily/algorithm/OneMarkedStationPerCutRegion.hpp"
#include "daily/algorithm/DistanceSeparatedPrizeStations.hpp"
#include "daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp"
#include "daily/algorithm/MinimumAcyclicRoadCalendar.hpp"
#include "daily/algorithm/ThreeTerminalLongestRoadUnion.hpp"
#include "daily/algorithm/OneCycleNetworkSimpleItineraries.hpp"
#include "daily/algorithm/OneTimeParentCreditOrder.hpp"
#include "daily/algorithm/ZeroFareRoadForDeliveryList.hpp"
#include "daily/algorithm/OneStepLiftsToCommonRootRoute.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m,k;
    auto edges=[&](int cnt){vector<P> e(cnt);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V p(n,-1),q{0};
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return p;};
    if(key=="cf1336a"){cin>>n>>k;cout<<industry_capital_ancestor_rewards(root(edges(n-1)),k).first;}
    else if(key=="cf461b"){cin>>n;V p(n,-1),m(n);for(int i=1;i<n;++i)cin>>p[i];for(int& x:m)cin>>x;cout<<one_marked_station_per_cut_region(p,m,1000000007);}
    else if(key=="cf1249f"){cin>>n>>k;vector<uint32_t>w(n);for(auto&x:w)cin>>x;cout<<distance_separated_prize_stations(root(edges(n-1)),w,k);}
    else if(key=="cf1000e"){cin>>n>>m;cout<<most_unavoidable_roads_between_stations(n,edges(m)).required.size();}
    else if(key=="cf1217d"){cin>>n>>m;auto z=minimum_acyclic_road_calendar(n,edges(m));cout<<z->first<<"\n";for(auto x:z->second)cout<<x+1<<" ";}
    else if(key=="cf1294f"){cin>>n;auto z=three_terminal_longest_road_union(root(edges(n-1)));cout<<z->first<<"\n";for(auto x:z->second)cout<<x+1<<" ";}
    else if(key=="cf1454e"){int cases;cin>>cases;while(cases--){cin>>n;cout<<one_cycle_network_simple_itineraries(n,edges(n)).total<<"\n";}}
    else if(key=="cf1388d"){cin>>n;V p(n);vector<int32_t>a(n);for(auto&x:a)cin>>x;for(auto&x:p){cin>>x;if(x>0)--x;}auto [sum,ord]=one_time_parent_credit_order(p,a);cout<<sum<<"\n";for(int i:ord)cout<<i+1<<" ";}
    else if(key=="cf1433g"){cin>>n>>m>>k;vector<FreeRoadCandidate>r(m);for(auto&[a,b,w]:r){cin>>a>>b>>w;--a;--b;}auto ans=zero_fare_road_for_delivery_list(n,r,edges(k));if(ans)cout<<ans->first;else cout<<-1;}
    else if(key=="cf1328e"){cin>>n>>m;OneStepLiftsToCommonRootRoute idx(root(edges(n-1)));while(m--){cin>>k;V s(k);for(int&x:s){cin>>x;--x;}cout<<(idx.endpoint(s)?"YES":"NO")<<"\n";}}
    else return 1;
}