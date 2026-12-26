#include "daily/algorithm/AlternatingSuccessorJumps.hpp"
#include "daily/algorithm/DescendingViewJumps.hpp"
#include "daily/algorithm/SparseExpressManhattanTrip.hpp"
#include "daily/algorithm/ParityReturnRoomVisits.hpp"
#include "daily/algorithm/HalfPriceFlightTicket.hpp"
#include "daily/algorithm/CircularEntrancePlacement.hpp"
#include "daily/algorithm/IntersectingPastureTrails.hpp"
#include "daily/algorithm/ClockTreeStarts.hpp"
#include "daily/algorithm/FixedRadiusPlanarSteps.hpp"
#include "daily/algorithm/MixedSlowdownCheckpoints.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(){mt19937 rng(271391);auto rr=[&](int n){return int(rng()%n);};int checks=0;auto ok=[&](bool p){assert(p);++checks;};const int inf=100000;
    for(int rep=0;rep<650;++rep){int n=1+rr(9),lim=rr(11);V a(n);for(int&x:a)x=rr(9)-4;auto j=alternating_successor_jumps(a);
        for(int s=0;s<n;++s)for(int mode=0;mode<2;++mode){int u=s,m=mode;while(u<n-1){int who=-1;
                for(int i=u+1;i<n;++i){bool legal=m?a[i]<=a[u]:a[i]>=a[u];if(legal&&(who<0||(m?a[i]>a[who]:a[i]<a[who])))who=i;}
                if(who<0)break;
                m^=1;u=who;}ok((mode?j.down[s]:j.up[s])==(u==n-1));}
        auto desc=descending_view_jumps(a,lim);auto walk=[&](auto&& self,int u)->int{int ans=1;for(int dir:{-1,1}){
                for(int i=1;i<=lim;++i){int v=u+dir*i;if(v<0||v>=n||a[v]>=a[u])break;ans=max(ans,1+self(self,v));}}
            return ans;};for(int i=0;i<n;++i)ok(desc[i]==walk(walk,i));
        V nxt(n);for(int i=0;i<n;++i)nxt[i]=rr(i+1);
        int mod=1+rr(50),day=0,u=0;V visits(n),first(n,-1);
        while(first.back()==-1){if(first[u]==-1)first[u]=day%mod;++visits[u];u=visits[u]%2?nxt[u]:u+1;++day;}
        auto ds=parity_room_first_days(nxt,mod);for(int i=0;i<n;++i)ok(ds[i]==unsigned(first[i]));
        vector<uint32_t> demand(n);for(auto&v:demand)v=rr(8);int k=1+rr(n),mincost=inf;
        for(int mask=1;mask<1<<n;++mask)if(popcount(unsigned(mask))==k){int sum=0;for(int i=0;i<n;++i){
                int dist=0;while(!(mask>>((n+i-dist)%n)&1))++dist;sum+=demand[i]*dist;}mincost=min(mincost,sum);}
        ok(circular_entrance_distance(demand,k)==unsigned(mincost));
        vector<DiscountFlight>flights;vector<V>f(2*n,V(2*n,inf));for(int i=0;i<2*n;++i)f[i][i]=0;
        for(int i=0;i<15;++i){int v=rr(n),w=rr(n),p=rr(9);flights.push_back({v,w,unsigned(p)});f[v][w]=min(f[v][w],p);f[v+n][w+n]=min(f[v+n][w+n],p);f[v][w+n]=min(f[v][w+n],p/2);}
        for(int z=0;z<2*n;++z)for(int i=0;i<2*n;++i)for(int l=0;l<2*n;++l)f[i][l]=min(f[i][l],f[i][z]+f[z][l]);
        int s=rr(n),dest=rr(n);auto flight=half_price_flight(n,flights,s,dest);
        if(f[s][dest+n]==inf)ok(!flight);else{int pick=0;for(;pick<int(flights.size());++pick){auto [v,w,pr]=flights[pick];if(f[s][v]+int(pr/2)+f[w][dest]==f[s][dest+n])break;}
            ok(flight&&flight->first==unsigned(f[s][dest+n])&&flight->second==pick);}
        vector<ExpressRoad>ex;auto point=[&](){return ExpressPoint{rr(5),rr(5)};};auto key=[](ExpressPoint p){return p.x+5*p.y;};
        vector<V>grid(25,V(25,inf));for(int i=0;i<25;++i){grid[i][i]=0;for(int j=0;j<25;++j)if(abs(i%5-j%5)+abs(i/5-j/5)==1)grid[i][j]=1;}
        for(int z=0;z<8;++z){auto v=point(),w=point();int cost=rr(8);ex.push_back({v,w,unsigned(cost)});grid[key(v)][key(w)]=min(grid[key(v)][key(w)],cost);}
        for(int z=0;z<25;++z)for(int i=0;i<25;++i)for(int l=0;l<25;++l)grid[i][l]=min(grid[i][l],grid[i][z]+grid[z][l]);
        auto left=point(),right=point();ok(sparse_express_fare(left,right,ex)==unsigned(grid[key(left)][key(right)]));
        // Tick-by-tick paths, storing previously grazed integer cells rather than intersections.
        V xs(n),ys(n);iota(xs.begin(),xs.end(),-3);iota(ys.begin(),ys.end(),-2);shuffle(xs.begin(),xs.end(),rng);shuffle(ys.begin(),ys.end(),rng);
        vector<PastureWalker>ws;map<P,int>record;for(int i=0;i<n;++i){ws.push_back({xs[i],ys[i],rr(2)?'N':'E'});record[{xs[i],ys[i]}]=i;}
        V stop(n,-1),parent(n,-1),sub(n);for(int time=1;time<=n+1;++time){vector<pair<P,int>>now;
            for(int i=0;i<n;++i)if(stop[i]<0){auto p=ws[i];P cell{p.x+time*(p.direction=='E'),p.y+time*(p.direction=='N')};
                auto it=record.find(cell);if(it!=record.end()){stop[i]=time;parent[i]=it->second;}else now.emplace_back(cell,i);}
            for(auto [cell,i]:now)record[cell]=i;}
        for(int i=0;i<n;++i)for(int a0=parent[i];a0>=0;a0=parent[a0])++sub[a0];
        auto tr=intersecting_pasture_trails(ws);ok(tr.parent==parent&&tr.affected==sub);for(int i=0;i<n;++i)ok(stop[i]==tr.time[i].value_or(-1));
    }
    // Reverse the *original* walk transitions on the complete modulo-12 state space.
    for(int n=1;n<=4;++n)for(int shape=0;shape<(n>=4?2:1);++shape){vector<P> edges;vector<V>g(n);
        for(int i=1;i<n;++i){int p=shape?0:i-1;edges.emplace_back(i,p);g[i].push_back(p);g[p].push_back(i);}
        V power(n+1,1);for(int i=0;i<n;++i)power[i+1]=12*power[i];
        vector<bool>seen(n*power[n]);V q;for(int i=0;i<n;++i){seen[i]=true;q.push_back(i);}
        for(size_t j=0;j<q.size();++j){int u=q[j]%n,mask=q[j]/n,old=mask+(mask/power[u]%12==0?11:-1)*power[u];
            for(int v:g[u])if(!seen[old*n+v]){seen[old*n+v]=true;q.push_back(old*n+v);}}
        for(int mask=0;mask<power[n];++mask){V a(n),want;for(int i=0;i<n;++i){a[i]=mask/power[i]%12;if(!a[i])a[i]=12;if(seen[mask*n+i])want.push_back(i);}
            ok(clock_tree_starts(a,edges)==want);}}
    for(int x=-25;x<=25;++x)for(int y=-25;y<=25;++y)for(int r=1;r<=15;++r){int d=x*x+y*y,k=0;
        if(d>0){k=1;if(r*r!=d){k=2;while(k*k*r*r<d)++k;}}ok(fixed_radius_steps(r,x,y)==unsigned(k));}
    ok(fixed_radius_steps(1,INT32_MIN,INT32_MIN)==3037000500ULL);
    // Independent microscopic spatial ticks: at most three events imply every
    // event coordinate has denominator dividing 4!, including coincident events.
    for(int z=0;z<1500;++z){int len=rr(11),cnt=rr(4);vector<uint32_t>ts,ds;for(int i=0;i<cnt;++i){if(rr(2))ts.push_back(rr(21));else ds.push_back(rr(15));}
        int tm=0,pace=1;for(int tick=0;tick<24*len;++tick){for(auto x:ts)if(24*x==unsigned(tm))++pace;for(auto x:ds)if(24*x==unsigned(tick))++pace;tm+=pace;}
        auto out=mixed_slowdown_time(len,ts,ds);ok(out==Rational64(tm,24));}
    cout<<checks<<" independent checks\n";
}
