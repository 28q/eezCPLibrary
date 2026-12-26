#include "daily/algorithm/SimultaneousMeetingNews.hpp"
#include "daily/algorithm/SingleModeSwitchTrip.hpp"
#include "daily/algorithm/UniformForkClosure.hpp"
#include "daily/algorithm/RouteOrderedTrade.hpp"
#include "daily/algorithm/CyclicPreferredServer.hpp"
#include "daily/algorithm/WheelLastProfitableTurn.hpp"
#include "daily/algorithm/StackWashableArrivalPrefix.hpp"
#include "daily/algorithm/DailyOpenRoadMigration.hpp"
#include "daily/algorithm/AlternatingBarterChain.hpp"
#include "daily/algorithm/JointWalkRadioCost.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
bool dishes_oracle(vector<int64_t> a){
    auto target=a;sort(target.begin(),target.end());using Stacks=vector<vector<int64_t>>;
    auto dfs=[&](auto&& self,int fed,int out,Stacks piles)->bool{
        while(!piles.empty()&&piles[0].back()==target[out]){piles[0].pop_back();++out;if(piles[0].empty())piles.erase(piles.begin());}
        if(fed==int(a.size()))return out==fed;
        for(int i=0;i<=int(piles.size());++i){auto next=piles;if(i==int(next.size()))next.emplace_back();
            else if(next[i].back()<a[fed])continue;
            next[i].push_back(a[fed]);if(self(self,fed+1,out,std::move(next)))return true;}
        return false;};
    return dfs(dfs,0,0,{});
}
int main(){
    mt19937 rng(271831);int checks=0;auto ok=[&](bool v){assert(v);++checks;};auto roll=[&](int n){return int(rng()%n);};constexpr int INF=100000;
    for(int z=0;z<500;++z){
        int n=1+roll(6),s=roll(n),t=roll(n);V seeds;vector<NewsMeeting>meet;V d(n,-1);
        for(int i=0;i<n;++i)if(roll(3)==0){seeds.push_back(i);d[i]=0;}
        for(int j=0;j<12;++j)meet.push_back({roll(n),roll(n),unsigned(roll(6))});
        auto got=meeting_news(n,meet,seeds);
        for(int time=0;time<=5;++time)for(int k=0;k<n;++k)for(auto [u,v,c]:meet)if(c==unsigned(time)){
            if(d[u]<0&&d[v]>=0)d[u]=time;
            if(d[v]<0&&d[u]>=0)d[v]=time;}
        for(int i=0;i<n;++i)ok((!got[i]&&d[i]==-1)||(got[i]&&*got[i]==unsigned(d[i])));
        vector<vector<uint32_t>>dist(n,vector<uint32_t>(n));int a=roll(5),b=roll(5),c=roll(7);
        vector<V> f(2*n,V(2*n,INF));for(int i=0;i<n;++i){f[i][n+i]=f[i][i]=f[n+i][n+i]=0;
            for(int j=0;j<n;++j)if(i!=j){dist[i][j]=roll(9);f[i][j]=dist[i][j]*a;f[n+i][n+j]=dist[i][j]*b+c;}}
        for(int k=0;k<2*n;++k)for(int i=0;i<2*n;++i)for(int j=0;j<2*n;++j)f[i][j]=min(f[i][j],f[i][k]+f[k][j]);
        auto best=single_switch_trip(dist,a,b,c,s,t);int sw=0;while(f[s][sw]+f[n+sw][n+t]!=f[s][n+t])++sw;
        ok(best.first==unsigned(f[s][n+t])&&best.second==sw);
        vector<int32_t>price(n);for(auto&x:price)x=roll(15)-7;vector<P>roads;vector<V>reach(n,V(n));
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(roll(3)==0){roads.emplace_back(i,j);reach[i][j]=1;}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)reach[i][j]|=reach[i][k]&&reach[k][j];
        optional<tuple<int64_t,int,int>>trade;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(reach[i][j]){
            tuple<int64_t,int,int>x{price[j]-price[i],i,j};if(!trade||get<0>(x)>get<0>(*trade))trade=x;}
        ok(route_ordered_trade(price,roads)==trade);
        int k=1+roll(7);vector<uint64_t>arrival(15),len(15),end(k);
        V counts(k),as;uint64_t now=0;for(int i=0;i<15;++i){now+=roll(2);arrival[i]=now;len[i]=roll(7);int who=-1;
            for(int j=0;j<k;++j){int u=(i+j)%k;if(end[u]<=now){who=u;break;}}
            if(who>=0){end[who]=now+len[i];++counts[who];}as.push_back(who);}
        auto srv=cyclic_preferred_servers(k,arrival,len);ok(srv.counts==counts&&srv.assignment==as);
        vector<uint32_t>people(roll(8));for(auto&x:people)x=roll(15);int cap=1+roll(7),fare=roll(9),cost=roll(15);
        int wait=0,total=0,turn=0,record=0,when=0;while(turn<int(people.size())||wait){if(turn<int(people.size()))wait+=people[turn];
            ++turn;int board=min(cap,wait);wait-=board;total+=board*fare-cost;if(total>record){record=total;when=turn;}}
        auto wheel=best_wheel_turn(people,cap,fare,cost);ok(wheel.first==record&&wheel.second==unsigned(when));
        using M=pair<int64_t,int64_t>;vector<M>open,query;for(int j=0;j<6;++j){int x=roll(10),y=roll(10);open.emplace_back(min(x,y),max(x,y));}
        for(int j=0;j<8;++j)query.emplace_back(roll(10),roll(10));
        auto arr=daily_open_road_arrivals(open,query);
        for(int id=0;id<int(query.size());++id){auto [from,to]=query[id];int mask=1<<from,day=0;
            while(day<int(open.size())&&!(mask>>to&1)){auto [lo,hi]=open[day++];int can=0;for(int w=lo;w<=hi;++w)can|=1<<w;if(mask&can)mask|=can;}
            ok(arr[id]==((mask>>to&1)?day:-1));}
        int L=roll(6),R=roll(6),gap=roll(4);vector<BarterValue>g(L+R);
        for(auto& x:g)x={unsigned(roll(6)),unsigned(roll(6))};
        auto bar=alternating_barter_chains(span(g).first(L),span(g).subspan(L),gap);V lengths=bar.first;lengths.insert(lengths.end(),bar.second.begin(),bar.second.end());
        for(int st=0;st<L+R;++st){V q{st},dd(L+R,-1);dd[st]=1;int ans=-1;
            for(size_t h=0;h<q.size();++h){int u=q[h];bool left=u<L;auto val=[&](int i){return left?g[i].right:g[i].left;};
                if(val(u)==0){ans=dd[u];break;}for(int v=0;v<L+R;++v)if((v<L)!=left&&dd[v]<0&&val(v)>=val(u)&&val(v)<=val(u)+gap){dd[v]=dd[u]+1;q.push_back(v);}}
            ok(ans==lengths[st]);}
        vector<pair<int32_t,int32_t>>u(1+roll(5)),v(1+roll(5));for(auto* p:{&u,&v})for(auto&x:*p)x={roll(9)-4,roll(9)-4};
        int mn=INF;auto rec=[&](auto&&self,int i,int j,int acc)->void{if(i==int(u.size())-1&&j==int(v.size())-1){mn=min(mn,acc);return;}
            for(auto [di,dj]:{P{0,1},P{1,0},P{1,1}}){int x=i+di,y=j+dj;if(x<int(u.size())&&y<int(v.size())){
                int dx=u[x].first-v[y].first,dy=u[x].second-v[y].second;self(self,x,y,acc+dx*dx+dy*dy);}}};
        rec(rec,0,0,0);ok(joint_walk_radio_cost(u,v)==unsigned(mn));
    }
    for(int n=1;n<=7;++n){vector<int64_t>a(n);iota(a.begin(),a.end(),0);
        do{int p=0;for(int k=n;k>=0;--k){if(dishes_oracle(vector<int64_t>(a.begin(),a.begin()+k))){p=k;break;}}
            ok(stack_washable_prefix(a)==p);}while(next_permutation(a.begin(),a.end()));}
    for(int z=0;z<900;++z){int n=1+roll(9),s=roll(n);vector<P>e;for(int u=0;u<n-1;++u){
            e.emplace_back(u,u+1);for(int v=u+1;v<n;++v)if(roll(3)==0)e.emplace_back(u,v);}
        auto exact=[&](int ban)->long double{
            // Enumerate paths with their native probabilities on the modified graph.
            auto go=[&](auto&&self,int u)->long double{if(u==n-1)return 0;
                long double sum=0;int degree=0;for(int i=0;i<int(e.size());++i)if(i!=ban&&e[i].first==u){
                    ++degree;sum+=1+self(self,e[i].second);}
                return degree?sum/degree:std::numeric_limits<long double>::infinity();};
            if(ban>=0){int cnt=0;for(auto [u,v]:e){(void)v;cnt+=u==e[ban].first;}if(cnt==1)return std::numeric_limits<long double>::infinity();}
            return go(go,s);};
        long double best=exact(-1);for(int i=0;i<int(e.size());++i)best=min(best,exact(i));
        auto ans=uniform_fork_closure(n,e,s);ok(std::abs(ans.first-best)<1e-10L);ok(std::abs(exact(ans.second)-best)<1e-10L);}
    {using X=uint32_t;vector<X>a{numeric_limits<X>::max()};auto w=best_wheel_turn(a,1,1,0);ok(w.first==int64_t(a[0])&&w.second==a[0]);}
    cout<<checks<<" independent checks\n";
}
