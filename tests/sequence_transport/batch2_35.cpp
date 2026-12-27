#include "daily/algorithm/ConditionalTreeCycleLength.hpp"
#include "daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp"
#include "daily/algorithm/SharedChargerOperatingTime.hpp"
#include "daily/algorithm/MinDiameterFixedLeafNetwork.hpp"
#include "daily/algorithm/RadiusLimitedServiceForestCuts.hpp"
#include "daily/algorithm/BoundedCollectiveInspectionWalks.hpp"
#include "daily/algorithm/LowestThresholdLongStationWalk.hpp"
#include "daily/algorithm/LeastEdgeSimpleRoadCycle.hpp"
#include "daily/algorithm/WorkFundedDirectedItinerary.hpp"
#include "daily/algorithm/UniformLeafDepthPruning.hpp"
#include <deque>
#include <bit>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;using U=uint64_t;
mt19937 rng(35078);int checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}
vector<int> dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t j=0;j<q.size();++j)for(int u:g[q[j]])if(d[u]<0){d[u]=d[q[j]]+1;q.push_back(u);}return d;}
void trees(){for(int t=0;t<480;++t){int n=2+R(10);G g(n);vector<int>p(n,-1);for(int i=1;i<n;++i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);}vector<vector<int>>d;for(int i=0;i<n;++i)d.push_back(dist(g,i));int few=n,level=n;for(int m=1;m<(1<<n);m+=2){int leaf=-1;bool ok=true;vector<int>deg(n);for(int j=1;j<n;++j)if(m>>j&1){if(!(m>>p[j]&1)){ok=false;break;}++deg[p[j]];}if(!ok)continue;for(int j=0;j<n;++j)if((m>>j&1)&&!deg[j]){if(leaf<0)leaf=d[0][j];else if(leaf!=d[0][j])ok=false;}if(ok){int cut=n-popcount(unsigned(m));if(pair{cut,leaf}<pair{few,level}){few=cut;level=leaf;}}}auto prune=UniformLeafDepthPruning::minimum(p);ck(prune.removed==few&&prune.depth==level);ConditionalTreeCycleLength length(p);
        for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(i>=j)continue;U sum=0,ways=0;for(int a=1;a<n;++a)for(int b=0;b<a;++b)if(d[a][i]+d[i][b]==d[a][b]&&d[a][j]+d[j][b]==d[a][b]){sum+=unsigned(d[a][b]+1);++ways;}
            ck(abs(length.expected(i,j)-static_cast<long double>(sum)/ways)<1e-13L);}
        vector<int>s;for(int i=0;i<n;++i)if(R(3)==0){s.push_back(i);if(R(3)==0)s.push_back(i);}int h=R(5),best=-1;
        auto legal=[&](int mask){G a(n);for(int i=1;i<n;++i)if(!(mask>>(i-1)&1)){a[i].push_back(p[i]);a[p[i]].push_back(i);}vector<int>dd(n,300);for(int v:s){auto z=dist(a,v);for(int i=0;i<n;++i)if(z[i]>=0)dd[i]=min(dd[i],z[i]);}return *max_element(dd.begin(),dd.end())<=h;};
        for(int m=0;m<(1<<(n-1));++m)if(legal(m))best=max(best,popcount(unsigned(m)));
        auto cuts=RadiusLimitedServiceForestCuts::cuts(p,s,h);ck(bool(cuts)==(best>=0));if(cuts){int mask=0;for(int u:*cuts)mask|=1<<(u-1);ck(int(cuts->size())==best&&legal(mask));}}
    for(int n=3;n<=7;++n){vector<int>best(n,999),p(n-2);auto gen=[&](auto&&f,int i)->void{if(i<n-2){for(int v=0;v<n;++v){p[i]=v;f(f,i+1);}return;}vector<int>deg(n,1);for(int v:p)++deg[v];int leaves=int(count(deg.begin(),deg.end(),1));G g(n);for(int v:p){int u=int(find(deg.begin(),deg.end(),1)-deg.begin());g[v].push_back(u);g[u].push_back(v);--deg[u];--deg[v];}int a=int(find(deg.begin(),deg.end(),1)-deg.begin()),b=int(find(deg.begin()+a+1,deg.end(),1)-deg.begin());g[a].push_back(b);g[b].push_back(a);auto d=dist(g,0);d=dist(g,int(max_element(d.begin(),d.end())-d.begin()));best[leaves]=min(best[leaves],*max_element(d.begin(),d.end()));};gen(gen,0);
        for(int k=2;k<n;++k){auto plan=MinDiameterFixedLeafNetwork::build(n,k);G g(n);for(auto[u,v]:plan.edges){g[u].push_back(v);g[v].push_back(u);}auto d=dist(g,0);d=dist(g,int(max_element(d.begin(),d.end())-d.begin()));ck(plan.diameter==best[k]&&plan.diameter==*max_element(d.begin(),d.end())&&count_if(g.begin(),g.end(),[](auto&r){return r.size()==1;})==k);}}
}
void rates(){for(int t=0;t<1650;++t){using P=SharedChargerOperatingTime;int n=1+R(8),speed=R(21);vector<P::Device>a(n);int total=0;for(auto&[u,b]:a){u=1+R(12);b=1+R(30);total+=u;}auto got=P::limit(a,speed);ck(bool(got)==(total>speed));if(!got)continue;
        auto[x,y]=*got;U need=0;for(auto[u,b]:a)if(u*x>b*y)need+=u*x-b*y;ck(need==x*speed&&gcd(x,y)==1);long double l=0,r=1e6;for(int i=0;i<80;++i){auto m=(l+r)/2;long double deficit=0;for(auto[u,b]:a)deficit+=max(0.0L,u*m-b);if(deficit<=speed*m)l=m;else r=m;}ck(abs(static_cast<long double>(x)/y-l)<1e-11L);}
    for(int t=0;t<1200;++t){using P=UnitUpgradeSpanningRoadNetwork;int n=2+R(5),m=R(9),s=R(15);vector<P::Road>e;for(int i=0;i<m;++i){int u=R(n),v=(u+1+R(n-1))%n;e.push_back({u,v,R(15)-6,unsigned(1+R(5))});}
        int best=INT32_MAX;for(int mask=0;mask<(1<<m);++mask)if(popcount(unsigned(mask))==n-1){G g(n);vector<int>dp(s+1);int start=0;for(int i=0;i<m;++i)if(mask>>i&1){auto[u,v,w,c]=e[i];g[u].push_back(v);g[v].push_back(u);start+=w;for(int b=int(c);b<=s;++b)dp[b]=max(dp[b],1+dp[b-c]);}auto d=dist(g,0);if(find(d.begin(),d.end(),-1)==d.end())best=min(best,start-dp[s]);}
        auto a=P::minimum(n,e,s);ck(bool(a)==(best<INT32_MAX));if(a){G g(n);int sum=0;set<int>used;for(int i:a->edges){auto z=e[i];g[z.u].push_back(z.v);g[z.v].push_back(z.u);sum+=z.price;used.insert(i);}auto d=dist(g,0);ck(int(used.size())==n-1&&find(d.begin(),d.end(),-1)==d.end()&&used.count(a->discounted)&&a->amount*e[a->discounted].unit<=unsigned(s)&&sum-int(a->amount)==best&&a->total==best);}}
}
void walk(){for(int t=0;t<1100;++t){int n=1+R(11),k=1+R(n);vector<E>e;G g(n);for(int i=1;i<n;++i)e.emplace_back(i,R(i));for(int j=0;j<n;++j)e.emplace_back(R(n),R(n));for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}
        auto trips=BoundedCollectiveInspectionWalks::build(n,e,k);set<int>cover;ck(int(trips.size())==k);for(auto&r:trips){ck(!r.empty()&&int(r.size())<=(2*n+k-1)/k);for(size_t i=0;i<r.size();++i){cover.insert(r[i]);if(i)ck(find(g[r[i-1]].begin(),g[r[i-1]].end(),r[i])!=g[r[i-1]].end());}}ck(int(cover.size())==n);}
    for(int t=0;t<1650;++t){int n=1+R(8),k=1+R(15);vector<E>e;vector<int>w(n);for(int i=0;i<n;++i){w[i]=R(13)-6;for(int j=0;j<n;++j)if(R(4)==0)e.emplace_back(i,j);}vector<int>a=w;const int inf=999;for(int j=1;j<k;++j){vector<int>b(n,inf);for(auto[u,v]:e)b[v]=min(b[v],max(a[u],w[v]));a.swap(b);}ck(LowestThresholdLongStationWalk::minimum(w,e,k).value_or(inf)==*min_element(a.begin(),a.end()));}
    for(int t=0;t<850;++t){using P=LeastEdgeSimpleRoadCycle;int n=2+R(7);vector<P::Road>e;vector<vector<int>>weight(n,vector<int>(n,999));for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(R(3)==0){int w=R(21)-8;e.push_back({i,j,w});weight[i][j]=weight[j][i]=w;}
        int best=999;for(int s=0;s<n;++s){auto dfs=[&](auto&&f,int u,int mask,int w)->void{if(popcount(unsigned(mask))>=3&&weight[u][s]!=999)best=min(best,min(weight[u][s],w));for(int v=s+1;v<n;++v)if(!(mask>>v&1)&&weight[u][v]!=999)f(f,v,mask|(1<<v),min(w,weight[u][v]));};dfs(dfs,s,1<<s,999);}
        auto a=P::find(n,e);ck(bool(a)==(best!=999));if(a){int actual=999;set<int>x(a->vertices.begin(),a->vertices.end());ck(x.size()==a->vertices.size()&&x.size()>=3);for(size_t i=0;i<x.size();++i){int u=a->vertices[i],v=a->vertices[(i+1)%x.size()];auto z=e[a->edges[i]];ck((u==z.u&&v==z.v)||(u==z.v&&v==z.u));actual=min(actual,z.weight);}ck(best==actual&&a->weight==best);}}
}
void work(){using P=WorkFundedDirectedItinerary;for(int t=0;t<1000;++t){int n=2+R(5),start=R(8),s=R(n),target=R(n);vector<uint32_t>pay(n);for(auto&w:pay)w=1+R(8);vector<P::Flight>e;vector<vector<P::Flight>>g(n);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(R(3)==0){P::Flight z{i,j,unsigned(R(9))};e.push_back(z);g[i].push_back(z);}
        int cap=8*(n-1)+8,inf=999;vector<vector<int>>d(n,vector<int>(cap+1,inf));deque<pair<int,int>>q{{s,start}};d[s][start]=0;
        while(!q.empty()){auto [u,c]=q.front();q.pop_front();int old=d[u][c],gain=min(cap,c+int(pay[u]));if(d[u][gain]>old+1){d[u][gain]=old+1;q.emplace_back(u,gain);}for(auto f:g[u])if(f.fare<=unsigned(c)&&d[f.to][c-f.fare]>old){d[f.to][c-f.fare]=old;q.emplace_front(f.to,c-f.fare);}}
        int got=*min_element(d[target].begin(),d[target].end());ck(P::minimum(pay,e,s,target,start).value_or(inf)==got);}}
int main(){trees();rates();walk();work();cout<<checks<<" independent oracle comparisons\n";}