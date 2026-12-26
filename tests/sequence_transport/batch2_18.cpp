#include "daily/algorithm/DiameterSafeStationClosures.hpp"
#include "daily/algorithm/BannedPositionReversalToken.hpp"
#include "daily/algorithm/RepeatableRoadBitAndFares.hpp"
#include "daily/algorithm/RestrictedCrewUnionRequests.hpp"
#include "daily/algorithm/UniformRoadClassPathEdits.hpp"
#include "daily/algorithm/SummitLevelGoodTreePaths.hpp"
#include "daily/algorithm/SubtreeCoinDecayHarvest.hpp"
#include "daily/algorithm/NoncrossingRoadShortcutStream.hpp"
#include "daily/algorithm/AsymmetricTreeActivationTimes.hpp"
#include "daily/algorithm/OneTimeCoinsDirectedTour.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){
    mt19937 rng(591351);auto rd=[&](int k){return int(rng()%k);};int checks=0;auto ok=[&](bool z){++checks;assert(z);};
    for(int test=0;test<440;++test){
        int n=1+rd(7),all=(1<<n)-1;V p(n,-1),color(n);vector<V> tree(n);vector<int32_t> h(n);vector<uint32_t> coins(n),delay(n);
        for(int v=1;v<n;++v){p[v]=rd(v);tree[v].push_back(p[v]);tree[p[v]].push_back(v);color[v]=1+rd(5);}
        for(int i=0;i<n;++i){h[i]=rd(5)-2;coins[i]=rd(37);delay[i]=rd(6);}
        UniformRoadClassPathEdits edits(p,color);U good=0;vector<U> spread(n);
        for(int s=0;s<n;++s){V prev(n,-2),q{s};prev[s]=-1;for(size_t i=0;i<q.size();++i)for(int v:tree[q[i]])if(prev[v]==-2){prev[v]=q[i];q.push_back(v);}
            for(int t=0;t<n;++t){V freq(27);int len=0,mx=h[s];U elapsed=0;for(int v=t;v!=s;v=prev[v]){
                    int a=p[v]==prev[v]?v:prev[v];++freq[color[a]];++len;mx=max(mx,int(h[v]));elapsed+=delay[v];}
                spread[s]=max(spread[s],elapsed);if(t>=s && h[s]==h[t] && mx==h[t])++good;
                auto x=edits.query(s,t);auto it=max_element(freq.begin(),freq.end());ok(x==P{len-*it,int(it-freq.begin())});}}
        ok(summit_level_good_tree_paths(p,h)==good);ok(asymmetric_tree_activation_times(p,delay)==spread);
        uint32_t fee=rd(16);auto revenue=[&](int mask){int64_t sum=0;for(int i=0;i<n;++i){int s=0;for(int a=p[i];a>=0;a=p[a])s+=mask>>a&1;
                sum+=(mask>>i&1)?int64_t((coins[i]>>s)/2):int64_t(coins[i]>>s)-fee;}return sum;};
        int64_t best=0;for(int mask=0;mask<=all;++mask)best=max(best,revenue(mask));auto harvest=subtree_coin_decay_harvest(p,coins,fee);int taken=0;
        for(int v:harvest.halve){assert(!(taken>>v&1));taken|=1<<v;}ok(harvest.points==best && revenue(taken)==best);
        vector<ClosureRoad> roads;vector<BitAndFareRoad>fares;vector<P>arcs;vector<V> graph(n);V out(n);
        for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(rd(4)==0){arcs.emplace_back(i,j);out[i]|=1<<j;}
            if(i!=j && rd(6)==0){uint32_t w=rd(9);int e=int(roads.size());roads.push_back({i,j,w});fares.push_back({i,j,w});graph[i].push_back(e);graph[j].push_back(e);}}
        int cap=rd(14);int closures=0;
        for(int mask=0;mask<=all;++mask){bool valid=true;
            for(int s=0;s<n && valid;++s)if(mask>>s&1){V d(n,1000);d[s]=0;
                for(int iter=0;iter<n;++iter)for(auto[a,b,w]:roads)if((mask>>a&1) && (mask>>b&1)){d[a]=min(d[a],d[b]+int(w));d[b]=min(d[b],d[a]+int(w));}
                for(int t=0;t<n;++t)if((mask>>t&1) && d[t]>cap)valid=false;}
            closures+=valid;}
        ok(diameter_safe_station_closures(n,roads,cap)==unsigned(closures));
        RepeatableRoadBitAndFares idx(n,fares);for(int s=0;s<n;++s){vector<V>vis(n,V(16));vector<P> q{{s,15}};vis[s][15]=1;
            for(size_t j=0;j<q.size();++j){auto[u,z]=q[j];for(int i:graph[u]){auto [a,b,w]=roads[i];int v=a==u?b:a,nz=z&int(w);if(!vis[v][nz]){vis[v][nz]=1;q.emplace_back(v,nz);}}}
            for(int b=0;b<n;++b){optional<uint32_t> ans;if(b==s)ans=0;else for(int j=0;j<16;++j)if(vis[b][j]){ans=j;break;}ok(idx.query(s,b)==ans);}
        }
        U best_coins=0;vector<V> vis(n,V(1<<n));vector<P> walk;for(int i=0;i<n;++i){vis[i][1<<i]=1;walk.emplace_back(i,1<<i);}
        for(size_t j=0;j<walk.size();++j){auto[a,mask]=walk[j];U total=0;for(int i=0;i<n;++i)if(mask>>i&1)total+=coins[i];best_coins=max(best_coins,total);
            for(int b=0;b<n;++b)if(out[a]>>b&1){int next=mask|(1<<b);if(!vis[b][next]){vis[b][next]=1;walk.emplace_back(b,next);}}}
        ok(one_time_coins_directed_tour(coins,arcs)==best_coins);
        int k=1+rd(n),s=rd(n);V ban,blocked(n),d(n,-1),queue{s};
        for(int i=0;i<n;++i)if(i!=s && rd(3)==0){ban.push_back(i);blocked[i]=1;}
        d[s]=0;for(size_t it=0;it<queue.size();++it){int at=queue[it];for(int l=0;l+k<=n;++l){V a(n);a[at]=1;reverse(a.begin()+l,a.begin()+l+k);int next=int(find(a.begin(),a.end(),1)-a.begin());
                if(!blocked[next] && d[next]<0){d[next]=d[at]+1;queue.push_back(next);}}}
        ok(banned_position_reversal_token(n,s,k,ban)==d);
        vector<P> forbidden,req;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(rd(5)==0)forbidden.emplace_back(i,j);
        V group(n);iota(group.begin(),group.end(),0);vector<bool> accept;
        for(int i=0;i<12;++i){int u=rd(n),v=rd(n);req.emplace_back(u,v);V proposed=group;for(int&g:proposed)if(g==group[v])g=group[u];
            bool valid=true;for(auto[a,b]:forbidden)if(proposed[a]==proposed[b])valid=false;accept.push_back(valid);if(valid)group=proposed;}
        ok(restricted_crew_union_requests(n,forbidden,req)==accept);
        V shortest;vector<P>shortcuts;bool crosses=false;int m=rd(12);
        if(n>=2)for(int t=0;t<m;++t){int a=rd(n-1),b=a+1+rd(n-1-a);for(auto[x,y]:shortcuts)if((x<a && a<y && y<b)||(a<x && x<b && b<y))crosses=true;
            shortcuts.emplace_back(a,b);V dis(n,n);dis[0]=0;for(int u=0;u<n;++u){if(u+1<n)dis[u+1]=min(dis[u+1],dis[u]+1);for(auto[x,y]:shortcuts)if(x==u)dis[y]=min(dis[y],dis[u]+1);}shortest.push_back(dis[n-1]);}
        try{auto ans=noncrossing_road_shortcut_stream(n,shortcuts);ok(!crosses && ans==shortest);}catch(const invalid_argument&){ok(crosses);}
    }
    cout<<checks<<" independent comparisons passed\n";
}
