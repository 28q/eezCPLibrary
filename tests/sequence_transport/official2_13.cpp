#include "daily/algorithm/FourCityWorldTour.hpp"
#include "daily/algorithm/TwoCappedRouteRoadRetention.hpp"
#include "daily/algorithm/RechargingStationCapacity.hpp"
#include "daily/algorithm/SeparateMarkedTreeStations.hpp"
#include "daily/algorithm/GroupedTreeRoadMultipliers.hpp"
#include "daily/algorithm/CoverMarkedTreeRoads.hpp"
#include "daily/algorithm/OptimalForestDiameterMerges.hpp"
#include "daily/algorithm/PrescribedLeafInspectionTour.hpp"
#include "daily/algorithm/VertexChargeRoadNetwork.hpp"
#include "daily/algorithm/IncidentRoadColorToggles.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <set>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m,k;auto edges=[&](int z){vector<P>e(z);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](int nn,auto &g){V p(nn,-1),q{0};for(size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(w!=p[q[i]]){p[w]=q[i];q.push_back(w);}
        return p;};
    if(key=="cf666b"){cin>>n>>m;auto g=edges(m);auto r=four_city_world_tour(n,g);assert(r);auto p=r->cities;assert(set<int>(p.begin(),p.end()).size()==4);
        vector<V>adj(n);for(auto[a,b]:g)adj[a].push_back(b);int sum=0;for(int j=1;j<=3;++j){V q{p[j-1]},d(n,-1);d[p[j-1]]=0;for(size_t i=0;i<q.size();++i)for(int w:adj[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}
            assert(d[p[j]]>=0);sum+=d[p[j]];}assert(sum==r->length);cout<<sum;}
    else if(key=="cf543b"){cin>>n>>m;auto g=edges(m);CappedCityJourney a,b;cin>>a.from>>a.to>>a.limit>>b.from>>b.to>>b.limit;--a.from;--a.to;--b.from;--b.to;
        cout<<two_capped_route_road_retention(n,g,a,b).value_or(-1);}
    else if(key=="cf1253f"){int q;cin>>n>>m>>k>>q;vector<RechargeRoad>r(m);for(auto&e:r){cin>>e.a>>e.b>>e.length;--e.a;--e.b;}V s(k);iota(s.begin(),s.end(),0);auto a=recharging_station_capacity(n,r,s,edges(q));
        for(auto x:a){assert(x);cout<<*x<<" ";}}
    else if(key=="cf613d"){cin>>n;auto e=edges(n-1);SeparateMarkedTreeStations st(n,e);cin>>m;while(m--){cin>>k;V mark(k);for(int&i:mark){cin>>i;--i;}auto r=st.close(mark);if(r)cout<<r->size()<<" ";else cout<<-1<<" ";}}
    else if(key=="cf1401d"){cin>>k;while(k--){cin>>n;auto e=edges(n-1);vector<V>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}cin>>m;vector<uint32_t>f(m);for(auto&v:f)cin>>v;
            cout<<grouped_tree_road_multipliers(root(n,g),f)<<" ";}}
    else if(key=="cf369c"){cin>>n;vector<V>g(n);set<P>bad;for(int i=1;i<n;++i){int u,v,tag;cin>>u>>v>>tag;--u;--v;g[u].push_back(v);g[v].push_back(u);if(tag==2)bad.insert(minmax(u,v));}
        auto p=root(n,g);V mark(n);for(int i=1;i<n;++i)mark[i]=bad.count(minmax(i,p[i]));auto select=cover_marked_tree_roads(p,mark);
        for(int u:select)while(p[u]>=0){bad.erase(minmax(u,p[u]));u=p[u];}
        assert(bad.empty());cout<<select.size();}
    else if(key=="cf455c"){int q;cin>>n>>m>>q;OptimalForestDiameterMerges st(n,edges(m));while(q--){int what,v;cin>>what>>v;--v;if(what==1)cout<<st.diameter(v)<<" ";else{int u;cin>>u;st.merge_regions(v,u-1);}}}
    else if(key=="cf29d"){cin>>n;auto e=edges(n-1);vector<V>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}V ord;int c;while(cin>>c)ord.push_back(c-1);auto t=prescribed_leaf_inspection_tour(root(n,g),ord);
        if(t)for(int i:*t)cout<<i+1<<" ";else cout<<-1;}
    else if(key=="cf1095f"){cin>>n>>m;vector<uint32_t>f(n);for(auto&i:f)cin>>i;vector<CityRoadOffer>o(m);for(auto&x:o){cin>>x.a>>x.b>>x.price;--x.a;--x.b;}cout<<vertex_charge_road_network(f,o).cost;}
    else if(key=="cf662b"){cin>>n>>m;vector<ColoredToggleRoad>g(m);for(auto&e:g){char c;cin>>e.a>>e.b>>c;--e.a;--e.b;e.color=c=='R';}
        auto r=incident_road_color_toggles(n,g);if(!r)cout<<-1;else{V v(n);for(int i:r->vertices){assert(!v[i]);v[i]=1;}for(auto[a,b,c]:g)assert((v[a]^v[b]^c)==r->color);cout<<r->vertices.size();}}
    else return 1;
}
