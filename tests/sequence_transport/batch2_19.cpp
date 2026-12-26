#include "daily/algorithm/IsolatedStationRoadUpdates.hpp"
#include "daily/algorithm/MinimumRingJumpRoadCost.hpp"
#include "daily/algorithm/ShortestParityVisitProfile.hpp"
#include "daily/algorithm/EvenBoundaryStationMarkings.hpp"
#include "daily/algorithm/OneRoadCubicCycleAdditions.hpp"
#include "daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp"
#include "daily/algorithm/SharedTwoOriginRoadSubgraph.hpp"
#include "daily/algorithm/NoWaitBrewingLineStarts.hpp"
#include "daily/algorithm/FewestFullBinaryTreePrunings.hpp"
#include "daily/algorithm/EnduranceLimitedRelayHorses.hpp"
#include <bit>
#include <cassert>
#include <cmath>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){mt19937 rng(101851);auto rd=[&](int k){return int(rng()%k);};int checks=0;auto ok=[&](bool z){++checks;assert(z);};
    for(int test=0;test<430;++test){int n=1+rd(6),all=(1<<n)-1,r=rd(n);V adj(n),p(n,-1),q{r},prv(n);vector<uint32_t> prizes(n);vector<P> tree;
        for(int i=1;i<n;++i){int u=rd(i);tree.emplace_back(u,i);adj[i]|=1<<u;adj[u]|=1<<i;}
        for(size_t j=0;j<q.size();++j){int v=q[j];for(int i=0;i<n;++i)if((adj[v]>>i&1) && p[v]!=i){p[i]=v;q.push_back(i);}}
        V temp(n);IsolatedStationRoadUpdates maintained(n);for(int it=0;it<40;++it){int v=rd(n),c=0;
            if(n==1 || rd(3)==0){for(int u=0;u<n;++u)temp[u]&=~(1<<v);temp[v]=0;c=maintained.isolate(v);}else{
                int u=(v+1+rd(n-1))%n;temp[u]|=1<<v;temp[v]|=1<<u;c=maintained.add(u,v);}
            ok(c==count(temp.begin(),temp.end(),0) && c==maintained.isolated());}
        vector<pair<uint32_t,uint32_t>>opt;int m=rd(7);vector<V> cost(n,V(n,1000));
        for(int i=0;i<m;++i){int step=rd(n+3),w=rd(9);opt.emplace_back(step,w);for(int j=0;j<n;++j){int v=(j+step)%n;cost[j][v]=cost[v][j]=min(cost[j][v],w);}}
        int used=1,prim=0;while(used!=all){int best=1000,u=-1;for(int i=0;i<n;++i)if(used>>i&1)for(int j=0;j<n;++j)if(!(used>>j&1) && cost[i][j]<best){best=cost[i][j];u=j;}
            if(u<0)break;
            prim+=best;used|=1<<u;}
        auto wiring=minimum_ring_jump_road_cost(n,opt);ok(used==all?(wiring && wiring->cost==U(prim)):!wiring);if(wiring){U price=0,edges=0;
            for(size_t i=0;i<opt.size();++i){price+=U(opt[i].second)*wiring->counts[i];edges+=wiring->counts[i];}assert(price==wiring->cost && edges==U(n-1));}
        V roads(n);vector<P> e;for(int a=0;a<n;++a)for(int b=0;b<a;++b)if(rd(3)==0){e.emplace_back(a,b);roads[a]|=1<<b;roads[b]|=1<<a;}
        V observed(1<<n);for(int mask=0;mask<=all;++mask){int boundary=0;for(auto[a,b]:e)boundary+=((mask>>a&1)!=(mask>>b&1));if(!(boundary%2))++observed[popcount(unsigned(mask))];}
        for(int k=0;k<=n;++k)ok(even_boundary_station_markings(n,e,k)==unsigned(observed[k]));
        if(n<=5){vector<V> steps(n,V(all+1,1000));for(int v=0;v<n;++v)steps[v][1<<v]=1;bool change=true;
            while(change){change=false;for(int v=0;v<n;++v)for(int mask=0;mask<=all;++mask)for(int u=0;u<n;++u)if(roads[v]>>u&1){
                    int candidate=1+steps[u][mask^(1<<v)];if(candidate<steps[v][mask]){steps[v][mask]=candidate;change=true;}}}
            auto z=shortest_parity_visit_profile(n,e);for(int mask=0;mask<=all;++mask){int best=mask==0?0:1000;for(int i=0;i<n;++i)best=min(best,steps[i][mask]);ok(z[mask]==(best==1000?-1:best));}}
        U cycles=0;for(int a=0;a<n;++a){V prev(n,-2),scan{a};prev[a]=-1;for(size_t j=0;j<scan.size();++j)for(int i=0;i<n;++i)if((adj[scan[j]]>>i&1) && prev[i]==-2){prev[i]=scan[j];scan.push_back(i);}
            for(int b=0;b<a;++b)if(!(adj[a]>>b&1)){bool good=true;for(int v=b;v!=-1;v=prev[v])if(popcount(unsigned(adj[v]))+(v==a || v==b)!=3)good=false;cycles+=good;}}
        ok(one_road_cubic_cycle_additions(p)==cycles);
        if(n>1){for(int i=0;i<n;++i)if(i!=r)prizes[i]=rd(8);
            map<P,int> memo;auto solve=[&](auto&& self,int v,int erased)->int{P state{v,erased};if(memo.contains(state))return memo[state];
                int worst=1000;
                for(int c=0;c<n;++c)if(c!=r){int mask=erased|(1<<c),best=0;
                    for(int u=0;u<n;++u)if(p[u]==v){int stop=(mask>>u&1)?0:int(prizes[u]);best=max(best,stop);bool leaf=none_of(p.begin(),p.end(),[&](int x){return x==u;});if(!leaf)best=max(best,self(self,u,mask));}
                    worst=min(worst,best);}
                return memo[state]=worst;};
            ok(adversarial_prize_erasure_tree_descent(p,prizes)==unsigned(solve(solve,r,0)));}
        auto binary=[&](int mask,int root){V prev(n,-2),scan{root};prev[root]=-1;
            for(size_t i=0;i<scan.size();++i){int v=scan[i],cnt=0;for(int u=0;u<n;++u)if((mask>>u&1) && (adj[v]>>u&1) && u!=prev[v]){
                    prev[u]=v;scan.push_back(u);++cnt;}
                if(cnt!=0 && cnt!=2)return false;
            }
            return int(scan.size())==popcount(unsigned(mask));};
        int kept=0;for(int mask=1;mask<=all;++mask)for(int v=0;v<n;++v)if((mask>>v&1) && binary(mask,v))kept=max(kept,popcount(unsigned(mask)));
        auto plan=fewest_full_binary_tree_prunings(p);int kept_mask=0;for(int v:plan.kept){assert(!(kept_mask>>v&1));kept_mask|=1<<v;}
        ok(plan.removed==n-kept && int(plan.kept.size())==kept && (kept_mask>>plan.root&1) && binary(kept_mask,plan.root));
        vector<PurchasedRouteArc> edges;int ne=rd(10);for(int j=0;j<ne;++j)edges.push_back({rd(n),rd(n),unsigned(rd(8))});
        int s=rd(n),t=rd(n),sink=rd(n),best=1000;for(int mask=0;mask<(1<<ne);++mask){int seen=1<<sink,old=-1,price=0;for(int i=0;i<ne;++i)if(mask>>i&1)price+=int(edges[i].cost);
            while(old!=seen){old=seen;for(int i=0;i<ne;++i)if((mask>>i&1) && (seen>>edges[i].to&1))seen|=1<<edges[i].from;}
            if((seen>>s&1) && (seen>>t&1))best=min(best,price);}
        auto routes=shared_two_origin_road_subgraph(n,edges,s,t,sink);ok(best==1000?!routes:(routes && routes->first==U(best)));
        vector<uint32_t> skill(n),weights(rd(6));for(auto&x:skill)x=rd(5);for(auto&x:weights)x=rd(5);
        V free(n);vector<U> starts;for(auto w:weights){int start=0;
            for(;;++start){int at=start;bool good=true;for(int i=0;i<n;++i){if(at<free[i])good=false;at+=int(w*skill[i]);}if(good)break;}
            starts.push_back(start);int at=start;for(int i=0;i<n;++i){at+=int(w*skill[i]);free[i]=at;}}
        auto brew=no_wait_brewing_line_starts(skill,weights);ok(brew.finish==U(free.back()) && brew.starts==starts);
        vector<RelayHorse>horses(n);vector<HorseRoad>horse_roads;for(auto& h:horses)h={unsigned(rd(10)),unsigned(1+rd(4))};
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(i!=j && rd(3)==0)horse_roads.push_back({i,j,unsigned(1+rd(5))});
        EnduranceLimitedRelayHorses express(horses,horse_roads);
        for(int src=0;src<n;++src){const int inf=100000,total=n*n*10;auto id=[&](int v,int h,int rem){return 10*(v*n+h)+rem;};
            V dis(total,inf);using Step=P;priority_queue<Step,vector<Step>,greater<Step>> pq;int first=id(src,src,int(horses[src].endurance));dis[first]=0;pq.emplace(0,first);
            while(!pq.empty()){auto [at,j]=pq.top();pq.pop();if(at!=dis[j])continue;int v=j/10/n,h=j/10%n,remaining=j%10;
                auto relax=[&](int x,int z){if(z<dis[x]){dis[x]=z;pq.emplace(z,x);}};relax(id(v,v,int(horses[v].endurance)),at);
                for(auto [a,b,w]:horse_roads)if(a==v && int(w)<=remaining)relax(id(b,h,remaining-w),at+int(w)*(12/int(horses[h].speed)));}
            for(int v=0;v<n;++v){int want=*min_element(dis.begin()+v*n*10,dis.begin()+(v+1)*n*10);auto got=express.time(src,v);ok(want==inf?!got:(got && abs(*got-want/12.0L)<1e-12L));}}
    }
    cout<<checks<<" independent comparisons passed\n";
}
