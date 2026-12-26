#include "daily/algorithm/BoundedDiameterRoadCutCount.hpp"
#include "daily/algorithm/RootConnectedUnitClearing.hpp"
#include "daily/algorithm/AlternatingDepthSubtreeFlips.hpp"
#include "daily/algorithm/RootResetHeightBudget.hpp"
#include "daily/algorithm/LargestSmallestCutRegion.hpp"
#include "daily/algorithm/MaximumLeafRemovalMileage.hpp"
#include "daily/algorithm/OneHubMonochromeBranches.hpp"
#include "daily/algorithm/AlternatingTreeTagSurvival.hpp"
#include "daily/algorithm/SingleRewireCentroidCandidates.hpp"
#include "daily/algorithm/CyclicTimetableTaskSpan.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){
    mt19937 rng(8112755);auto rd=[&](int k){return int(rng()%k);};int checks=0;auto ok=[&](bool z){++checks;assert(z);};
    for(int test=0;test<550;++test){
        int n=1+rd(8),r=rd(n),all=(1<<n)-1;vector<P> edges;V adj(n);
        for(int v=1;v<n;++v){int u=rd(v);edges.emplace_back(u,v);adj[u]|=1<<v;adj[v]|=1<<u;}
        V p(n,-1),q{r},depth(n);
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u=0;u<n;++u)if((adj[v]>>u&1)&&u!=p[v]){p[u]=v;depth[u]=depth[v]+1;q.push_back(u);}}
        auto flood=[&](int seed,int allowed,const V&g){int state=seed&allowed,old=-1;while(old!=state){old=state;for(int v=0;v<n;++v)if(old>>v&1)state|=(g[v]&allowed);}return state;};
        vector<V>d(n,V(n,n));for(int i=0;i<n;++i)d[i][i]=0;for(auto[a,b]:edges)d[a][b]=d[b][a]=1;
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
        int cap=rd(n+1),K=rd(n);uint32_t mod=1+rd(1000);U cnt=0;int best_size=0,best_height=n;V color(n),zero(n),initial(n),target(n),effect(n);
        for(int i=0;i<n;++i){color[i]=rd(3);zero[i]=rd(3)-1;initial[i]=rd(2);target[i]=rd(2);
            for(int v=0;v<n;++v)if(depth[v]>=depth[i] && d[v][i]==depth[v]-depth[i] && !(d[v][i]%2))effect[i]|=1<<v;}
        int need=0;for(int i=0;i<n;++i)need|=(initial[i]^target[i])<<i;
        auto split=[&](const V& g){int diam=0,minsz=n,remaining=all;
            while(remaining){int z=flood(remaining&-remaining,remaining,g);remaining^=z;minsz=min(minsz,popcount(unsigned(z)));
                for(int i=0;i<n;++i)if(z>>i&1)for(int j=0;j<i;++j)if(z>>j&1)diam=max(diam,d[i][j]);}
            return P{diam,minsz};};
        for(int mask=0;mask<(1<<(n-1));++mask){
            V g=adj;for(int i=0;i<n-1;++i)if(mask>>i&1){auto[a,b]=edges[i];g[a]^=1<<b;g[b]^=1<<a;}
            auto [diam,minsz]=split(g);if(diam<=cap)++cnt;if(popcount(unsigned(mask))==K)best_size=max(best_size,minsz);
        }
        ok(bounded_diameter_road_cut_count(p,cap,mod)==cnt%mod);auto sizes=largest_smallest_cut_region(p,K);
        ok(sizes.minimum_size==best_size);assert(int(sizes.cut_child.size())==K);V checkg=adj;
        for(int v:sizes.cut_child){assert(v!=r);int u=p[v];assert(checkg[u]>>v&1);checkg[u]^=1<<v;checkg[v]^=1<<u;}assert(split(checkg).second==best_size);
        auto height=[&](const V& par){int h=0;for(int v=0;v<n;++v){int x=v,z=0;while(par[x]!=-1){x=par[x];++z;}h=max(h,z);}return h;};
        int flips_best=n+1;
        for(int mask=0;mask<=all;++mask){
            int changes=0;for(int v=0;v<n;++v)if(mask>>v&1)changes^=effect[v];
            if(changes==need)flips_best=min(flips_best,popcount(unsigned(mask)));
            if((mask>>r&1)||popcount(unsigned(mask))>K)continue;
            V pp=p;for(int v=0;v<n;++v)if(mask>>v&1)pp[v]=r;best_height=min(best_height,height(pp));
        }
        auto h=root_reset_height_budget(p,K);ok(h.height==best_height);assert(int(h.reset.size())<=K);
        V pp=p;for(int v:h.reset){assert(v!=r);pp[v]=r;}assert(height(pp)==best_height);
        auto flips=alternating_depth_subtree_flips(p,initial,target);ok(int(flips.size())==flips_best);int change=0;
        for(int v:flips)change^=effect[v];
        assert(change==need);
        V hubs,cent(n);for(int v=0;v<n;++v){bool good=true;int rem=all^(1<<v);while(rem){
            int z=flood(rem&-rem,rem,adj);rem^=z;int col=color[countr_zero(unsigned(z))];for(int i=0;i<n;++i)if((z>>i&1) && color[i]!=col)good=false;}
            if(good)hubs.push_back(v);}
        ok(one_hub_monochrome_branches(p,color)==hubs);
        auto collect=[&](const V& gg){for(int v=0;v<n;++v){int left=all^(1<<v);bool good=true;while(left){int z=flood(left&-left,left,gg);left^=z;if(popcount(unsigned(z))>n/2)good=false;}cent[v]|=good;}};
        collect(adj);for(auto [a,b]:edges){V g=adj;g[a]^=1<<b;g[b]^=1<<a;int left=flood(1<<a,all,g);
            for(int u=0;u<n;++u)if(left>>u&1)for(int v=0;v<n;++v)if(!(left>>v&1)){
                g[u]|=1<<v;g[v]|=1<<u;collect(g);g[u]^=1<<v;g[v]^=1<<u;}}
        ok(single_rewire_centroid_candidates(p)==cent);
        V score(1<<n);for(int mask=1;mask<=all;++mask)if(popcount(unsigned(mask))>1 && flood(mask&-mask,mask,adj)==mask){
            V leaves;for(int u=0;u<n;++u)if((mask>>u&1) && popcount(unsigned(mask&adj[u]))==1)leaves.push_back(u);
            for(int u:leaves)for(int v:leaves)if(u!=v)score[mask]=max(score[mask],d[u][v]+score[mask^(1<<u)]);
        }
        auto mileage=maximum_leaf_removal_mileage(p);ok(mileage.mileage==U(score[all]));int mask=all,sum=0;
        for(auto [v,u]:mileage.moves){assert(u!=v && (mask>>u&1) && (mask>>v&1));assert(popcount(unsigned(mask&adj[u]))==1 && popcount(unsigned(mask&adj[v]))==1);sum+=d[u][v];mask^=1<<v;}
        assert(popcount(unsigned(mask))==1 && sum==score[all]);
        if(n>1){int a=rd(n),b=(a+1+rd(n-1))%n,rounds=0;vector<V>prev(n,V(n,1));
            for(int k=1;k<=n;++k){vector<V> cur(n,V(n));
                for(int i=0;i<n;++i){for(int j=0;j<n;++j)if(i!=j)for(int x=0;x<n;++x)if((adj[i]>>x&1)&&x!=j){
                bool valid=true;if(k>1)for(int y=0;y<n;++y)if(adj[j]>>y&1)if(y==x || !prev[x][y])valid=false;
                cur[i][j]|=valid;
            }}
                prev=cur;if(cur[a][b])rounds=k;
            }
            ok(alternating_tree_tag_survival(p,a,b)==rounds);
        }
        if(n<=4 && test<240){V masks;for(int z=1;z<=all;++z)if((z>>r&1) && flood(1<<r,z,adj)==z)masks.push_back(z);
            map<V,int> distance;vector<V> queue(1,V(n));distance[queue[0]]=0;
            for(size_t it=0;it<queue.size() && !distance.contains(zero);++it){V current=queue[it];int dist=distance[current];for(int z:masks)for(int delta:{-1,1}){
                auto next=current;for(int i=0;i<n;++i)if(z>>i&1)next[i]+=delta;
                if(!distance.contains(next)){distance[next]=dist+1;queue.push_back(next);}
            }}
            auto z=root_connected_unit_clearing(p,zero);ok(z.moves()==U(distance[zero]));
        }
        int period=1+rd(6);vector<uint32_t> phase(n);for(auto&v:phase)v=rd(period);
        V order(n),req(n);iota(order.begin(),order.end(),0);shuffle(order.begin(),order.end(),rng);vector<P> prereq;
        for(int j=1;j<n;++j)for(int i=0;i<j;++i)if(rd(4)==0){int a=order[i],b=order[j];req[b]|=1<<a;prereq.emplace_back(a,b);}
        int best=1000;
        for(int start=0;start<period;++start){int done=0,first=-1;
            for(int t=start;done!=all;++t){int old=-1;while(old!=done){old=done;for(int v=0;v<n;++v)if(phase[v]==uint32_t(t%period) && !(req[v]&~done))done|=1<<v;}
                if(first<0 && done)first=t;
                if(done==all)best=min(best,t-first);}
        }
        auto schedule=cyclic_timetable_task_span(period,phase,prereq);ok(schedule.span==U(best));
        auto [mi,ma]=minmax_element(schedule.time.begin(),schedule.time.end());assert(*ma-*mi==schedule.span);
        for(int i=0;i<n;++i)assert(schedule.time[i]%period==phase[i]);
        for(auto[a,b]:prereq)assert(schedule.time[a]<=schedule.time[b]);
    }
    cout<<checks<<" independent comparisons passed\n";
}
