#include "daily/algorithm/NoPassingDownhillArrival.hpp"
#include "daily/algorithm/ExactSlidingRouteCountNetwork.hpp"
#include "daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp"
#include "daily/algorithm/OriginOnlyOutfitColorVisits.hpp"
#include "daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp"
#include "daily/algorithm/DescendingStopsWithTurnEnergy.hpp"
#include "daily/algorithm/LevelEqualizingWaterContainers.hpp"
#include "daily/algorithm/ScheduledCorridorSightseeing.hpp"
#include "daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp"
#include "daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp"
#include <bit>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using U=uint64_t;
mt19937 rng(38023);int checks=0;int R(int n){return int(rng()%n);}void ck(bool ok){assert(ok);++checks;}
void acceleration(){for(int trial=0;trial<320;++trial){using P=NoPassingDownhillArrival;int n=2+R(7);vector<P::Observation>s{{0,(long double)R(3)}};for(int j=1;j<n;++j)s.push_back({s.back().time+1+R(4),s.back().position+1+R(4)});long double D=1+R(int(s.back().position)),a=1+R(9);P api(D,s);long double free=sqrtl(2*D/a),lo=free,hi=free+s.back().time+1;
    auto good=[&](long double finish){long double delay=finish-free;auto check=[&](long double t,long double x){long double dt=max(0.L,t-delay);return .5L*a*dt*dt<=x+1e-15L;};if(s[0].position>=D)return true;
        for(int j=1;j<n;++j){auto p=s[j-1],q=s[j];long double stop=min(q.position,D),last=p.time+(q.time-p.time)*(stop-p.position)/(q.position-p.position);
            for(int k=0;k<=8;++k){long double v=(long double)k/8;if(!check(p.time+(last-p.time)*v,p.position+(stop-p.position)*v))return false;}
            if(stop==D)break;}return true;};
    for(int k=0;k<80;++k){long double mid=(lo+hi)/2;if(good(mid))hi=mid;else lo=mid;}ck(abs(api.earliest(a)-hi)<1e-10L);}}
void slides(){for(int n=2;n<=10;++n){int cap=1<<(n-2);for(int m=0;m<=cap+2;++m){auto z=ExactSlidingRouteCountNetwork::build(n,m);ck(bool(z)==(m<=cap));if(z){vector<vector<int>>g(n);for(auto [u,v]:*z){ck(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}vector<int>on(n);auto walk=[&](auto&&f,int v)->int{if(v==n-1)return 1;assert(!on[v]);on[v]=1;int sum=0;for(int u:g[v])sum+=f(f,u);on[v]=0;return sum;};ck(walk(walk,0)==m);}}}
    auto big=ExactSlidingRouteCountNetwork::build(66,UINT64_MAX);ck(bool(big));vector<U>dp(66);dp[0]=1;for(int v=0;v<66;++v)for(auto[a,b]:*big)if(a==v){ck(UINT64_MAX-dp[b]>=dp[a]);dp[b]+=dp[a];}ck(dp[65]==UINT64_MAX);}
void trees(){for(int trial=0;trial<420;++trial){int n=1+R(10);vector<int>p(n,-1),dep(n);vector<int32_t>w(n);vector<uint32_t>load(n);vector<U>toll(n);for(int i=0;i<n;++i){w[i]=R(25)-12;if(i){p[i]=R(i);dep[i]=dep[p[i]]+1;load[i]=R(6);toll[i]=R(20);}}
    int a=1+R(6),b=1+R(6);auto walk=[&](int v,int step){int mask=0;while(v>=0){mask|=1<<v;for(int j=0;v>=0&&j<step;++j)v=p[v];}return mask;};vector<int>vis(n);U total=0;
    for(int i=0;i<n;++i){int x=walk(i,a);for(int j=0;j<n;++j){vis[j]+=(x>>j)&1;total+=popcount(unsigned(x|walk(j,b)));}}ck(vis==TwoStrideAncestorPaintingExpectation::visits(p,a));ck(abs(TwoStrideAncestorPaintingExpectation::expected(p,a,b)-static_cast<long double>(total)/(n*n))<1e-12L);
    int best=0;for(int mask=0;mask<(1<<n);++mask){int seen=mask;for(int v=1;v<n;++v){if(mask>>v&1)seen|=1<<p[v];if(mask>>p[v]&1)seen|=1<<v;}int value=0;for(int j=0;j<n;++j)if(seen>>j&1)value+=w[j];best=max(best,value);}ck(SignedNeighborhoodLighthouseBenefit::maximum(p,w)==best);
    LevelEqualizingWaterContainers fluid(p);for(int liters=0;liters<=n+3;++liters){int filled=0,left=liters;for(int level=0;level<n;++level){int group=int(count(dep.begin(),dep.end(),level));if(group>left)break;left-=group;filled+=group;}ck(fluid.full(liters)==filled);}
    vector<ThresholdTruckTollsOnRootRoad::Order>orders;vector<U>ans;for(int j=0;j<40;++j){int v=R(n);unsigned weight=R(6);orders.push_back({v,weight});U x=0;while(p[v]>=0){if(load[v]<=weight)x=gcd(x,toll[v]);v=p[v];}ans.push_back(x);}ck(ThresholdTruckTollsOnRootRoad::answer(p,load,toll,orders)==ans);
}}
void colors(){for(int trial=0;trial<210;++trial){int n=1+R(7),k=R(n+1);using A=OriginOnlyOutfitColorVisits;vector<A::Stop>s(n);for(auto&[x,c]:s){x=R(8);c=R(4);}unsigned best=10000;auto perm=[&](auto&&self,int last,unsigned tm,int seen,int todo)->void{if(!todo){best=min(best,tm);return;}for(int i=0;i<n;++i)if(!(seen>>i&1)){unsigned cost=last<0?s[i].position:s[i].color==s[last].color?unsigned(abs(int(s[i].position)-int(s[last].position))):s[i].position+s[last].position;self(self,i,tm+cost,seen|(1<<i),todo-1);}};perm(perm,-1,0,0,k);ck(A::minimum(s,k)==best);}}
void flight(){for(int t=0;t<320;++t){int n=1+R(7),fee=R(12);using A=DescendingStopsWithTurnEnergy;vector<A::Stop>s(n);for(auto&[x,y,g]:s){x=R(6);y=R(5);g=R(10);}int best=0;auto walk=[&](auto&&self,int x,int y,int dir,int mask,int profit)->void{best=max(best,profit);
    for(int i=0;i<n;++i)if(!(mask>>i&1)&&int(s[i].y)<=y){int u=int(s[i].x),next=u==x?dir:u>x?1:-1;self(self,u,int(s[i].y),next,mask|(1<<i),profit+int(s[i].gain)-(next!=dir?fee:0));}};walk(walk,0,100,1,0,0);ck(A::maximum(s,fee)==best);}}
void bus(){for(int t=0;t<580;++t){using S=ScheduledCorridorSightseeing;int n=R(8),visit=R(6),bound=R(40);vector<S::Leg>legs(n);for(auto&[a,b,c]:legs){a=R(8);b=1+R(7);c=R(5);}int best=-1,arrival=-1;for(int m=0;m<(1<<n);++m){int tm=0;for(int i=0;i<n;++i){tm+=((m>>i)&1)*visit;auto [a,b,c]=legs[i];while(unsigned(tm)<a||(unsigned(tm)-a)%b!=0)++tm;tm+=int(c);}int k=popcount(unsigned(m));if(tm<=bound&&(k>best||(k==best&&tm<arrival))){best=k;arrival=tm;}}auto z=S::best(legs,visit,bound);ck(bool(z)==(best>=0));if(z)ck(z->stops==best&&z->arrival==unsigned(arrival));}}
void opening(){for(int t=0;t<360;++t){using A=ScoreWindowConnectedRoadOpenings;int n=1+R(7),goal=R(12);vector<A::Station>s(n);vector<E>e;vector<vector<int>>road(n,vector<int>(n));for(int i=0;i<n;++i){int lo=R(7);s[i]={unsigned(lo),unsigned(lo+R(7)),unsigned(R(5))};for(int j=0;j<i;++j)if(R(2)){e.emplace_back(i,j);road[i][j]=road[j][i]=1;}}
    U ways=0;vector<int>used(n);auto extend=[&](auto&&self,int score,int k)->void{if(k&&score==goal)++ways;for(int v=0;v<n;++v)if(!used[v]){bool yes=!k;for(int j=0;j<n;++j)yes|=used[j]&&road[j][v];if(!yes||(k&&(unsigned(score)<s[v].low||unsigned(score)>s[v].high)))continue;used[v]=1;self(self,score+int(s[v].gain),k+1);used[v]=0;}};extend(extend,0,0);ck(A::count(s,e,goal)==ways);}}
int main(){acceleration();slides();trees();colors();flight();bus();opening();cout<<checks<<" independent oracle comparisons\n";}
