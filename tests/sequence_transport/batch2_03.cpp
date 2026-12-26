#include "daily/algorithm/SubdividedRoadBudget.hpp"
#include "daily/algorithm/DestinationDecreasingWalks.hpp"
#include "daily/algorithm/ExactNearestBeaconPaint.hpp"
#include "daily/algorithm/ResidueFareNetwork.hpp"
#include "daily/algorithm/TargetShortestRoadSigns.hpp"
#include "daily/algorithm/ForestDegreeRoadCompletion.hpp"
#include "daily/algorithm/DownhillEnjoymentTrip.hpp"
#include "daily/algorithm/DirectedArcClosureDetours.hpp"
#include "daily/algorithm/RestartDieRoad.hpp"
#include "daily/algorithm/FullTankRefuelHops.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <random>
#include <tuple>
#include <set>
using namespace std;
using namespace eez::daily;
using E=pair<int,int>;
using V=vector<int>;
const int inf=1000000;
vector<V> fw(int n,vector<tuple<int,int,int>> e,bool undir){
    vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;
    for(auto [a,b,w]:e){d[a][b]=min(d[a][b],w);if(undir)d[b][a]=min(d[b][a],w);}
    for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
    return d;
}
int main(){
    mt19937 rng(72031);int checks=0;auto ok=[&](bool v){assert(v);++checks;};auto roll=[&](int n){return int(rng()%n);};
    for(int trial=0;trial<1200;++trial){
        int n=1+roll(7),s=roll(n),t=roll(n),moves=roll(10),mod=1+roll(11);
        vector<E>edges;vector<SubdividedRoad>sub;vector<DistanceWalkRoad>weighted;vector<TankRoad>fuels;
        vector<tuple<int,int,int>> e,unw,split;
        int sz=n;
        for(int i=0;i<11;++i){int u=roll(n),v=roll(n),w=1+roll(5),k=roll(4);if(u==v)continue;
            edges.emplace_back(u,v);e.emplace_back(u,v,w);unw.emplace_back(u,v,1);
            weighted.push_back({u,v,unsigned(w)});fuels.push_back({u,v,unsigned(w)});sub.push_back({u,v,unsigned(k)});
            int z=u;for(int j=0;j<k;++j){split.emplace_back(z,sz,1);z=sz++;}
            split.emplace_back(z,v,1);}
        auto dsub=fw(sz,split,true);ok(subdivided_road_budget(n,sub,s,moves)==size_t(count_if(dsub[s].begin(),dsub[s].end(),[&](int f){return f<=moves;})));
        auto d=fw(n,e,true);
        auto count=[&](auto&&self,int u)->int{if(u==t)return 1;int sum=0;for(auto [a,b]:edges){
            if(b==u)swap(a,b);
            if(a==u&&d[b][t]<d[u][t])sum+=self(self,b);}
            return sum;};
        ok(destination_decreasing_walks(n,weighted,s,t,mod)==unsigned(count(count,s)%mod));
        auto hop=fw(n,unw,true);vector<E>req;for(int i=roll(5);i--;){req.emplace_back(roll(n),roll(n));}
        auto valid=[&](int mask){if(!mask)return false;for(auto [u,k]:req){int best=inf;
            for(int i=0;i<n;++i)if(mask>>i&1)best=min(best,hop[u][i]);
            if(best!=k)return false;}return true;};
        bool exists=false;for(int mask=1;mask<(1<<n);++mask)exists|=valid(mask);
        auto marked=exact_nearest_beacons(n,edges,req);ok(exists==bool(marked));if(marked){int m=0;for(int i=0;i<n;++i)m|=(*marked)[i]<<i;ok(valid(m));}
        vector<uint32_t>a(n),b(n);for(int i=0;i<n;++i){a[i]=rng();b[i]=rng();}
        vector<tuple<int,int,int>>complete;for(int i=0;i<n;++i)for(int j=0;j<n;++j)complete.emplace_back(i,j,(uint64_t(a[i])+b[j])%mod);
        auto fares=residue_fares(a,b,mod,s);auto ref=fw(n,complete,false);
        for(int i=0;i<n;++i)ok(fares[i]==unsigned(ref[s][i]));
        vector<int32_t> h(n);for(auto& x:h)x=roll(15)-7;vector<tuple<int,int,int>>joy;
        for(auto [u,v]:edges){auto wt=[&](int a0,int b0){int delta=h[b0]-h[a0];return delta>0?2*delta:delta;};joy.emplace_back(u,v,wt(u,v));joy.emplace_back(v,u,wt(v,u));}
        auto score=fw(n,joy,false);int who=min_element(score[s].begin(),score[s].end())-score[s].begin();auto best=best_downhill_trip(h,edges,s);
        ok(best.first==-score[s][who]&&best.second==who);
        auto detour=directed_arc_detours(n,edges,s,t);
        for(int i=0;i<int(edges.size());++i){auto f=unw;f.erase(f.begin()+i);int distance=fw(n,f,false)[s][t];ok(detour[i]==(distance>=inf?-1:distance));}
        int cap=roll(8);auto got=full_tank_refuels(n,fuels,cap);vector<V>state(n,V(cap+1,inf));state[s][cap]=0;
        for(int iter=0;iter<n*(cap+1);++iter){bool change=false;
            auto relax=[&](int&x,int y){if(y<x){x=y;change=true;}};
            for(int u=0;u<n;++u)for(int f=0;f<=cap;++f){relax(state[u][cap],state[u][f]+1);
                for(auto [a0,b0,w]:e){if(b0==u)swap(a0,b0);if(a0==u&&f>=w)relax(state[b0][f-w],state[u][f]);}}
            if(!change)break;}
        for(int i=0;i<n;++i){int v=*min_element(state[i].begin(),state[i].end());ok(got[s][i]==(v==inf?-1:v));}
    }
    for(int trial=0;trial<800;++trial){
        int n=1+roll(5),s=roll(n),t=roll(n),target=roll(7);vector<AdjustableRoad> e;int unknown=0;
        for(int i=0;i<5;++i){int w=(unknown<3&&roll(2)==0)?0:1+roll(8);unknown+=w==0;e.push_back({roll(n),roll(n),unsigned(w)});}
        auto calc=[&](const vector<uint64_t>&w){vector<tuple<int,int,int>>x;for(int i=0;i<int(e.size());++i)x.emplace_back(e[i].u,e[i].v,w[i]);return fw(n,x,true)[s][t];};
        vector<uint64_t>w(e.size());auto search=[&](auto&& self,int i)->bool{if(i==int(e.size()))return calc(w)==target;
            if(e[i].fare){w[i]=e[i].fare;return self(self,i+1);}for(int k=1;k<=target+1;++k){w[i]=k;if(self(self,i+1))return true;}return false;};
        bool can=search(search,0);auto answer=fit_shortest_road_length(n,e,s,t,target);ok(can==bool(answer));if(answer){ok(calc(*answer)==target);for(int i=0;i<int(e.size());++i)ok((*answer)[i]>0&&(!e[i].fare||(*answer)[i]==e[i].fare));}
    }
    for(int trial=0;trial<800;++trial){
        int n=1+roll(5);vector<E> all,e;V degree(n);
        for(int i=0;i<n;++i)for(int j=0;j<i;++j)all.emplace_back(j,i);
        int fixed=all.empty()?0:(roll(1<<all.size())&roll(1<<all.size()));
        for(int i=0;i<int(all.size());++i)if(fixed>>i&1)e.push_back(all[i]);
        for(int i=0;i<2*(n-1);++i)++degree[roll(n)];
        auto valid=[&](const vector<E>&edges){if(int(edges.size())!=n-1)return false;V got(n);vector<tuple<int,int,int>>x;
            for(auto [u,v]:edges){++got[u];++got[v];x.emplace_back(u,v,1);}
            auto d=fw(n,x,true);return got==degree&&count(d[0].begin(),d[0].end(),inf)==0;};
        bool exists=false;for(int mask=0;mask<(1<<all.size());++mask)if((mask&fixed)==fixed&&std::popcount(unsigned(mask))==n-1){
            vector<E>z;for(int i=0;i<int(all.size());++i)if(mask>>i&1)z.push_back(all[i]);if(valid(z)){exists=true;break;}}
        auto built=complete_road_forest(degree,e);ok(exists==bool(built));if(built){e.insert(e.end(),built->begin(),built->end());ok(valid(e));}
    }
    for(int n=1;n<=9;++n)for(int mask=0;mask<(1<<(n-1));++mask)for(int f=1;f<=n+2;++f){
        V trap(n);for(int i=1;i<n;++i)trap[i]=(mask>>(i-1))&1;
        // Solve the original expectation equations by dense Gaussian elimination,
        // not the excursion recurrence used by the implementation.
        vector<vector<long double>>a(n,vector<long double>(n+1));
        for(int i=0;i<n;++i){a[i][i]=1;if(trap[i]){a[i][0]-=1;continue;}
            a[i][n]=1;for(int j=1;j<=f&&i+j<n;++j)a[i][i+j]-=1.L/f;}
        bool sing=false;for(int j=0;j<n;++j){int p=j;for(int k=j+1;k<n;++k)if(abs(a[k][j])>abs(a[p][j]))p=k;
            if(abs(a[p][j])<1e-15L){sing=true;break;}swap(a[p],a[j]);long double v=a[j][j];for(int k=j;k<=n;++k)a[j][k]/=v;
            for(int i=0;i<n;++i)if(i!=j){v=a[i][j];for(int k=j;k<=n;++k)a[i][k]-=v*a[j][k];}}
        auto val=restart_die_road(trap,f);ok(sing==!val);if(val)ok(abs(*val-a[0][n])<1e-9L*max(1.L,*val));
    }
    cout<<checks<<" independent checks\n";
}
