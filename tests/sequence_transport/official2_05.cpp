#include "daily/algorithm/OrderedColorLineTour.hpp"
#include "daily/algorithm/SafeLandingDiceRoute.hpp"
#include "daily/algorithm/StationTrackModeSwitches.hpp"
#include "daily/algorithm/PalindromeLabeledItinerary.hpp"
#include "daily/algorithm/PipelineTransitCompletion.hpp"
#include "daily/algorithm/QuadraticDayReturnEarnings.hpp"
#include "daily/algorithm/SharedCommuteShortcut.hpp"
#include "daily/algorithm/SkybridgeElevatorRoutes.hpp"
#include "daily/algorithm/SingleReversedArcRoundtrip.hpp"
#include "daily/algorithm/RequiredTransferHubRoutes.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 1;string mode=argv[1];uint64_t count;cin>>count;
    if(mode=="abc123_c"){vector<PipelineStage>st(5);for(auto& e:st){e.transit=1;cin>>e.seats;}cout<<pipeline_completion(count,st).value()<<"\n";return 0;}
    int n=count,m,k;auto pairs=[&](int len){vector<pair<int,int>>e(len);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return e;};
    if(mode=="abc197_e"){vector<LineColorItem>x(n);for(auto&[p,c]:x)cin>>p>>c;cout<<ordered_color_line_tour(x,0,0)<<"\n";}
    else if(mode=="abc146_f"){cin>>m;string s;cin>>s;vector<int>safe;for(char c:s)safe.push_back(c=='0');auto a=safe_landing_dice_route(safe,m);if(a){for(int j:*a)cout<<j<<" ";cout<<"\n";}else cout<<"-1\n";}
    else if(mode=="abc277_e"){cin>>m>>k;vector<SwitchRail>e(m);for(auto&[u,v,z]:e){cin>>u>>v>>z;--u;--v;}vector<int>sw(k);for(int&u:sw){cin>>u;--u;}cout<<track_mode_rides(n,e,sw,0,1).back()<<"\n";}
    else if(mode=="abc197_f"){cin>>m;vector<MarkedArc>e;while(m--){int u,v;char c;cin>>u>>v>>c;--u;--v;e.push_back({u,v,unsigned(c)});e.push_back({v,u,unsigned(c)});}
        auto r=palindrome_itinerary_length(n,e,0,n-1);if(r)cout<<*r<<"\n";else cout<<"-1\n";}
    else if(mode=="abc254_g"){int q;cin>>m>>q;vector<LiftSpan>lifts(m);for(auto&[b,x,y]:lifts){cin>>b>>x>>y;--b;}SkybridgeElevatorRoutes board(n,lifts);
        while(q--){int a,b,y,w;cin>>a>>y>>b>>w;auto v=board.travel(a-1,y,b-1,w);if(v)cout<<*v<<"\n";else cout<<"-1\n";}}
    else if(mode=="usaco_time"){uint32_t c;cin>>m>>c;vector<uint32_t>p(n);for(auto&x:p)cin>>x;cout<<quadratic_day_return(p,pairs(m),0,c).first<<"\n";}
    else if(mode=="usaco_shortcut"){uint32_t t;cin>>m>>t;vector<uint32_t>p(n);for(auto&x:p)cin>>x;vector<CommuteRoad>r(m);for(auto&[a,b,w]:r){cin>>a>>b>>w;--a;--b;}cout<<shared_commute_shortcut(p,r,0,t).first<<"\n";}
    else if(mode=="usaco_grass"){cin>>m;cout<<single_reverse_roundtrip(n,pairs(m),0)<<"\n";}
    else if(mode=="usaco_vacation"){int q;cin>>m>>k>>q;vector<HubFareArc>e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}vector<int>h(k);for(auto&x:h){cin>>x;--x;}RequiredTransferHubRoutes r(n,e,h);uint64_t sum=0;int valid=0;
        while(q--){int u,v;cin>>u>>v;auto cost=r.fare(u-1,v-1);if(cost){++valid;sum+=*cost;}}cout<<valid<<"\n"<<sum<<"\n";}
    else return 1;
}
