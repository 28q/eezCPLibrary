#include "daily/algorithm/AlternatingTreePathMedianGame.hpp"
#include "daily/algorithm/AllPairsPreservingRoadRemovals.hpp"
#include "daily/algorithm/InducedTreeRegionCountProfile.hpp"
#include "daily/algorithm/StationBeaconRemainingReach.hpp"
#include "daily/algorithm/ImplicitHeapTreeDistanceShell.hpp"
#include "daily/algorithm/MonotoneLevelRoadScore.hpp"
#include "daily/algorithm/PricedCliqueRoadGroupPurchases.hpp"
#include "daily/algorithm/SignedRoadProfitTripStatus.hpp"
#include "daily/algorithm/DeadlineChickOvertakeAssists.hpp"
#include "daily/algorithm/DivisibleLoadTreeRegions.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m,k;
    auto edges=[&](int count){vector<P> e(count);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return e;};
    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V p(n,-1),q{0};
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return p;};
    if(key=="abc218_g"){cin>>n;vector<int32_t> val(n);for(auto& x:val)cin>>x;cout<<alternating_tree_path_median_game(root(edges(n-1)),val);}
    else if(key=="abc243_e"){cin>>n>>m;vector<DistancePreservingRoad> e(m);for(auto& [a,b,w]:e){cin>>a>>b>>w;--a;--b;}cout<<all_pairs_preserving_road_removals(n,e).size();}
    else if(key=="lc2872"){uint32_t mod;cin>>n>>mod;vector<int64_t> a(n);for(auto& x:a)cin>>x;auto q=divisible_load_tree_regions(root(edges(n-1)),a,mod);if(q)cout<<q->size()+1;else cout<<-1;}
    else if(key=="abc287_f"){cin>>n;auto ans=induced_tree_region_count_profile(root(edges(n-1)),998244353);for(int i=1;i<=n;++i)cout<<ans[i]<<"\n";}
    else if(key=="abc305_e"){cin>>n>>m>>k;auto e=edges(m);vector<P> s(k);for(auto&[a,b]:s){cin>>a>>b;--a;}
        auto ans=station_beacon_remaining_reach(n,e,s);cout<<count_if(ans.begin(),ans.end(),[](int x){return x>=0;})<<"\n";
        for(int i=0;i<n;++i)if(ans[i]>=0)cout<<i+1<<" ";}
    else if(key=="abc321_e"){int tc;cin>>tc;while(tc--){uint64_t count,x,d;cin>>count>>x>>d;cout<<implicit_heap_tree_distance_shell(count,x,d)<<"\n";}}
    else if(key=="abc335_e"){cin>>n>>m;vector<int64_t> h(n);for(auto&x:h)cin>>x;cout<<monotone_level_road_score(h,edges(m),0,n-1);}
    else if(key=="abc352_e"){cin>>n>>m;vector<CliqueRoadOffer> offers(m);for(auto&[v,c]:offers){cin>>k>>c;v.resize(k);for(auto& a:v){cin>>a;--a;}}auto ans=priced_clique_road_group_purchases(n,offers);if(ans)cout<<ans->cost;else cout<<-1;}
    else if(key=="abc280_f"){cin>>n>>m>>k;vector<SignedProfitRoad> e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}SignedRoadProfitTrips index(n,e);
        for(auto [a,b]:edges(k)){auto r=index.query(a,b);if(r.state==SignedTripState::finite)cout<<r.profit;else cout<<(r.state==SignedTripState::unbounded?"inf":"nan");cout<<"\n";}}
    else if(key=="gcjchicks"){int tc;cin>>tc;for(int t=1;t<=tc;++t){uint64_t barn,time;cin>>n>>k>>barn>>time;vector<uint64_t>x(n),v(n);for(auto& a:x)cin>>a;for(auto& a:v)cin>>a;
        auto ans=deadline_chick_overtake_assists(x,v,barn,time,k);cout<<"Case #"<<t<<": ";if(ans)cout<<ans->assists;else cout<<"IMPOSSIBLE";cout<<"\n";}}
    else return 1;
}