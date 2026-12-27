#include "daily/algorithm/CircularOneTimePrizeWalk.hpp"
#include "daily/algorithm/LineShortcutDistanceHistogram.hpp"
#include "daily/algorithm/CyclicSuccessorWalkPrize.hpp"
#include "daily/algorithm/ForbiddenRoadJourneyCounts.hpp"
#include "daily/algorithm/LeafJoinedStarDepots.hpp"
#include "daily/algorithm/UniqueFarthestRoadNetworks.hpp"
#include "daily/algorithm/MonochromeLeafTreeRegions.hpp"
#include "daily/algorithm/InheritedSwingReach.hpp"
#include "daily/algorithm/TwoDepotTimetableStocks.hpp"
#include "daily/algorithm/LastCircularStationVisitors.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <tuple>
using namespace std;using namespace eez::daily;using G=vector<vector<int>>;using E=pair<int,int>;mt19937 rng(19030);int checked=0;
int R(int n){return int(rng()%n);}void ck(bool b){assert(b);++checked;}
vector<int> dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}return d;}
void rewards(){using P=CircularOneTimePrizeWalk;for(int t=0;t<1200;++t){int n=R(7);vector<P::Stop>a;vector<int>x{0},val{0};
        for(int i=0;i<n;++i){x.push_back(x.back()+1+R(5));val.push_back(R(14));a.emplace_back(x.back(),val.back());}int c=x.back()+1+R(5),total=n+1,ans=0;
        vector<vector<int>>d(1<<total,vector<int>(total,1<<27));using State=tuple<int,int,int>;priority_queue<State,vector<State>,greater<State>>q;q.emplace(0,1,0);d[1][0]=0;
        while(!q.empty()){auto [time,mask,u]=q.top();q.pop();if(d[mask][u]!=time)continue;int s=0;for(int i=1;i<total;++i)if(mask>>i&1)s+=val[i];ans=max(ans,s-time);
            for(int step:{1,-1}){int v=(u+step+total)%total;int w=step==1?(x[v]-x[u]+c)%c:(x[u]-x[v]+c)%c,mm=mask|(1<<v);
                if(d[mm][v]>time+w){d[mm][v]=time+w;q.emplace(time+w,mm,v);}}}
        ck(P::solve(c,a)==ans);}
    for(int n=1;n<=22;++n)for(int x=0;x<n;++x)for(int y=0;y<n;++y){G g(n);for(int j=1;j<n;++j){g[j-1].push_back(j);g[j].push_back(j-1);}g[x].push_back(y);g[y].push_back(x);vector<int64_t>a(n);
        for(int i=0;i<n;++i){auto d=dist(g,i);for(int j=i+1;j<n;++j)++a[d[j]];}ck(a==LineShortcutDistanceHistogram::solve(n,x,y));}
    for(int t=0;t<3500;++t){int n=1+R(13),k=1+R(130);vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);vector<int32_t>v(n);for(auto&x:v)x=R(25)-12;
        int64_t best=INT64_MIN;for(int s=0;s<n;++s){int64_t score=0;int u=s;for(int i=0;i<k;++i){u=p[u];score+=v[u];best=max(best,score);}}ck(best==CyclicSuccessorWalkPrize::solve(p,v,k));}
    vector<int>p{0};vector<int32_t>v{INT32_MAX};ck(CyclicSuccessorWalkPrize::solve(p,v,UINT32_MAX)==int64_t(INT32_MAX)*UINT32_MAX);
}
void graphs(){for(int t=0;t<2400;++t){int n=1+R(9),s=R(n),k=R(9),mod=t%23==0?INT32_MAX:1+R(61);vector<E>e;G ok(n);for(int u=0;u<n;++u)for(int v=0;v<u;++v){if(R(2))e.emplace_back(u,v);else{ok[u].push_back(v);ok[v].push_back(u);}}
        vector<int>a(n);a[s]=1%mod;for(int i=0;i<k;++i){vector<int>b(n);for(int v=0;v<n;++v)for(int x:ok[v])b[x]=int((int64_t(b[x])+a[v])%mod);a.swap(b);}ck(a==ForbiddenRoadJourneyCounts::solve(n,e,s,k,mod));}
    for(int n=2;n<=6;++n){vector<E>es;for(int i=1;i<n;++i)for(int j=0;j<i;++j)es.emplace_back(i,j);int cnt=0;
        for(int mask=0;mask<(1<<es.size());++mask){G g(n);for(size_t j=0;j<es.size();++j)if(mask>>j&1){auto[a,b]=es[j];g[a].push_back(b);g[b].push_back(a);}auto d=dist(g,0);
            bool ok=true;for(int i=0;i<n-1;++i)if(d[i]<0||d[i]>=d.back())ok=false;cnt+=ok;}
        for(int mod:{1,2,6,35,97,1000,INT32_MAX})ck(cnt%mod==UniqueFarthestRoadNetworks::count(n,mod));}
}
void regions(){for(int t=0;t<2200;++t){int n=1+R(10);vector<int>p(n,-1),c(n);G g(n);for(int i=1;i<n;++i){int v=R(i);p[i]=v;g[i].push_back(v);g[v].push_back(i);}for(int&i:c)i=R(4)-1;
        vector<int> centers;int ans=0;for(int mask=1;mask<(1<<n);++mask){bool star=true;int edges=0,leafC=-5;bool mono=true;for(int i=0;i<n;++i){int deg=0;for(int j:g[i])deg+=(mask>>j&1);bool in=mask>>i&1;
                if(in){if(deg||g[i].size()<2)star=false;edges+=deg;if(deg==1){if(leafC!=-5&&leafC!=c[i])mono=false;leafC=c[i];}}
                else if(deg!=1||g[i].size()>2)star=false;}
            if(star)centers.push_back(mask);
            if(mono&&edges/2==int(popcount(unsigned(mask)))-1)++ans;}
        auto a=LeafJoinedStarDepots::solve(p);ck(centers.size()<=1&&bool(a)==!centers.empty());if(a){int m=0;for(int i:a->centers)m|=1<<i;ck(m==centers[0]);
            for(int i=0;i<n;++i)ck((m>>i&1)?a->owner[i]==i:(find(g[i].begin(),g[i].end(),a->owner[i])!=g[i].end()&&(m>>a->owner[i]&1)));}
        int mod=1+R(60);ck(ans%mod==MonochromeLeafTreeRegions::count(p,c,mod));}
}
void routes(){for(int t=0;t<2500;++t){int n=1+R(10),x=0;vector<InheritedSwingReach::Support>s;for(int i=0;i<n;++i){x+=1+R(5);s.emplace_back(x,i?1+R(17):x+R(5));}uint64_t goal=x+1+R(10);
        set<pair<int,uint64_t>>seen;vector<pair<int,uint64_t>>q{{0,s[0].first}};bool ans=false;for(size_t i=0;i<q.size();++i){auto[u,r]=q[i];if(s[u].first+r>=goal)ans=true;
            for(int v=0;v<n;++v){auto delta=max(s[u].first,s[v].first)-min(s[u].first,s[v].first);auto nn=make_pair(v,min(delta,s[v].second));if(delta>0&&delta<=r&&seen.insert(nn).second)q.push_back(nn);}}
        ck(ans==InheritedSwingReach::reaches(s,goal));}
    for(int t=0;t<800;++t){using P=TwoDepotTimetableStocks;vector<P::Trip>a;int n=R(8);uint32_t turn=R(4);for(int i=0;i<n;++i){uint32_t d=R(10);a.push_back({R(2),d,d+1+R(4)});}
        sort(a.begin(),a.end(),[](auto x,auto y){return x.depart<y.depart;});vector<pair<int,uint32_t>>cars;int m0=n,m1=n;
        auto dfs=[&](auto&& rec,int i,int c0,int c1)->void{if(i==n){m0=min(m0,c0);m1=min(m1,c1);return;}auto [s,d,f]=a[i];for(size_t j=0;j<cars.size();++j){auto old=cars[j];if(old.first==s&&old.second<=d){cars[j]={1-s,f+turn};rec(rec,i+1,c0,c1);cars[j]=old;}}
            cars.emplace_back(1-s,f+turn);rec(rec,i+1,c0+(s==0),c1+(s==1));cars.pop_back();};dfs(dfs,0,0,0);
        auto v=P::minimum(a,turn);ck(v[0]==m0&&v[1]==m1);}
    for(int t=0;t<3600;++t){using P=LastCircularStationVisitors;int n=1+R(10),m=R(11),k=R(41);vector<P::Guest>a;for(int i=0;i<m;++i)a.push_back({R(n),bool(R(2))});vector<vector<int>>last(n,vector<int>(m,-1));vector<int>ans(m);
        for(int j=0;j<=k;++j)for(int i=0;i<m;++i){auto [v,dir]=a[i];int x=((v+(dir?j:-j))%n+n)%n;last[x][i]=j;}
        for(auto& row:last)if(m){int z=*max_element(row.begin(),row.end());for(int i=0;i<m;++i)if(z>=0&&row[i]==z)++ans[i];}
        ck(ans==P::count(n,a,k));}
}
int main(){rewards();graphs();regions();routes();cout<<checked<<" independent oracle comparisons\n";}