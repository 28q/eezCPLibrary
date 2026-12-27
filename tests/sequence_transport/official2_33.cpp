#include "daily/algorithm/NoWaitDagMeetingTime.hpp"
#include "daily/algorithm/TreeRouteXorPairProfile.hpp"
#include "daily/algorithm/ListedThreeColorTreeStations.hpp"
#include "daily/algorithm/UniformSuccessorStationColors.hpp"
#include "daily/algorithm/SpacetimeOneShotPickups.hpp"
#include "daily/algorithm/BackwardTimeFlightArrivals.hpp"
#include "daily/algorithm/FirstVisitWeightedTreeService.hpp"
#include "daily/algorithm/LastGroupMemberDispatch.hpp"
#include "daily/algorithm/AlternatingPhaseParticlePairs.hpp"
#include "daily/algorithm/MovingLaneFrontlineObservation.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;int I(){int x;cin>>x;return x;}
vector<pair<int,int>> edges(int m){vector<pair<int,int>>e(m);for(auto&[u,v]:e){u=I()-1;v=I()-1;}return e;}
vector<int> tree(int n,const vector<pair<int,int>>&e){vector<vector<int>>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-1),q{0};for(size_t j=0;j<q.size();++j)for(int v:g[q[j]])if(v!=p[q[j]]){p[v]=q[j];q.push_back(v);}return p;}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=I();
    if(id=="meeting"){int m=I();vector<NoWaitDagMeetingTime::Road>e(m);for(auto&[u,v,a,b]:e){u=I()-1;v=I()-1;a=I();b=I();}auto r=NoWaitDagMeetingTime::earliest(n,e,0,n-1,100*(n-1));if(r)cout<<*r;else cout<<"IMPOSSIBLE";}
    else if(id=="abc201_e"){vector<pair<int,int>>e;vector<uint64_t>len,w(n);for(int i=1;i<n;++i){int u=I()-1,v=I()-1;uint64_t a;cin>>a;e.emplace_back(u,v);len.push_back(a);}auto p=tree(n,e);for(size_t i=0;i<e.size();++i){auto[u,v]=e[i];w[p[u]==v?u:v]=len[i];}cout<<TreeRouteXorPairProfile::profile(p,w).sum_mod(1000000007);}
    else if(id=="barnpaint"){int k=I();auto p=tree(n,edges(n-1));vector<int>m(n,7);for(int i=0;i<k;++i){int u=I()-1,c=I()-1;m[u]&=1<<c;}cout<<ListedThreeColorTreeStations::count(p,m);}
    else if(id=="colors"){auto e=edges(I());for(int x:UniformSuccessorStationColors::classify(n,e))cout<<x+1<<'\n';}
    else if(id=="apple"){vector<SpacetimeOneShotPickups::Event>e;while(n--){int q=I();auto t=uint32_t(I());int x=I();auto c=uint32_t(I());e.push_back({t,x,c,q==1});}cout<<SpacetimeOneShotPickups::maximum(e);}
    else if(id=="moo"){int m=I();vector<BackwardTimeFlightArrivals::Flight>f(m);for(auto&[u,r,v,s]:f){u=I()-1;cin>>r;v=I()-1;cin>>s;}vector<uint32_t>lag(n);for(auto&x:lag)cin>>x;for(auto a:BackwardTimeFlightArrivals::earliest(lag,f,0,0))cout<<(a?int64_t(*a):-1)<<'\n';}
    else if(id=="fertil"){int open=I();vector<int>p(n,-1);vector<uint32_t>a(n);for(int i=1;i<n;++i){p[i]=I()-1;cin>>a[i];}auto r=FirstVisitWeightedTreeService::minimum(p,a,!open);cout<<r.time<<' '<<r.cost;}
    else if(id=="invite"){int m=I();vector<vector<int>>g(m);for(auto&v:g){v.resize(I());for(auto&x:v)x=I()-1;}vector<int>s{0};cout<<LastGroupMemberDispatch::members(n,g,s).size();}
    else if(id=="quantum"){while(n--){int k=I();vector<uint64_t>x(k);vector<uint32_t>s(k);for(auto&i:x)cin>>i;for(auto&i:s)cin>>i;for(auto v:AlternatingPhaseParticlePairs::rounds(x,s))cout<<v<<' ';cout<<'\n';}}
    else if(id=="stampede"){vector<MovingLaneFrontlineObservation::Runner>a(n);for(auto&[b,z,r]:a){b=uint32_t(-I());z=I();cin>>r;}cout<<MovingLaneFrontlineObservation::visible(a).size();}else return 2;
}