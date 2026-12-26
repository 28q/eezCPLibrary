#include "daily/algorithm/OrderedHammersWallRoute.hpp"
#include "daily/algorithm/MinimumQuadraticRoadDegrees.hpp"
#include "daily/algorithm/ScheduledRoadSubsequence.hpp"
#include "daily/algorithm/ExponentialSkippedCheckpoints.hpp"
#include "daily/algorithm/SingleUseRoundtripFuel.hpp"
#include "daily/algorithm/WeightedNeighborDemolition.hpp"
#include "daily/algorithm/SuccessiveBarnClosures.hpp"
#include "daily/algorithm/TreeStockRedistribution.hpp"
#include "daily/algorithm/PairedPortalNetworkUpgrades.hpp"
#include "daily/algorithm/EqualEdgePathDelegation.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){mt19937 rng(27010);auto rr=[&](int n){return int(rng()%n);};int checks=0;auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;
    for(int rep=0;rep<420;++rep){int k=rr(5),ran=2*k+3;V c;for(int x=-ran;x<=ran;++x)if(x)c.push_back(x);shuffle(c.begin(),c.end(),rng);
        int goal=c[0];V wall(c.begin()+1,c.begin()+1+k),h(c.begin()+1+k,c.begin()+1+2*k);vector<V>d(2*ran+1,V(1<<k,-1));
        queue<P>q;q.emplace(0,0);d[ran][0]=0;int best=-1;while(!q.empty()){auto [x,keys]=q.front();q.pop();int dep=d[x+ran][keys];if(x==goal){best=dep;break;}
            for(int v:{x-1,x+1})if(v>=-ran&&v<=ran){int add=0;bool pass=true;for(int j=0;j<k;++j){if(v==wall[j]&&!(keys>>j&1))pass=false;if(v==h[j])add|=1<<j;}
                int nw=keys|add;if(pass&&d[v+ran][nw]<0){q.emplace(v,nw);d[v+ran][nw]=dep+1;}}}
        auto wr=ordered_hammers_wall_route(goal,wall,h);ok((best<0&&!wr)||(wr&&*wr==U(best)));
        int n=2+rr(5);vector<uint32_t>w(n);for(auto&v:w)v=rr(9);V degrees(n,1);int minCost=inf;
        auto prufer=[&](auto&&self,int remain)->void{if(!remain){int sc=0;for(int i=0;i<n;++i)sc+=int(w[i])*degrees[i]*degrees[i];minCost=min(minCost,sc);return;}
            for(int i=0;i<n;++i){++degrees[i];self(self,remain-1);--degrees[i];}};
        prufer(prufer,n-2);auto tr=minimum_quadratic_road_degrees(w);U sc=0;for(int i=0;i<n;++i){ok(tr.degree[i]>0);sc+=U(tr.degree[i])*tr.degree[i]*w[i];}
        ok(accumulate(tr.degree.begin(),tr.degree.end(),0)==2*n-2&&sc==tr.cost&&tr.cost==U(minCost));
        int m=1+rr(6),sz=rr(10),src=rr(n),dest=rr(n);vector<ScheduledRoad>roads(m);for(auto&e:roads)e={rr(n),rr(n),rr(14)-6};
        V permits(sz);for(int&v:permits)v=rr(m);int cost=inf;
        for(int mask=0;mask<(1<<sz);++mask){int v=src,price=0;for(int j=0;j<sz;++j)if(mask>>j&1){auto e=roads[permits[j]];if(e.from!=v){v=-1;break;}v=e.to;price+=e.cost;}
            if(v==dest)cost=min(cost,price);}
        auto sp=scheduled_road_subsequence(n,roads,permits,src,dest);ok((cost==inf&&!sp)||(sp&&sp->cost==cost));if(sp){int v=src,last=-1,sum=0;
            for(int j:sp->positions){ok(j>last&&j<sz&&roads[permits[j]].from==v);v=roads[permits[j]].to;sum+=roads[permits[j]].cost;last=j;}ok(v==dest&&sum==cost);}
        vector<P>points(n);for(auto&[x,y]:points){x=rr(13)-6;y=rr(13)-6;}long double shortest=inf;
        for(int pattern=0;pattern<(1<<(n-2));++pattern){int prev=0,jump=0;long double total=0;for(int i=1;i<n;++i)if(i==n-1||(pattern>>(i-1)&1)){
                auto[a,b]=points[i];auto[x,y]=points[prev];total+=hypot(double(a-x),double(b-y));prev=i;}else ++jump;
            if(jump)total+=1<<(jump-1);
            shortest=min(shortest,total);}
        ok(abs(exponential_skipped_checkpoints(points)-shortest)<1.e-10L);
        int stops=rr(5),tank=rr(10),last=0;vector<FuelPackStop>packs;for(int i=0;i<stops;++i){last+=1+rr(3);packs.push_back({unsigned(last),unsigned(rr(8)),unsigned(rr(8))});}int end=last+1+rr(3),fuelBest=inf,tern=1;
        for(int i=0;i<stops;++i)tern*=3;
        for(int code=0;code<tern;++code){V choice(stops);int v=code,remaining=tank,spent=0,at=0;bool pass=true;for(int&i:choice){i=v%3;v/=3;}
            auto advance=[&](int pos){remaining-=abs(at-pos);at=pos;if(remaining<0)pass=false;};
            for(int i=0;i<stops;++i){advance(packs[i].position);if(choice[i]==1){remaining=min(tank,remaining+int(packs[i].liters));spent+=packs[i].price;}}
            advance(end);for(int i=stops-1;i>=0;--i){advance(packs[i].position);if(choice[i]==2){remaining=min(tank,remaining+int(packs[i].liters));spent+=packs[i].price;}}
            advance(0);if(pass)fuelBest=min(fuelBest,spent);}
        auto fuel=single_use_roundtrip_fuel(tank,end,packs);ok((fuelBest==inf&&!fuel)||(fuel&&*fuel==U(fuelBest)));
        vector<P>e;vector<V>g(n);for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(rr(2)){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);}
        V ord(n);iota(ord.begin(),ord.end(),0);auto peak=[&](const V&p){int val=0;V live(n,1);for(int u:p){int now=0;for(int v:g[u])now+=live[v]*int(w[v]);
            live[u]=0;val=max(val,now);}return val;};int opt=inf;do{opt=min(opt,peak(ord));}while(next_permutation(ord.begin(),ord.end()));
        auto remove=weighted_neighbor_demolition(w,e);ok(remove.peak==U(opt)&&peak(remove.order)==opt);auto sorted=remove.order;sort(sorted.begin(),sorted.end());ok(sorted==ord);
        shuffle(ord.begin(),ord.end(),rng);auto states=successive_barn_closures(n,e,ord);V live(n,1);
        for(int i=0;i<n;++i){V seen(n),todo{ord[i]};seen[ord[i]]=1;for(size_t j=0;j<todo.size();++j)for(int a:g[todo[j]])if(live[a]&&!seen[a]){seen[a]=1;todo.push_back(a);}
            ok(states[i]==(int(todo.size())==n-i));live[ord[i]]=0;}
        V parent(n,-1);for(int i=1;i<n;++i)parent[i]=rr(i);auto del=equal_edge_path_delegation(parent);V edgeMask(n);
        for(int i=1;i<n;++i)edgeMask[i]=edgeMask[parent[i]]|(1<<(i-1));
        for(int len=1;len<n;++len){V paths;for(int i=1;i<n;++i)for(int j=0;j<i;++j){int path=edgeMask[i]^edgeMask[j];if(popcount(unsigned(path))==len)paths.push_back(path);}
            V can(1<<(n-1));can[0]=1;for(int mask=0;mask<int(can.size());++mask)if(can[mask])for(int path:paths)if(!(mask&path))can[mask|path]=1;ok(del[len]==bool(can.back()));}
    }
    for(int round=0;round<320;++round){int n=1+rr(5),units=rr(6);V parent(n,-1),initial(n),goal(n);for(int i=1;i<n;++i)parent[i]=rr(i);
        for(int i=0;i<units;++i){++initial[rr(n)];++goal[rr(n)];}queue<V>q;map<V,int>visited;q.push(initial);visited[initial]=0;
        while(!q.empty()){V v=q.front();q.pop();if(v==goal)break;
            for(int i=1;i<n;++i)for(int side=0;side<2;++side){int a=side?parent[i]:i,b=side?i:parent[i];for(int amount=1;amount<=v[a];++amount){V st=v;
                        st[a]-=amount;st[b]+=amount;if(!visited.count(st)){visited[st]=visited[v]+1;q.push(st);}}}}
        auto r=tree_stock_redistribution(parent,vector<uint32_t>(initial.begin(),initial.end()),vector<uint32_t>(goal.begin(),goal.end()));ok(r&&int(r->size())==visited[goal]);
        for(auto[a,b,amount]:*r){ok((parent[a]==b||parent[b]==a)&&amount>0&&amount<=U(initial[a]));initial[a]-=int(amount);initial[b]+=int(amount);}ok(initial==goal);}
    for(int iter=0;iter<180;++iter){int n=2+rr(5);vector<FourPortalStation>st(n);V pos(n);iota(pos.begin(),pos.end(),0);V cnt(n);
        for(int layer=0;layer<2;++layer){shuffle(pos.begin(),pos.end(),rng);for(int i=0;i<n;++i){int id=layer*n+i,v=pos[i],u=pos[(i+1)%n];st[u].portal[cnt[u]++]=id;st[v].portal[cnt[v]++]=id;}}
        for(auto&v:st){shuffle(v.portal.begin(),v.portal.end(),rng);v.price=rr(7);}
        auto cost=[&](const V&sw){vector<V>g(2*n);int sum=0;for(int i=0;i<n;++i){auto a=st[i].portal;if(sw[i]){sum+=st[i].price;swap(a[1],a[sw[i]==1?2:3]);}
                for(int j:{0,2}){g[a[j]].push_back(a[j+1]);g[a[j+1]].push_back(a[j]);}}V todo{0},seen(2*n);seen[0]=1;
            for(size_t i=0;i<todo.size();++i)for(int w:g[todo[i]])if(!seen[w]){seen[w]=1;todo.push_back(w);}
            return int(todo.size())==2*n?sum:inf;};
        int best=inf;V select(n);auto choices=[&](auto&& self,int i)->void{if(i==n){best=min(best,cost(select));return;}
            for(int j=0;j<=2;++j){select[i]=j;self(self,i+1);}};choices(choices,0);
        auto r=paired_portal_network_upgrades(st);ok((best==inf&&!r)||(r&&r->cost==U(best)));if(r){fill(select.begin(),select.end(),0);for(int i:r->stations){ok(!select[i]);select[i]=1;}ok(cost(select)==best);}}
    ok(!tree_stock_redistribution({-1},{0},{1}));cout<<checks<<" independent comparisons passed\n";
}
