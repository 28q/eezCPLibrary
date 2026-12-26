#include "daily/algorithm/WholeNetworkDirectionFlips.hpp"
#include "daily/algorithm/LastPeriodicTrainDepartures.hpp"
#include "daily/algorithm/TimetableConnectionDelay.hpp"
#include "daily/algorithm/MinimumCableEndRewires.hpp"
#include "daily/algorithm/TwoHandRingInstructions.hpp"
#include "daily/algorithm/LeftReachBowlConsolidation.hpp"
#include "daily/algorithm/OrderedLeagueMatchDays.hpp"
#include "daily/algorithm/FewestCyclicBusBoardings.hpp"
#include "daily/algorithm/TimeBudgetedCityTolls.hpp"
#include "daily/algorithm/IndependentTreeTripDiscounts.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){mt19937 rnd(27901);auto rr=[&](int n){return int(rnd()%n);};int checks=0;
    auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;
    for(int it=0;it<650;++it){int n=1+rr(7),s=rr(n),target=rr(n),m=rr(15),x=rr(9);vector<P>g;vector<V>d(2*n,V(2*n,inf));
        for(int i=0;i<2*n;++i){d[i][i]=0;d[i][(i+n)%(2*n)]=x;}
        for(int i=0;i<m;++i){int a=rr(n),b=rr(n);g.emplace_back(a,b);if(a!=b){d[a][b]=1;d[b+n][a+n]=1;}}
        for(int k=0;k<2*n;++k)for(int i=0;i<2*n;++i)for(int j=0;j<2*n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
        int best=min(d[s][target],d[s][target+n]);auto f=whole_network_direction_flips(n,g,s,target,x);
        ok((best==inf&&!f)||(f&&*f==U(best)));
        vector<RepeatingTrain>r;vector<tuple<int,int,int,int>>list;for(auto[a,b]:g){int first=rr(8),period=rr(5),count=rr(4),ride=rr(5);r.push_back({a,b,unsigned(first),unsigned(period),unsigned(count),unsigned(ride)});
            for(int j=0;j<count;++j){int time=first+j*period;list.emplace_back(a,b,time,time+ride);}}
        int deadline=rr(15);auto latest=last_periodic_train_departures(n,r,target,deadline);
        for(int u=0;u<n;++u){int want=-1;for(int start=0;start<=deadline;++start){V ear(n,inf);ear[u]=start;
                for(int k=0;k<n;++k)for(auto[a,b,dep,arr]:list)if(ear[a]<=dep)ear[b]=min(ear[b],arr);
                if(ear[target]<=deadline)want=start;}
            ok((want<0&&!latest[u])||(latest[u]&&*latest[u]==U(want)));}
        vector<DelayProtectedTrip>tr;vector<U>wanted;for(auto[a,b]:g){unsigned st=rr(8),delay=rr(7);tr.push_back({a,b,st,st+1+unsigned(rr(5)),delay});wanted.push_back(delay);}
        for(int rep=0;rep<m;++rep)for(int i=0;i<m;++i)for(int j=0;j<m;++j)if(tr[i].to==tr[j].from&&tr[i].arrival<=tr[j].departure){
            U arrive=tr[i].arrival+wanted[i];if(arrive>tr[j].departure)wanted[j]=max(wanted[j],arrive-tr[j].departure);}
        ok(timetable_connection_delay(n,tr)==wanted);
        V comp(n);iota(comp.begin(),comp.end(),0);auto merge=[&](int a,int b){int prev=comp[b];for(int&v:comp)if(v==prev)v=comp[a];};
        for(auto[a,b]:g)merge(a,b);
        int count=int(set<int>(comp.begin(),comp.end()).size());auto rew=minimum_cable_end_rewires(n,g);
        ok(bool(rew)==(m>=n-1));if(rew){ok(int(rew->size())==count-1);auto e=g;for(auto [id,old,dest]:*rew){
                ok(id>=0&&id<m&&dest>=0&&dest<n&&dest!=old&&(e[id].first==old||e[id].second==old));
                if(e[id].first==old)e[id].first=dest;else e[id].second=dest;}
            iota(comp.begin(),comp.end(),0);for(auto[a,b]:e)merge(a,b);ok(set<int>(comp.begin(),comp.end()).size()==1);}
        int nn=3+rr(5),q=rr(7),l=rr(nn),ri=(l+1+rr(nn-1))%nn;vector<P>orders;for(int j=0;j<q;++j)orders.emplace_back(rr(2),rr(nn));
        auto finish=[&](int a,int b,int j){while(j<q&&(orders[j].first?b:a)==orders[j].second)++j;return j;};
        using S=tuple<int,int,int>;queue<S> qu;map<S,int>depth;S first{l,ri,finish(l,ri,0)};qu.push(first);depth[first]=0;int goal=-1;
        while(!qu.empty()){auto curr=qu.front();qu.pop();auto[a,b,k]=curr;int dist=depth[curr];if(k==q){goal=dist;break;}
            for(int hand=0;hand<2;++hand)for(int step:{-1,1}){int al=hand?a:(a+nn+step)%nn,be=hand?(b+nn+step)%nn:b;if(al==be)continue;
                S next{al,be,finish(al,be,k)};if(!depth.count(next)){depth[next]=dist+1;qu.push(next);}}}
        ok(goal>=0&&two_hand_ring_instructions(nn,l,ri,orders)==U(goal));
        vector<V>ord(n);for(int i=0;i<n;++i){for(int j=0;j<n;++j)if(i!=j)ord[i].push_back(j);shuffle(ord[i].begin(),ord[i].end(),rnd);}
        auto id=[&](int a,int b){return min(a,b)*n+max(a,b);};vector<V>after(n*n);V incoming(n*n),day(n*n,1),todo;
        for(int i=0;i<n;++i)for(int j=1;j<n-1;++j){int a=id(i,ord[i][j-1]),b=id(i,ord[i][j]);after[a].push_back(b);++incoming[b];}
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!incoming[id(i,j)])todo.push_back(id(i,j));
        int maxDay=0;for(size_t i=0;i<todo.size();++i){int v=todo[i];maxDay=max(maxDay,day[v]);for(int w:after[v]){
                day[w]=max(day[w],day[v]+1);if(!--incoming[w])todo.push_back(w);}}
        auto league=ordered_league_match_days(ord);ok(bool(league)==(int(todo.size())==n*(n-1)/2));
        if(league){ok(int(league->size())==maxDay);V pos(n);for(auto&batch:*league){set<int>used;
                for(auto[a,b]:batch){ok(used.insert(a).second&&used.insert(b).second&&ord[a][pos[a]++]==b&&ord[b][pos[b]++]==a);}}
            for(int z:pos)ok(z==n-1);}
        vector<V>lines(rr(8));for(auto&line:lines){int len=rr(6);while(len--)line.push_back(rr(n));}
        vector<V>h(n,V(n,inf));for(int i=0;i<n;++i)h[i][i]=0;
        for(auto&line:lines)for(int u:line)for(int v:line)if(u!=v)h[u][v]=1;
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)h[i][j]=min(h[i][j],h[i][k]+h[k][j]);
        auto via=fewest_cyclic_bus_boardings(lines,s,target);ok((!via&&h[s][target]==inf)||(via&&int(via->size())==h[s][target]));
        if(via){set<int>at{s};for(int i:*via){ok(i>=0&&i<int(lines.size())&&any_of(lines[i].begin(),lines[i].end(),[&](int v){return at.count(v);}));
                at=set<int>(lines[i].begin(),lines[i].end());}ok(at.count(target));}
        vector<TimedTollRoad>roads;vector<uint32_t>fees(n);for(auto&v:fees)v=rr(10);for(auto[a,b]:g)roads.push_back({a,b,1+unsigned(rr(5))});
        int lim=rr(11),val=inf;auto dfs=[&](auto&&self,int u,int rem,int cost,int vis)->void{cost+=fees[u];if(u==target){val=min(val,cost);return;}
            for(auto[a,b,dt]:roads)if((a==u||b==u)&&int(dt)<=rem){int w=a==u?b:a;if(!(vis&(1<<w)))self(self,w,rem-int(dt),cost,vis|(1<<w));}};
        dfs(dfs,s,lim,0,1<<s);auto toll=time_budgeted_city_tolls(fees,roads,s,target,lim);ok((val==inf&&!toll)||(toll&&*toll==U(val)));
        V parent(n,-1),visits(n);vector<V>tree(n);for(int i=1;i<n;++i){parent[i]=rr(i);tree[i].push_back(parent[i]);tree[parent[i]].push_back(i);}
        for(auto[a,b]:g){V path{a},prev(n,-2);prev[a]=-1;for(size_t i=0;i<path.size();++i)for(int z:tree[path[i]])if(prev[z]==-2){prev[z]=path[i];path.push_back(z);}
            for(int v=b;v>=0;v=prev[v])++visits[v];}
        auto cost=[&](int mask){int c=0;for(int i=0;i<n;++i){if((mask>>i&1)&&parent[i]>=0&&(mask>>parent[i]&1))return inf;
                c+=int((mask>>i&1)?fees[i]/2:fees[i])*visits[i];}return c;};
        int minCost=inf;for(int mask=0;mask<(1<<n);++mask)minCost=min(minCost,cost(mask));
        auto td=independent_tree_trip_discounts(parent,fees,g);int mask=0;for(int j:td.discounted){ok(j>=0&&j<n&&!(mask>>j&1));mask|=1<<j;}
        ok(td.cost==U(minCost)&&cost(mask)==minCost);
    }
    for(int it=0;it<800;++it){int n=1+rr(5);V reach(n),beans(n);for(int i=0;i<n;++i){reach[i]=rr(i+1);beans[i]=rr(2);}
        queue<V>q;map<V,int>dist;q.push(beans);dist[beans]=0;int ans=-1;while(!q.empty()){auto v=q.front();q.pop();int d=dist[v];bool done=true;
            for(int p=1;p<n;++p)if(v[p]){done=false;if(!reach[p])continue;auto w=v;w[p]=0;
                auto distribute=[&](auto&&self,int dest,int left)->void{if(dest==p){w[p]=left;if(w!=v&&!dist.count(w)){dist[w]=d+1;q.push(w);}return;}
                    for(int count=0;count<=left;++count){w[dest]+=count;self(self,dest+1,left-count);w[dest]-=count;}};
                distribute(distribute,p-reach[p],v[p]);}
            if(done){ans=d;break;}}
        auto result=left_reach_bowl_consolidation(reach,beans);ok((ans<0&&!result)||(result&&*result==ans));}
    ok(!minimum_cable_end_rewires(4,{}));ok(last_periodic_train_departures(2,{{0,1,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX}},1)[0]==U(UINT32_MAX)*UINT32_MAX);
    cout<<checks<<" independent comparisons passed\n";
}
