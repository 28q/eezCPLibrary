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
#include <bit>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){
    mt19937 rng(28559311);auto rd=[&](int k){return int(rng()%k);};int checks=0;auto ok=[&](bool z){++checks;assert(z);};
    for(int test=0;test<960;++test){
        int n=1+rd(8),r=rd(n),all=(1<<n)-1;vector<P>edges;
        for(int i=1;i<n;++i)edges.emplace_back(i,rd(i));
        shuffle(edges.begin(),edges.end(),rng);V adj(n),p(n,-1),q{r};
        for(auto[a,b]:edges){adj[a]|=1<<b;adj[b]|=1<<a;}
        for(size_t i=0;i<q.size();++i){int u=q[i];for(int v=0;v<n;++v)if((adj[u]>>v&1) && p[u]!=v){p[v]=u;q.push_back(v);}}
        auto flood=[&](int seed,int allowed,const V& g){int state=seed&allowed,old=-1;while(state!=old){old=state;for(int v=0;v<n;++v)if(old>>v&1)state|=(g[v]&allowed);}return state;};
        vector<P>arcs;V g(n);for(auto[a,b]:edges){arcs.emplace_back(a,b);arcs.emplace_back(b,a);g[a]|=1<<b;g[b]|=1<<a;}
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(rd(5)==0){g[i]|=1<<j;arcs.emplace_back(i,j);}
        V d(n,n),got=single_retreat_capital_layers(n,arcs,r);d[r]=0;
        for(int times=0;times<n;++times)for(auto[a,b]:arcs)d[b]=min(d[b],d[a]+1);
        for(int a=0;a<n;++a){vector<vector<bool>> been(2,vector<bool>(n));vector<P> walk{{a,0}};been[0][a]=true;int best=n;
            for(size_t j=0;j<walk.size();++j){auto [u,used]=walk[j];best=min(best,d[u]);for(int v=0;v<n;++v)if(g[u]>>v&1){int use=used+(d[u]>=d[v]);if(use<2 && !been[use][v]){been[use][v]=true;walk.emplace_back(v,use);}}}
            ok(got[a]==best);
        }
        vector<P> requests;for(int i=rd(6);i-->0;)requests.emplace_back(rd(n),rd(n));
        U selections=0;int cut_best=n;
        for(int mask=0;mask<(1<<(n-1));++mask){V left(n),deg(n);
            for(int j=0;j<n-1;++j)if(!(mask>>j&1)){auto[a,b]=edges[j];left[a]|=1<<b;left[b]|=1<<a;++deg[a];++deg[b];}
            bool hits=true;for(auto[a,b]:requests)if(flood(1<<a,all,left)>>b&1)hits=false;
            selections+=hits;if(*max_element(deg.begin(),deg.end())<=2)cut_best=min(cut_best,popcount(unsigned(mask)));
        }
        ok(hit_every_requested_tree_route(p,requests)==selections);
        auto rewires=minimum_tree_to_line_rewires(p);ok(int(rewires.size())==cut_best);auto temp=adj;
        for(auto [u,v,a,b]:rewires){assert(temp[u]>>v&1);temp[u]^=1<<v;temp[v]^=1<<u;assert(a!=b && !(temp[a]>>b&1));
            temp[a]|=1<<b;temp[b]|=1<<a;assert(flood(1,all,temp)==all);}
        for(int bits:temp)assert(popcount(unsigned(bits))<=2);
        int painted=1<<r,rounds=0;
        while(painted!=all){++rounds;for(auto[a,b]:edges)if((painted>>a&1) || (painted>>b&1))painted|=(1<<a)|(1<<b);}
        ok(ordered_road_discovery_sweeps(n,edges,r)==rounds);
        vector<V> dist(n,V(n,n));
        for(int i=0;i<n;++i)dist[i][i]=0;
        for(auto[a,b]:edges)dist[a][b]=dist[b][a]=1;
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)dist[i][j]=min(dist[i][j],dist[i][k]+dist[k][j]);
        V eq(n+1);for(int mask=0;mask<=all;++mask){int len=-1;bool good=true;
            for(int i=0;i<n;++i)if(mask>>i&1)for(int j=0;j<i;++j)if(mask>>j&1){if(len!=-1 && len!=dist[i][j])good=false;len=dist[i][j];}
            if(good)++eq[popcount(unsigned(mask))];
        }
        uint32_t mod=1+rd(19);for(int k=0;k<=n;++k)ok(pairwise_equidistant_tree_meetings(p,k,mod)==uint32_t(eq[k])%mod);
        vector<pair<int32_t,int32_t>> bounds(n);for(auto&[a,b]:bounds){a=rd(5)-2;b=a+rd(3);}
        V levels(n);U diffbest=0;
        auto tryvals=[&](auto&& self,int i)->void{if(i==n){U score=0;for(auto[a,b]:edges)score+=abs(levels[a]-levels[b]);diffbest=max(diffbest,score);return;}
            for(int z=bounds[i].first;z<=bounds[i].second;++z){levels[i]=z;self(self,i+1);}};
        tryvals(tryvals,0);auto dp=interval_station_level_differences(p,bounds);ok(dp.score==diffbest);U score=0;
        for(int v=0;v<n;++v){assert(bounds[v].first<=dp.level[v]&&dp.level[v]<=bounds[v].second);if(p[v]>=0)score+=abs(dp.level[v]-dp.level[p[v]]);}assert(score==dp.score);
        vector<int32_t> weight(n);for(auto&x:weight)x=rd(9)-4;
        int max_profit=-100;vector<int> connected;
        for(int mask=1;mask<=all;++mask)if(flood(mask&-mask,mask,adj)==mask){
            int val=0;for(int j=0;j<n;++j)if(mask>>j&1)val+=weight[j];
            if(val>max_profit){max_profit=val;connected.clear();}if(val==max_profit)connected.push_back(mask);
        }
        V max_pack(1<<n,-100);max_pack[0]=0;
        for(int mask=0;mask<=all;++mask)for(int z:connected)if((mask&z)==0)max_pack[mask|z]=max(max_pack[mask|z],max_pack[mask]+1);
        auto prof=disjoint_peak_profit_territories(p,weight);ok(prof.average==max_profit && prof.count==*max_element(max_pack.begin(),max_pack.end()) && prof.total==prof.count*prof.average);
        V above(n);for(int v=0;v<n;++v)for(int u=v;u!=-1;u=p[u])above[v]|=1<<u;
        V matching(1<<n);for(int mask=1;mask<=all;++mask){int u=countr_zero(unsigned(mask));int rest=mask^(1<<u);matching[mask]=matching[rest];
            for(int v=u+1;v<n;++v)if((rest>>v&1) && !(above[v]>>u&1) && !(above[u]>>v&1))matching[mask]=max(matching[mask],1+matching[rest^(1<<v)]);}
        ok(incomparable_tree_crew_pairs(p)==matching[all]);
        vector<uint32_t> pop(n);V children(n),agents,load(n);for(int v=0;v<n;++v)if(p[v]>=0)++children[p[v]];
        int people=rd(8);while(people--){int v=rd(n);++pop[v];agents.push_back(v);}
        int loadbest=100;auto assign=[&](auto&& self,size_t i)->void{
            if(i==agents.size()){loadbest=min(loadbest,*max_element(load.begin(),load.end()));return;}
            for(int v=0;v<n;++v)if(!children[v] && (above[v]>>agents[i]&1)){++load[v];self(self,i+1);--load[v];}
        };assign(assign,0);ok(downstream_leaf_load_cap(p,pop)==U(loadbest));
        vector<uint32_t> len(n);V price(n);for(int v=0;v<n;++v)if(v!=r){len[v]=rd(6);price[v]=1+rd(2);}
        int cap=rd(20),best=1000;
        auto reduce=[&](auto&& self,int i,int cost)->void{
            if(cost>=best)return;
            if(i==n){int sum=0;for(int v=0;v<n;++v)if(!children[v])for(int u=v;p[u]>=0;u=p[u])sum+=int(len[u]);if(sum<=cap)best=cost;return;}
            auto old=len[i];for(;;){self(self,i+1,cost);if(len[i]==0)break;len[i]/=2;cost+=price[i];}len[i]=old;
        };
        reduce(reduce,0,0);ok(priced_tree_road_halvings(p,len,price,cap)==U(best));
    }
    V p(64,-1);for(int i=1;i<64;++i)p[i]=i-1;
    ok(hit_every_requested_tree_route(p,{})==(U(1)<<63));
    ok(hit_every_requested_tree_route(p,{{0,1},{0,1},{0,1}})==(U(1)<<62));
    cout<<checks<<" independent comparisons passed\n";
}
