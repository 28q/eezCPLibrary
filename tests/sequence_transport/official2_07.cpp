#include "daily/algorithm/AlternatingSuccessorJumps.hpp"
#include "daily/algorithm/DescendingViewJumps.hpp"
#include "daily/algorithm/SparseExpressManhattanTrip.hpp"
#include "daily/algorithm/ParityReturnRoomVisits.hpp"
#include "daily/algorithm/HalfPriceFlightTicket.hpp"
#include "daily/algorithm/CircularEntrancePlacement.hpp"
#include "daily/algorithm/IntersectingPastureTrails.hpp"
#include "daily/algorithm/ClockTreeStarts.hpp"
#include "daily/algorithm/FixedRadiusPlanarSteps.hpp"
#include "daily/algorithm/MixedSlowdownCheckpoints.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;
int main(int argc,char** argv){if(argc!=2)return 1;string mode=argv[1];
    if(mode=="abc198_c"){uint32_t r;int32_t x,y;cin>>r>>x>>y;cout<<fixed_radius_steps(r,x,y)<<"\n";return 0;}
    int n;cin>>n;
    if(mode=="usaco_cbarn"){int k;cin>>k;vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<circular_entrance_distance(a,k)<<"\n";}
    else if(mode=="usaco_rut"){vector<PastureWalker> w(n);for(auto&[x,y,c]:w)cin>>c>>x>>y;for(int v:intersecting_pasture_trails(w).affected)cout<<v<<"\n";}
    else if(mode=="usaco_clock"){vector<int>a(n);for(auto&x:a)cin>>x;vector<pair<int,int>>e(n-1);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}cout<<clock_tree_starts(a,e).size()<<"\n";}
    else if(mode=="usaco_slow"){vector<uint32_t>t,d;while(n--){char c;uint32_t x;cin>>c>>x;(c=='T'?t:d).push_back(x);}auto z=mixed_slowdown_time(1000,t,d);
        auto den=z.denominator(),num=uint64_t(z.numerator());cout<<(num/den+(num%den>=den-num%den))<<"\n";}
    else if(mode=="cses1195"){int m;cin>>m;vector<DiscountFlight>e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}cout<<half_price_flight(n,e,0,n-1).value().first<<"\n";}
    else return 1;
}
