#include "daily/algorithm/OneWayRingOrientationCost.hpp"
#include "daily/algorithm/StationRetirementDistanceTotals.hpp"
#include "daily/algorithm/MutuallyReachableDepotInstallations.hpp"
#include "daily/algorithm/SingleCompanyConnectivityCounts.hpp"
#include "daily/algorithm/SubtreeDepthStationPalindrome.hpp"
#include "daily/algorithm/AllRootedDepotSubtreeCentroids.hpp"
#include "daily/algorithm/SingleRootSuccessorRepairs.hpp"
#include "daily/algorithm/DisjointWholeDepotSubtrees.hpp"
#include "daily/algorithm/TwoHopRootShortcutCoverage.hpp"
#include "daily/algorithm/SharedRouteMaskShortestCycle.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;mt19937 rng(3401);int checks=0;int R(int n){return int(rng()%n);}void ck(bool b){assert(b);++checks;}
int reach(const G&g,int s,int mask){if(!(mask>>s&1))return 0;int seen=1<<s;vector<int>q{s};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if((mask>>v&1)&&!(seen>>v&1)){seen|=1<<v;q.push_back(v);}return seen;}
void routes(){for(int t=0;t<1000;++t){int n=3+R(7);vector<int>v(n);iota(v.begin(),v.end(),0);shuffle(v.begin(),v.end(),rng);vector<OneWayRingOrientationCost::Road>e;for(int i=0;i<n;++i){int x=v[i],y=v[(i+1)%n];if(R(2))swap(x,y);e.push_back({x,y,unsigned(R(9))});}shuffle(e.begin(),e.end(),rng);
        int best=INT32_MAX,all=(1<<n)-1;auto bill=[&](int mask){int cost=0;G g(n);for(int i=0;i<n;++i){auto[x,y,w]=e[i];if(mask>>i&1){swap(x,y);cost+=w;}g[x].push_back(y);}for(int i=0;i<n;++i)if(reach(g,i,all)!=all)return INT32_MAX;return cost;};for(int b=0;b<=all;++b)best=min(best,bill(b));
        auto a=OneWayRingOrientationCost::minimum(n,e);int mask=0;for(int i:a.reverse)mask|=1<<i;ck(a.cost==unsigned(best)&&bill(mask)==best);}
    for(int t=0;t<800;++t){int n=1+R(7);vector<vector<uint32_t>>w(n,vector<uint32_t>(n));for(int i=0;i<n;++i)for(int j=0;j<n;++j)w[i][j]=i==j?0:1+R(29);vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);auto a=StationRetirementDistanceTotals::totals(w,p);
        for(int k=0;k<n;++k){uint64_t sum=0;for(int l=k;l<n;++l){vector<int>d(n,100000);d[p[l]]=0;for(int it=0;it<n;++it)for(int i=k;i<n;++i)for(int j=k;j<n;++j)d[p[j]]=min(d[p[j]],d[p[i]]+int(w[p[i]][p[j]]));for(int j=k;j<n;++j)sum+=d[p[j]];}ck(a[k]==sum);}}
    for(int t=0;t<800;++t){int n=1+R(8),all=(1<<n)-1;G g(n);vector<E>es;vector<uint32_t>w(n);for(int i=0;i<n;++i){w[i]=R(5);for(int j=0;j<n;++j)if(R(4)==0){g[i].push_back(j);es.emplace_back(i,j);}}vector<int>r(n),c(n);for(int i=0;i<n;++i)r[i]=reach(g,i,all);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if((r[i]>>j&1)&&(r[j]>>i&1))c[i]|=1<<j;
        pair<int,int>best{INT32_MAX,0};int ways=0;for(int b=1;b<=all;++b){int bits=0,money=0;for(int i=0;i<n;++i)if(b>>i&1){bits|=c[i];money+=w[i];}if(bits!=all)continue;pair val{money,popcount(unsigned(b))};if(val<best){best=val;ways=0;}if(val==best)++ways;}
        auto a=MutuallyReachableDepotInstallations::minimum(w,es,7);ck(a.total==unsigned(best.first)&&a.depots==best.second&&a.ways==ways%7);}
    for(int t=0;t<1500;++t){int n=2+R(9),m=R(27);vector<SingleCompanyConnectivityCounts::Road>e;vector<G>g(6,G(n));for(int i=0;i<m;++i){int u=R(n),v=R(n),c=R(6);e.push_back({u,v,c-3});g[c][u].push_back(v);g[c][v].push_back(u);}
        vector<E>q;vector<int>a;for(int i=0;i<17;++i){int u=R(n),v=(u+1+R(n-1))%n;q.emplace_back(u,v);int count=0;for(auto&h:g)count+=reach(h,u,(1<<n)-1)>>v&1;a.push_back(count);}ck(a==SingleCompanyConnectivityCounts::count(n,e,q));}
}
bool single(const vector<int>&p){int n=int(p.size()),root=-1;for(int i=0;i<n;++i)if(p[i]==i){if(root>=0)return false;root=i;}if(root<0)return false;for(int i=0;i<n;++i){int v=i;for(int j=0;j<n;++j)v=p[v];if(v!=root)return false;}return true;}
void repairs(){for(int t=0;t<400;++t){int n=1+R(5);vector<int>p(n),temp(n);for(int&i:p)i=R(n);int best=n;auto dfs=[&](auto&&f,int i,int cost)->void{if(i==n){if(single(temp))best=min(best,cost);return;}for(int j=0;j<n;++j)if(cost+(j!=p[i])<=best){temp[i]=j;f(f,i+1,cost+(j!=p[i]));}};dfs(dfs,0,0);auto a=SingleRootSuccessorRepairs::repair(p);
        vector<int>changes;for(int i=0;i<n;++i)if(a.next[i]!=p[i])changes.push_back(i);auto sorted=a.changed;sort(sorted.begin(),sorted.end());ck(changes==sorted&&int(sorted.size())==best&&a.next[a.root]==a.root&&single(a.next));}
    for(int t=0;t<1800;++t){int n=R(12);vector<uint64_t>w(n);for(auto&x:w){x=R(2)?1ULL<<R(16):R(256);}G g(n);for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(w[i]&w[j]){g[i].push_back(j);g[j].push_back(i);}int best=n+1;
        for(int i=0;i<n;++i)for(int j:g[i])if(i<j){vector<int>d(n,-1),q{i};d[i]=0;for(size_t l=0;l<q.size();++l)for(int v:g[q[l]])if(!(q[l]==i&&v==j)&&d[v]<0){d[v]=d[q[l]]+1;q.push_back(v);}if(d[j]>=0)best=min(best,d[j]+1);}
        ck(SharedRouteMaskShortestCycle::length(w).value_or(n+1)==best);}
}
void trees(){for(int t=0;t<900;++t){int n=1+R(9),all=(1<<n)-1;G g(n);vector<int>p(n,-1),d(n),label(n),sub(n);vector<int32_t>w(n);
        for(int i=1;i<n;++i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);d[i]=d[p[i]]+1;}for(int i=0;i<n;++i){label[i]=R(2)?R(4):63;w[i]=R(35)-17;for(int j=i;j>=0;j=p[j])sub[j]|=1<<i;}
        auto c=AllRootedDepotSubtreeCentroids::centroids(p);SubtreeDepthStationPalindrome h(p,label);
        for(int i=0;i<n;++i){int best=-1;for(int u=0;u<n;++u)if(sub[i]>>u&1){bool ok=true;int rest=sub[i]^(1<<u);for(int j=0;j<n;++j)if(rest>>j&1)if(2*popcount(unsigned(reach(g,j,rest)))>popcount(unsigned(sub[i])))ok=false;if(ok&&(best<0||d[u]<d[best]))best=u;}ck(c[i]==best);
            for(int dep=0;dep<=n;++dep){int freq[64]={};for(int j=0;j<n;++j)if((sub[i]>>j&1)&&d[j]==dep)++freq[label[j]];int odd=0;for(int x:freq)odd+=x%2;ck(h.can(i,dep)==(odd<=1));}}
        int best=INT32_MIN;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(!(sub[i]&sub[j])){int value=0;for(int k=0;k<n;++k)if((sub[i]|sub[j])>>k&1)value+=w[k];best=max(best,value);}
        auto a=DisjointWholeDepotSubtrees::maximum(p,w);ck(bool(a)==(best!=INT32_MIN));if(a){int sum=0;for(int k=0;k<n;++k)if((sub[a->first]|sub[a->second])>>k&1)sum+=w[k];ck(sum==best&&a->sum==best&&!(sub[a->first]&sub[a->second]));}
        auto list=TwoHopRootShortcutCoverage::endpoints(p);int base=1;for(int u:g[0])base|=1<<u;auto good=[&](int mask){int have=base|mask,covered=have;for(int i=0;i<n;++i)if(have>>i&1)for(int v:g[i])covered|=1<<v;return covered==all;};
        int few=n,mask=0;for(int v:list)mask|=1<<v;for(int s=0;s<=all;++s)if(good(s))few=min(few,popcount(unsigned(s)));ck(int(list.size())==few&&good(mask));
        if(n<=5){vector<E>extra;for(int u=0;u<n;++u)for(int v=0;v<u;++v)if(p[u]!=v)extra.emplace_back(u,v);int arbitrary=n;for(int s=0;s<(1<<extra.size());++s){G a=g;for(size_t i=0;i<extra.size();++i)if(s>>i&1){auto[u,v]=extra[i];a[u].push_back(v);a[v].push_back(u);}int seen=1;for(int u:a[0]){seen|=1<<u;for(int v:a[u])seen|=1<<v;}if(seen==all)arbitrary=min(arbitrary,popcount(unsigned(s)));}ck(few==arbitrary);}
    }}
int main(){routes();repairs();trees();cout<<checks<<" independent oracle comparisons\n";}