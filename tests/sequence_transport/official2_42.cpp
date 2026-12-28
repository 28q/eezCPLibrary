#include "daily/algorithm/ConvoyEntryBlackoutJourney.hpp"
#include "daily/algorithm/OneUnforcedMoveTerminals.hpp"
#include "daily/algorithm/SwitchableSquareBranchSupply.hpp"
#include "daily/algorithm/PartnerLossDepartureWaves.hpp"
#include "daily/algorithm/CurvedHighwayLaneDistance.hpp"
#include "daily/algorithm/FullyBookedDailyFlights.hpp"
#include "daily/algorithm/InheritanceAndMemberRelations.hpp"
#include "daily/algorithm/RegrowingCropsDailyReturnRadius.hpp"
#include "daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp"
#include "daily/algorithm/TerminalOnlyStationNetwork.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <map>
using namespace std;using namespace eez::daily;int I(){int x;cin>>x;return x;}string S(){string x;cin>>x;return x;}
int main(int argc,char**argv){if(argc!=2)return 2;string slug=argv[1];int n=I();
if(slug=="george"){using G=ConvoyEntryBlackoutJourney;int m=I(),s=I()-1,t=I()-1,start=I(),k=I();vector<int>v(k),trip;for(int&x:v)x=I()-1;map<pair<int,int>,int>ids;vector<G::Road>e(m);for(int j=0;j<m;j++){auto&[u,w,c]=e[j];u=I()-1;w=I()-1;cin>>c;ids[minmax(u,w)]=j;}for(int j=1;j<k;j++)trip.push_back(ids.at(minmax(v[j-1],v[j])));cout<<G::elapsed(n,e,trip,s,t,start).value();}
else if(slug=="faultyrobot"){int m=I();vector<int>nx(n,-1);vector<pair<int,int>>e;while(m--){int u=I(),v=I()-1;if(u<0)nx[-u-1]=v;else e.emplace_back(u-1,v);}cout<<OneUnforcedMoveTerminals::possible(nx,e,0).size();}
else if(slug=="mravi"){struct Edge{int to,percent,amp;};vector<vector<Edge>>g(n);for(int i=1;i<n;i++){int u=I()-1,v=I()-1,x=I(),k=I();g[u].push_back({v,x,k});g[v].push_back({u,x,k});}vector<int>p(n,-1),pct(n),on(n),q{0};for(size_t i=0;i<q.size();++i)for(auto[v,x,k]:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];pct[v]=x;on[v]=k;q.push_back(v);}vector<long double>a(n);for(auto&x:a)x=max(0,I());cout<<setprecision(15)<<SwitchableSquareBranchSupply::required(p,pct,on,a);}
else if(slug=="brexit"){int m=I(),x=I()-1,s=I()-1;vector<pair<int,int>>e(m);for(auto&[a,b]:e){a=I()-1;b=I()-1;}cout<<(PartnerLossDepartureWaves::rounds(n,e,{s})[x]<0?"stay":"leave");}
else if(slug=="drivinglanes"){using A=CurvedHighwayLaneDistance;int m=I(),k=I(),r=I();vector<int>l(n);for(int&x:l)cin>>x;vector<A::Curve>c(n-1);for(auto&[s,v]:c)cin>>s>>v;cout<<A::minimum(m,l,c,k,r,0,0).value();}
else if(slug=="traveltheskies"){using A=FullyBookedDailyFlights;int days=I(),m=I();vector<A::Flight>e(m);for(auto&f:e){f.from=I()-1;f.to=I()-1;f.day=I()-1;cin>>f.seats;}vector<vector<uint32_t>>c(days,vector<uint32_t>(n));for(int j=0;j<n*days;j++){int a=I()-1,d=I()-1;cin>>c[d][a];}cout<<(A::shortage(c,e)?"suboptimal":"optimal");}
else if(slug=="isahasa"){using A=InheritanceAndMemberRelations;int q=I();map<string,int>ids;auto put=[&](const string& a){return ids.emplace(a,int(ids.size())).first->second;};auto edge=[&](){int a=put(S());bool h=S()=="has-a";int b=put(S());return A::Edge{a,b,h};};vector<A::Edge>e(n),ask(q);for(auto&x:e)x=edge();for(auto&x:ask)x=edge();A z(int(ids.size()),e);for(int j=0;j<q;j++){auto[a,b,h]=ask[j];cout<<"Query "<<j+1<<": "<<((h?z.has_a(a,b):z.is_a(a,b))?"true":"false")<<'\n';}}
else if(slug=="forestfruits"){using A=RegrowingCropsDailyReturnRadius;int m=I(),h=I(),k=I(),d=I();vector<A::Road>e(m);for(auto&[a,b,w]:e){a=I()-1;b=I()-1;cin>>w;}vector<int>c(h);for(int&v:c)v=I()-1;auto r=A::minimum(n,e,0,c,k,d);if(r)cout<<*r;else cout<<-1;}
else if(slug=="promotions"){int b=I(),k=I(),m=I();vector<pair<int,int>>e(m);for(auto&[u,v]:e)cin>>u>>v;auto z=GuaranteedPrecedencePromotionQuotas::analyze(k,e);cout<<z.certain[n]<<'\n'<<z.certain[b]<<'\n'<<z.impossible[b];}
else if(slug=="landline"){using A=TerminalOnlyStationNetwork;int m=I(),l=I();vector<int>leaf(n);while(l--)leaf[I()-1]=1;vector<A::Link>e(m);for(auto&[u,v,c]:e){u=I()-1;v=I()-1;cin>>c;}auto z=A::minimum(leaf,e);if(z)cout<<z->cost;else cout<<"impossible";}
else return 3;
}
