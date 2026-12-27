#include "daily/algorithm/PrescribedTwoHopPairNetwork.hpp"
#include "daily/algorithm/HypotheticalSingleLineFarePaths.hpp"
#include "daily/algorithm/IntervalInducedForestComponentTotal.hpp"
#include "daily/algorithm/RandomRoadEndpointLoadAveraging.hpp"
#include "daily/algorithm/TreeServiceNeighborhoodDistribution.hpp"
#include "daily/algorithm/ImplicitBinaryStationNavigation.hpp"
#include "daily/algorithm/SameLineTerminalDistanceTotals.hpp"
#include "daily/algorithm/RandomTerminalPairingComponentMean.hpp"
#include "daily/algorithm/MonotoneSuccessorStationLabelings.hpp"
#include "daily/algorithm/LimitedVertexDisjointPrizePaths.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;
int checks=0;void ck(bool b){assert(b);++checks;}
vector<int> distance(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}return d;}
void networks(){for(int n=1;n<=5;++n){vector<E>all;for(int i=0;i<n;++i)for(int j=0;j<i;++j)all.emplace_back(i,j);set<int>possible;
    for(int b=0;b<(1<<all.size());++b){G g(n);for(int i=0;i<int(all.size());++i)if(b>>i&1){auto[u,v]=all[i];g[u].push_back(v);g[v].push_back(u);}
        bool ok=true;int c=0;for(int u=0;u<n;++u){auto d=distance(g,u);ok&=find(d.begin(),d.end(),-1)==d.end();c+=count(d.begin(),d.end(),2);}if(ok)possible.insert(c/2);}
    for(int k=0;k<=n*n;++k){auto ans=PrescribedTwoHopPairNetwork::solve(n,k);ck(bool(ans)==possible.contains(k));if(ans){G g(n);set<E>used;
        for(auto[a,b]:*ans){ck(0<=a&&a<n&&0<=b&&b<n&&a!=b&&used.emplace(min(a,b),max(a,b)).second);g[a].push_back(b);g[b].push_back(a);}
        int c=0;for(int u=0;u<n;++u){auto d=distance(g,u);ck(find(d.begin(),d.end(),-1)==d.end());c+=count(d.begin(),d.end(),2);}ck(c==2*k);}}
}}
void trees(mt19937&r){for(int z=0;z<300;++z){int n=1+r()%9;vector<int>p(n,-1),c(n);vector<uint32_t>w(n);vector<E>e;G g(n);vector<int32_t>val(n);vector<int>sub(n);
    for(int i=1;i<n;++i){p[i]=int(r()%i);g[p[i]].push_back(i);g[i].push_back(p[i]);e.emplace_back(i,p[i]);}
    for(int i=0;i<n;++i){for(int j=i;j>=0;j=p[j])sub[j]|=1<<i;c[i]=int(r()%5)-2;w[i]=r()%10;val[i]=int(r()%16)-5;}
    using H=HypotheticalSingleLineFarePaths;vector<H::Query> ask;vector<uint64_t>expect;
    for(int j=0;j<25;++j){int a=r()%n,b=r()%n,col=int(r()%6)-3;uint32_t cost=r()%11;ask.push_back({a,b,col,cost});uint64_t s=0;
        for(int v=1;v<n;++v)if(((sub[v]>>a)^(sub[v]>>b))&1)s+=col==c[v]?cost:w[v];
        expect.push_back(s);}ck(H::solve(p,c,w,ask)==expect);
    map<int,uint64_t> by;for(int i=0;i<n;++i){by[c[i]];for(int j=0;j<i;++j)if(c[j]==c[i]){
        for(int v=1;v<n;++v)if(((sub[v]>>i)^(sub[v]>>j))&1)by[c[i]]+=w[v];}}ck(by==SameLineTerminalDistanceTotals::solve(p,c,w));
    vector<uint64_t> ends(n);for(int a=0;a<n;++a)for(int b=a;b<n;++b){vector<int> seen(n);int groups=0;
        for(int s=a;s<=b;++s)if(!seen[s]){++groups;vector<int>q{s};seen[s]=1;for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(a<=v&&v<=b&&!seen[v]){seen[v]=1;q.push_back(v);}}
        ends[b]+=groups;}
    auto arr=IntervalInducedForestComponentTotal::solve(n,e);ck(arr.by_right==ends&&arr.total==accumulate(ends.begin(),ends.end(),uint64_t(0)));
    unsigned mod=1+r()%739;vector<uint32_t> hist(n+1);for(int m=0;m<(1<<n);++m){int near=m;for(int i=0;i<n;++i)if(m>>i&1)for(int v:g[i])near|=1<<v;
        auto &x=hist[popcount(unsigned(near))];x=(x+1)%mod;}ck(TreeServiceNeighborhoodDistribution::solve(p,mod)==hist);
    // Enumerate vertex masks for every single path, then pack masks by exhaustive unions.
    vector<int> paths;for(int u=0;u<n;++u){auto d=distance(g,u);for(int v=u;v<n;++v){int mask=0;auto b=distance(g,v);for(int i=0;i<n;++i)if(d[i]+b[i]==d[v])mask|=1<<i;paths.push_back(mask);}}
    vector<int> needed(1<<n,n+1);needed[0]=0;for(int m=0;m<(1<<n);++m)if(needed[m]<=n)for(int h:paths)if(!(m&h))needed[m|h]=min(needed[m|h],needed[m]+1);
    for(int k=0;k<=min(4,n);++k){int best=0;for(int m=0;m<(1<<n);++m)if(needed[m]<=k){int sum=0;for(int j=0;j<n;++j)if(m>>j&1)sum+=val[j];best=max(best,sum);}
        ck(LimitedVertexDisjointPrizePaths::solve(p,val,k)==best);}
}}
void walk(mt19937&r){for(int z=0;z<500;++z){uint64_t start=1+r()%100,x=start;string s;
    for(int j=0;j<40;++j){int op=r()%3;if(op==0&&x==1)op=1;
        s.push_back("ULR"[op]);if(!op)x/=2;else x=x*2+(op==2);}ck(ImplicitBinaryStationNavigation::finish(start,s)==x);}
    ck(ImplicitBinaryStationNavigation::finish(UINT64_MAX,string(500,'L')+string(500,'U'))==UINT64_MAX);
    bool over=false;try{(void)ImplicitBinaryStationNavigation::finish(UINT64_MAX,"R");}catch(const overflow_error&){over=true;}ck(over);
}
using Mod=ModInt<101>;
void smooth(mt19937&r){for(int z=0;z<150;++z){int n=1+r()%5,m=1+r()%5,k=r()%4;vector<E>e;vector<int64_t> a(n);for(auto&x:a)x=int(r()%21)-10;
    for(int i=0;i<m;++i)e.emplace_back(r()%n,r()%n);
    vector<Mod>ta(n),sum(n);for(int i=0;i<n;++i)ta[i]=a[i];int paths=0;auto walk=[&](auto&&self,int j,const vector<Mod>&v)->void{
        if(j==k){++paths;for(int i=0;i<n;++i)sum[i]+=v[i];return;}
        for(auto[x,y]:e){auto next=v;next[x]=next[y]=(v[x]+v[y])/Mod(2);self(self,j+1,next);}
    };walk(walk,0,ta);auto ans=RandomRoadEndpointLoadAveraging::solve<101>(a,e,k);
    for(int i=0;i<n;++i)ck(ans[i]==(sum[i]/Mod(paths)).value());
}}
void paired(mt19937&r){using V=ModInt<998244353>;for(int z=0;z<160;++z){int n=1+r()%6,m=r()%7;vector<int>a(m),b(m),p(m);for(int i=0;i<m;++i){a[i]=r()%n;b[i]=r()%n;}iota(p.begin(),p.end(),0);
    int ways=0,sum=0;do{++ways;G g(n);for(int i=0;i<m;++i){g[a[i]].push_back(b[p[i]]);g[b[p[i]]].push_back(a[i]);}
        vector<int>seen(n);for(int i=0;i<n;++i)if(!seen[i]){++sum;auto d=distance(g,i);for(int j=0;j<n;++j)seen[j]|=d[j]>=0;}}while(next_permutation(p.begin(),p.end()));
    ck(RandomTerminalPairingComponentMean::solve(n,a,b)==(V(sum)/V(ways)).value());
}}
void labels(mt19937&r){for(int z=0;z<370;++z){int n=1+r()%7,k=r()%5;unsigned mod=1+r()%48;vector<int>a(n),x(n);for(int&v:a)v=int(r()%n);int ways=0;
    auto rec=[&](auto&& self,int i)->void{if(i<n){for(int j=1;j<=k;++j){x[i]=j;self(self,i+1);}return;}for(int u=0;u<n;++u)if(x[u]>x[a[u]])return;++ways;};rec(rec,0);
    ck(MonotoneSuccessorStationLabelings::count(a,k,mod)==unsigned(ways)%mod);
}}
int main(){mt19937 r(173199);networks();trees(r);walk(r);smooth(r);paired(r);labels(r);cout<<checks<<" comparisons\n";}
