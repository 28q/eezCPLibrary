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
#include <bit>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using M=vector<V>;using U=uint64_t;using I=int64_t;
int main(){int checks=0;auto ck=[&](bool v){assert(v);++checks;};mt19937 rng(817673);auto R=[&](int n){return int(rng()%n);};
    for(int it=0;it<190;++it){int n=1+R(7);V p(n,-1);M adj(n);vector<P> edges;for(int i=1;i<n;++i){p[i]=R(i);edges.emplace_back(p[i],i);adj[p[i]].push_back(i);adj[i].push_back(p[i]);}
        auto paths=[&](int a,int b){V prev(n,-1),q{a};prev[a]=a;for(size_t i=0;i<q.size();++i)for(int u:adj[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}
            V path{b};while(path.back()!=a)path.push_back(prev[path.back()]);reverse(path.begin(),path.end());return path;};
        auto isdesc=[&](int v,int u){while(u>=0 && u!=v)u=p[u];return u==v;};
        vector<uint32_t>w(n);vector<U>limit(n);vector<int32_t>a(n),b(n);for(int i=0;i<n;++i){w[i]=R(7);limit[i]=R(14);a[i]=R(21)-10;b[i]=R(21)-10;}
        auto weighted=[&](const V& path){I total=0;for(size_t j=1;j<path.size();++j){int x=path[j],y=path[j-1];total+=w[p[x]==y?x:y];}return total;};
        int cnt=R(9);vector<DepthGrant> gs;vector<I> sum(n,0);for(int j=0;j<cnt;++j){int v=R(n),dep=R(9),val=R(17)-8;gs.push_back({v,uint32_t(dep),val});
            for(int u=0;u<n;++u)if(isdesc(v,u) && int(paths(v,u).size())-1<=dep)sum[u]+=val;}
        ck(depth_capped_subtree_grants(p,gs)==sum);V up(n);for(int v=0;v<n;++v)for(int u=0;u<n;++u)if(u!=v && isdesc(v,u) && U(weighted(paths(v,u)))<=limit[u])++up[v];
        ck(descendant_upward_budget_coverage(p,w,limit)==up);
        auto [fare,next]=affine_descendant_jump_to_leaf(p,a,b);vector<I> naive(n,0);for(int v=n-1;v>=0;--v){I best=numeric_limits<I>::max();
            for(int u=0;u<n;++u)if(u!=v && isdesc(v,u))best=min(best,I(a[v])*b[u]+naive[u]);
            if(best!=numeric_limits<I>::max()){naive[v]=best;ck(next[v]!=v && isdesc(v,next[v]) && naive[v]==I(a[v])*b[next[v]]+naive[next[v]]);}else ck(next[v]==-1);}
        ck(fare==naive);
        V order;auto preorder=[&](auto&& self,int v)->void{order.push_back(v);V child;for(int u=0;u<n;++u)if(p[u]==v)child.push_back(u);for(int u:child)self(self,u);};preorder(preorder,0);
        vector<PreorderLeafQuery> qs;vector<optional<pair<I,int>>> expected;for(int q=0;q<16;++q){int v=R(n),l=R(n+1),r=R(n+1);if(l>r)swap(l,r);qs.push_back({v,l,r});optional<pair<I,int>> best;
            for(int i=l;i<r;++i){int u=order[i];if(find(p.begin(),p.end(),u)==p.end()){pair<I,int> val{weighted(paths(v,u)),u};if(!best || val<*best)best=val;}}expected.push_back(best);}
        ck(preorder_band_nearest_leaf(p,w,qs)==expected);
        V label(n-1);iota(label.begin(),label.end(),0);auto mex=[&](V const& labs){int worst=0;for(int v=0;v<n;++v)for(int u=0;u<v;++u){int code=0;auto path=paths(v,u);for(size_t z=1;z<path.size();++z){int y=path[z],x=path[z-1];code|=1<<labs[(p[y]==x?y:x)-1];}
                    worst=max(worst,int(countr_one(unsigned(code))));}
            return worst;};
        int best=n;do{best=min(best,mex(label));}while(next_permutation(label.begin(),label.end()));auto [score,labs]=minimax_route_missing_road_number(p);labs.erase(labs.begin());ck(best==score && best==mex(labs));sort(labs.begin(),labs.end());ck(labs==label);
        vector<P> toggles,possible;for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)if(p[u]!=v && p[v]!=u)possible.emplace_back(u,v);
        set<P> active;V good;for(int j=0;j<15 && !possible.empty();++j){auto e=possible[R(int(possible.size()))];toggles.push_back(e);if(!active.erase(e))active.insert(e);
            int roots=0;for(int s=0;s<n;++s){bool valid=true;for(auto[x,y]:active){auto ax=paths(s,x),ay=paths(s,y);
                    if(find(ax.begin(),ax.end(),y)==ax.end() && find(ay.begin(),ay.end(),x)==ay.end())valid=false;}roots+=valid;}good.push_back(roots);}
        ck(toggle_detour_dfs_root_counts(p,toggles)==good);
        auto cover=mutually_meeting_tree_path_cover(p);vector<pair<int,int>> pieces;for(int x=0;x<n;++x)for(int y=x+1;y<n;++y){int vm=0,em=0;auto path=paths(x,y);for(int u:path)vm|=1<<u;
            for(size_t i=1;i<path.size();++i){int v=path[i],u=path[i-1];em|=1<<((p[v]==u?v:u)-1);}pieces.emplace_back(em,vm);}
        int all=(1<<(n-1))-1;auto search=[&](auto&& self,int used,V touched)->bool{if(used==all)return true;int first=(all^used)&-(all^used);
            for(auto[e,v]:pieces)if((e&first) && !(e&used) && all_of(touched.begin(),touched.end(),[&](int s){return (s&v)!=0;})){
                auto more=touched;more.push_back(v);if(self(self,used|e,more))return true;}
            return false;};ck(bool(cover)==search(search,0,{}));
        if(cover){int used=0;V vs;for(auto[a0,b0]:*cover){int em=0,vm=0;auto path=paths(a0,b0);for(int u:path)vm|=1<<u;
                for(size_t h=1;h<path.size();++h){int u=path[h],v=path[h-1];em|=1<<((p[u]==v?u:v)-1);}ck(em && !(used&em));for(int v:vs)ck(vm&v);used|=em;vs.push_back(vm);}ck(used==all);}
        // Enumerate every legal opening sequence, measuring the real remaining white component each step.
        auto open=[&](auto&& self,int done)->int{if(done==(1<<n)-1)return 0;int value=0;for(int v=0;v<n;++v)if(!(done>>v&1) && (!done || any_of(adj[v].begin(),adj[v].end(),[&](int u){return done>>u&1;}))){
                    V q{v};int seen=done|(1<<v);for(size_t j=0;j<q.size();++j)for(int u:adj[q[j]])if(!(seen>>u&1)){q.push_back(u);seen|=1<<u;}
                    value=max(value,int(q.size())+self(self,done|(1<<v)));}
            return value;};
        auto maxscore=white_component_expansion_score(p);ck(maxscore.first==open(open,0));ck(maxscore.first==n+open(open,1<<maxscore.second));
    }
    for(int t=0;t<240;++t){int n=1+R(6),budget=R(11),depot=R(n);vector<uint32_t> prize(n);for(auto& x:prize)x=R(13);
        vector<HomecomingRoad> road;M costs(n,V(n,999));for(int a=0;a<n;++a)for(int b=0;b<a;++b)if(R(3)){int w=1+R(5);road.push_back({a,b,uint32_t(w)});costs[a][b]=costs[b][a]=w;}
        vector<M> dp(budget+1,M(n,V(1<<n)));dp[0][depot][1<<depot]=1;int best=0;for(int h=0;h<=budget;++h)for(int a=0;a<n;++a)for(int mask=0;mask<(1<<n);++mask)if(dp[h][a][mask]){
            int sum=0;for(int i=0;i<n;++i)if(mask>>i&1)sum+=prize[i];if(a==depot)best=max(best,sum);
            for(int b=0;b<n;++b)if(h+costs[a][b]<=budget)dp[h+costs[a][b]][b][mask|1<<b]=1;}
        auto r=homecoming_first_visit_prizes(prize,road,depot,budget);int time=0,sum=0;V seen(n);for(size_t i=0;i<r.walk.size();++i){int u=r.walk[i];if(!seen[u]++)sum+=prize[u];if(i)time+=costs[r.walk[i-1]][u];}
        ck(r.score==U(best) && sum==best && time<=budget && r.walk.front()==depot && r.walk.back()==depot);
        vector<string> code(n);V ix(n);iota(ix.begin(),ix.end(),0);shuffle(ix.begin(),ix.end(),rng);for(int i=0;i<n;++i)code[i]=to_string(10+ix[i]);vector<P> e;for(auto[a,b,w]:road)e.emplace_back(a,b);
        optional<string> optimum;auto tour=[&](auto&& self,int mask,V st,string zip)->void{if(mask==(1<<n)-1){if(!optimum || zip<*optimum)optimum=zip;return;}
            if(st.empty())return;
            for(int v=0;v<n;++v)if(!(mask>>v&1) && costs[st.back()][v]<999){auto more=st;more.push_back(v);self(self,mask|(1<<v),more,zip+code[v]);}
            st.pop_back();self(self,mask,st,zip);};
        for(int v=0;v<n;++v)tour(tour,1<<v,{v},code[v]);
        auto z=stacked_return_ticket_postcode_tour(code,e);ck(bool(z)==bool(optimum));if(z){string zip;V st;for(size_t i=0;i<z->order.size();++i){int v=z->order[i],u=z->from[i];zip+=code[v];if(i){while(!st.empty() && st.back()!=u)st.pop_back();ck(!st.empty() && costs[u][v]<999);}st.push_back(v);}ck(zip==*optimum);}
    }
    std::cout<<checks<<" comparisons\n";
}