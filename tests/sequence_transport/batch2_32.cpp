#include "daily/algorithm/ExpectedUnmarkedSeedHubs.hpp"
#include "daily/algorithm/ReachableContactCandidates.hpp"
#include "daily/algorithm/BipartiteSingleRoadAdditions.hpp"
#include "daily/algorithm/DagTotalBenefitPriceRoute.hpp"
#include "daily/algorithm/IntervalHubSpanningCost.hpp"
#include "daily/algorithm/SparseExitCircularJourneys.hpp"
#include "daily/algorithm/BottleneckFreightPairing.hpp"
#include "daily/algorithm/UniformTwoLevelDepotTree.hpp"
#include "daily/algorithm/EqualVertexPathPartition.hpp"
#include "daily/algorithm/StationClosuresForPrefixReach.hpp"
#include <cassert>
#include <bit>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;mt19937 rng(703212);int checks=0;int R(int n){return int(rng()%n);}void ck(bool yes){assert(yes);++checks;}
int reach(const G&g,int s,int mask){if(!(mask>>s&1))return 0;int seen=1<<s;vector<int>q{s};for(size_t j=0;j<q.size();++j)for(int v:g[q[j]])if((mask>>v&1)&&!(seen>>v&1)){seen|=1<<v;q.push_back(v);}return seen;}
void trees(){for(int t=0;t<800;++t){int n=1+R(9),all=(1<<n)-1;vector<int>p(n,-1);G g(n);for(int i=1;i<n;++i){int u=R(i);p[i]=u;g[i].push_back(u);g[u].push_back(i);}
        int sum=0,fl=0;vector<int>shapes(1<<n);for(int mask=1;mask<=all;++mask){int used=all;
            bool go=true;while(go){go=false;for(int v=0;v<n;++v)if((used>>v&1)&&!(mask>>v&1)){int deg=0;for(int j:g[v])deg+=(used>>j&1);if(deg<=1){used^=1<<v;go=true;}}}
            sum+=popcount(unsigned(used^mask));int first=countr_zero(unsigned(mask));if(reach(g,first,mask)!=mask)continue;
            bool path=true;for(int i=0;i<n;++i)if(mask>>i&1){int a=0;for(int v:g[i])a+=(mask>>v&1);if(a>2)path=false;
                int arms=0,y=-1,covered=1;bool ok=true;for(int v:g[i])if(mask>>v&1){++arms;++covered;int leaves=0;for(int w:g[v])if(w!=i&&(mask>>w&1)){++leaves;++covered;}if(y<0)y=leaves;if(!leaves||y!=leaves)ok=false;}
                if(ok&&arms&&covered==popcount(unsigned(mask)))fl=max(fl,covered);}
            shapes[mask]=path;}
        ck((int64_t(ExpectedUnmarkedSeedHubs::expectation(p))*(1<<n))%1000000007==sum);
        auto snow=UniformTwoLevelDepotTree::maximum(p);ck((snow?snow->size:0)==fl);if(snow){ck(snow->size==1+snow->arms*(1+snow->leaves_per_arm));
            int eligible=0;for(int v:g[snow->center])eligible+=int(g[v].size())>snow->leaves_per_arm;ck(eligible>=snow->arms);}
        for(int k=1;k<=n;++k){vector<bool>dp(all+1);dp[0]=true;for(int s=1;s<=all;++s)if(popcount(unsigned(s))%k==0)for(int sub=s;sub;sub=(sub-1)&s)if(shapes[sub]&&popcount(unsigned(sub))==k&&dp[s^sub]){dp[s]=true;break;}
            auto ans=EqualVertexPathPartition::partition(p,k);ck(bool(ans)==dp[all]);if(ans){int vis=0;for(auto&r:*ans){ck(int(r.size())==k);for(size_t j=0;j<r.size();++j){ck(!(vis>>r[j]&1));vis|=1<<r[j];if(j)ck(p[r[j]]==r[j-1]||p[r[j-1]]==r[j]);}}ck(vis==all);}}
    }}
void undirected(){for(int t=0;t<1100;++t){int n=1+R(8),all=(1<<n)-1;vector<E>e,b;G g(n);vector<int>no(n);for(int v=0;v<n;++v)for(int u=0;u<v;++u){if(R(2)){e.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u);no[v]|=1<<u;no[u]|=1<<v;}if(R(3)==0){b.emplace_back(u,v);b.emplace_back(v,u);no[u]|=1<<v;no[v]|=1<<u;}}
        auto c=ReachableContactCandidates::counts(n,e,b);for(int i=0;i<n;++i)ck(c[i]==popcount(unsigned(reach(g,i,all)&~no[i]&~(1<<i))));
        vector<int>best(n,-1);for(int keep=1;keep<=all;keep+=2){int mask=reach(g,0,keep),k=popcount(unsigned(mask));if(mask!=(1<<k)-1)continue;
            int missing=n-popcount(unsigned(keep));if(best[k-1]<0||missing<best[k-1])best[k-1]=missing;}ck(best==StationClosuresForPrefixReach::minimum(n,e));
        vector<int>cols;for(int s=0;s<=all;++s){bool ok=true;for(auto[u,v]:e)if(((s>>u)^(s>>v))%2==0)ok=false;if(ok)cols.push_back(s);}
        int total=0;for(int v=0;v<n;++v)for(int u=0;u<v;++u)if(find(g[u].begin(),g[u].end(),v)==g[u].end()){bool ok=false;for(int col:cols)if(((col>>u)^(col>>v))%2)ok=true;total+=ok;}ck(total==BipartiteSingleRoadAdditions::count(n,e));}
}
void dag(){for(int t=0;t<1600;++t){int n=2+R(8);using P=DagTotalBenefitPriceRoute;vector<P::Edge>e;vector<vector<P::Edge>>g(n);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(2)){P::Edge edge{i,j,uint32_t(R(23)),uint32_t(1+R(15))};g[i].push_back(edge);e.push_back(edge);}
        long double best=-1;auto dfs=[&](auto&&rec,int v,int b,int c)->void{if(v+1==n){best=max(best,static_cast<long double>(b)/c);return;}for(auto r:g[v])rec(rec,r.to,b+r.benefit,c+r.price);};dfs(dfs,0,0,0);
        auto ans=P::maximum(n,e,0,n-1);ck(bool(ans)==(best>=0));if(ans)ck(abs(*ans-best)<1e-10L);
        int k=R(16),s=R(n),mod=1+R(50);vector<E>x;G h(n);for(int i=0;i<n;++i){h[i].push_back((i+1)%n);for(int j=0;j<n;++j)if(j!=i&&j!=(i+1)%n&&R(4)==0){h[i].push_back(j);x.emplace_back(i,j);}}
        vector<int>a(n);a[s]=1%mod;for(int it=0;it<k;++it){vector<int>b(n);for(int i=0;i<n;++i)for(int j:h[i])b[j]=(b[j]+a[i])%mod;a.swap(b);}ck(a==SparseExitCircularJourneys::counts(n,x,s,k,mod));}
}
void weighted(){for(int t=0;t<1250;++t){int n=1+R(7),m=R(7),l=n+m;vector<IntervalHubSpanningCost::Hub>h;vector<vector<int>>w(l,vector<int>(l,5000));for(int i=0;i<m;++i){int a=R(n),b=R(n),c=R(30);if(a>b)swap(a,b);h.push_back({a,b,unsigned(c)});for(int j=a;j<=b;++j)w[j][n+i]=w[n+i][j]=c;}
        int total=0;vector<int>d(l,5000);d[0]=0;vector<bool>seen(l);bool ok=true;for(int j=0;j<l;++j){int v=-1;for(int i=0;i<l;++i)if(!seen[i]&&(v<0||d[i]<d[v]))v=i;if(d[v]==5000){ok=false;break;}seen[v]=true;total+=d[v];for(int i=0;i<l;++i)d[i]=min(d[i],w[v][i]);}
        auto a=IntervalHubSpanningCost::minimum(n,h);ck(bool(a)==ok);if(a)ck(*a==unsigned(total));}
    for(int t=0;t<1100;++t){int n=1+R(8),k=R(7);vector<BottleneckFreightPairing::Road>e;vector<vector<int>>d(n,vector<int>(n,999));for(int i=0;i<n;++i){d[i][i]=0;
            for(int j=0;j<i;++j)if(R(3)){int w=R(13);e.push_back({i,j,unsigned(w)});d[i][j]=d[j][i]=w;}}
        for(int v=0;v<n;++v)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],max(d[i][v],d[v][j]));
        vector<int>a(k),b(k);for(int&i:a)i=R(n);for(int&i:b)i=R(n);
        auto got=BottleneckFreightPairing::minimum(n,e,a,b);sort(b.begin(),b.end());int best=999999;do{int cost=0;bool can=true;for(int j=0;j<k;++j){if(d[a[j]][b[j]]==999)can=false;cost+=d[a[j]][b[j]];}if(can)best=min(best,cost);}while(next_permutation(b.begin(),b.end()));
        ck(bool(got)==(best!=999999));if(got)ck(*got==unsigned(best));}
}
int main(){trees();undirected();dag();weighted();cout<<checks<<" independent oracle comparisons\n";}