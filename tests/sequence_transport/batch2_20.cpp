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
#include <bit>
#include <cassert>
#include <iostream>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){
    int checks=0;auto ck=[&](bool x){assert(x);++checks;};mt19937 rng(526732);auto R=[&](int n){return int(rng()%n);};
    using Mat=vector<V>;const int inf=1000000;
    for(int t=0;t<350;++t){
        int n=1+R(8);V p(n,-1);vector<V>g(n);vector<int32_t> val(n);
        for(int i=0;i<n;++i){val[i]=R(101)-50;if(i){p[i]=R(i);g[p[i]].push_back(i);}}
        auto med=[&](auto&& self,int v,V path)->int{path.push_back(val[v]);if(g[v].empty()){sort(path.begin(),path.end());int l=int(path.size()),sum=path[(l-1)/2]+path[l/2];return sum/2-(sum<0 && sum%2);}
            V next;for(int u:g[v])next.push_back(self(self,u,path));return path.size()%2?*max_element(next.begin(),next.end()):*min_element(next.begin(),next.end());};
        ck(alternating_tree_path_median_game(p,val)==med(med,0,{}));
        uint32_t mod=1+R(19);auto profile=induced_tree_region_count_profile(p,mod);vector<uint32_t> oracle(n+1);
        for(int mask=0;mask<(1<<n);++mask){int parts=0;int left=mask;while(left){int seed=countr_zero(unsigned(left));V q{seed};left^=1<<seed;++parts;
                for(size_t i=0;i<q.size();++i){int v=q[i];for(int u=0;u<n;++u)if((left>>u&1) && (p[v]==u || p[u]==v)){left^=1<<u;q.push_back(u);}}}
            oracle[parts]=(oracle[parts]+1)%mod;}
        ck(profile==oracle);
    }
    for(int t=0;t<260;++t){int n=1+R(5),m=R(8);vector<DistancePreservingRoad>e;for(int i=0;i<m;++i)e.push_back({R(n),R(n),uint32_t(1+R(5))});
        auto dist=[&](int mask){Mat res(n,V(n,inf));for(int s=0;s<n;++s){res[s][s]=0;for(int j=0;j<n;++j)for(int i=0;i<m;++i)if(mask>>i&1){
                    auto[a,b,w]=e[i];res[s][b]=min(res[s][b],res[s][a]+int(w));res[s][a]=min(res[s][a],res[s][b]+int(w));}}return res;};
        int all=(1<<m)-1;auto target=dist(all);int best=m;for(int mask=0;mask<=all;++mask)if(popcount(unsigned(mask))<best && dist(mask)==target)best=popcount(unsigned(mask));
        auto removed=all_pairs_preserving_road_removals(n,e);int retained=all;for(int i:removed){ck(i>=0 && i<m && (retained>>i&1));retained^=1<<i;}
        ck(popcount(unsigned(retained))==best && dist(retained)==target);
    }
    for(int q=0;q<300;++q){int n=1+R(9);V p(n,-1);vector<int64_t> load(n);int k=1+R(8);for(int i=0;i<n;++i){if(i)p[i]=R(i);load[i]=R(17)-8;}
        auto valid=[&](int mask){V component(n,-1);vector<int64_t> sums(n);for(int i=0;i<n;++i){if(!i || (mask>>(i-1)&1))component[i]=i;else component[i]=component[p[i]];sums[component[i]]+=load[i];}
            return all_of(sums.begin(),sums.end(),[&](int64_t x){return x%k==0;});};
        int best=-1;for(int mask=0;mask<(1<<(n-1));++mask)if(valid(mask))best=max(best,popcount(unsigned(mask)));
        auto cuts=divisible_load_tree_regions(p,load,k);ck(bool(cuts)==(best>=0));if(cuts){int mask=0;for(int v:*cuts){ck(v>0 && v<n);mask|=1<<(v-1);}ck(valid(mask) && int(cuts->size())==best && popcount(unsigned(mask))==best);}}
    for(int t=0;t<400;++t){int n=1+R(7),m=R(14);Mat h(n,V(n,inf));vector<P> roads,beacons;
        for(int v=0;v<n;++v){h[v][v]=0;if(R(2))beacons.emplace_back(v,R(8));}
        while(m--){int a=R(n),b=R(n);roads.emplace_back(a,b);h[a][b]=h[b][a]=min(h[a][b],1);}
        for(int k=0;k<n;++k)for(int a=0;a<n;++a)for(int b=0;b<n;++b)h[a][b]=min(h[a][b],h[a][k]+h[k][b]);
        auto remaining=station_beacon_remaining_reach(n,roads,beacons);
        for(int v=0;v<n;++v){int cap=-1;for(auto[s,r]:beacons)cap=max(cap,r-h[s][v]);ck(remaining[v]==cap);}
        vector<int64_t> height(n);for(auto& x:height)x=R(7)-3;int start=R(n),goal=R(n),score=0;
        auto walk=[&](auto&& self,int v,int used,int value)->void{if(v==goal){score=max(score,value);return;}for(int u=0;u<n;++u)if(!(used>>u&1) && h[v][u]==1 && height[u]>=height[v])
                self(self,u,used|(1<<u),value+(height[u]>height[v]));};walk(walk,start,1<<start,1);ck(monotone_level_road_score(height,roads,start,goal)==score);
    }
    for(int n=1;n<=70;++n)for(int s=1;s<=n;++s){V q{s},d(n+1,-1);d[s]=0;for(size_t i=0;i<q.size();++i){int v=q[i];for(int x:{v/2,v*2,v*2+1})if(x>0 && x<=n && d[x]<0){d[x]=d[v]+1;q.push_back(x);}}
        for(int k=0;k<=14;++k)ck(implicit_heap_tree_distance_shell(n,s,k)==U(count(d.begin()+1,d.end(),k)));}
    U mx=~U(0);ck(implicit_heap_tree_distance_shell(mx,1,63)==(U(1)<<63));ck(implicit_heap_tree_distance_shell(mx,mx,126)==(U(1)<<62));ck(implicit_heap_tree_distance_shell(mx,mx,mx)==0);
    for(int t=0;t<350;++t){int n=1+R(8),cnt=R(10);vector<CliqueRoadOffer> offers;Mat d(n,V(n,inf));while(cnt--){V members;int sz=R(n+2),w=R(10);while(sz--)members.push_back(R(n));
            offers.push_back({members,uint32_t(w)});for(int a:members)for(int b:members)d[a][b]=min(d[a][b],w);}
        int total=0;V in(n),best(n,inf);best[0]=0;for(int i=0;i<n;++i){int v=-1;for(int j=0;j<n;++j)if(!in[j] && (v<0 || best[j]<best[v]))v=j;
            if(best[v]==inf){total=inf;break;}in[v]=1;total+=best[v];for(int u=0;u<n;++u)best[u]=min(best[u],d[v][u]);}
        auto r=priced_clique_road_group_purchases(n,offers);ck(bool(r)==(total!=inf));if(r){ck(r->cost==U(total) && r->edges.size()==size_t(n-1));vector<V>tree(n);U sum=0;
            for(auto[a,b,i]:r->edges){ck(i>=0 && i<int(offers.size()));auto& mem=offers[i].members;ck(count(mem.begin(),mem.end(),a) && count(mem.begin(),mem.end(),b));
                tree[a].push_back(b);tree[b].push_back(a);sum+=offers[i].price;}
            V q{0},seen(n);seen[0]=1;for(size_t i=0;i<q.size();++i)for(int u:tree[q[i]])if(!seen[u]){seen[u]=1;q.push_back(u);}
            ck(sum==r->cost && q.size()==size_t(n));}
    }
    for(int t=0;t<400;++t){int n=1+R(7),m=R(12);vector<SignedProfitRoad> roads;while(m--)roads.push_back({R(n),R(n),R(13)-6});SignedRoadProfitTrips index(n,roads);
        for(int s=0;s<n;++s){V best(n,-inf);best[s]=0;auto improve=[&](const V& a){V b=a;for(auto[x,y,c]:roads){
                    if(a[x]!=-inf)b[y]=max(b[y],a[x]+c);
                    if(a[y]!=-inf)b[x]=max(b[x],a[y]-c);}return b;};
            for(int i=1;i<n;++i)best=improve(best);
            bool cycle=best!=improve(best);for(int u=0;u<n;++u){auto r=index.query(s,u);
                ck(r.state==(best[u]==-inf?SignedTripState::unreachable:cycle?SignedTripState::unbounded:SignedTripState::finite));if(r.state==SignedTripState::finite)ck(r.profit==best[u]);}}
    }
    for(int t=0;t<450;++t){int n=R(9),k=R(n+1),barn=4+n*3,time=R(6);vector<U>x(n),speed(n);V ok(n);for(int i=0;i<n;++i){x[i]=3*i+R(3);speed[i]=R(12);ok[i]=x[i]+speed[i]*time>=U(barn);}
        int best=inf;for(int mask=0;mask<(1<<n);++mask)if(popcount(unsigned(mask))==k){int cost=0;for(int i=0;i<n;++i)if(mask>>i&1){if(!ok[i]){cost=inf;break;}
                        for(int j=i+1;j<n;++j)cost+=!ok[j];}
            best=min(best,cost);}
        auto r=deadline_chick_overtake_assists(x,speed,barn,time,k);ck(bool(r)==(best!=inf));if(r){int cost=0;ck(r->selected.size()==size_t(k));V seen(n);
            for(int i:r->selected){ck(!seen[i] && ok[i]);seen[i]=1;for(int j=i+1;j<n;++j)cost+=!ok[j];}ck(cost==best && r->assists==U(best));}}
    ck(deadline_chick_overtake_assists({0},{mx},mx,mx,1)->assists==0);
    std::cout<<checks<<" comparisons\n";
}
