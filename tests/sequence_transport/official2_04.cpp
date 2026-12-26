#include "daily/algorithm/SimultaneousMeetingNews.hpp"
#include "daily/algorithm/SingleModeSwitchTrip.hpp"
#include "daily/algorithm/TimeSilverRailExchange.hpp"
#include "daily/algorithm/RouteOrderedTrade.hpp"
#include "daily/algorithm/CyclicPreferredServer.hpp"
#include "daily/algorithm/WheelLastProfitableTurn.hpp"
#include "daily/algorithm/StackWashableArrivalPrefix.hpp"
#include "daily/algorithm/DailyOpenRoadMigration.hpp"
#include "daily/algorithm/AlternatingBarterChain.hpp"
#include "daily/algorithm/JointWalkRadioCost.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 1;string mode=argv[1];int n;cin>>n;
    if(mode=="abc325_e"){uint32_t a,b,c;cin>>a>>b>>c;vector<vector<uint32_t>>d(n,vector<uint32_t>(n));for(auto& row:d)for(auto& x:row)cin>>x;cout<<single_switch_trip(d,a,b,c,0,n-1).first<<"\n";}
    else if(mode=="abc164_e"){int m;uint64_t s;cin>>m>>s;vector<SilverRail>e(m);for(auto&[u,v,c,t]:e){cin>>u>>v>>c>>t;--u;--v;}vector<SilverBooth>x(n);for(auto&[c,t]:x)cin>>c>>t;auto out=silver_rail_times(n,e,x,0,s);for(int i=1;i<n;++i)cout<<out[i].value()<<"\n";}
    else if(mode=="abc188_e"){int m;cin>>m;vector<int32_t>v(n);for(auto&x:v)cin>>x;vector<pair<int,int>>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}cout<<get<0>(route_ordered_trade(v,e).value())<<"\n";}
    else if(mode=="abc024_c"){int days,k;cin>>days>>k;using P=pair<int64_t,int64_t>;vector<P>e(days),q(k);for(auto&[u,v]:e)cin>>u>>v;for(auto&[u,v]:q)cin>>u>>v;for(int x:daily_open_road_arrivals(e,q))cout<<x<<"\n";}
    else if(mode=="usaco_dishes"){vector<int64_t>a(n);for(auto&x:a)cin>>x;cout<<stack_washable_prefix(a)<<"\n";}
    else if(mode=="usaco_piepie"){uint32_t d;cin>>d;vector<BarterValue>a(n),b(n);for(auto&x:a)cin>>x.left>>x.right;for(auto&x:b)cin>>x.left>>x.right;for(int x:alternating_barter_chains(a,b,d).first)cout<<x<<"\n";}
    else if(mode=="usaco_radio"){int m;cin>>m;using P=pair<int32_t,int32_t>;vector<P>a(1),b(1);cin>>a[0].first>>a[0].second>>b[0].first>>b[0].second;
        auto road=[&](auto& p){string z;cin>>z;for(char c:z){auto [x,y]=p.back();p.emplace_back(x+(c=='E')-(c=='W'),y+(c=='N')-(c=='S'));}};road(a);road(b);cout<<joint_walk_radio_cost(a,b)<<"\n";}
    else return 1;
}
