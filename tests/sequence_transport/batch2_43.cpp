#include "daily/algorithm/ExactLengthRoadOpeningThresholds.hpp"
#include "daily/algorithm/PoweredCitiesAfterLineRetirements.hpp"
#include "daily/algorithm/SimpleTripViaOneRequiredStation.hpp"
#include "daily/algorithm/WeightedNetworkRelabelingEdits.hpp"
#include "daily/algorithm/OrientedSegmentPlotterTour.hpp"
#include "daily/algorithm/IncrementalClosestCityGroupMerges.hpp"
#include "daily/algorithm/RepeatedExactTreeJumpDistances.hpp"
#include "daily/algorithm/IncrementalAirportTripDistanceSum.hpp"
#include "daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp"
#include "daily/algorithm/FastestSlalomEquipment.hpp"
#include <iostream>
#include <cassert>
#include <random>
#include <numeric>
#include <bit>
using namespace std;using namespace eez::daily;int checks=0;void ck(bool b){++checks;assert(b);}
mt19937 rng(86111);int R(int n){return int(rng()%n);}using E=pair<int,int>;using M=vector<vector<int>>;const int inf=100000;
M floyd(M d){int n=int(d.size());for(int k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return d;}
void thresholds(){for(int it=0;it<650;it++){int n=1+R(7),s=R(n),steps=R(10);vector<E>e;for(int j=R(15);j--;)e.emplace_back(R(n),R(n));vector<int>want(n,-1);
    for(size_t k=0;k<=e.size();k++){vector<bool>at(n);at[s]=true;for(int j=0;j<steps;j++){vector<bool>b(n);for(size_t i=0;i<k;i++)if(at[e[i].first])b[e[i].second]=true;at.swap(b);}for(int v=0;v<n;v++)if(at[v]&&want[v]<0)want[v]=int(k);}
    ck(ExactLengthRoadOpeningThresholds::first(n,e,s,steps)==want);}}
void outage(){for(int it=0;it<550;it++){int cities=R(7),plants=1+R(3),n=cities+plants;vector<E>e;for(int j=R(14);j--;)e.emplace_back(R(n),R(n));vector<int>rem(e.size());iota(rem.begin(),rem.end(),0);shuffle(rem.begin(),rem.end(),rng);rem.resize(R(int(rem.size())+1));vector<bool>off(e.size());vector<int>w;
    for(int j:rem){off[j]=true;vector<bool>at(n);for(int v=cities;v<n;v++)at[v]=true;for(int k=0;k<n;k++)for(size_t i=0;i<e.size();i++)if(!off[i]){auto[a,b]=e[i];if(at[a]||at[b])at[a]=at[b]=true;}w.push_back(count(at.begin(),at.begin()+cities,true));}
    ck(PoweredCitiesAfterLineRetirements::counts(cities,plants,e,rem)==w);}}
void middle(){for(int it=0;it<520;it++){int n=3+R(6);vector<E>e;vector<vector<int>>g(n);for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);}
    vector<int>v(n);iota(v.begin(),v.end(),0);shuffle(v.begin(),v.end(),rng);auto go=[&](auto&&self,int u,int mask)->bool{if(u==v[2])return mask>>v[1]&1;for(int w:g[u])if(!(mask>>w&1)&&self(self,w,mask|(1<<w)))return true;return false;};
    ck(SimpleTripViaOneRequiredStation::exists(n,e,v[0],v[1],v[2])==go(go,v[0],1<<v[0]));}}
void edits(){for(int it=0;it<165;it++){int n=1+R(5);vector<E>pairs;M a(n,vector<int>(n)),b=a;vector<vector<uint32_t>>cost(n,vector<uint32_t>(n));
    for(int i=0;i<n;i++)for(int j=0;j<i;j++){pairs.emplace_back(i,j);a[i][j]=a[j][i]=R(2);b[i][j]=b[j][i]=R(2);cost[i][j]=cost[j][i]=R(10);}
    auto z=WeightedNetworkRelabelingEdits::solve(a,b,cost);M got=b;uint64_t used=0;for(auto[i,j]:z.edits){used+=cost[i][j];got[i][j]^=1;got[j][i]^=1;}ck(used==z.cost);for(auto[i,j]:pairs)ck(got[z.mapping[i]][z.mapping[j]]==a[i][j]);
    vector<int>p(n);iota(p.begin(),p.end(),0);vector<bool>images(1u<<pairs.size());do{unsigned mask=0;for(size_t j=0;j<pairs.size();j++){auto[u,v]=pairs[j];mask|=unsigned(a[p[u]][p[v]])<<j;}images[mask]=true;}while(next_permutation(p.begin(),p.end()));
    unsigned original=0;for(size_t j=0;j<pairs.size();j++)original|=unsigned(b[pairs[j].first][pairs[j].second])<<j;
    unsigned best=inf;for(size_t mask=0;mask<images.size();mask++)if(images[mask]){unsigned c=0;for(size_t j=0;j<pairs.size();j++)if((mask^original)>>j&1)c+=cost[pairs[j].first][pairs[j].second];best=min(best,c);}ck(z.cost==best);}}
void plotting(){using A=OrientedSegmentPlotterTour;for(int it=0;it<125;it++){int n=R(6),s=1+R(3),d=1+R(5);auto point=[](){return A::Point{R(12),R(12)};};auto start=point();vector<A::Segment>a(n);for(auto&x:a)x={point(),point()};
    auto len=[](A::Point x,A::Point y){return hypotl(x.first-y.first,x.second-y.second);};vector<int>ord(n);iota(ord.begin(),ord.end(),0);long double best=1e20L;
    do{for(int mask=0;mask<(1<<n);mask++){long double time=0;auto at=start;for(int j:ord){auto[x,y]=a[j];if(mask>>j&1)swap(x,y);time+=len(at,x)/s+len(x,y)/d;at=y;}best=min(best,time);}}while(next_permutation(ord.begin(),ord.end()));
    ck(abs(best-A::minimum(start,a,s,d))<1e-10L);}}
void groups(){for(int it=0;it<380;it++){int cap=1+R(12);IncrementalClosestCityGroupMerges q(cap);vector<E>p;vector<int>id;
    for(int step=0;step<40;step++){int n=int(p.size());if(n<cap&&(!n||R(3)==0)){int x=R(11)-5,y=R(11)-5;ck(q.add(x,y)==n);p.emplace_back(x,y);id.push_back(n);continue;}
        if(R(2)){int a=R(n),b=R(n);ck(q.same(a,b)==(id[a]==id[b]));continue;}
        int best=inf;vector<E>pairs;for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(id[i]!=id[j]){int d=abs(p[i].first-p[j].first)+abs(p[i].second-p[j].second);if(d<best){best=d;pairs.clear();}if(d==best)pairs.emplace_back(i,j);}
        for(auto[u,v]:pairs){int old=id[u],target=id[v];for(int& x:id)if(x==old)x=target;}
        auto z=q.join_nearest();ck(z?*z==best:best==inf);}}}
void trees(){for(int it=0;it<550;it++){int n=1+R(15),k=1+R(n+1),s=R(n);vector<int>p(n,-1);M d(n,vector<int>(n,inf));vector<bool>leaf(n,true);for(int i=0;i<n;i++){d[i][i]=0;if(i){p[i]=R(i);leaf[p[i]]=false;d[i][p[i]]=d[p[i]][i]=1;}}d=floyd(d);M hop(n,vector<int>(n,inf));for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i==j)hop[i][j]=0;else if(d[i][j]==k)hop[i][j]=1;hop=floyd(hop);
    auto z=RepeatedExactTreeJumpDistances::minimum(p,s,k);for(int i=0;i<n;i++)ck(z[i]==(hop[s][i]==inf?-1:hop[s][i]));auto range=MinimumWidthLeafSubtreeIntervals::assign(p);int w=count(leaf.begin(),leaf.end(),true);
    for(int i=0;i<n;i++){auto[a,b]=range[i];ck(a>=1&&a<=b&&b<=w);for(int j=0;j<i;j++){int v=i;while(v>=0&&v!=j)v=p[v];auto[c,f]=range[j];if(v==j)ck(c<=a&&b<=f);else ck(b<c||f<a);}}
}}
void network(){using A=IncrementalAirportTripDistanceSum;for(int it=0;it<370;it++){int n=1+R(8),fare=R(9);vector<A::Road>e;vector<int>h;A a(n,e,h,fare);for(int j=0;j<19;j++){int u=R(n),v=R(n);if(R(3)==0){a.airport(u);h.push_back(u);}else{int w=R(15);a.road(u,v,w);e.push_back({u,v,unsigned(w)});}
    M d(n,vector<int>(n,inf));for(int i=0;i<n;i++)d[i][i]=0;for(auto[x,y,w]:e)d[x][y]=d[y][x]=min(d[x][y],int(w));for(int x:h)for(int y:h)if(x!=y)d[x][y]=min(d[x][y],fare);d=floyd(d);uint64_t sum=0;for(auto&row:d)for(int x:row)if(x!=inf)sum+=x;ck(a.sum()==sum);}}}
void slalom(){using A=FastestSlalomEquipment;for(int it=0;it<550;it++){int n=1+R(6),width=R(5),vh=R(6),h=-8;vector<A::Gate>g;for(int j=0;j<n;j++){h+=1+R(4);g.push_back({R(13)-6,h});}
    vector<int>skis;for(int j=R(7);j--;)skis.push_back(1+R(7));int best=-1;
    for(int k:skis){vector<int>prev;for(int x=g[0].left*k;x<=(g[0].left+width)*k;x++)prev.push_back(x);
        for(int j=1;j<n;j++){vector<int>next;for(int x=g[j].left*k;x<=(g[j].left+width)*k;x++){for(int y:prev)if(abs(x-y)<=vh*(g[j].height-g[j-1].height)){next.push_back(x);break;}}prev.swap(next);}if(!prev.empty())best=max(best,k);}
    ck(A::choose(g,width,vh,skis).value_or(-1)==best);}}
int main(){thresholds();outage();middle();edits();plotting();groups();trees();network();slalom();cout<<checks<<" independent oracle comparisons\n";}
