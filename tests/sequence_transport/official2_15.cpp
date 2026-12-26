#include "daily/algorithm/SingleRetreatCapitalLayers.hpp"
#include "daily/algorithm/HitEveryRequestedTreeRoute.hpp"
#include "daily/algorithm/PairwiseEquidistantTreeMeetings.hpp"
#include "daily/algorithm/IntervalStationLevelDifferences.hpp"
#include "daily/algorithm/OrderedRoadDiscoverySweeps.hpp"
#include "daily/algorithm/DisjointPeakProfitTerritories.hpp"
#include "daily/algorithm/MinimumTreeToLineRewires.hpp"
#include "daily/algorithm/IncomparableTreeCrewPairs.hpp"
#include "daily/algorithm/DownstreamLeafLoadCap.hpp"
#include "daily/algorithm/PricedTreeRoadHalvings.hpp"
#include <cassert>
#include <iostream>
#include <set>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){
    if(argc!=2)return 1;
    string key=argv[1];int n,m,k,test=1;
    if(key!="abc152_f" && key!="cf1088e" && key!="cf1436d")cin>>test;
    auto edges=[&](int count){vector<P> e(count);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](int N,const vector<P>&edges_){vector<V>g(N);for(auto [a,b]:edges_){g[a].push_back(b);g[b].push_back(a);}V p(N,-1),q{0};
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return p;};
    for(int z=0;z<test;++z){
        if(key=="cf1472g"){cin>>n>>m;auto e=edges(m);auto d=single_retreat_capital_layers(n,e,0);for(int x:d)cout<<x<<" ";}
        else if(key=="abc152_f"){cin>>n;auto p=root(n,edges(n-1));cin>>m;auto pairs=edges(m);cout<<hit_every_requested_tree_route(p,pairs);}
        else if(key=="cf1551f"){cin>>n>>k;auto p=root(n,edges(n-1));cout<<pairwise_equidistant_tree_meetings(p,k,1000000007);}
        else if(key=="cf1528a"){cin>>n;vector<pair<int32_t,int32_t>>b(n);for(auto&[l,r]:b)cin>>l>>r;auto p=root(n,edges(n-1));auto a=interval_station_level_differences(p,b);
            uint64_t score=0;for(int v=0;v<n;++v){assert(b[v].first<=a.level[v]&&a.level[v]<=b[v].second);if(p[v]!=-1)score+=abs(int64_t(a.level[v])-a.level[p[v]]);}
            assert(a.score==score);cout<<score;}
        else if(key=="cf1830a"){cin>>n;auto e=edges(n-1);cout<<ordered_road_discovery_sweeps(n,e,0);}
        else if(key=="cf1088e"){cin>>n;vector<int32_t>w(n);for(auto&v:w)cin>>v;auto p=root(n,edges(n-1));auto x=disjoint_peak_profit_territories(p,w);cout<<x.total<<" "<<x.count;}
        else if(key=="cf1521d"){cin>>n;auto e=edges(n-1);auto p=root(n,e);auto ops=minimum_tree_to_line_rewires(p);
            auto norm=[](int a,int b)->P{return {min(a,b),max(a,b)};};set<P> s;for(auto[a,b]:e)s.insert(norm(a,b));
            for(auto [a,b,x,y]:ops){assert(s.erase(norm(a,b))==1);assert(x>=0&&x<n&&y>=0&&y<n&&x!=y);assert(s.insert(norm(x,y)).second);
                vector<V>g(n);for(auto[u,v]:s){g[u].push_back(v);g[v].push_back(u);}V seen(n),q{0};seen[0]=1;
                for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(!seen[v]){seen[v]=1;q.push_back(v);}
                assert(int(q.size())==n);}
            V deg(n);for(auto[a,b]:s){++deg[a];++deg[b];}assert(*max_element(deg.begin(),deg.end())<=2);cout<<ops.size();}
        else if(key=="cf1914f" || key=="cf1436d"){cin>>n;V p(n,-1);for(int v=1;v<n;++v){cin>>p[v];--p[v];}
            if(key=="cf1914f")cout<<incomparable_tree_crew_pairs(p);else{vector<uint32_t> w(n);for(auto&x:w)cin>>x;cout<<downstream_leaf_load_cap(p,w);}}
        else if(key=="cf1399e2"){uint64_t budget;cin>>n>>budget;vector<P>e(n-1);vector<uint32_t>length(n),w(n-1);V c(n-1),price(n);
            for(int i=0;i<n-1;++i){auto&[a,b]=e[i];cin>>a>>b>>w[i]>>c[i];--a;--b;}auto p=root(n,e);
            for(int i=0;i<n-1;++i){auto [a,b]=e[i];int v=p[a]==b?a:b;length[v]=w[i];price[v]=c[i];}
            cout<<priced_tree_road_halvings(p,length,price,budget);}
        else return 1;
        cout<<"\n";
    }
}
