#include "daily/algorithm/AssignedRoadPricesThreeStop.hpp"
#include "daily/algorithm/RepairOnlyOneShortestRoute.hpp"
#include "daily/algorithm/MinimumWeightShortestPathTree.hpp"
#include "daily/algorithm/TogglePortalLineCrossing.hpp"
#include "daily/algorithm/DegreeCappedLongestRoadTree.hpp"
#include "daily/algorithm/AllMarkedTreeRadiusCenters.hpp"
#include "daily/algorithm/AncestralDistanceLimitPruning.hpp"
#include "daily/algorithm/ThreeGroupAdjacentCityLabels.hpp"
#include "daily/algorithm/HeaviestChildTreePromotions.hpp"
#include "daily/algorithm/UnicyclicEscapeToLoop.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m,k;auto edges=[&](int z){vector<P>e(z);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](int nn){auto e=edges(nn-1);vector<V>g(nn);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}V p(nn,-1),q{0};
        for(size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(w!=p[q[i]]){p[w]=q[i];q.push_back(w);}
        return p;};
    if(key=="cf1343e"){cin>>k;while(k--){int a,b,c;cin>>n>>m>>a>>b>>c;vector<uint32_t>p(m);for(auto&x:p)cin>>x;auto e=edges(m);
            cout<<*assigned_road_prices_three_stop(n,e,p,a-1,b-1,c-1)<<"\n";}}
    else if(key=="cf507e"){cin>>n>>m;vector<RepairableRouteEdge>e(m);for(auto&x:e){cin>>x.a>>x.b>>x.open;--x.a;--x.b;}auto r=repair_only_one_shortest_route(n,e,0,n-1);assert(r);
        for(auto[id,open]:r->edits){assert(0<=id&&id<m&&e[id].open!=open);e[id].open=open;}vector<bool>used(m);int u=0;
        for(int id:r->route){assert(id>=0&&id<m&&!used[id]&&e[id].open&&(e[id].a==u||e[id].b==u));u=e[id].a==u?e[id].b:e[id].a;used[id]=true;}assert(u==n-1);
        for(int i=0;i<m;++i)assert(used[i]==e[i].open);
        cout<<r->edits.size();}
    else if(key=="cf545e"){cin>>n>>m;vector<RouteTreeRoad>e(m);for(auto&x:e){cin>>x.a>>x.b>>x.length;--x.a;--x.b;}int s;cin>>s;--s;auto r=minimum_weight_shortest_path_tree(n,e,s);assert(r);
        U sum=0;for(int i=0;i<n;++i)if(i!=s){int id=r->parent_edge[i];assert(id>=0&&id<m&&(e[id].a==i||e[id].b==i));sum+=e[id].length;}assert(sum==r->weight);cout<<sum;}
    else if(key=="cf1552f"){cin>>n;vector<LineTogglePortal>p(n);for(auto&v:p)cin>>v.at>>v.back>>v.active;cout<<toggle_portal_line_crossing(p);}
    else if(key=="cf1082d"){cin>>n;V cap(n);for(int&x:cap)cin>>x;auto r=degree_capped_longest_road_tree(cap);if(!r)cout<<"NO";else{
            assert(int(r->edges.size())==n-1);vector<V>g(n);for(auto[a,b]:r->edges){assert(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);}
            for(int u=0;u<n;++u)assert(int(g[u].size())<=cap[u]);
            auto far=[&](int s){V d(n,-1),q{s};d[s]=0;for(size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}
                assert(int(q.size())==n);return P{q.back(),d[q.back()]};};assert(far(far(0).first).second==r->diameter);cout<<"YES "<<r->diameter;}}
    else if(key=="cf337d"){cin>>n>>m>>k;V mark(m);for(int&v:mark){cin>>v;--v;}auto p=root(n);cout<<all_marked_tree_radius_centers(p,mark,k).size();}
    else if(key=="cf682c"){cin>>n;vector<uint32_t>cap(n);for(auto&v:cap)cin>>v;V p(n,-1),w(n);for(int i=1;i<n;++i){cin>>p[i]>>w[i];--p[i];}
        cout<<ancestral_distance_limit_pruning(p,w,cap).size();}
    else if(key=="cf1354e"){cin>>n>>m;array<int,3>cnt;cin>>cnt[0]>>cnt[1]>>cnt[2];auto e=edges(m);auto r=three_group_adjacent_city_labels(n,e,cnt);
        if(!r)cout<<"NO";else{array<int,3>got{};for(int z:*r){assert(1<=z&&z<=3);++got[z-1];}assert(got==cnt);for(auto[a,b]:e)assert(abs((*r)[a]-(*r)[b])==1);cout<<"YES";}}
    else if(key=="cf1797d"){cin>>n>>m;V w(n);for(int&v:w)cin>>v;auto p=root(n);HeaviestChildTreePromotions h(p,w);while(m--){int type,u;cin>>type>>u;--u;
            if(type==1)cout<<h.subtree_weight(u)<<"\n";else h.promote(u);}}
    else if(key=="cf1873h"){cin>>k;while(k--){int a,b;cin>>n>>a>>b;auto e=edges(n);cout<<(unicyclic_escape_to_loop(n,e,a-1,b-1)?"YES":"NO")<<"\n";}}
    else return 1;
}
