#include "daily/algorithm/ComplementaryRoadRailPair.hpp"
#include "daily/algorithm/ForbiddenThreeStopRoute.hpp"
#include "daily/algorithm/RedundantCapitalExpressTrains.hpp"
#include "daily/algorithm/MandatoryShortestRoadDiscounts.hpp"
#include "daily/algorithm/BlockedStationDepartureTimes.hpp"
#include "daily/algorithm/ExtremeRoadWeightAdjustments.hpp"
#include "daily/algorithm/MonotoneBinaryTreeRoutes.hpp"
#include "daily/algorithm/NavigationRecalculationRange.hpp"
#include "daily/algorithm/PairedEdgeSquareFares.hpp"
#include "daily/algorithm/AdversarialSpecialCityShortcut.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){mt19937 rng(27110);auto rr=[&](int n){return int(rng()%n);};int checks=0;auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;
    auto floyd=[](vector<V>&d){int n=int(d.size());for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);};
    for(int rep=0;rep<460;++rep){int n=2+rr(6),src=rr(n),dst=rr(n);vector<P>roads;vector<V>rail(n,V(n)),g(n);for(int i=1;i<n;++i)for(int j=0;j<i;++j)if(rr(2)){
            roads.emplace_back(i,j);rail[i][j]=rail[j][i]=1;g[i].push_back(j);g[j].push_back(i);}
        vector<V>d(n,V(n,-1));d[src][src]=0;queue<P>q;q.emplace(src,src);while(!q.empty()){auto[a,b]=q.front();q.pop();
            for(int u=0;u<n;++u)if(a==dst?u==dst:rail[a][u])for(int v=0;v<n;++v)if((b==dst?v==dst:v!=b&&!rail[b][v])&&(u!=v||u==dst)&&d[u][v]<0){
                d[u][v]=d[a][b]+1;q.emplace(u,v);}}
        auto pairroute=complementary_road_rail_pair(n,roads,src,dst);ok((!pairroute&&d[dst][dst]<0)||(pairroute&&pairroute->hours==d[dst][dst]));
        if(pairroute){for(int layer=0;layer<2;++layer){const auto&route=layer?pairroute->road:pairroute->rail;
                ok(route.front()==src&&route.back()==dst);for(size_t i=1;i<route.size();++i)ok(rail[route[i-1]][route[i]]==int(!layer));}}
        vector<array<int,3>>ban;for(int j=0;j<12;++j)ban.push_back({rr(n),rr(n),rr(n)});set<array<int,3>>denied(ban.begin(),ban.end());
        vector<V>paths(n+1,V(n,-1));paths[n][src]=0;q.emplace(n,src);while(!q.empty()){auto[p,u]=q.front();q.pop();for(int v:g[u])if(!denied.count({p,u,v})&&paths[u][v]<0){
                paths[u][v]=paths[p][u]+1;q.emplace(u,v);}}
        int best=inf;for(int i=0;i<=n;++i)if(paths[i][dst]>=0)best=min(best,paths[i][dst]);
        auto r=forbidden_three_stop_route(n,roads,ban,src,dst);ok((best==inf&&!r)||(r&&int(r->size())==best+1));if(r){
            for(size_t i=1;i<r->size();++i)ok(rail[(*r)[i-1]][(*r)[i]]&&(i==1||!denied.count({(*r)[i-2],(*r)[i-1],(*r)[i]})));}
        vector<ExpressRoad>ex;for(auto[a,b]:roads)ex.push_back({a,b,1+unsigned(rr(6))});int nt=rr(7);vector<pair<int,uint32_t>>train;
        for(int i=0;i<nt;++i)train.emplace_back(rr(n),rr(7));
        auto train_dist=[&](int mask){vector<V>v(n,V(n,inf));for(int i=0;i<n;++i)v[i][i]=0;
            for(auto[a,b,w]:ex)v[a][b]=v[b][a]=min(v[a][b],int(w));
            for(int i=0;i<nt;++i)if(mask>>i&1){auto[x,w]=train[i];v[src][x]=min(v[src][x],int(w));}
            floyd(v);return v[src];};
        int full=(1<<nt)-1;auto all=train_dist(full);int mn=nt;for(int m=0;m<=full;++m)if(train_dist(m)==all)mn=min(mn,popcount(unsigned(m)));
        auto removed=redundant_capital_express_trains(n,ex,train,src);int keep=full;
        for(int id:removed){ok(id>=0&&id<nt&&(keep>>id&1));keep^=1<<id;}
        ok(train_dist(keep)==all&&int(removed.size())==nt-mn);
        vector<MandatoryRoad>mr;int m=rr(13);for(int i=0;i<m;++i)mr.push_back({rr(n),rr(n),1+unsigned(rr(6))});
        auto shortcost=[&](int skip,int change,int new_w){vector<V>v(n,V(n,inf));for(int i=0;i<n;++i)v[i][i]=0;
            for(int j=0;j<m;++j)if(j!=skip){auto[a,b,w]=mr[j];v[a][b]=min(v[a][b],j==change?new_w:int(w));}
            floyd(v);return v[src][dst];};
        auto cls=mandatory_shortest_road_discounts(n,mr,src,dst);int normal=shortcost(-1,-1,0);
        for(int i=0;i<m;++i){bool required=normal<shortcost(i,-1,0);ok(cls[i].required==required);optional<uint32_t>want;
            if(!required)for(int amount=1;amount<int(mr[i].weight);++amount)if(shortcost(-1,i,int(mr[i].weight)-amount)<shortcost(i,-1,0)){want=amount;break;}
            ok(cls[i].discount==want);}
        vector<vector<uint32_t>>blocked(n);for(int i=0;i<n;++i)for(int t=0;t<8;++t)if(rr(3)==0)blocked[i].push_back(t);
        vector<BlockedDepartureRoad>br;for(auto[a,b,w]:ex)br.push_back({a,b,w});int begin=rr(5),maxT=60;
        vector<V>can(maxT+1,V(n));can[begin][src]=1;int first=-1;
        for(int t=begin;t<maxT;++t){if(can[t][dst]){first=t;break;}for(int u=0;u<n;++u)if(can[t][u]){can[t+1][u]=1;
                if(find(blocked[u].begin(),blocked[u].end(),unsigned(t))!=blocked[u].end())continue;
                for(auto[a,b,w]:br)if((a==u||b==u)&&t+int(w)<=maxT)can[t+w][a==u?b:a]=1;}}
        auto bt=blocked_station_departure_times(blocked,br,src,dst,begin);ok((!bt&&first<0)||(bt&&*bt==U(first)));
        vector<ExtremeFareRoad>er;vector<SquaredPairRoad>sq;vector<vector<P>>wg(n);for(auto[a,b]:roads){int w=rr(5);wg[a].emplace_back(b,w);wg[b].emplace_back(a,w);er.push_back({a,b,unsigned(w)});sq.push_back({a,b,uint8_t(w)});}
        using T=tuple<int,int,int,int>;map<T,int> dist;priority_queue<T,vector<T>,greater<T>>heap;heap.emplace(0,src,5,-1);
        V extreme(n,inf);extreme[src]=0;while(!heap.empty()){auto[sum,v,low,high]=heap.top();heap.pop();T key={v,low,high,0};
            if(dist.count(key))continue;
            dist[key]=sum;if(high>=0)extreme[v]=min(extreme[v],sum-high+low);
            for(auto[w,c]:wg[v])if(!dist.count({w,min(low,c),max(high,c),0}))heap.emplace(sum+c,w,min(low,c),max(high,c));}
        auto fee=extreme_road_weight_adjustments(n,er,src);vector<V>cost(n,V(n,inf));for(int i=0;i<n;++i){cost[i][i]=0;for(auto[v,c]:wg[i])for(auto[w,z]:wg[v])cost[i][w]=min(cost[i][w],(c+z)*(c+z));}
        floyd(cost);auto ps=paired_edge_square_fares(n,sq,src);for(int i=0;i<n;++i){ok((!fee[i]&&extreme[i]==inf)||(fee[i]&&*fee[i]==U(extreme[i])));
            ok((!ps[i]&&cost[src][i]==inf)||(ps[i]&&*ps[i]==U(cost[src][i])));}
        V parent(n,-1),color(n);vector<vector<P>>tree(n);for(int i=1;i<n;++i){parent[i]=rr(i);color[i]=rr(2);tree[i].emplace_back(parent[i],color[i]);tree[parent[i]].emplace_back(i,color[i]);}
        int cnt=0;for(int i=0;i<n;++i){auto walk=[&](auto&&self,int p,int v,int last)->void{for(auto[w,c]:tree[v])if(w!=p&&c>=last){++cnt;self(self,v,w,c);}};walk(walk,-1,i,0);}
        ok(monotone_binary_tree_routes(parent,color)==U(cnt));
        vector<P>direct;vector<V>nav(n);V path(n);iota(path.begin(),path.end(),0);shuffle(path.begin(),path.end(),rng);path.resize(1+rr(n));
        set<P>arcs;for(size_t i=1;i<path.size();++i)arcs.emplace(path[i-1],path[i]);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(i!=j&&!rr(4))arcs.emplace(i,j);
        vector<V>dd(n,V(n,inf));for(int i=0;i<n;++i)dd[i][i]=0;for(auto[a,b]:arcs){direct.emplace_back(a,b);nav[a].push_back(b);dd[a][b]=1;}floyd(dd);
        auto simulate=[&](auto&&self,int at)->P{if(at+1==int(path.size()))return {0,0};int a=inf,b=-1;V proposed{path[at]};int end=path.back();
            auto enumerate=[&](auto&&rec,int v)->void{if(v==end){int j=at;for(size_t h=1;h<proposed.size();++h){++j;if(proposed[h]!=path[j]){
                                auto [lo,hi]=self(self,j);a=min(a,1+lo);b=max(b,1+hi);return;}}
                        a=min(a,0);b=max(b,0);return;}
                for(int w:nav[v])if(dd[v][end]==1+dd[w][end]){proposed.push_back(w);rec(rec,w);proposed.pop_back();}};
            enumerate(enumerate,path[at]);return {a,b};};ok(navigation_recalculation_range(n,direct,path)==simulate(simulate,0));
        vector<P>connected=roads;for(int i=1;i<n;++i)connected.emplace_back(i,parent[i]);V special(n);iota(special.begin(),special.end(),0);shuffle(special.begin(),special.end(),rng);special.resize(2+rr(n-1));
        auto roadval=[&](int u,int v){vector<V> mat(n,V(n,inf));for(int i=0;i<n;++i)mat[i][i]=0;
            for(auto[a,b]:connected)mat[a][b]=mat[b][a]=1;
            mat[u][v]=mat[v][u]=1;floyd(mat);return mat[src][dst];};
        int opt=-1;for(int u:special)for(int v:special)if(u!=v)opt=max(opt,roadval(u,v));
        auto sc=adversarial_special_city_shortcut(n,connected,special,src,dst);
        ok(sc.distance==opt&&sc.a!=sc.b&&roadval(sc.a,sc.b)==opt&&find(special.begin(),special.end(),sc.a)!=special.end()&&find(special.begin(),special.end(),sc.b)!=special.end());}
    cout<<checks<<" independent comparisons passed\n";
}
