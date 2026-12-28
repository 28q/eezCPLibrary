#include "daily/algorithm/NoPassingDownhillArrival.hpp"
#include "daily/algorithm/ExactSlidingRouteCountNetwork.hpp"
#include "daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp"
#include "daily/algorithm/OriginOnlyOutfitColorVisits.hpp"
#include "daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp"
#include "daily/algorithm/DescendingStopsWithTurnEnergy.hpp"
#include "daily/algorithm/LevelEqualizingWaterContainers.hpp"
#include "daily/algorithm/ScheduledCorridorSightseeing.hpp"
#include "daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp"
#include "daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;int I(){int x;cin>>x;return x;}
vector<pair<int,int>> roads(int m,int base){vector<E>e(m);for(auto&[u,v]:e){u=I()-base;v=I()-base;}return e;}
vector<int> parents(int n,const vector<E>&e){vector<vector<int>>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}vector<int>q{0},p(n,-1);for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(u!=p[q[i]]){p[u]=q[i];q.push_back(u);}return p;}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int cases=I();cout<<setprecision(17);for(int tc=1;tc<=cases;++tc){cout<<"Case #"<<tc<<":";
if(id=="gcj2012r1coutofgas"){long double d;cin>>d;int n=I(),a=I();vector<NoPassingDownhillArrival::Observation>p(n);for(auto&[t,x]:p)cin>>t>>x;NoPassingDownhillArrival s(d,p);while(a--){long double accel;cin>>accel;cout<<'\n'<<s.earliest(accel);}}
else if(id=="gcj2016r1cslides"){int n=I();uint64_t m;cin>>m;auto z=ExactSlidingRouteCountNetwork::build(n,m);if(!z)cout<<" IMPOSSIBLE";else{cout<<" POSSIBLE";vector<string>rows(n,string(n,'0'));for(auto[u,v]:*z)rows[u][v]='1';for(auto& r:rows)cout<<'\n'<<r;}}
else if(id=="gs2020dbeautyoftree"){int n=I(),a=I(),b=I();vector<int>p(n,-1);for(int i=1;i<n;++i)p[i]=I()-1;cout<<' '<<TwoStrideAncestorPaintingExpectation::expected(p,a,b);}
else if(id=="gs2019ccatchsome"){int n=I(),k=I();vector<OriginOnlyOutfitColorVisits::Stop>s(n);for(auto& z:s)cin>>z.position;for(auto&z:s)z.color=I();cout<<' '<<OriginOnlyOutfitColorVisits::minimum(s,k);}
else if(id=="gs2019fspectatingvillages"){int n=I();vector<int32_t>w(n);for(auto&x:w)cin>>x;auto p=parents(n,roads(n-1,1));cout<<' '<<SignedNeighborhoodLighthouseBenefit::maximum(p,w);}
else if(id=="gs2022gcutelittlebutterfly"){int n=I(),fee=I();vector<DescendingStopsWithTurnEnergy::Stop>f(n);for(auto&[x,y,r]:f)cin>>x>>y>>r;cout<<' '<<DescendingStopsWithTurnEnergy::maximum(f,fee);}
else if(id=="gs2022fwatercontainersystem"){int n=I(),q=I();auto p=parents(n,roads(n-1,1));for(int i=0;i<q;++i)I();cout<<' '<<LevelEqualizingWaterContainers(p).full(unsigned(q));}
else if(id=="gs2017dsightseeing"){int n=I(),t=I(),d=I();vector<ScheduledCorridorSightseeing::Leg>l(n-1);for(auto&[a,b,c]:l)cin>>a>>b>>c;auto z=ScheduledCorridorSightseeing::best(l,t,unsigned(d));if(z)cout<<' '<<z->stops;else cout<<" IMPOSSIBLE";}
else if(id=="gs2021btruckdelivery"){int n=I(),q=I();vector<E>e;vector<uint32_t>l(n);vector<uint64_t>toll(n);vector<pair<uint32_t,uint64_t>>cost(n-1);for(auto&[k,w]:cost){int u=I()-1,v=I()-1;cin>>k>>w;e.emplace_back(u,v);}auto p=parents(n,e);for(int i=0;i<n-1;++i){auto [a,b]=e[i];int u=p[a]==b?a:b;l[u]=cost[i].first;toll[u]=cost[i].second;}vector<ThresholdTruckTollsOnRootRoad::Order>o(q);for(auto&[u,w]:o){u=I()-1;cin>>w;}for(auto x:ThresholdTruckTollsOnRootRoad::answer(p,l,toll,o))cout<<' '<<x;}
else if(id=="gs2021fgraphtravel"){int n=I(),m=I(),target=I();vector<ScoreWindowConnectedRoadOpenings::Station>s(n);for(auto&[l,r,a]:s)cin>>l>>r>>a;auto e=roads(m,0);cout<<' '<<ScoreWindowConnectedRoadOpenings::count(s,e,unsigned(target));}
else return 3;
cout<<'\n';}}
