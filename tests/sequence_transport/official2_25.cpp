#include "daily/algorithm/BestArrivalBeforeWindowClose.hpp"
#include "daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp"
#include "daily/algorithm/MostIncreasingTourStops.hpp"
#include "daily/algorithm/TwoTreeChainAntichainStations.hpp"
#include "daily/algorithm/EditableDownwardAndDepotRoads.hpp"
#include "daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp"
#include "daily/algorithm/TiedInterviewServerPossibilities.hpp"
#include "daily/algorithm/BestNoWorseGiftRedistribution.hpp"
#include "daily/algorithm/ExpectedRandomPreorderStationTime.hpp"
#include "daily/algorithm/LargestRootRankByLeafPermutation.hpp"
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m;
    auto edges=[&](int count){vector<P> e(count);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V p(n,-1),q{0};
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return p;};
    auto parent=[&]{V p(n,-1);for(int j=1;j<n;++j){cin>>p[j];--p[j];}return p;};
    if(key=="cf767b"){uint64_t s,t,d;cin>>s>>t>>d>>n;vector<uint64_t> times(n);for(auto&x:times)cin>>x;auto z=best_arrival_before_window_close(s,t,d,times);if(z)cout<<z->arrival;else cout<<-1;}
    else if(key=="cf580c"){cin>>n>>m;V bits(n);for(int& x:bits)cin>>x;cout<<consecutive_mark_limited_leaf_arrivals(root(edges(n-1)),bits,m).size();}
    else if(key=="cf490f"){cin>>n;vector<int64_t> a(n);for(auto&x:a)cin>>x;cout<<most_increasing_tour_stops(root(edges(n-1)),a).size();}
    else if(key=="cf1528c"){int tc;cin>>tc;while(tc--){cin>>n;auto a=parent(),b=parent();cout<<two_tree_chain_antichain_stations(a,b).size()<<"\n";}}
    else if(key=="cf838b"){cin>>n>>m;V p(n,-1),owner;vector<uint32_t>down(n),back(n);
        for(int i=1;i<2*n-1;++i){int a,b;uint32_t w;cin>>a>>b>>w;--a;--b;if(i<n){p[b]=a;down[b]=w;owner.push_back(b);}else{back[a]=w;owner.push_back(a);}}
        EditableDownwardAndDepotRoads idx(p,down,back);while(m--){int mode,v;uint32_t z;cin>>mode>>v>>z;--v;if(mode==2)cout<<idx.fare(v,int(z)-1)<<"\n";else if(v<n-1)idx.set_down(owner[v],z);else idx.set_back(owner[v],z);}}
    else if(key=="cf543d"){cin>>n;for(auto x:one_unrepaired_road_capital_plans(parent(),1000000007))cout<<x<<" ";}
    else if(key=="interview"){int k;cin>>n>>k;vector<uint32_t>d(n);for(auto&x:d)cin>>x;auto r=tied_interview_server_possibilities(d,k);cout<<r.start<<"\n";string bits(k,'0');for(int v:r.servers)bits[v]='1';cout<<bits;}
    else if(key=="gifts"){cin>>n;vector<V> pref(n,V(n));for(auto&v:pref)for(auto&x:v){cin>>x;--x;}for(auto x:best_no_worse_gift_redistribution(pref))cout<<x+1<<"\n";}
    else if(key=="cf696b"){cin>>n;for(auto x:expected_random_preorder_station_time(parent()))cout<<fixed<<setprecision(1)<<x/2.<<" ";}
    else if(key=="cf1153d"){cin>>n;V op(n);for(int& x:op)cin>>x;cout<<largest_root_rank_by_leaf_permutation(parent(),op).first;}
    else return 1;
}