#include "daily/algorithm/OrderedColorLineTour.hpp"
#include "daily/algorithm/SafeLandingDiceRoute.hpp"
#include "daily/algorithm/StationTrackModeSwitches.hpp"
#include "daily/algorithm/PalindromeLabeledItinerary.hpp"
#include "daily/algorithm/PipelineTransitCompletion.hpp"
#include "daily/algorithm/QuadraticDayReturnEarnings.hpp"
#include "daily/algorithm/SharedCommuteShortcut.hpp"
#include "daily/algorithm/SkybridgeElevatorRoutes.hpp"
#include "daily/algorithm/SingleReversedArcRoundtrip.hpp"
#include "daily/algorithm/RequiredTransferHubRoutes.hpp"
#include <cassert>
#include <set>
#include <iostream>
#include <random>
#include <numeric>
#include <bit>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(){mt19937 rng(43321);auto rr=[&](int n){return int(rng()%n);};int checks=0;auto ok=[&](bool b){assert(b);++checks;};const int inf=1000000;
    for(int n=1;n<=13;++n)for(int mask=0;mask<(1<<n);++mask)for(int step=1;step<=4;++step){
        V a(n);for(int i=0;i<n;++i)a[i]=(mask>>i)&1;
        vector<optional<V>>p(n);if(a[0])p[0]=V{};
        for(int v=1;v<n;++v)if(a[v])for(int j=1;j<=step&&j<=v;++j)if(p[v-j]){V z=*p[v-j];z.push_back(j);
            if(!p[v]||z.size()<p[v]->size()||(z.size()==p[v]->size()&&z<*p[v]))p[v]=std::move(z);}
        ok(safe_landing_dice_route(a,step)==p.back());}
    for(int rep=0;rep<450;++rep){int n=1+rr(5),s=rr(n),t=rr(n),k=rr(7);
        vector<LineColorItem>items(k);for(auto&[x,c]:items){x=rr(11)-5;c=rr(4);}int start=rr(9)-4,finish=rr(9)-4,best=inf;V order(k);iota(order.begin(),order.end(),0);
        do{int at=start,cost=0,prev=-1;bool valid=true;for(int i:order){auto [x,c]=items[i];if(c<prev){valid=false;break;}cost+=abs(x-at);at=x;prev=c;}
            if(valid)best=min(best,cost+abs(finish-at));}while(next_permutation(order.begin(),order.end()));
        ok(ordered_color_line_tour(items,start,finish)==unsigned(best));
        vector<SwitchRail> switchRoad;V sw;vector<V>d(2*n,V(2*n,inf));for(int i=0;i<2*n;++i)d[i][i]=0;
        for(int i=0;i<n;++i)if(rr(2)){sw.push_back(i);d[i][n+i]=d[n+i][i]=0;}
        for(int i=0;i<6;++i){int a=rr(n),b=rr(n),m=rr(2);switchRoad.push_back({a,b,m});if(a!=b)d[a+n*m][b+n*m]=d[b+n*m][a+n*m]=1;}
        for(int a=0;a<2*n;++a)for(int i=0;i<2*n;++i)for(int j=0;j<2*n;++j)d[i][j]=min(d[i][j],d[i][a]+d[a][j]);
        auto z=track_mode_rides(n,switchRoad,sw,s,1);for(int j=0;j<n;++j){int v=min(d[n+s][j],d[n+s][n+j]);ok(z[j]==(v==inf?-1:v));}
        vector<MarkedArc> lab;for(int i=0;i<8;++i)lab.push_back({rr(n),rr(n),unsigned(rr(3))});
        // Dynamic language recognition at each exact length, rather than a pair shortest-path search.
        vector<vector<V>>lang(2,vector<V>(n,V(n)));for(int i=0;i<n;++i)lang[0][i][i]=1;
        for(auto [u,v,c]:lab){(void)c;lang[1][u][v]=1;}
        optional<uint64_t> recognized;
        for(int len=0;len<=2*n*n+1;++len){int b=len&1;if(lang[b][s][t]){recognized=len;break;}
            vector<V> nxt(n,V(n));for(auto [a0,b0,c]:lab)for(auto [a1,b1,cc]:lab)if(c==cc&&lang[b][b0][a1])nxt[a0][b1]=1;lang[b]=std::move(nxt);}
        ok(palindrome_itinerary_length(n,lab,s,t)==recognized);
        int people=rr(15),stations=rr(6);vector<PipelineStage>sp(stations);for(auto&v:sp)v={unsigned(1+rr(4)),unsigned(rr(4))};
        vector<V>pack(stations+1,V(100));pack[0][0]=people;int last=0;
        for(int tm=0;tm<75;++tm)for(int p=0;p<stations;++p){int cnt=min(pack[p][tm],int(sp[p].seats));pack[p][tm+1]+=pack[p][tm]-cnt;
            pack[p+1][tm+sp[p].transit]+=cnt;if(cnt&&p+1==stations)last=tm+sp[p].transit;}
        ok(pipeline_completion(people,sp)==unsigned(last));
        vector<P>roads;vector<V>g(n);for(int i=0;i<7;++i){int u=rr(n),v=rr(n);roads.emplace_back(u,v);g[u].push_back(v);}
        vector<uint32_t>rewards(n);for(auto&x:rewards)x=rr(6);int cost=1+rr(3);pair<uint64_t,uint64_t> expected{0,0};
        // Enumerate actual trips to deliberately more days than the algorithm needs.
        auto walk=[&](auto&&self,int v,int day,int gross)->void{if(v==s){int val=gross-cost*day*day;if(val>int(expected.first)||(val==int(expected.first)&&unsigned(day)<expected.second))expected={val,day};}
            if(day>=7)return;
            for(int to:g[v])self(self,to,day+1,gross+int(rewards[to]));};walk(walk,s,0,0);
        ok(quadratic_day_return(rewards,roads,s,cost)==expected);
        // Reachable masks under individual forward/reversed edges.
        using State=tuple<int,int,int>;vector<State>q{{s,1<<s,0}};set<State>seen{q[0]};int maxvisit=1;
        for(size_t it=0;it<q.size();++it){auto [v,mask,reversed]=q[it];if(v==s)maxvisit=max(maxvisit,popcount(unsigned(mask)));
            auto push=[&](int u,int used){State w{u,mask|(1<<u),used};if(seen.insert(w).second)q.push_back(w);};
            for(auto [u,w]:roads){if(u==v)push(w,reversed);if(!reversed&&w==v)push(u,1);}}
        ok(single_reverse_roundtrip(n,roads,s)==maxvisit);
        vector<CommuteRoad>cr;vector<V>dist(n,V(n,inf));for(int i=0;i<n;++i)dist[i][i]=0;
        for(int i=1;i<n;++i)cr.push_back({i,rr(i),unsigned(1+rr(5))});
        for(auto [u,v]:roads)cr.push_back({u,v,unsigned(1+rr(5))});
        for(auto [u,v,w]:cr)dist[u][v]=dist[v][u]=min(dist[u][v],int(w));
        for(int a=0;a<n;++a)for(int i=0;i<n;++i)for(int j=0;j<n;++j)dist[i][j]=min(dist[i][j],dist[i][a]+dist[a][j]);
        int duration=rr(6);vector<uint32_t>p(n);for(auto&x:p)x=rr(6);V savings(n);
        for(int i=0;i<n;++i){int v=i;while(v!=s){savings[v]+=max(0,dist[v][s]-duration)*p[i];int next=n;
            for(auto [a,b,w]:cr){if(b==v)swap(a,b);if(a==v&&int(w)+dist[b][s]==dist[v][s])next=min(next,b);}v=next;}}
        auto u=shared_commute_shortcut(p,cr,s,duration);auto win=max_element(savings.begin(),savings.end());ok(u.first==unsigned(*win)&&u.second==win-savings.begin());
        vector<HubFareArc>fa;V hubs;for(int i=0;i<n;++i)if(rr(2))hubs.push_back(i);
        vector<V>full(2*n,V(2*n,inf));for(int i=0;i<2*n;++i)full[i][i]=0;for(int hub:hubs)full[hub][n+hub]=0;
        for(auto [a,b]:roads){int w=rr(8);fa.push_back({a,b,unsigned(w)});full[a][b]=min(w,full[a][b]);full[n+a][n+b]=min(w,full[n+a][n+b]);}
        for(int p0=0;p0<2*n;++p0)for(int i=0;i<2*n;++i)for(int j=0;j<2*n;++j)full[i][j]=min(full[i][j],full[i][p0]+full[p0][j]);
        RequiredTransferHubRoutes hub(n,fa,hubs);for(int i=0;i<n;++i)for(int j=0;j<n;++j){auto x=hub.fare(i,j);ok(full[i][n+j]==inf?!x:x==unsigned(full[i][j+n]));}
    }
    for(int rep=0;rep<500;++rep){int n=1+rr(5),f=1+rr(8),num=rr(15);vector<LiftSpan> ls;
        vector<V>g(n*f);auto connect=[&](int u,int v){g[u].push_back(v);g[v].push_back(u);};
        for(int h=0;h<f;++h)for(int i=0;i<n;++i)for(int j=0;j<i;++j)connect(i*f+h,j*f+h);
        for(int it=0;it<num;++it){int b=rr(n),l=rr(f),r=rr(f);if(l>r)swap(l,r);ls.push_back({b,l-3,r-3});for(int y=l;y<r;++y)connect(b*f+y,b*f+y+1);}
        SkybridgeElevatorRoutes solver(n,ls);
        for(int s=0;s<n*f;++s){V d(n*f,-1),q{s};d[s]=0;for(size_t ix=0;ix<q.size();++ix)for(int v:g[q[ix]])if(d[v]<0){d[v]=d[q[ix]]+1;q.push_back(v);}
            for(int t=0;t<n*f;++t){auto answer=solver.travel(s/f,s%f-3,t/f,t%f-3);ok(d[t]<0?!answer:answer==unsigned(d[t]));}}}
    {vector<PipelineStage>stop{{0,1}};ok(!pipeline_completion(1,stop));ok(pipeline_completion(0,stop)==0);}
    cout<<checks<<" independent checks\n";
}
