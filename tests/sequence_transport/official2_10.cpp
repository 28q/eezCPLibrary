#include "daily/algorithm/OrderedHammersWallRoute.hpp"
#include "daily/algorithm/MinimumQuadraticRoadDegrees.hpp"
#include "daily/algorithm/ScheduledRoadSubsequence.hpp"
#include "daily/algorithm/ExponentialSkippedCheckpoints.hpp"
#include "daily/algorithm/SingleUseRoundtripFuel.hpp"
#include "daily/algorithm/WeightedNeighborDemolition.hpp"
#include "daily/algorithm/SuccessiveBarnClosures.hpp"
#include "daily/algorithm/TreeStockRedistribution.hpp"
#include "daily/algorithm/PairedPortalNetworkUpgrades.hpp"
#include "daily/algorithm/EqualEdgePathDelegation.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m,k;
    auto edges=[&](int z){vector<P>e(z);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](int nn){auto e=edges(nn-1);vector<V>g(nn);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}
        V p(nn,-1),todo{0};for(size_t i=0;i<todo.size();++i)for(int w:g[todo[i]])if(p[todo[i]]!=w){p[w]=todo[i];todo.push_back(w);}return p;};
    if(key=="abc273_f"){cin>>n>>k;vector<int32_t>w(n),h(n);for(auto&v:w)cin>>v;for(auto&v:h)cin>>v;auto a=ordered_hammers_wall_route(k,w,h);if(a)cout<<*a;else cout<<-1;}
    else if(key=="abc359_f"){cin>>n;vector<uint32_t>w(n);for(auto&v:w)cin>>v;cout<<minimum_quadratic_road_degrees(w).cost;}
    else if(key=="abc271_e"){cin>>n>>m>>k;vector<ScheduledRoad>e(m);for(auto&v:e){cin>>v.from>>v.to>>v.cost;--v.from;--v.to;}V perm(k);for(int&i:perm){cin>>i;--i;}
        auto a=scheduled_road_subsequence(n,e,perm,0,n-1);cout<<(a?a->cost:-1);}
    else if(key=="abc315_f"){cin>>n;vector<pair<int32_t,int32_t>>p(n);for(auto&[x,y]:p)cin>>x>>y;cout<<setprecision(18)<<exponential_skipped_checkpoints(p);}
    else if(key=="abc320_f"){cin>>n>>k;vector<uint32_t>x(n);for(auto&v:x)cin>>v;vector<FuelPackStop>st(n-1);for(int i=0;i<n-1;++i){st[i].position=x[i];cin>>st[i].price>>st[i].liters;}
        auto a=single_use_roundtrip_fuel(k,x.back(),st);if(a)cout<<*a;else cout<<-1;}
    else if(key=="abc267_e"){cin>>n>>m;vector<uint32_t>w(n);for(auto&v:w)cin>>v;cout<<weighted_neighbor_demolition(w,edges(m)).peak;}
    else if(key=="usaco_closing"){cin>>n>>m;auto g=edges(m);V ord(n);for(int&i:ord){cin>>i;--i;}for(bool v:successive_barn_closures(n,g,ord))cout<<(v?"YES":"NO")<<"\n";}
    else if(key=="usaco_barntree"){cin>>n;vector<uint32_t>w(n);for(auto&i:w)cin>>i;auto p=root(n);U average=accumulate(w.begin(),w.end(),U(0))/n;auto a=tree_stock_redistribution(p,w,vector<uint32_t>(n,unsigned(average)));assert(a);
        vector<U>stock(w.begin(),w.end());for(auto[u,v,mv]:*a){assert(u>=0&&u<n&&v>=0&&v<n&&(p[u]==v||p[v]==u)&&mv>0&&stock[u]>=mv);stock[u]-=mv;stock[v]+=mv;}
        for(U z:stock)assert(z==average);
        cout<<a->size();}
    else if(key=="usaco_portals"){cin>>n;vector<FourPortalStation>st(n);for(auto&v:st){cin>>v.price;for(int&i:v.portal){cin>>i;--i;}}auto a=paired_portal_network_upgrades(st);assert(a);cout<<a->cost;}
    else if(key=="usaco_deleg"){cin>>n;auto a=equal_edge_path_delegation(root(n));for(int j=1;j<n;++j)cout<<int(a[j]);}
    else return 1;
}
