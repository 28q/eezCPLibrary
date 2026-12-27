#include "daily/algorithm/ConditionalTreeCycleLength.hpp"
#include "daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp"
#include "daily/algorithm/SharedChargerOperatingTime.hpp"
#include "daily/algorithm/MinDiameterFixedLeafNetwork.hpp"
#include "daily/algorithm/RadiusLimitedServiceForestCuts.hpp"
#include "daily/algorithm/BoundedCollectiveInspectionWalks.hpp"
#include "daily/algorithm/EquidistantDepotCandidateCounts.hpp"
#include "daily/algorithm/LowestThresholdLongStationWalk.hpp"
#include "daily/algorithm/LeastEdgeSimpleRoadCycle.hpp"
#include "daily/algorithm/WorkFundedDirectedItinerary.hpp"
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;int I(){int x;cin>>x;return x;}vector<E> edges(int m){vector<E>e(m);for(auto&[u,v]:e){u=I()-1;v=I()-1;}return e;}
vector<int> tree(int n,const vector<E>&e){vector<vector<int>>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-1),q{0};for(size_t j=0;j<q.size();++j)for(int v:g[q[j]])if(v!=p[q[j]]){p[v]=q[j];q.push_back(v);}return p;}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=I();
    if(id=="cf629e"){int q=I();auto p=tree(n,edges(n-1));ConditionalTreeCycleLength a(p);while(q--){int u=I()-1,v=I()-1;cout<<setprecision(18)<<a.expected(u,v)<<'\n';}}
    else if(id=="cf733f"){int m=I();vector<UnitUpgradeSpanningRoadNetwork::Road>e(m);for(auto&x:e)cin>>x.price;for(auto&x:e)cin>>x.unit;for(auto&x:e){x.u=I()-1;x.v=I()-1;}uint32_t budget;cin>>budget;auto a=UnitUpgradeSpanningRoadNetwork::minimum(n,e,budget).value();cout<<a.total<<'\n';for(int i:a.edges)cout<<i+1<<' '<<(int64_t(e[i].price)-(i==a.discounted?a.amount:0u))<<'\n';}
    else if(id=="cf772a"){uint32_t speed;cin>>speed;vector<SharedChargerOperatingTime::Device>d(n);for(auto&[a,b]:d)cin>>a>>b;auto f=SharedChargerOperatingTime::limit(d,speed);if(f)cout<<setprecision(18)<<static_cast<long double>(f->first)/f->second;else cout<<-1;}
    else if(id=="cf827b"){auto a=MinDiameterFixedLeafNetwork::build(n,I());cout<<a.diameter<<'\n';for(auto[u,v]:a.edges)cout<<u+1<<' '<<v+1<<'\n';}
    else if(id=="cf796d"){int k=I(),d=I();vector<int>s(k);for(int&x:s)x=I()-1;auto e=edges(n-1);auto p=tree(n,e);vector<int>id(n);for(size_t i=0;i<e.size();++i){auto[x,y]=e[i];id[p[x]==y?x:y]=int(i)+1;}auto r=RadiusLimitedServiceForestCuts::cuts(p,s,d).value();cout<<r.size()<<'\n';for(int v:r)cout<<id[v]<<' ';}
    else if(id=="cf781c"){int m=I(),k=I();auto a=BoundedCollectiveInspectionWalks::build(n,edges(m),k);for(auto&r:a){cout<<r.size();for(int v:r)cout<<' '<<v+1;cout<<'\n';}}
    else if(id=="cf519e"){auto p=tree(n,edges(n-1));EquidistantDepotCandidateCounts a(p);int q=I();while(q--){int u=I()-1,v=I()-1;cout<<a.count(u,v)<<'\n';}}
    else if(id=="cf1679d"){int m=I();uint64_t k;cin>>k;vector<int>v(n);for(auto&x:v)cin>>x;cout<<LowestThresholdLongStationWalk::minimum(v,edges(m),k).value_or(-1);}
    else if(id=="cf1927f"){while(n--){int l=I(),m=I();vector<LeastEdgeSimpleRoadCycle::Road>e(m);for(auto&[u,v,w]:e){u=I()-1;v=I()-1;cin>>w;}auto a=LeastEdgeSimpleRoadCycle::find(l,e).value();cout<<a.weight<<' '<<a.vertices.size()<<'\n';for(int i:a.vertices)cout<<i+1<<' ';cout<<'\n';}}
    else if(id=="cf1801d"){while(n--){int l=I(),m=I();uint32_t cash;cin>>cash;vector<uint32_t>w(l);for(auto&x:w)cin>>x;vector<WorkFundedDirectedItinerary::Flight>e(m);for(auto&[u,v,c]:e){u=I()-1;v=I()-1;cin>>c;}cout<<WorkFundedDirectedItinerary::minimum(w,e,0,l-1,cash).value_or(-1)<<'\n';}}else return 2;
}