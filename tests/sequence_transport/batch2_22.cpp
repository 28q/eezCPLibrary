#include "daily/algorithm/IndustryCapitalAncestorRewards.hpp"
#include "daily/algorithm/OneMarkedStationPerCutRegion.hpp"
#include "daily/algorithm/DistanceSeparatedPrizeStations.hpp"
#include "daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp"
#include "daily/algorithm/MinimumAcyclicRoadCalendar.hpp"
#include "daily/algorithm/ThreeTerminalLongestRoadUnion.hpp"
#include "daily/algorithm/OneCycleNetworkSimpleItineraries.hpp"
#include "daily/algorithm/OneTimeParentCreditOrder.hpp"
#include "daily/algorithm/ZeroFareRoadForDeliveryList.hpp"
#include "daily/algorithm/OneStepLiftsToCommonRootRoute.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using M=vector<V>;using P=pair<int,int>;using U=uint64_t;using I=int64_t;
int main(){int checks=0;auto ck=[&](bool x){assert(x);++checks;};mt19937 gen(210645);auto R=[&](int n){return int(gen()%n);};
    for(int run=0;run<340;++run){int n=1+R(9),k=R(n+1),gap=R(n+2);V p(n,-1),mark(n);vector<uint32_t> prize(n);M d(n,V(n,1000));for(int i=0;i<n;++i){d[i][i]=0;mark[i]=R(2);prize[i]=R(14);if(i){p[i]=R(i);d[p[i]][i]=d[i][p[i]]=1;}}
        for(int j=0;j<n;++j)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][j]+d[j][b]);
        auto reward=[&](int mask){int w=0;for(int i=0;i<n;++i)if(mask>>i&1)for(int v=p[i];v>=0;v=p[v])w+=!(mask>>v&1);return w;};
        int best=-1,weight=0;for(int mask=0;mask<(1<<n);++mask){if(popcount(unsigned(mask))==k)best=max(best,reward(mask));bool ok=true;int sum=0;
            for(int i=0;i<n;++i)if(mask>>i&1){sum+=prize[i];for(int j=0;j<i;++j)if((mask>>j&1) && d[i][j]<=gap)ok=false;}
            if(ok)weight=max(weight,sum);}
        auto [value,sel]=industry_capital_ancestor_rewards(p,k);int mask=0;for(int u:sel)mask|=1<<u;ck(value==best && int(sel.size())==k && popcount(unsigned(mask))==k && reward(mask)==best);
        ck(distance_separated_prize_stations(p,prize,gap)==U(weight));int count=0;for(int cut=0;cut<(1<<(n-1));++cut){V comp(n),cnt(n);
            for(int i=0;i<n;++i){comp[i]=i && !(cut>>(i-1)&1)?comp[p[i]]:i;cnt[comp[i]]+=mark[i];}
            bool ok=true;for(int i=0;i<n;++i)if(comp[i]==i && cnt[i]!=1)ok=false;count+=ok;}
        uint32_t mod=1+R(31);ck(one_marked_station_per_cut_region(p,mark,mod)==U(count)%mod);
        auto three=three_terminal_longest_road_union(p);ck(bool(three)==(n>=3));if(three){int best3=0;for(int a=0;a<n;++a)for(int b=0;b<a;++b)for(int c=0;c<b;++c)best3=max(best3,(d[a][b]+d[b][c]+d[c][a])/2);
            auto[a,b,c]=three->second;ck(a!=b && b!=c && a!=c && three->first==best3 && d[a][b]+d[b][c]+d[c][a]==2*best3);}
        OneStepLiftsToCommonRootRoute idx(p);for(int r=0;r<18;++r){V s;int size=R(7);while(size--)s.push_back(R(n));auto valid=[&](int end){for(int v:s)if(d[0][v]+d[v][end]!=d[0][end] && (p[v]<0 || d[0][p[v]]+d[p[v]][end]!=d[0][end]))return false;return true;};
            bool ok=false;for(int v=0;v<n;++v)ok|=valid(v);auto e=idx.endpoint(s);ck(ok==bool(e) && (!e || valid(*e)));}
    }
    for(int run=0;run<160;++run){int n=1+R(7);V p(n,-1),ord(n);vector<int32_t> a(n);for(int i=0;i<n;++i){if(i && R(4))p[i]=R(i);a[i]=R(19)-9;}iota(ord.begin(),ord.end(),0);
        auto simulate=[&](const V& order){V v(a.begin(),a.end());int sum=0;for(int x:order){sum+=v[x];if(p[x]>=0)v[p[x]]+=v[x];}return sum;};int best=-1000;do{best=max(best,simulate(ord));}while(next_permutation(ord.begin(),ord.end()));
        auto [score,plan]=one_time_parent_credit_order(p,a);ck(score==best && simulate(plan)==best);sort(plan.begin(),plan.end());ck(plan==ord);
    }
    for(int run=0;run<300;++run){int n=1+R(7);vector<P> e;for(int i=1;i<n;++i)e.emplace_back(i,R(i));int extra=R(8);while(extra--)e.emplace_back(R(n),R(n));
        auto reach=[&](int start,int skip){V vis(n),q{start};vis[start]=1;for(size_t i=0;i<q.size();++i)for(int j=0;j<int(e.size());++j)if(j!=skip){auto[a,b]=e[j];if(a!=q[i])swap(a,b);if(a==q[i] && !vis[b]){vis[b]=1;q.push_back(b);}}return vis;};
        M count(n,V(n));for(int s=0;s<n;++s)for(int i=0;i<int(e.size());++i){auto vis=reach(s,i);for(int j=0;j<n;++j)count[s][j]+=!vis[j];}
        int best=0;for(auto& row:count)best=max(best,*max_element(row.begin(),row.end()));auto ans=most_unavoidable_roads_between_stations(n,e);ck(int(ans.required.size())==best && count[ans.from][ans.to]==best && (n==1 || ans.from!=ans.to));
        for(auto id:ans.required)ck(!reach(ans.from,int(id))[ans.to]);
        ck(set<size_t>(ans.required.begin(),ans.required.end()).size()==ans.required.size());
    }
    for(int t=0;t<340;++t){int n=1+R(6),m=R(10);vector<P>arcs;while(m--)arcs.emplace_back(R(n),R(n));auto acyclic=[&](int subset){
            M d(n,V(n));for(int i=0;i<int(arcs.size());++i)if(subset>>i&1)d[arcs[i].first][arcs[i].second]=1;
            for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]|=(d[i][k]&d[k][j]);
            for(int i=0;i<n;++i)if(d[i][i])return false;
            return true;};
        auto r=minimum_acyclic_road_calendar(n,arcs);int all=(1<<arcs.size())-1,days=3;
        if(!all)days=0;else if(acyclic(all))days=1;else for(int s=0;s<=all;++s)if(acyclic(s)&&acyclic(all^s)){days=2;break;}
        ck(bool(r)==(days<3));if(r){ck(r->first==days && r->second.size()==arcs.size());for(int h=0;h<days;++h){int mask=0;for(int i=0;i<int(arcs.size());++i)if(r->second[i]==h)mask|=1<<i;ck(acyclic(mask));}}}
    for(int r=0;r<180;++r){int n=3+R(6);vector<P> e;M adj(n);auto add=[&](int a,int b){e.emplace_back(a,b);adj[a].push_back(b);adj[b].push_back(a);};for(int i=1;i<n;++i)add(i,R(i));
        for(;;){int a=R(n),b=R(n);if(a!=b && find(adj[a].begin(),adj[a].end(),b)==adj[a].end()){add(a,b);break;}}U total=0;
        for(int s=0;s<n;++s){auto count=[&](auto&& self,int v,int seen)->void{for(int u:adj[v])if(!(seen>>u&1)){total+=u>s;self(self,u,seen|(1<<u));}};count(count,s,1<<s);}
        auto res=one_cycle_network_simple_itineraries(n,e);ck(res.total==total && accumulate(res.branch_size.begin(),res.branch_size.end(),0)==n);}
    for(int r=0;r<260;++r){int n=1+R(7),m=R(12),q=R(8);vector<FreeRoadCandidate> e(m);for(auto&[a,b,w]:e){a=R(n);b=R(n);w=R(11);}vector<P> trips(q);for(auto&[a,b]:trips){a=R(n);b=R(n);}
        auto cost=[&](int zero){int tot=0;for(auto[s,t]:trips){V d(n,9999);d[s]=0;for(int h=0;h<n;++h)for(int i=0;i<m;++i){auto[a,b,weight]=e[i];int w=i==zero?0:int(weight);d[a]=min(d[a],d[b]+w);d[b]=min(d[b],d[a]+w);}
                if(d[t]==9999)return 9999;
                tot+=d[t];}return tot;};
        int best=9999;for(int i=-1;i<m;++i)best=min(best,cost(i));auto ans=zero_fare_road_for_delivery_list(n,e,trips);ck(bool(ans)==(best!=9999));if(ans)ck(ans->first==U(best) && ans->second>=-1 && ans->second<m && cost(ans->second)==best);}
    cout<<checks<<" comparisons\n";
}