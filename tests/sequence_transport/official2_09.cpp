#include "daily/algorithm/WholeNetworkDirectionFlips.hpp"
#include "daily/algorithm/LastPeriodicTrainDepartures.hpp"
#include "daily/algorithm/TimetableConnectionDelay.hpp"
#include "daily/algorithm/MinimumCableEndRewires.hpp"
#include "daily/algorithm/TwoHandRingInstructions.hpp"
#include "daily/algorithm/LeftReachBowlConsolidation.hpp"
#include "daily/algorithm/OrderedLeagueMatchDays.hpp"
#include "daily/algorithm/FewestCyclicBusBoardings.hpp"
#include "daily/algorithm/TimeBudgetedCityTolls.hpp"
#include "daily/algorithm/IndependentTreeTripDiscounts.hpp"
#include <cassert>
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(int argc,char**argv){if(argc!=2)return 1;string s=argv[1];int n,m,k;
    auto edges=[&](int sz,bool one){vector<P>e(sz);for(auto&[a,b]:e){cin>>a>>b;a-=one;b-=one;}return e;};
    if(s=="abc395_e"){cin>>n>>m>>k;auto a=whole_network_direction_flips(n,edges(m,true),0,n-1,k);if(a)cout<<*a;else cout<<-1;}
    else if(s=="abc342_e"){cin>>n>>m;vector<RepeatingTrain>t(m);for(auto&e:t){cin>>e.first>>e.period>>e.count>>e.ride>>e.from>>e.to;--e.from;--e.to;}auto d=last_periodic_train_departures(n,t,n-1);
        for(int i=0;i<n-1;++i){if(d[i])cout<<*d[i];else cout<<"Unreachable";cout<<'\n';}}
    else if(s=="abc368_e"){cin>>n>>m>>k;vector<DelayProtectedTrip>t(m);for(auto&e:t){cin>>e.from>>e.to>>e.departure>>e.arrival;--e.from;--e.to;}t[0].min_delay=k;
        auto d=timetable_connection_delay(n,t);for(int i=1;i<m;++i)cout<<d[i]<<' ';}
    else if(s=="abc392_e"){cin>>n>>m;auto g=edges(m,true);auto r=minimum_cable_end_rewires(n,g);assert(r);
        for(auto [i,old,v]:*r){assert(i>=0&&i<m&&v>=0&&v<n&&v!=old);auto&[a,b]=g[i];if(a==old)a=v;else {assert(b==old);b=v;}}
        UnionFind uf(n);for(auto[a,b]:g)uf.merge(a,b);assert(uf.component_count()==1);cout<<r->size();}
    else if(s=="abc376_f"){cin>>n>>m;vector<P>o(m);for(auto&[a,b]:o){char c;cin>>c>>b;a=c=='R';--b;}cout<<two_hand_ring_instructions(n,0,1,o);}
    else if(s=="abc404_e"){cin>>n;V r(n),a(n);for(int i=1;i<n;++i)cin>>r[i];for(int i=1;i<n;++i){cin>>a[i];a[i]=a[i]>0;}cout<<*left_reach_bowl_consolidation(r,a);}
    else if(s=="abc139_e"){cin>>n;vector<V>o(n,V(n-1));for(auto&v:o)for(int&i:v){cin>>i;--i;}auto a=ordered_league_match_days(o);if(a)cout<<a->size();else cout<<-1;}
    else if(s=="lc815"){int x,y;cin>>n>>x>>y;vector<V>r(n);for(auto&v:r){cin>>m;v.resize(m);for(int&i:v)cin>>i;}auto a=fewest_cyclic_bus_boardings(r,x,y);if(a)cout<<a->size();else cout<<-1;}
    else if(s=="lc1928"){cin>>n>>m>>k;vector<uint32_t>p(n);for(auto&x:p)cin>>x;vector<TimedTollRoad>r(m);for(auto&e:r)cin>>e.a>>e.b>>e.minutes;auto a=time_budgeted_city_tolls(p,r,0,n-1,k);if(a)cout<<*a;else cout<<-1;}
    else if(s=="lc2646"){cin>>n>>k;vector<uint32_t>p(n);for(auto&x:p)cin>>x;auto e=edges(n-1,false),tr=edges(k,false);vector<V>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}
        V parent(n,-1),visit{0};for(size_t i=0;i<visit.size();++i)for(int j:g[visit[i]])if(parent[visit[i]]!=j){parent[j]=visit[i];visit.push_back(j);}cout<<independent_tree_trip_discounts(parent,p,tr).cost;}
    else return 1;
}
