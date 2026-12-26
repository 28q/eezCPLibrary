#include "daily/algorithm/SubdividedRoadBudget.hpp"
#include "daily/algorithm/DestinationDecreasingWalks.hpp"
#include "daily/algorithm/ExactNearestBeaconPaint.hpp"
#include "daily/algorithm/ResidueFareNetwork.hpp"
#include "daily/algorithm/TargetShortestRoadSigns.hpp"
#include "daily/algorithm/ForestDegreeRoadCompletion.hpp"
#include "daily/algorithm/DownhillEnjoymentTrip.hpp"
#include "daily/algorithm/DirectedArcClosureDetours.hpp"
#include "daily/algorithm/RestartDieRoad.hpp"
#include "daily/algorithm/FullTankRefuelHops.hpp"
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;
using namespace eez::daily;
int main(int argc,char**argv){
    if(argc!=2)return 1;
    string mode=argv[1];int n,m;cin>>n>>m;
    auto road=[&](){int u,v;cin>>u>>v;return pair{u-1,v-1};};
    auto edges=[&](int k){vector<pair<int,int>>e;while(k--)e.push_back(road());return e;};
    if(mode=="abc299_e"){auto e=edges(m);int k;cin>>k;vector<pair<int,int>>req;
        while(k--){int u,d;cin>>u>>d;req.emplace_back(u-1,d);}auto a=exact_nearest_beacons(n,e,req);
        if(a){cout<<"Yes\n";for(int v:*a)cout<<v;cout<<"\n";}else cout<<"No\n";
    }else if(mode=="abc232_g"){vector<uint32_t>a(n),b(n);for(auto&x:a)cin>>x;for(auto&x:b)cin>>x;cout<<residue_fares(a,b,m,0).back()<<"\n";
    }else if(mode=="abc239_f"){vector<int>d(n);for(auto& x:d)cin>>x;auto x=complete_road_forest(d,edges(m));
        if(!x)cout<<"-1\n";else for(auto [u,v]:*x)cout<<u+1<<" "<<v+1<<"\n";
    }else if(mode=="abc237_e"){vector<int32_t>h(n);for(auto&x:h)cin>>x;cout<<best_downhill_trip(h,edges(m),0).first<<"\n";
    }else if(mode=="abc218_f"){for(auto d:directed_arc_detours(n,edges(m),0,n-1))cout<<d<<"\n";
    }else if(mode=="abc189_f"){int k;cin>>k;vector<int>trap(n);while(k--){int i;cin>>i;trap[i]=1;}cout<<setprecision(18)<<restart_die_road(trap,m).value_or(-1.L)<<"\n";
    }else if(mode=="abc143_e"){uint32_t cap;cin>>cap;vector<TankRoad>e;while(m--){auto [u,v]=road();uint32_t c;cin>>c;e.push_back({u,v,c});}
        auto a=full_tank_refuels(n,e,cap);int q;cin>>q;while(q--){auto [u,v]=road();cout<<a[u][v]<<"\n";}
    }else return 1;
}
