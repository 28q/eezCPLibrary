#include "daily/algorithm/HomecomingFirstVisitPrizes.hpp"
#include "daily/algorithm/DepthCappedSubtreeGrants.hpp"
#include "daily/algorithm/DescendantUpwardBudgetCoverage.hpp"
#include "daily/algorithm/MinimaxRouteMissingRoadNumber.hpp"
#include "daily/algorithm/MutuallyMeetingTreePathCover.hpp"
#include "daily/algorithm/WhiteComponentExpansionScore.hpp"
#include "daily/algorithm/AffineDescendantJumpToLeaf.hpp"
#include "daily/algorithm/PreorderBandNearestLeaf.hpp"
#include "daily/algorithm/ToggleDetourDfsRootCounts.hpp"
#include "daily/algorithm/StackedReturnTicketPostcodeTour.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m;
    auto edges=[&](int cnt){vector<P> e(cnt);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V p(n,-1),q{0};
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return p;};
    if(key=="lc2065"){uint32_t time;cin>>n>>m>>time;vector<uint32_t>a(n);for(auto&v:a)cin>>v;vector<HomecomingRoad> e(m);for(auto&[a,b,w]:e)cin>>a>>b>>w;cout<<homecoming_first_visit_prizes(a,e,0,time).score;}
    else if(key=="cf1076e"){cin>>n;auto p=root(edges(n-1));cin>>m;vector<DepthGrant> q(m);for(auto&[v,d,x]:q){cin>>v>>d>>x;--v;}for(auto v:depth_capped_subtree_grants(p,q))cout<<v<<" ";}
    else if(key=="cf739b"){cin>>n;V p(n,-1);vector<uint32_t>w(n);vector<uint64_t>lim(n);for(auto& x:lim)cin>>x;for(int i=1;i<n;++i){cin>>p[i]>>w[i];--p[i];}for(int x:descendant_upward_budget_coverage(p,w,lim))cout<<x<<" ";}
    else if(key=="cf1325c"){cin>>n;auto e=edges(n-1);auto p=root(e);auto res=minimax_route_missing_road_number(p);for(auto[a,b]:e)cout<<res.second[p[a]==b?a:b]<<"\n";}
    else if(key=="cf981c"){cin>>n;auto z=mutually_meeting_tree_path_cover(root(edges(n-1)));if(!z)cout<<"No\n";else{cout<<"Yes\n"<<z->size()<<"\n";for(auto[a,b]:*z)cout<<a+1<<" "<<b+1<<"\n";}}
    else if(key=="cf932f"){cin>>n;vector<int32_t>a(n),b(n);for(auto& x:a)cin>>x;for(auto& x:b)cin>>x;auto p=root(edges(n-1));for(auto v:affine_descendant_jump_to_leaf(p,a,b).first)cout<<v<<" ";}
    else if(key=="cf1110f"){cin>>n>>m;V p(n,-1);vector<uint32_t>w(n);for(int i=1;i<n;++i){cin>>p[i]>>w[i];--p[i];}vector<PreorderLeafQuery> q(m);for(auto& [v,l,r]:q){cin>>v>>l>>r;--v;--l;}
        for(const auto& a:preorder_band_nearest_leaf(p,w,q)){if(a)cout<<a->first;else cout<<-1;cout<<"\n";}}
    else if(key=="cf1074f"){cin>>n>>m;auto p=root(edges(n-1));for(int x:toggle_detour_dfs_root_counts(p,edges(m)))cout<<x<<"\n";}
    else if(key=="cf1187e"){cin>>n;cout<<white_component_expansion_score(root(edges(n-1))).first;}
    else if(key=="gcjbored"){int cases;cin>>cases;for(int i=1;i<=cases;++i){cin>>n>>m;vector<string> code(n);for(auto& x:code)cin>>x;auto tour=stacked_return_ticket_postcode_tour(code,edges(m));
            cout<<"Case #"<<i<<": ";if(tour)for(int v:tour->order)cout<<code[v];cout<<"\n";}}
    else return 1;
}