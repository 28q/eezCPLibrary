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
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){mt19937 rng(27130);auto rr=[&](int n){return int(rng()%n);};int checks=0;auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;
    auto floyd=[](vector<V>&d){int n=int(d.size());for(int z=0;z<n;++z)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][z]+d[z][j]);};
    for(int rep=0;rep<320;++rep){int n=2+rr(6),m=rr(9);vector<P>e;vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;
        for(int i=0;i<m;++i){int a=rr(n),b=rr(n);e.emplace_back(a,b);d[a][b]=min(d[a][b],1);}floyd(d);
        int world=-1;for(int a=0;a<n;++a)for(int b=0;b<n;++b)if(a!=b&&d[a][b]!=inf)for(int c=0;c<n;++c)if(c!=a&&c!=b&&d[b][c]!=inf)for(int v=0;v<n;++v)if(v!=a&&v!=b&&v!=c&&d[c][v]!=inf)world=max(world,d[a][b]+d[b][c]+d[c][v]);
        auto tour=four_city_world_tour(n,e);ok((!tour&&world<0)||(tour&&tour->length==world));if(tour){auto[a,b,c,v]=tour->cities;
            ok(set<int>{a,b,c,v}.size()==4&&d[a][b]+d[b][c]+d[c][v]==world);}
        CappedCityJourney p{rr(n),rr(n),rr(n)},q{rr(n),rr(n),rr(n)};int removed=-1;
        for(int mask=0;mask<1<<m;++mask){vector<V>v(n,V(n,inf));for(int i=0;i<n;++i)v[i][i]=0;
            for(int i=0;i<m;++i)if(mask>>i&1){auto[a,b]=e[i];v[a][b]=v[b][a]=min(v[a][b],1);}
            floyd(v);
            if(v[p.from][p.to]<=p.limit&&v[q.from][q.to]<=q.limit)removed=max(removed,m-popcount(unsigned(mask)));}
        ok(two_capped_route_road_retention(n,e,p,q).value_or(-1)==removed);
        vector<RechargeRoad>re;vector<V>dist(n,V(n,inf));for(int i=0;i<n;++i)dist[i][i]=0;for(auto[a,b]:e){int w=rr(8);re.push_back({a,b,unsigned(w)});dist[a][b]=dist[b][a]=min(dist[a][b],w);}floyd(dist);
        V st;for(int i=0;i<n;++i)if(rr(2))st.push_back(i);shuffle(st.begin(),st.end(),rng);int S=int(st.size());vector<V>bot(S,V(S));vector<P>jobs;
        for(int a=0;a<S;++a)for(int b=0;b<S;++b){bot[a][b]=dist[st[a]][st[b]];jobs.emplace_back(st[a],st[b]);}
        for(int z=0;z<S;++z)for(int a=0;a<S;++a)for(int b=0;b<S;++b)bot[a][b]=min(bot[a][b],max(bot[a][z],bot[z][b]));
        auto capacity=recharging_station_capacity(n,re,st,jobs);for(int a=0;a<S;++a)for(int b=0;b<S;++b){auto got=capacity[a*S+b];ok((!got&&bot[a][b]==inf)||(got&&*got==U(bot[a][b])));}
        V parent(n,-1),marked;vector<P>tr;vector<V>tree(n);for(int i=0;i<n;++i){if(rr(2))marked.push_back(i);if(i){int z=rr(i);parent[i]=z;tr.emplace_back(i,z);tree[i].push_back(z);tree[z].push_back(i);}}
        SeparateMarkedTreeStations sep(n,tr);auto plan=sep.close(marked);int protected_mask=0;for(int x:marked)protected_mask|=1<<x;
        auto separated=[&](int mask){if(mask&protected_mask)return false;V vis(n);
            for(int i=0;i<n;++i)if(!vis[i]&&!(mask>>i&1)){V bfs{i};int hits=0;vis[i]=1;for(size_t j=0;j<bfs.size();++j){int u=bfs[j];hits+=protected_mask>>u&1;
                        for(int v:tree[u])if(!vis[v]&&!(mask>>v&1)){vis[v]=1;bfs.push_back(v);}}if(hits>1)return false;}
            return true;};
        int cheap=inf;for(int mask=0;mask<1<<n;++mask)if(separated(mask))cheap=min(cheap,popcount(unsigned(mask)));
        ok((!plan&&cheap==inf)||(plan&&int(plan->size())==cheap));if(plan){int mask=0;for(int v:*plan)mask|=1<<v;ok(separated(mask));}
        vector<uint32_t>factor(rr(6));for(auto&c:factor)c=2+rr(4);V weights(n,1),uses(n);int leastFree=n;U high=0;
        auto scored=[&](auto&&self,int i)->void{if(i!=int(factor.size())){for(int j=1;j<n;++j){weights[j]*=int(factor[i]);++uses[j];self(self,i+1);--uses[j];weights[j]/=int(factor[i]);}return;}
            int free=0;for(int j=1;j<n;++j)free+=uses[j]==0;
            vector<V>lens(n,V(n,inf));for(int j=0;j<n;++j){lens[j][j]=0;if(j)lens[j][parent[j]]=lens[parent[j]][j]=weights[j];}floyd(lens);U sum=0;
            for(int u=0;u<n;++u)for(int v=0;v<u;++v)sum+=lens[u][v];
            if(free<leastFree){leastFree=free;high=sum;}else if(free==leastFree)high=max(high,sum);};
        scored(scored,0);unsigned mod=1+rr(35);ok(grouped_tree_road_multipliers(parent,factor,mod)==high%mod);
        V bad(n),pathmask(n);int required=0;for(int i=1;i<n;++i){bad[i]=rr(2);if(bad[i])required|=1<<i;pathmask[i]=pathmask[parent[i]]|(1<<i);}
        auto covered=[&](int mask){int got=0;for(int i=0;i<n;++i)if(mask>>i&1)got|=pathmask[i];return (got&required)==required;};
        int needed=n;for(int mask=0;mask<1<<n;++mask)if(covered(mask))needed=min(needed,popcount(unsigned(mask)));
        auto r=cover_marked_tree_roads(parent,bad);int chosen=0;for(int a:r)chosen|=1<<a;ok(covered(chosen)&&int(r.size())==needed);
        V leaves;for(int i=1;i<n;++i)if(tree[i].size()==1)leaves.push_back(i);shuffle(leaves.begin(),leaves.end(),rng);V sequence{0};int current=0;
        V itinerary=leaves;itinerary.push_back(0);for(int target:itinerary){V prev(n,-2),bfs{current};prev[current]=-1;for(size_t j=0;j<bfs.size();++j)for(int v:tree[bfs[j]])if(prev[v]==-2){prev[v]=bfs[j];bfs.push_back(v);}
            V chunk;for(int u=target;u!=current;u=prev[u])chunk.push_back(u);sequence.insert(sequence.end(),chunk.rbegin(),chunk.rend());current=target;}
        auto walk=prescribed_leaf_inspection_tour(parent,leaves);ok((!walk&&int(sequence.size())!=2*n-1)||(walk&&*walk==sequence&&int(walk->size())==2*n-1));
        vector<uint32_t>charges(n);for(auto&v:charges)v=rr(18);vector<CityRoadOffer>offer;vector<V>cost(n,V(n));for(int i=0;i<n;++i)for(int j=0;j<n;++j)cost[i][j]=charges[i]+charges[j];
        for(auto[a,b]:e){int z=rr(22);offer.push_back({a,b,unsigned(z)});cost[a][b]=cost[b][a]=min(z,cost[a][b]);}
        V best(n,inf),in(n);best[0]=0;int expense=0;for(int i=0;i<n;++i){int v=-1;for(int u=0;u<n;++u)if(!in[u]&&(v<0||best[v]>best[u]))v=u;
            expense+=best[v];in[v]=1;for(int w=0;w<n;++w)best[w]=min(best[w],cost[v][w]);}
        auto build=vertex_charge_road_network(charges,offer);ok(build.cost==U(expense)&&int(build.edges.size())==n-1);int verify=0;UnionFind uf(n);
        for(auto[a,b,id]:build.edges){ok(uf.merge(a,b));if(id<0)verify+=charges[a]+charges[b];else{ok(offer[id].a==a&&offer[id].b==b);verify+=offer[id].price;}}
        ok(verify==expense);
        vector<ColoredToggleRoad>color;for(auto[a,b]:e)if(a!=b)color.push_back({a,b,rr(2)});
        auto uniform=[&](int mask,int t){for(auto[a,b,c]:color)if((c^(mask>>a&1)^(mask>>b&1))!=t)return false;return true;};
        int flips=inf;for(int mask=0;mask<1<<n;++mask)if(uniform(mask,0)||uniform(mask,1))flips=min(flips,popcount(unsigned(mask)));
        auto ct=incident_road_color_toggles(n,color);ok((!ct&&flips==inf)||(ct&&int(ct->vertices.size())==flips));if(ct){int mask=0;for(int v:ct->vertices)mask|=1<<v;ok(uniform(mask,ct->color));}
    }
    for(int rep=0;rep<100;++rep){int n=1+rr(8);vector<P>e;for(int i=1;i<n;++i)if(rr(2))e.emplace_back(i,rr(i));OptimalForestDiameterMerges f(n,e);
        auto mat=[&](vector<P>ed){vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;for(auto[a,b]:ed)d[a][b]=d[b][a]=1;floyd(d);return d;};
        auto dia=[&](auto&d,int a){int largest=0;for(int x=0;x<n;++x)if(d[a][x]<inf)for(int y=0;y<n;++y)if(d[a][y]<inf)largest=max(largest,d[x][y]);return largest;};
        for(int j=0;j<8;++j){int a=rr(n),b=rr(n);auto d=mat(e);int ans=dia(d,a);ok(f.diameter(a)==ans);if(d[a][b]==inf){ans=inf;P picked;
                for(int u=0;u<n;++u)if(d[a][u]<inf)for(int v=0;v<n;++v)if(d[b][v]<inf){auto trial=e;trial.emplace_back(u,v);auto next=mat(trial);int val=dia(next,a);if(val<ans){ans=val;picked={u,v};}}
                e.push_back(picked);}ok(f.merge_regions(a,b)==ans);}}
    cout<<checks<<" independent comparisons passed\n";
}
