#include "daily/algorithm/FirstCircularRelayTimes.hpp"
#include "daily/algorithm/FreeEndpointRequiredCityTour.hpp"
#include "daily/algorithm/TwoNewBarnLinks.hpp"
#include "daily/algorithm/ContestedPasturePlacement.hpp"
#include "daily/algorithm/WeightedBarnExitMeetings.hpp"
#include "daily/algorithm/BreedCompatibleLineRelay.hpp"
#include "daily/algorithm/DirectoryBaseTypingCost.hpp"
#include "daily/algorithm/OppositeParityJumpDistance.hpp"
#include "daily/algorithm/MinimumTraversalPotionRoute.hpp"
#include "daily/algorithm/ArrowLinePopulation.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <numeric>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;
int main(){mt19937 rnd(2708);auto rr=[&](int n){return int(rnd()%n);};int checks=0;auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;
    for(int rep=0;rep<620;++rep){int n=1+rr(8);vector<U> stock(n),travel(n);
        for(int i=0;i<n;++i){stock[i]=rr(20);travel[i]=rr(7);}auto times=first_circular_relay_times(stock,travel);
        for(int i=0;i<n;++i){U best=stock[i];for(int j=0;j<n;++j){U sum=stock[j];for(int z=j;z!=i;z=(z+1)%n)sum+=travel[z];best=min(best,sum);}ok(times[i]==best);}
        vector<P>e;vector<V>g(n),ds(n,V(n,inf));for(int i=0;i<n;++i){ds[i][i]=0;for(int j=0;j<i;++j)if(!rr(4)){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);ds[i][j]=ds[j][i]=1;}}
        for(int v=0;v<n;++v)for(int l=0;l<n;++l)for(int h=0;h<n;++h)ds[l][h]=min(ds[l][h],ds[l][v]+ds[v][h]);
        V r;int mask=0;for(int v=0;v<n;++v)if(rr(2)){r.push_back(v);mask|=1<<v;}if(!r.empty())r.push_back(r[0]);
        vector<V>d(n,V(1<<n,-1));queue<P> q;for(int v=0;v<n;++v){int m=mask&(1<<v);d[v][m]=0;q.emplace(v,m);}
        int want=-1;while(!q.empty()){auto [v,m]=q.front();q.pop();if(m==mask){want=d[v][m];break;}for(int w:g[v]){int b=m|((1<<w)&mask);if(d[w][b]<0){d[w][b]=d[v][m]+1;q.emplace(w,b);}}}
        auto route=required_city_tour(n,e,r);ok(bool(route)==(want>=0));if(route){ok(route->first==want);int got=0,sum=0,prev=-1;for(int v:route->second){ok(!(got>>v&1));got|=1<<v;if(prev>=0)sum+=ds[prev][v];prev=v;}ok(got==mask&&sum==want);}
        int src=rr(n),dst=rr(n);V d0(n,inf);for(int i=0;i<n;++i)if(ds[src][i]<inf)d0[i]=0;
        for(int pass=0;pass<2;++pass){V fresh=d0;for(int u=0;u<n;++u)for(int v=0;v<n;++v)for(int w=0;w<n;++w)if(ds[v][w]<inf)fresh[w]=min(fresh[w],d0[u]+(u-v)*(u-v));d0=fresh;}ok(two_new_barn_links(n,e,src,dst)==U(d0[dst]));
        vector<pair<int32_t,uint32_t>>patch;V rv;for(int j=0;j<n;++j)patch.emplace_back(rr(8)-4,rr(8));for(int j=0;j<3;++j)if(rr(2))rv.push_back(rr(8)-4);int nc=rr(3);int best=0;
        for(int p=-10;p<=10;++p)for(int z=-10;z<=10;++z){int val=0;for(auto[x,w]:patch){int old=100;
            for(int v:rv)old=min(old,abs(2*(v-x)));
            int own=100;if(nc)own=abs(p-2*x);if(nc>1)own=min(own,abs(z-2*x));if(own<old)val+=w;}best=max(best,val);}
        ok(contested_pasture_placement(patch,rv,nc)==U(best));
        int L=n+2;vector<BarnWalker>cows;V weight,dir,pos;int mass=0;for(int i=1;i<L;++i)if(rr(3)){
            int w=1+rr(4),dir0=rr(2)?1:-1;cows.push_back({unsigned(i),unsigned(w),dir0});weight.push_back(w);dir.push_back(dir0);pos.push_back(2*i);mass+=w;}
        int pairs=0,gone=0,t=0;while(gone*2<mass){++t;for(int i=0;i<int(pos.size());++i)if(dir[i]){
                pos[i]+=dir[i];if(pos[i]==0||pos[i]==2*L){gone+=weight[i];dir[i]=0;}}
            for(int i=0;i<int(pos.size());++i)for(int j=0;j<i;++j)if(dir[i]&&dir[j]&&pos[i]==pos[j]){swap(dir[i],dir[j]);++pairs;}}
        auto bm=weighted_barn_exit_meetings(L,cows);ok(bm.time*2==unsigned(t)&&bm.meetings==U(pairs));
        int k=1+rr(4);V b(n);vector<V>a(k,V(k));for(auto&row:a)for(int&x:row)x=rr(2);for(int&x:b)x=rr(k);vector<V>cost(n,V(n,inf));
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(i==j||a[b[i]][b[j]])cost[i][j]=abs(i-j);
        for(int j=0;j<n;++j)for(int i=0;i<n;++i)for(int h=0;h<n;++h)cost[i][h]=min(cost[i][h],cost[i][j]+cost[j][h]);
        auto relay=breed_compatible_line_relay(b,a);ok((cost[0][n-1]==inf&&!relay)||(relay&&*relay==U(cost[0][n-1])));
        V parent(n,-1),leaf(n,1);vector<uint32_t> len(n);for(int i=0;i<n;++i){len[i]=rr(8);if(i){parent[i]=rr(i);leaf[parent[i]]=0;}}
        int up=rr(5),bestCost=inf,bestId=-1;for(int i=0;i<n;++i)if(!leaf[i]||n==1){int sum=0;
            for(int j=0;j<n;++j)if(leaf[j]&&n>1){V ancestor(n);for(int u=i;u>=0;u=parent[u])ancestor[u]=1;
                int f=j;while(!ancestor[f]){sum+=int(len[f])+!leaf[f];f=parent[f];}for(int v=i;v!=f;v=parent[v])sum+=up;}
            if(sum<bestCost){bestCost=sum;bestId=i;}}
        auto dr=directory_base_typing_cost(parent,len,up);ok(dr.cost==U(bestCost)&&dr.directory==bestId);
        vector<uint32_t> steps(n);for(auto&v:steps)v=rr(n+2);auto opposite=opposite_parity_jump_distance(steps);
        for(int i=0;i<n;++i){V depth(n,-1),todo{i};depth[i]=0;int found=-1;for(size_t j=0;j<todo.size();++j){int v=todo[j];
                if((steps[v]^steps[i])&1u){found=depth[v];break;}for(int w:{v+int(steps[v]),v-int(steps[v])})if(w>=0&&w<n&&depth[w]<0){depth[w]=depth[v]+1;todo.push_back(w);}}
            ok(opposite[i]==found);}
        V sp(n),lv;for(int i=0;i<n;++i){sp[i]=rr(n);if(leaf[i])lv.push_back(i);}int maxGet=0;
        do{int count=0;for(size_t i=0;i<lv.size();++i){int v=lv[i];while(v>=0&&v!=sp[i])v=parent[v];count+=v>=0;}maxGet=max(maxGet,count);}while(next_permutation(lv.begin(),lv.end()));
        auto pr=minimum_traversal_potion_route(parent,sp);ok(pr.traversals==int(lv.size())&&pr.collected==maxGet);
        string arrows(n,'R');for(char&c:arrows)if(rr(2))c='L';int limit=rr(20);vector<U>pop=stock;U left=0,right=0;
        for(int p=0;p<limit;++p){vector<U>nxt(n);for(int i=0;i<n;++i){int j=i+(arrows[i]=='L'?-1:1);if(j<0)left+=pop[i];else if(j>=n)right+=pop[i];else nxt[j]+=pop[i];}pop=nxt;}
        auto ar=arrow_line_population(arrows,stock,limit);ok(ar.at==pop&&ar.left_out==left&&ar.right_out==right);
    }
    auto ar=arrow_line_population("RLLR",{2,3,4,5},~U(0));ok(ar.left_out==0&&ar.right_out==5&&ar.at==vector<U>({3,6,0,0}));
    auto f=first_circular_relay_times(vector<U>{~U(0),~U(0)-1},vector<U>{10,0});ok(f==vector<U>({~U(0)-1,~U(0)-1}));
    ok(contested_pasture_placement({{INT32_MIN,7},{INT32_MAX,6}},{0},2)==13);
    cout<<checks<<" independent comparisons passed\n";
}
