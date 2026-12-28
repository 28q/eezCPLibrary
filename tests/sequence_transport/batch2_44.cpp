#include "daily/algorithm/AlternatingJumpTollProfile.hpp"
#include "daily/algorithm/PrescribedHeightDiameterTree.hpp"
#include "daily/algorithm/EqualThirdsTreeCuts.hpp"
#include "daily/algorithm/RootPathOneOmissionGcd.hpp"
#include "daily/algorithm/MeetingHubFlightWindow.hpp"
#include "daily/algorithm/TotalTreePathLabelRange.hpp"
#include "daily/algorithm/EvenDegreeTreeErasure.hpp"
#include "daily/algorithm/UniqueMstUnitFareRaises.hpp"
#include "daily/algorithm/SubtreeMostFrequentLabelSums.hpp"
#include "daily/algorithm/ProperIntervalCrossingTree.hpp"
#include <cassert>
#include <bit>
#include <iostream>
#include <random>
using namespace std;using namespace eez::daily;mt19937 rng(92871);int R(int n){return int(rng()%n);}int checks=0;void ck(bool v){++checks;assert(v);}
void jumps(){for(int it=0;it<5000;++it){int n=2+R(20);vector<uint32_t>a(n-1);for(auto&x:a)x=1+R(2*n);auto b=AlternatingJumpTollProfile::totals(a);for(int j=1;j<n;++j){int pos=0,left=0;uint64_t cost=0;set<pair<int,int>>seen;while(0<=pos&&pos<n&&seen.emplace(pos,left).second){int step=pos?int(a[pos-1]):j;cost+=step;pos+=left?-step:step;left^=1;}ck(pos<0||pos>=n?b[j-1]==cost:!b[j-1]);}}}
vector<int> prufer(int n,int code){if(n==1)return {-1};vector<int>s(max(0,n-2)),d(n,1);for(int&x:s){x=code%n;code/=n;++d[x];}vector<vector<int>>g(n);auto add=[&](int a,int b){g[a].push_back(b);g[b].push_back(a);};for(int x:s){int y=int(find(d.begin(),d.end(),1)-d.begin());add(x,y);--d[x];--d[y];}int a=int(find(d.begin(),d.end(),1)-d.begin());d[a]=0;int b=int(find(d.begin(),d.end(),1)-d.begin());add(a,b);vector<int>p(n,-2),q{0};p[0]=-1;for(size_t i=0;i<q.size();++i)for(int x:g[q[i]])if(p[x]==-2){p[x]=q[i];q.push_back(x);}return p;}
pair<int,int> hd(const vector<int>&p){int n=int(p.size());vector<vector<int>>d(n,vector<int>(n,n+1));for(int i=0;i<n;++i){d[i][i]=0;if(p[i]>=0)d[i][p[i]]=d[p[i]][i]=1;}for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);int dia=0;for(auto&v:d)dia=max(dia,*max_element(v.begin(),v.end()));return {dia,*max_element(d[0].begin(),d[0].end())};}
void shape(){for(int n=1;n<=7;++n){int z=1;for(int j=0;j<n-2;++j)z*=n;set<pair<int,int>>can;for(int j=0;j<z;++j)can.insert(hd(prufer(n,j)));for(int h=0;h<=n;++h)for(int d=0;d<=n;++d){auto q=PrescribedHeightDiameterTree::build(n,d,h);ck(bool(q)==bool(can.count({d,h})));if(q)ck(hd(*q)==pair{d,h});}}}
void trees(){for(int it=0;it<4000;++it){int n=1+R(10);auto p=prufer(n,R(100000000));vector<int32_t>a(n);vector<uint32_t>g(n);for(int i=0;i<n;++i){a[i]=R(13)-6;g[i]=1+R(210);}
  auto cuts=EqualThirdsTreeCuts::choose(p,a);set<pair<int,int>>good;for(int i=1;i<n;++i)for(int j=i+1;j<n;++j){vector<int>s(3);for(int v=0;v<n;++v){int u=v;while(u&&u!=i&&u!=j)u=p[u];s[u==i?1:u==j?2:0]+=a[v];}if(s[0]==s[1]&&s[1]==s[2])good.emplace(i,j);}ck(bool(cuts)==!good.empty());if(cuts)ck(good.count(minmax(cuts->first,cuts->second)));
  auto gcds=RootPathOneOmissionGcd::maximum(p,g);auto modes=SubtreeMostFrequentLabelSums::sums(p,a);uint64_t range=0;vector<vector<int>>paths(n);for(int i=0;i<n;++i){for(int v=i;v!=-1;v=p[v])paths[i].push_back(v);uint32_t best=0;for(int skip=-1;skip<n;++skip){uint32_t div=0;for(int v:paths[i])if(v!=skip)div=gcd(div,g[v]);best=max(best,div);}ck(best==gcds[i]);}
  for(int i=0;i<n;++i){map<int,int>f;for(int j=0;j<n;++j)if(find(paths[j].begin(),paths[j].end(),i)!=paths[j].end())++f[a[j]];int peak=0;for(auto[k,c]:f){(void)k;peak=max(peak,c);}int total=0;for(auto[k,c]:f)if(c==peak)total+=k;ck(total==modes[i]);
      for(int j=0;j<i;++j){set<int>s(paths[i].begin(),paths[i].end());int k=j;while(!s.count(k))k=p[k];int lo=a[k],hi=a[k];for(int v:{i,j})while(v!=k){lo=min(lo,a[v]);hi=max(hi,a[v]);v=p[v];}range+=hi-lo;}}
  ck(TotalTreePathLabelRange::sum(p,a)==range);
  vector<unsigned>adj(n);for(int i=1;i<n;++i){adj[i]|=1u<<p[i];adj[p[i]]|=1u<<i;}vector<bool>dp(1<<n);dp[0]=true;for(unsigned mask=1;mask<dp.size();++mask)for(int i=0;i<n;++i)if((mask>>i&1)&&!(popcount(mask&adj[i])&1)&&dp[mask^(1u<<i)]){dp[mask]=true;break;}auto q=EvenDegreeTreeErasure::order(p);ck(bool(q)==dp.back());if(q){unsigned mask=(1u<<n)-1;for(int v:*q){ck((mask>>v&1)&&!(popcount(adj[v]&mask)&1));mask^=1u<<v;}ck(!mask);}
}}
void flights(){using A=MeetingHubFlightWindow;for(int it=0;it<4000;++it){int n=1+R(4),k=R(5);vector<A::Flight>f;for(int i=R(28);i--;)f.push_back({R(15)-5,R(n),R(2)!=0,uint32_t(R(100))});int want=100000;for(int d=-7;d<=10;++d){int sum=0;for(int c=0;c<n;++c){int lo=100000,hi=100000;for(auto x:f)if(x.city==c){if(x.inbound&&x.day<=d)lo=min(lo,int(x.fare));if(!x.inbound&&x.day>d+k)hi=min(hi,int(x.fare));}sum+=lo+hi;}want=min(want,sum);}auto z=A::minimum(n,k,f);ck(z?*z==unsigned(want):want==100000);}}
void mst(){using A=UniqueMstUnitFareRaises;for(int it=0;it<350;++it){int n=1+R(5);vector<A::Edge>e;for(int i=1;i<n;++i)e.push_back({i,R(i),R(4)});for(int j=R(4);j--;)e.push_back({R(n),R(n),R(4)});int m=int(e.size());vector<pair<int,int>>trees;
  for(int mask=0;mask<(1<<m);++mask)if(popcount(unsigned(mask))==n-1){vector<int>vis(n);vis[0]=1;for(int k=0;k<n;++k)for(int i=0;i<m;++i)if(mask>>i&1){auto x=e[i];if(vis[x.u]||vis[x.v])vis[x.u]=vis[x.v]=1;}if(accumulate(vis.begin(),vis.end(),0)!=n)continue;int cost=0;for(int i=0;i<m;++i)if(mask>>i&1)cost+=int(e[i].weight);trees.emplace_back(cost,mask);}
  sort(trees.begin(),trees.end());int base=trees.front().first,best=m+1;auto valid=[&](int edit){int ways=0;for(auto[c,mask]:trees)ways+=c==base&&!(mask&edit);return ways==1;};
  for(int edit=0;edit<(1<<m);++edit)if(valid(edit))best=min(best,popcount(unsigned(edit)));
  auto z=A::plan(n,e);int got=0;for(int i:z.raise)got|=1<<i;ck(valid(got)&&best==int(z.raise.size()));int tr=0;for(int i:z.tree)tr|=1<<i;ck(!(tr&got)&&binary_search(trees.begin(),trees.end(),pair{base,tr}));}}
void chords(){for(int it=0;it<5800;++it){int n=1+R(12);vector<int>p(2*n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);vector<ProperIntervalCrossingTree::Interval>e;for(int i=0;i<2*n;i+=2)e.emplace_back(minmax(p[i],p[i+1]));vector<vector<int>>g(n);int m=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto[l,r]=e[i];auto[x,y]=e[j];if((l<x&&x<r)!=(l<y&&y<r)){g[i].push_back(j);g[j].push_back(i);++m;}}vector<bool>s(n);s[0]=true;vector<int>q{0};for(size_t i=0;i<q.size();++i)for(int x:g[q[i]])if(!s[x]){s[x]=true;q.push_back(x);}ck(ProperIntervalCrossingTree::is_tree(e)==(m==n-1&&int(q.size())==n));}}
int main(){jumps();shape();trees();flights();mst();chords();cout<<checks<<" independent oracle comparisons\n";}
