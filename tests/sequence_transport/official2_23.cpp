#include "daily/algorithm/SynchronousLeafClosureRounds.hpp"
#include "daily/algorithm/NondecreasingRootRouteGrants.hpp"
#include "daily/algorithm/BalancedSiblingPrizeRoutes.hpp"
#include "daily/algorithm/LeashedPairRequiredTreeTour.hpp"
#include "daily/algorithm/RootCreditByDescendantLevies.hpp"
#include "daily/algorithm/SingleRoadBreakPairLoss.hpp"
#include "daily/algorithm/ToggleCompleteStationPath.hpp"
#include "daily/algorithm/MountedStationRendezvous.hpp"
#include "daily/algorithm/LexicographicallyStrongConnectedRetention.hpp"
#include "daily/algorithm/LimitedSpecialStationTypeCount.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m,k,tc=1;
    auto edges=[&](int cnt){vector<P> e(cnt);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V p(n,-1),q{0};
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return p;};
    auto parents=[&]{V p(n,-1);for(int i=1;i<n;++i){cin>>p[i];--p[i];}return p;};
    if(key!="cf1774e" && key!="cf980e" && key!="cf855c")cin>>tc;
    while(tc--){
        if(key=="cf1593e"){cin>>n>>k;SynchronousLeafClosureRounds z(root(edges(n-1)));cout<<z.remaining(k);}
        else if(key=="cf1693b"){cin>>n;auto p=parents();vector<uint32_t>l(n),r(n);for(int i=0;i<n;++i)cin>>l[i]>>r[i];cout<<nondecreasing_root_route_grants(p,l,r).ends.size();}
        else if(key=="cf1746d"){uint32_t count;cin>>n>>count;auto p=parents();vector<uint32_t> s(n);for(auto&x:s)cin>>x;cout<<balanced_sibling_prize_routes(p,s,count);}
        else if(key=="cf1774e"){cin>>n>>k;auto p=root(edges(n-1));auto get=[&]{int cnt;cin>>cnt;V z(cnt);for(int&x:z){cin>>x;--x;}return z;};auto a=get(),b=get();auto ans=leashed_pair_required_tree_tour(p,a,b,k);if(ans)cout<<*ans;else cout<<-1;}
        else if(key=="cf1997d"){cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<root_credit_by_descendant_levies(parents(),a);}
        else if(key=="cf1986f"){cin>>n>>m;cout<<single_road_break_pair_loss(n,edges(m)).first;}
        else if(key=="cf1975e"){cin>>n>>m;V a(n);for(auto&x:a)cin>>x;ToggleCompleteStationPath z(root(edges(n-1)),a);while(m--){int v;cin>>v;cout<<(z.toggle(v-1)?"Yes":"No")<<"\n";}}
        else if(key=="cf2014e"){cin>>n>>m>>k;V h(n);while(k--){int u;cin>>u;h[u-1]=1;}vector<MountedRoad> e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}auto r=mounted_station_rendezvous(h,e,0,n-1);if(r)cout<<r->first;else cout<<-1;}
        else if(key=="cf980e"){cin>>n>>k;for(int v:lexicographically_strong_connected_retention(root(edges(n-1)),k))cout<<v+1<<" ";}
        else if(key=="cf855c"){uint32_t mtype,ktype;int x;cin>>n>>mtype;auto p=root(edges(n-1));cin>>ktype>>x;cout<<limited_special_station_type_count(p,mtype,ktype,x,1000000007);}
        else return 1;
        cout<<"\n";
    }
}