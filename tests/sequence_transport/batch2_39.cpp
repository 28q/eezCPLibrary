#include "daily/algorithm/SeparateRoadSystemMeetingStations.hpp"
#include "daily/algorithm/StrictlyPositiveEnergyItinerary.hpp"
#include "daily/algorithm/RoadCostsPlusLargestStationFee.hpp"
#include "daily/algorithm/HighestSingleTollWithinTripBudget.hpp"
#include "daily/algorithm/InterchangeElevatorTravelTime.hpp"
#include "daily/algorithm/BestAdditionalServiceDepot.hpp"
#include "daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp"
#include "daily/algorithm/DifferentInitialWordTransferRoute.hpp"
#include "daily/algorithm/RouteExcludingEveryShortestRoad.hpp"
#include "daily/algorithm/OvernightOnlyScheduledTransfers.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;using U=uint64_t;
mt19937 rng(39071);int checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}
constexpr int inf=1000000;G floyd(G d){int n=int(d.size());for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return d;}
void meet_and_energy(){for(int trial=0;trial<730;++trial){int n=1+R(8),s=R(n),t=R(n);G dx(n,vector<int>(n,inf)),dy=dx;vector<SeparateRoadSystemMeetingStations::Arc>x,y;vector<E>e;vector<int32_t>gain(n);
    for(int i=0;i<n;++i){gain[i]=R(13)-7;dx[i][i]=dy[i][i]=0;for(int j=0;j<n;++j){if(R(5)==0){unsigned c=R(8);dx[i][j]=min(dx[i][j],int(c));x.push_back({i,j,c});e.emplace_back(i,j);}if(R(5)==0){unsigned c=R(8);dy[i][j]=min(dy[i][j],int(c));y.push_back({i,j,c});}}}
    dx=floyd(dx);dy=floyd(dy);int best=inf;vector<int>ties;for(int i=0;i<n;++i){int v=dx[s][i]+dy[t][i];if(v<best){best=v;ties.clear();}if(v==best&&best<inf)ties.push_back(i);}auto a=SeparateRoadSystemMeetingStations::best(n,x,y,s,t);ck(a?(int(a->cost)==best&&a->stations==ties):ties.empty());
    int start=1+R(10),limit=1+7*n;vector<vector<bool>>seen(n,vector<bool>(limit+1));vector<E>q{{s,min(start,limit)}};seen[s][min(start,limit)]=true;
    for(size_t i=0;i<q.size();++i){auto [v,w]=q[i];for(auto [u,j]:e)if(v==u){int nw=min(limit,w+gain[j]);if(nw>0&&!seen[j][nw]){seen[j][nw]=true;q.emplace_back(j,nw);}}}
    ck(StrictlyPositiveEnergyItinerary::can(gain,e,s,t,start)==(find(seen[t].begin(),seen[t].end(),true)!=seen[t].end()));
}}
void fee_depot(){for(int k=0;k<450;++k){int n=1+R(8);vector<uint32_t>cost(n);G len(n,vector<int>(n,inf));vector<RoadCostsPlusLargestStationFee::Road>e;vector<BestAdditionalServiceDepot::Road>roads;vector<int>depots;
    for(int i=0;i<n;++i){len[i][i]=0;cost[i]=R(12);if(R(4)==0)depots.push_back(i);for(int j=0;j<i;++j)if(R(3)==0){unsigned w=R(9);e.push_back({i,j,w});roads.push_back({i,j,w});len[i][j]=len[j][i]=int(w);}}
    auto ans=RoadCostsPlusLargestStationFee::costs(cost,e);for(int s=0;s<n;++s){vector<int>best(n,inf);auto walk=[&](auto&&self,int v,int mask,int w,int highest)->void{best[v]=min(best[v],w+highest);for(int j=0;j<n;++j)if(!(mask>>j&1)&&len[v][j]<inf)self(self,j,mask|(1<<j),w+len[v][j],max(highest,int(cost[j])));};walk(walk,s,1<<s,0,int(cost[s]));for(int j=0;j<n;++j)ck(ans[s][j]==(best[j]>=inf?-1:best[j]));}
    auto d=floyd(len);int radius=inf,loc=-1;for(int i=0;i<n;++i){int r=0;for(int j=0;j<n;++j){int m=d[i][j];for(int v:depots)m=min(m,d[v][j]);r=max(r,m);}if(r<radius){radius=r;loc=i;}}auto z=BestAdditionalServiceDepot::choose(n,roads,depots);ck(z?(z->station==loc&&z->radius==radius):loc<0);
}}
void directed(){for(int t=0;t<520;++t){int n=2+R(6),s=R(n),goal=R(n),budget=R(18);using H=HighestSingleTollWithinTripBudget;using D=RouteExcludingEveryShortestRoad;vector<H::Arc>r;vector<D::Arc>e;vector<vector<int>>g(n);
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(R(5)==0){unsigned w=1+R(5);g[i].push_back(int(e.size()));e.push_back({i,j,w});r.push_back({i,j,w});}
    vector<vector<int>>pay(budget+1,vector<int>(n,-1));pay[0][s]=0;int best=0;for(int c=0;c<=budget;++c){best=max(best,pay[c][goal]);for(int v=0;v<n;++v)if(pay[c][v]>=0)for(int id:g[v]){auto z=e[id];int next=c+int(z.length);if(next<=budget)pay[next][z.v]=max(pay[next][z.v],max(pay[c][v],int(z.length)));}}
    auto hi=H::best(n,r,s,goal,budget);ck(hi?(int(hi->cost)==best&&r[hi->road].cost==hi->cost):!best);
    vector<int>used(e.size());int shortest=inf;set<int>removed;auto visit=[&](auto&&f,int u,int m,int cost,bool skip)->void{if(u==goal){if(cost<shortest){shortest=cost;if(!skip)removed.clear();}if(cost==shortest&&!skip)for(size_t i=0;i<used.size();++i)if(used[i])removed.insert(int(i));return;}
        for(int id:g[u]){auto z=e[id];if(m>>z.v&1||(skip&&removed.count(id)))continue;used[id]=1;f(f,z.v,m|(1<<z.v),cost+int(z.length),skip);used[id]=0;}};visit(visit,s,1<<s,0,false);shortest=inf;visit(visit,s,1<<s,0,true);auto z=D::solve(n,e,s,goal);ck(set<int>(z.removed.begin(),z.removed.end())==removed&&z.distance.value_or(-1)==(shortest==inf?-1:shortest));
}}
void lifts(){for(int trial=0;trial<370;++trial){using A=InterchangeElevatorTravelTime;int k=1+R(4),floors=2+R(5),s=R(floors),t=R(floors),penalty=R(7);vector<A::Lift>l(k);int m=k*floors;G d(m,vector<int>(m,inf));for(int i=0;i<m;++i)d[i][i]=0;
    for(int i=0;i<k;++i){l[i].seconds_per_floor=1+R(5);for(int j=0;j<floors;++j)if(R(2))l[i].stops.push_back(j);for(int a:l[i].stops)for(int b:l[i].stops)d[i*floors+a][i*floors+b]=abs(a-b)*l[i].seconds_per_floor;}
    for(int i=0;i<k;++i)for(int j=0;j<i;++j)for(int a:l[i].stops)for(int b:l[j].stops)if(a==b)d[i*floors+a][j*floors+b]=d[j*floors+b][i*floors+a]=penalty;
    d=floyd(d);int best=inf;for(int i=0;i<k;++i)if(find(l[i].stops.begin(),l[i].stops.end(),s)!=l[i].stops.end())for(int j=0;j<k;++j)if(find(l[j].stops.begin(),l[j].stops.end(),t)!=l[j].stops.end())best=min(best,d[i*floors+s][j*floors+t]);if(s==t)best=0;
    ck(A::minimum(l,s,t,penalty).value_or(-1)==(best==inf?-1:best));}}
void passes(){for(int tr=0;tr<460;++tr){using A=BoundedFreeRidesThroughAllowedStops;int n=1+R(7),s=R(n),t=R(n),tickets=R(4),range=R(9);vector<int>allow(n);vector<A::Road>r;vector<vector<E>>g(n);for(int i=0;i<n;++i){allow[i]=R(2);for(int j=0;j<i;++j)if(R(3)==0){int w=R(6);g[i].emplace_back(j,w);g[j].emplace_back(i,w);r.push_back({i,j,unsigned(w)});}}
    vector<vector<int>>free(n);for(int start=0;start<n;++start){auto walk=[&](auto&&self,int v,int seen,int length)->void{if(v!=start){free[start].push_back(v);if(!allow[v])return;}for(auto [u,w]:g[v])if(!(seen>>u&1)&&length+w<=range)self(self,u,seen|(1<<u),length+w);};walk(walk,start,1<<start,0);}
    int m=n*(tickets+1);G d(m,vector<int>(m,inf));for(int k=0;k<=tickets;++k)for(int v=0;v<n;++v){int i=k*n+v;d[i][i]=0;for(auto [u,w]:g[v])d[i][k*n+u]=w;if(k<tickets)for(int u:free[v])d[i][(k+1)*n+u]=0;}d=floyd(d);int best=inf;for(int k=0;k<=tickets;++k)best=min(best,d[s][k*n+t]);auto z=A::minimum(allow,r,s,t,range,tickets);ck(z?*z==unsigned(best):best==inf);
}}
void words_nights(){for(int tr=0;tr<500;++tr){int n=1+R(7),s=R(n),t=R(n);using W=DifferentInitialWordTransferRoute;vector<W::Word>w;vector<vector<E>>g(n);using N=OvernightOnlyScheduledTransfers;vector<N::Trip>ride;
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(R(6)==0){int a=R(4),len=1+R(5),id=int(w.size());w.push_back({i,j,string(len,char('a'+a))});g[i].emplace_back(j,id);g[j].emplace_back(i,id);ride.push_back({i,j,R(25),1+R(20)});}
    vector<vector<int>>best(n,vector<int>(5,inf));best[s][4]=0;for(int h=0;h<5*n;++h)for(int v=0;v<n;++v)for(auto[u,id]:g[v]){int a=w[id].text[0]-'a',l=int(w[id].text.size());for(int b=0;b<5;++b)if(a!=b)best[u][a]=min(best[u][a],best[v][b]+l);}
    int expected=*min_element(best[t].begin(),best[t].end());auto wz=W::minimum(n,w,s,t);ck(wz?*wz==unsigned(expected):expected==inf);
    vector<vector<char>>at(24*n+13,vector<char>(n));at[0][s]=true;for(int h=0;h<24*n+12;++h){for(int v=0;v<n;++v)at[h+1][v]|=at[h][v];for(auto[a,b,dep,len]:ride){int d=(dep+6)%24;if(d==h%24&&d+len<=12&&h+len<int(at.size())&&at[h][a])at[h+len][b]=1;}}
    int minnight=-1;for(int h=0;h<int(at.size());++h)if(at[h][t]){minnight=h/24;break;}ck(N::minimum(n,ride,s,t).value_or(-1)==minnight);
}}
int main(){meet_and_energy();fee_depot();directed();lifts();passes();words_nights();cout<<checks<<" independent oracle comparisons\n";}
