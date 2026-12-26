#include "daily/algorithm/FirstReturnColorTreePaths.hpp"
#include "daily/algorithm/MarkedRoadTupleItineraries.hpp"
#include "daily/algorithm/BoundedWeightDownchainPartition.hpp"
#include "daily/algorithm/EqualXorTreeCutBudget.hpp"
#include "daily/algorithm/MonochromeTreeFloodFlips.hpp"
#include "daily/algorithm/ObstaclePipelineLevelPlan.hpp"
#include "daily/algorithm/SpanBoundedConnectedTreeCrews.hpp"
#include "daily/algorithm/TwoHopSubwayDistanceTotal.hpp"
#include "daily/algorithm/AlternatingTreeTerritoryRace.hpp"
#include "daily/algorithm/BipartiteTeamGroupPairCount.hpp"
#include <cassert>
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){
    if(argc!=2)return 1;
    string key=argv[1];int n,m,k,test=1;
    if(key=="cf1923e" || key=="cf1592c" || key=="cf1207c")cin>>test;
    auto root=[&](int N,bool flagged,V&f){vector<vector<P>> g(N);int u,v,c=0;
        for(int j=1;j<N;++j){cin>>u>>v;--u;--v;if(flagged)cin>>c;g[u].emplace_back(v,c);g[v].emplace_back(u,c);}
        V p(N,-1),q{0};f.assign(N,0);
        for(size_t i=0;i<q.size();++i){int a=q[i];for(auto[b,w]:g[a])if(b!=p[a]){p[b]=a;f[b]=w;q.push_back(b);}}
        return p;};
    for(int z=0;z<test;++z){V f;
        if(key=="cf1923e" || key=="cf734e"){cin>>n;V c(n);for(int&x:c)cin>>x;auto p=root(n,false,f);
            if(key=="cf1923e")cout<<first_return_color_tree_paths(p,c);else cout<<monochrome_tree_flood_flips(p,c);}
        else if(key=="cf1139c"){uint64_t steps;cin>>n>>steps;auto p=root(n,true,f);cout<<marked_road_tuple_itineraries(p,f,steps,1000000007);}
        else if(key=="cf1059e"){uint64_t cap;cin>>n>>k>>cap;vector<uint32_t>w(n);for(auto&x:w)cin>>x;V p(n,-1);
            for(int v=1;v<n;++v){cin>>p[v];--p[v];}auto r=bounded_weight_downchain_partition(p,w,k,cap);cout<<(r?int(r->size()):-1);}
        else if(key=="cf1592c"){cin>>n>>k;vector<uint64_t>a(n);for(auto&x:a)cin>>x;auto p=root(n,false,f);cout<<(equal_xor_tree_cut_budget(p,a,k)?"YES":"NO");}
        else if(key=="cf1207c"){uint32_t a,b;string s;cin>>n>>a>>b>>s;cout<<*obstacle_pipeline_level_cost(s,a,b);}
        else if(key=="cf486d"){uint32_t d;cin>>d>>n;vector<int32_t>h(n);for(auto&x:h)cin>>x;auto p=root(n,false,f);cout<<span_bounded_connected_tree_crews(p,h,d,1000000007);}
        else if(key=="cf1060e"){cin>>n;cout<<two_hop_subway_distance_total(root(n,false,f));}
        else if(key=="abc067_d"){cin>>n;auto p=root(n,false,f);cout<<(alternating_tree_territory_race(p,0,n-1).first_wins()?"Fennec":"Snuke");}
        else if(key=="cf1444c"){cin>>n>>m>>k;V g(n);for(int&v:g){cin>>v;--v;}vector<P>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}cout<<bipartite_team_group_pair_count(k,g,e);}
        else return 1;
        cout<<"\n";
    }
}
