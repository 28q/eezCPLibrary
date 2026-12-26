#include "daily/algorithm/ComplementaryRoadRailPair.hpp"
#include "daily/algorithm/ForbiddenThreeStopRoute.hpp"
#include "daily/algorithm/RedundantCapitalExpressTrains.hpp"
#include "daily/algorithm/MandatoryShortestRoadDiscounts.hpp"
#include "daily/algorithm/BlockedStationDepartureTimes.hpp"
#include "daily/algorithm/ExtremeRoadWeightAdjustments.hpp"
#include "daily/algorithm/MonotoneBinaryTreeRoutes.hpp"
#include "daily/algorithm/NavigationRecalculationRange.hpp"
#include "daily/algorithm/PairedEdgeSquareFares.hpp"
#include "daily/algorithm/AdversarialSpecialCityShortcut.hpp"
#include <cassert>
#include <iostream>
#include <set>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(int argc,char**argv){if(argc!=2)return 1;string s=argv[1];int n,m,k;auto edges=[&](int z){vector<P>e(z);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    if(s=="cf601a"){cin>>n>>m;auto r=complementary_road_rail_pair(n,edges(m),0,n-1);cout<<(r?r->hours:-1);}
    else if(s=="cf59e"){cin>>n>>m>>k;auto e=edges(m);vector<array<int,3>>b(k);for(auto&z:b)for(int&i:z){cin>>i;--i;}auto r=forbidden_three_stop_route(n,e,b,0,n-1);
        if(!r)cout<<-1;else{assert(r->front()==0&&r->back()==n-1);set<P>g;for(auto[a,v]:e){g.emplace(a,v);g.emplace(v,a);}set<array<int,3>>bad(b.begin(),b.end());
            for(size_t i=1;i<r->size();++i){assert(g.count({(*r)[i-1],(*r)[i]}));if(i>=2)assert(!bad.count({(*r)[i-2],(*r)[i-1],(*r)[i]}));}
            cout<<r->size()-1;}}
    else if(s=="cf449b"){cin>>n>>m>>k;vector<ExpressRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.weight;--v.a;--v.b;}vector<pair<int,uint32_t>>t(k);for(auto&[v,w]:t){cin>>v>>w;--v;}cout<<redundant_capital_express_trains(n,e,t,0).size();}
    else if(s=="cf567e"){int src,t;cin>>n>>m>>src>>t;vector<MandatoryRoad>e(m);for(auto&v:e){cin>>v.from>>v.to>>v.weight;--v.from;--v.to;}
        for(auto q:mandatory_shortest_road_discounts(n,e,src-1,t-1)){if(q.required)cout<<"YES";else if(q.discount)cout<<"CAN "<<*q.discount;else cout<<"NO";cout<<"\n";}}
    else if(s=="cf229b"){cin>>n>>m;vector<BlockedDepartureRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.minutes;--v.a;--v.b;}vector<vector<uint32_t>>ban(n);for(auto&r:ban){cin>>k;r.resize(k);for(auto&x:r)cin>>x;}
        auto a=blocked_station_departure_times(ban,e,0,n-1);if(a)cout<<*a;else cout<<-1;}
    else if(s=="cf1473e"){cin>>n>>m;vector<ExtremeFareRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.weight;--v.a;--v.b;}auto r=extreme_road_weight_adjustments(n,e,0);
        for(int v=1;v<n;++v){if(r[v])cout<<*r[v];else cout<<-1;cout<<" ";}}
    else if(s=="cf1156d"){cin>>n;vector<vector<P>>g(n);for(int i=1;i<n;++i){int a,b,c;cin>>a>>b>>c;--a;--b;g[a].emplace_back(b,c);g[b].emplace_back(a,c);}
        V p(n,-1),q{0},color(n);for(size_t i=0;i<q.size();++i)for(auto[w,c]:g[q[i]])if(w!=p[q[i]]){p[w]=q[i];color[w]=c;q.push_back(w);}
        cout<<monotone_binary_tree_routes(p,color);}
    else if(s=="cf1320b"){cin>>n>>m;auto e=edges(m);cin>>k;V p(k);for(auto&v:p){cin>>v;--v;}auto r=navigation_recalculation_range(n,e,p);cout<<r.first<<" "<<r.second;}
    else if(s=="cf1486e"){cin>>n>>m;vector<SquaredPairRoad>e(m);for(auto&v:e){unsigned w;cin>>v.a>>v.b>>w;--v.a;--v.b;v.weight=static_cast<uint8_t>(w);}
        for(auto r:paired_edge_square_fares(n,e,0)){if(r)cout<<*r;else cout<<-1;cout<<" ";}}
    else if(s=="cf1307d"){cin>>n>>m>>k;V sp(k);for(int&v:sp){cin>>v;--v;}cout<<adversarial_special_city_shortcut(n,edges(m),sp,0,n-1).distance;}
    else return 1;
}
