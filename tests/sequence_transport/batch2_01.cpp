#include "daily/algorithm/FirstDeparturePassenger.hpp"
#include "daily/algorithm/ReciprocalDelayRoute.hpp"
#include "daily/algorithm/ForwardStationClosures.hpp"
#include "daily/algorithm/MovableHubStops.hpp"
#include "daily/algorithm/TemporaryTreeShortcutWalk.hpp"
#include "daily/algorithm/FuelCountedCityWalks.hpp"
#include "daily/algorithm/DegradingTireRace.hpp"
#include "daily/algorithm/WeightedFifoServerDispatch.hpp"
#include "daily/algorithm/CalendarRidePasses.hpp"
#include "daily/algorithm/RepeatingRobotFootprint.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <numeric>
#include <string>
using namespace eez::daily;
using V=std::vector<int>;using P=std::pair<int,int>;using E=std::vector<P>;
static std::mt19937 rng(1202701);
static int rnd(int k){return int(rng()%static_cast<unsigned>(k));}
static int checks=0;
static void eq(bool b){assert(b);++checks;}
static V graph_distance(int n,const E& e,int s,int skip=-1,bool directed=false) {
    V d(n,-1); if(s==skip)return d;
    d[s]=0;
    // Bellman-Ford, not the sweep routines being checked.
    for(int k=1;k<n;++k)for(auto [u,v]:e)if(u!=skip&&v!=skip){
        if(d[u]>=0&&(d[v]==-1||d[v]>d[u]+1))d[v]=d[u]+1;
        if(!directed && d[v]>=0&&(d[u]==-1||d[u]>d[v]+1))d[u]=d[v]+1;
    }
    return d;
}
static void timetable() {
    for(int trial=0;trial<150;++trial){
        int n=1+rnd(6),m=rnd(18);std::vector<PassengerTrip>a;
        for(int i=0;i<m;++i){int d=rnd(16)-3;a.push_back({rnd(n),rnd(n),d,d+1+rnd(5)});}
        FirstDeparturePassenger index(n,a);
        for(int s=0;s<n;++s)for(int t=-3;t<15;++t)for(int z=t;z<=19;++z){
            int v=s,now=t,on=-1;
            for(;;){
                int best=-1;
                for(int i=0;i<m;++i)if(a[i].from==v&&a[i].depart>=now&&a[i].depart<z&&
                    (best==-1||a[i].depart<a[best].depart))best=i;
                if(best==-1)break;
                if(a[best].arrive>=z){on=best;v=-1;break;}
                v=a[best].to;now=static_cast<int>(a[best].arrive);
            }
            auto actual=index.observe(s,t,z);eq(actual.station==v&&actual.trip==on);
        }
    }
}
static void rush() {
    for(int trial=0;trial<500;++trial){
        int n=1+rnd(5),m=rnd(10),start=rnd(5);std::vector<ReciprocalDelayArc>a;
        for(int i=0;i<m;++i)a.push_back({rnd(n),rnd(n),rnd(6),rnd(33)});
        // Expand integer time with one-step wait edges; close all zero-cost edges at each time.
        constexpr int H=180;std::vector<V> active(H+1,V(n));active[start][0]=1;V earliest(n,-1);
        for(int t=start;t<=H;++t){
            for(int k=0;k<n;++k)for(auto [u,v,c,d]:a)if(active[t][u]){
                int end=t+c+d/(t+1);if(end<=H)active[end][v]=1;
            }
            for(int v=0;v<n;++v)if(active[t][v]){
                if(earliest[v]<0)earliest[v]=t;
                if(t<H)active[t+1][v]=1;
            }
        }
        auto actual=reciprocal_delay_arrival(n,a,0,start);
        for(int v=0;v<n;++v)eq(actual[v]==earliest[v]);
    }
    for(int d=0;d<=600;++d)for(int start=0;start<35;++start){
        std::vector<ReciprocalDelayArc>a{{0,1,3,d}};int b=100000;
        for(int x=start;x<start+d+2;++x)b=std::min(b,x+3+d/(x+1));
        eq(reciprocal_delay_arrival(2,a,0,start)[1]==b);
    }
}
static void closures_and_hub(){
    for(int trial=0;trial<2500;++trial){
        int n=1+rnd(9);E e;
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!rnd(4))e.emplace_back(i,j);
        auto a=forward_station_closures(n,e);
        for(int k=0;k<n;++k)eq(a[k]==graph_distance(n,e,0,k,true).back());
        V loose;for(int i=0;i<n;++i)if(!rnd(3))loose.push_back(i);
        int s=rnd(n),t=rnd(n);V b=movable_hub_stops(n,e,loose,s,t);
        for(int k=0;k<n;++k){E augmented=e;for(int v:loose)augmented.emplace_back(v,k);
            eq(b[k]==graph_distance(n,augmented,s)[t]);}
    }
}
static void shortcut(){
    for(int trial=0;trial<100;++trial){
        int n=2+rnd(8);E e;for(int i=1;i<n;++i)e.emplace_back(i,rnd(i));
        HeavyLightDecomposition tree(n,e);
        for(int it=0;it<10;++it){
            int a=rnd(n),b=(a+1+rnd(n-1))%n,s=rnd(n);E aug=e;aug.emplace_back(a,b);
            V q(n);q[s]=1;
            for(int k=0;k<=18;++k){
                for(int t=0;t<n;++t)eq(temporary_tree_shortcut_walk(tree,a,b,s,t,k)==bool(q[t]));
                V next(n);for(auto [u,v]:aug){next[v]|=q[u];next[u]|=q[v];}q=next;
            }
        }
    }
}
static void fuel() {
    for(int it=0;it<5000;++it){
        int n=1+rnd(8),F=rnd(25),s=rnd(n),t=rnd(n);std::uint32_t mod=it%3?1+rnd(301):UINT32_MAX;
        V x(n);std::iota(x.begin(),x.end(),-4);for(int i=1;i<n;++i)x[i]=x[i-1]+1+rnd(4);
        std::shuffle(x.begin(),x.end(),rng);std::vector<std::vector<std::uint32_t>> d(F+1,std::vector<std::uint32_t>(n));
        for(int k=0;k<=F;++k)for(int v=0;v<n;++v){
            std::uint64_t z=v==t;
            for(int w=0;w<n;++w)if(v!=w&&std::abs(x[w]-x[v])<=k)z+=d[k-std::abs(x[w]-x[v])][w];
            d[k][v]=z%mod;
        }
        eq(fuel_counted_city_walks(x,s,t,F,mod)==d[F][s]);
    }
}
static void tires() {
    for(int it=0;it<1500;++it){
        int types=1+rnd(3),laps=rnd(8),change=rnd(12);
        E input;for(int j=0;j<types;++j)input.emplace_back(1+rnd(6),2+rnd(4));
        auto rec=[&](auto&& self,int done,int current,int next_time)->int{
            if(done==laps)return 0;
            int best=99999999;
            if(current>=0)best=next_time+self(self,done+1,current,next_time*input[current].second);
            for(int j=0;j<types;++j){auto [f,r]=input[j];
                best=std::min(best,(done?change:0)+f+self(self,done+1,j,f*r));}
            return best;
        };
        eq(degrading_tire_race(input,change,laps)==rec(rec,0,-1,0));
    }
}
static void dispatch(){
    for(int it=0;it<2000;++it){
        int n=1+rnd(7),m=rnd(24);V weights(n);for(int& v:weights)v=rnd(9)-4;
        std::vector<std::pair<std::uint32_t,std::uint32_t>> jobs;int t=0;
        for(int j=0;j<m;++j){t+=rnd(3);jobs.emplace_back(t,rnd(7));}
        auto a=weighted_fifo_dispatch(weights,jobs);
        V avail(n);int clock=0;
        for(int i=0;i<m;++i){auto [ready,z]=jobs[i];clock=std::max(clock,static_cast<int>(ready));
            while(*std::min_element(avail.begin(),avail.end())>clock)++clock;
            int chosen=-1;for(int j=0;j<n;++j)if(avail[j]<=clock&&(chosen<0||weights[j]<weights[chosen]))chosen=j;
            eq(a[i].server==chosen&&a[i].start==static_cast<unsigned>(clock));avail[chosen]=clock+z;}
    }
}
static void passes(){
    for(int it=0;it<2500;++it){int n=rnd(8),types=1+rnd(4);V days(n);int v=-6;
        for(int& x:days){v+=1+rnd(3);x=v;}E p;for(int i=0;i<types;++i)p.emplace_back(1+rnd(6),rnd(9));
        V brute(1<<n,100000);brute[0]=0;
        for(int mask=0;mask<(1<<n);++mask)for(int i=0;i<n;++i)for(auto [d,c]:p){
            int z=mask;for(int j=i;j<n&&days[j]<days[i]+d;++j)z|=1<<j;
            brute[z]=std::min(brute[z],brute[mask]+c);
        }
        auto a=calendar_ride_passes(days,p);eq(a.cost==brute.back());V cover(n);int price=0;
        for(auto [i,j]:a.buys){auto [d,c]=p.at(j);price+=c;
            for(int k=i;k<n&&days[k]<days[i]+d;++k)cover[k]=1;}
        eq(price==a.cost&&std::find(cover.begin(),cover.end(),0)==cover.end());
    }
}
static void footprint(){
    for(int l=0,pw=1;l<=8;++l,pw*=3)for(int c=0;c<pw;++c){
        std::string cmd(l,'G');int z=c;for(char& ch:cmd){ch="GLR"[z%3];z/=3;}
        int dx=0,dy=1,x=0,y=0;std::set<P> seen;
        bool returned=false; for(int k=0;k<16;++k){
            seen.emplace(x,y);
            for(char ch:cmd){
                if(ch=='G'){x+=dx;y+=dy;seen.emplace(x,y);}
                else if(ch=='L'){int ox=dx;dx=-dy;dy=ox;}
                else{int ox=dx;dx=dy;dy=-ox;}
            }
            if(x==0&&y==0&&dx==0&&dy==1)returned=true;
        }
        auto a=repeating_robot_footprint(cmd);eq(bool(a)==returned);
        if(a){int xmin=0,ymin=0,xmax=0,ymax=0;
            for(auto [u,v]:seen){xmin=std::min(xmin,u);xmax=std::max(xmax,u);ymin=std::min(ymin,v);ymax=std::max(ymax,v);}
            eq(a->xmin==xmin&&a->xmax==xmax&&a->ymin==ymin&&a->ymax==ymax);}
    }
}
int main(){timetable();rush();closures_and_hub();shortcut();fuel();tires();dispatch();passes();footprint();
    std::cout<<checks<<" transport assertions passed\n";}
