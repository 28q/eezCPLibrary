#include "daily/algorithm/TwoExplorerStampThreshold.hpp"
#include "daily/algorithm/FourDirectionPrescribedJumps.hpp"
#include "daily/algorithm/OneUseInspectionBridges.hpp"
#include "daily/algorithm/MandatorySubsequenceRoadLabels.hpp"
#include "daily/algorithm/MaximumTreeMetricItinerary.hpp"
#include "daily/algorithm/OptionalAirportPortNetwork.hpp"
#include "daily/algorithm/AlternatingLotusLeaps.hpp"
#include "daily/algorithm/SingleBonusMealReturn.hpp"
#include "daily/algorithm/AncestorReturnPasses.hpp"
#include "daily/algorithm/CapacityFeeRouteRatio.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 1;string mode=argv[1];int n,m,k;cin>>n;
    auto edges=[&](int len){vector<pair<int,int>>e(len);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return e;};
    if(mode=="abc270_f"){cin>>m;vector<uint32_t>a(n),b(n);for(auto&x:a)cin>>x;for(auto&x:b)cin>>x;vector<FacilityBridge>e(m);for(auto&[u,v,w]:e){cin>>u>>v>>w;--u;--v;}cout<<optional_terminal_network(a,b,e)<<"\n";}
    else if(mode=="agc002_d"){cin>>m;auto e=edges(m);cin>>k;vector<StampVisit>q(k);for(auto&[a,b,c]:q){cin>>a>>b>>c;--a;--b;}
        for(int v:two_explorer_thresholds(n,e,q))cout<<v<<"\n";}
    else if(mode=="abc221_g"){int32_t x,y;cin>>x>>y;vector<uint32_t>d(n);for(auto&w:d)cin>>w;auto out=prescribed_compass_jumps(d,x,y);if(out)cout<<"Yes\n"<<*out<<"\n";else cout<<"No\n";}
    else if(mode=="abc286_g"){cin>>m;auto e=edges(m);cin>>k;vector<int>mark(k);for(auto&i:mark){cin>>i;--i;}cout<<(one_use_inspection_bridges(n,e,mark)?"Yes":"No")<<"\n";}
    else if(mode=="arc150_c"){cin>>m>>k;auto e=edges(m);for(int i=0;i<m;++i){auto [u,v]=e[i];e.emplace_back(v,u);}vector<int>a(n),p(k);for(auto&x:a)cin>>x;for(auto&x:p)cin>>x;
        cout<<(mandatory_road_prefix(a,e,0,p).back()==k?"Yes":"No")<<"\n";}
    else if(mode=="agc018_d"){vector<TreeMetricRoad>e(n-1);for(auto&[u,v,w]:e){cin>>u>>v>>w;--u;--v;}cout<<maximum_tree_metric_itinerary(n,e)<<"\n";}
    else if(mode=="abc128_f"){vector<int32_t>a(n);for(auto&x:a)cin>>x;cout<<alternating_lotus_leaps(a).score<<"\n";}
    else if(mode=="abc295_g"){vector<int>p(n,-1);for(int i=1;i<n;++i){cin>>p[i];--p[i];}AncestorReturnPasses a(p);cin>>m;while(m--){int t,u,v;cin>>t>>u;if(t==1){cin>>v;a.add_return(u-1,v-1);}else cout<<a.least(u-1)+1<<"\n";}}
    else if(mode=="usaco_dining"){cin>>m>>k;vector<MealRoad>e(m);for(auto&[u,v,w]:e){cin>>u>>v>>w;--u;--v;}vector<MealStop>p(k);for(auto&[u,w]:p){cin>>u>>w;--u;}auto a=meal_return_savings(n,e,p,n-1);for(int i=0;i<n-1;++i)cout<<(a[i]&&*a[i]>=0)<<"\n";}
    else if(mode=="usaco_pump"){cin>>m;vector<FreightPipe>e(m);for(auto&[u,v,w,c]:e){cin>>u>>v>>w>>c;--u;--v;}auto [cap,val]=capacity_fee_ratio(n,e,0,n-1).value();cout<<1000000LL*cap/val<<"\n";}
    else return 1;
}
