#include "daily/algorithm/DiameterSafeStationClosures.hpp"
#include "daily/algorithm/BannedPositionReversalToken.hpp"
#include "daily/algorithm/RepeatableRoadBitAndFares.hpp"
#include "daily/algorithm/RestrictedCrewUnionRequests.hpp"
#include "daily/algorithm/UniformRoadClassPathEdits.hpp"
#include "daily/algorithm/SummitLevelGoodTreePaths.hpp"
#include "daily/algorithm/SubtreeCoinDecayHarvest.hpp"
#include "daily/algorithm/NoncrossingRoadShortcutStream.hpp"
#include "daily/algorithm/AsymmetricTreeActivationTimes.hpp"
#include "daily/algorithm/OneTimeCoinsDirectedTour.hpp"
#include <cassert>
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){
    if(argc!=2)return 1;
    string key=argv[1];int n,m,k;cin>>n;
    auto edges=[&](int count,int base=0){vector<P>e(count);for(auto&[u,v]:e){cin>>u>>v;u-=base;v-=base;}return e;};
    auto root=[&](const vector<P>& e){vector<vector<P>>g(n);for(int i=0;i<int(e.size());++i){auto[u,v]=e[i];g[u].emplace_back(v,i);g[v].emplace_back(u,i);}
        V p(n,-1),q{0},id(n,-1);for(size_t i=0;i<q.size();++i){int v=q[i];for(auto[u,j]:g[v])if(u!=p[v]){p[u]=v;id[u]=j;q.push_back(u);}}return pair{p,id};};
    if(key=="lc2959"){uint64_t d;cin>>m>>d;vector<ClosureRoad> e(m);for(auto&[a,b,w]:e)cin>>a>>b>>w;cout<<diameter_safe_station_closures(n,e,d);}
    else if(key=="lc2612"){int start;cin>>start>>k>>m;V ban(m);for(int&v:ban)cin>>v;for(int x:banned_position_reversal_token(n,start,k,ban))cout<<x<<" ";}
    else if(key=="lc3108"){cin>>m>>k;vector<BitAndFareRoad> e(m);for(auto&[a,b,w]:e)cin>>a>>b>>w;RepeatableRoadBitAndFares index(n,e);
        for(auto[a,b]:edges(k)){auto x=index.query(a,b);cout<<(x?int64_t(*x):-1)<<" ";}}
    else if(key=="lc2076"){cin>>m>>k;auto ban=edges(m),req=edges(k);for(bool v:restricted_crew_union_requests(n,ban,req))cout<<int(v)<<" ";}
    else if(key=="lc2846"){cin>>k;vector<P> e(n-1);V w(n-1),label(n);for(int i=0;i<n-1;++i){cin>>e[i].first>>e[i].second>>w[i];}
        auto[p,id]=root(e);for(int i=1;i<n;++i)label[i]=w[id[i]];UniformRoadClassPathEdits index(p,label);
        for(auto[a,b]:edges(k))cout<<index.query(a,b).first<<" ";}
    else if(key=="lc2421"){vector<int32_t> h(n);for(auto&x:h)cin>>x;auto[p,id]=root(edges(n-1));cout<<summit_level_good_tree_paths(p,h);}
    else if(key=="lc2920"){uint32_t fee;cin>>fee;vector<uint32_t>w(n);for(auto&x:w)cin>>x;auto[p,id]=root(edges(n-1));auto z=subtree_coin_decay_harvest(p,w,fee);V chosen(n);
        for(int v:z.halve)chosen[v]=1;
        int64_t sum=0;for(int v=0;v<n;++v){int s=0;for(int u=p[v];u!=-1;u=p[u])s+=chosen[u];
            uint32_t amount=s<32?w[v]>>s:0;sum+=chosen[v]?int64_t(amount/2):int64_t(amount)-fee;}
        assert(sum==z.points);cout<<sum;}
    else if(key=="lc3244"){cin>>k;auto req=edges(k);for(int x:noncrossing_road_shortcut_stream(n,req))cout<<x<<" ";}
    else if(key=="lc3241"){auto [p,id]=root(edges(n-1));vector<uint32_t>delay(n);for(int i=0;i<n;++i)delay[i]=i%2?1:2;for(auto z:asymmetric_tree_activation_times(p,delay))cout<<z<<" ";}
    else if(key=="cses1686"){cin>>m;vector<uint32_t>w(n);for(auto&x:w)cin>>x;auto e=edges(m,1);cout<<one_time_coins_directed_tour(w,e);}
    else return 1;
}
