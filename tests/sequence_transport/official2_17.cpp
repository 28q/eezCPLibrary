#include "daily/algorithm/SemesterCappedPrerequisitePlan.hpp"
#include "daily/algorithm/MaximumAdjacentTierGrouping.hpp"
#include "daily/algorithm/FavoriteNeighborCircleInvites.hpp"
#include "daily/algorithm/ResendingNetworkIdleTime.hpp"
#include "daily/algorithm/BranchDivisibleServerPairs.hpp"
#include "daily/algorithm/NoRevisitTreeJumpProbability.hpp"
#include "daily/algorithm/OutdegreeOneRoadOrientations.hpp"
#include "daily/algorithm/UniformJumpPowerToReachAll.hpp"
#include "daily/algorithm/FewestFlightsRichestSouvenirs.hpp"
#include "daily/algorithm/OpposingShortestRoutesNoCollision.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){
    if(argc!=2)return 1;
    string key=argv[1];int n,m,k;
    auto edges=[&](int count,int base){vector<P>e(count);for(auto&[u,v]:e){cin>>u>>v;u-=base;v-=base;}return e;};
    auto rooted=[&](const vector<P>& e){vector<vector<P>>g(n);for(int i=0;i<int(e.size());++i){auto[u,v]=e[i];g[u].emplace_back(v,i);g[v].emplace_back(u,i);}
        V p(n,-1),q{0},id(n,-1);for(size_t i=0;i<q.size();++i){int v=q[i];for(auto[u,j]:g[v])if(u!=p[v]){p[u]=v;id[u]=j;q.push_back(u);}}return pair{p,id};};
    if(key=="lc1494"){cin>>n>>m>>k;auto e=edges(m,1);auto r=semester_capped_prerequisite_plan(n,e,k);assert(r);V term(n,-1);
        for(int i=0;i<int(r->size());++i){assert(int((*r)[i].size())<=k);for(int v:(*r)[i]){assert(term[v]<0);term[v]=i;}}
        for(auto[a,b]:e)assert(term[a]<term[b]);
        cout<<r->size();}
    else if(key=="lc2493"){cin>>n>>m;auto e=edges(m,1);auto r=maximum_adjacent_tier_grouping(n,e);if(r){for(auto[a,b]:e)assert(abs(r->tier[a]-r->tier[b])==1);cout<<r->groups;}else cout<<-1;}
    else if(key=="lc2127"){cin>>n;V f(n);for(int&v:f)cin>>v;auto circle=favorite_neighbor_circle_invites(f);int k2=int(circle.size());V seen(n);
        for(int i=0;i<k2;++i){int a=circle[i];assert(!seen[a]++);assert(f[a]==circle[(i+1)%k2]||f[a]==circle[(i+k2-1)%k2]);}cout<<k2;}
    else if(key=="lc2039"){cin>>n>>m;vector<uint32_t> pat(n);for(auto&v:pat)cin>>v;auto e=edges(m,0);cout<<resending_network_idle_time(n,e,pat);}
    else if(key=="lc3067"){uint32_t speed;cin>>n>>speed;vector<P>e(n-1);vector<uint32_t> w(n-1),cost(n);
        for(int i=0;i<n-1;++i)cin>>e[i].first>>e[i].second>>w[i];
        auto [p,id]=rooted(e);for(int i=1;i<n;++i)cost[i]=w[id[i]];for(auto x:branch_divisible_server_pairs(p,cost,speed))cout<<x<<" ";}
    else if(key=="lc1377"){int t,target;cin>>n>>t>>target;auto [p,id]=rooted(edges(n-1,1));cout<<setprecision(17)<<no_revisit_tree_jump_probability(p,target-1,t).approximate();}
    else if(key=="abc226_e"){cin>>n>>m;auto e=edges(m,1);cout<<outdegree_one_road_orientations(n,e,998244353);}
    else if(key=="abc257_d"){cin>>n;vector<JumpPlatform>a(n);for(auto&x:a)cin>>x.x>>x.y>>x.power;cout<<uniform_jump_power_to_reach_all(a).first;}
    else if(key=="abc286_e"){cin>>n;vector<uint64_t> v(n);for(auto&x:v)cin>>x;vector<P>e;
        for(int i=0;i<n;++i){string s;cin>>s;for(int j=0;j<n;++j)if(s[j]=='Y')e.emplace_back(i,j);}
        FewestFlightsRichestSouvenirs index(v,e);cin>>k;while(k--){int a,b;cin>>a>>b;auto z=index.query(a-1,b-1);if(z)cout<<z->flights<<" "<<z->value<<"\n";else cout<<"Impossible\n";}}
    else if(key=="arc090_c"){int a,b;cin>>n>>m>>a>>b;vector<OpposingTripRoad>e(m);for(auto&[u,v,w]:e){cin>>u>>v>>w;--u;--v;}cout<<opposing_shortest_routes_no_collision(n,e,a-1,b-1,1000000007);}
    else return 1;
}
