#include "daily/algorithm/PeriodicForcedFlightFares.hpp"
#include "daily/algorithm/DiscountStoreRoundTrip.hpp"
#include "daily/algorithm/ParallelWindowServicePlan.hpp"
#include "daily/algorithm/OneExpressTicketRoute.hpp"
#include "daily/algorithm/TotalRoadDistanceShortcut.hpp"
#include "daily/algorithm/TransitTransferStationMedian.hpp"
#include "daily/algorithm/WalkingSubwayTransfers.hpp"
#include "daily/algorithm/HotelOvernightDrivingPlan.hpp"
#include "daily/algorithm/UnrestrictedRoadWalkCounts.hpp"
#include "daily/algorithm/SharedIdentifierTreeWitness.hpp"
#include <iostream>
#include <random>
#include <set>
#include <cassert>
#include <bit>
using namespace std;using namespace eez::daily;
mt19937 rng(782911);int R(int n){return int(rng()%n);} int checks=0;void ck(bool x){++checks;assert(x);}
const int inf=1000000;
template<typename T> auto floyd(vector<vector<T>> d){int n=int(d.size());for(int k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return d;}
void flights(){
    using A=PeriodicForcedFlightFares;
    for(int z=0;z<800;++z){int n=2+R(4),s=R(n),t=R(n),days=R(7);vector<A::Arc>a;
        for(int u=0;u<n;++u)for(int v=0;v<n;++v)if(v!=u&&R(2)){vector<uint32_t> f(1+R(4));for(auto&x:f)x=unsigned(R(6));a.push_back({u,v,f});}
        int best=inf;auto dfs=[&](auto&&self,int day,int v,int cost)->void{if(day==days){if(v==t)best=min(best,cost);return;}for(auto& e:a)if(e.from==v){int w=e.fare[day%e.fare.size()];if(w)self(self,day+1,e.to,cost+w);}};
        dfs(dfs,0,s,0);auto r=A::minimum(n,a,s,t,days);ck(r?*r==unsigned(best):best==inf);
    }
}
void shops(){
    using A=DiscountStoreRoundTrip;
    for(int z=0;z<500;++z){int n=1+R(7),s=R(n);vector<A::Road> roads;vector<vector<int>> d(n,vector<int>(n,inf));for(int v=0;v<n;++v)d[v][v]=0;
        for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(R(2)){int w=R(9);roads.push_back({i,j,unsigned(w)});d[i][j]=d[j][i]=w;}
        d=floyd(d);vector<A::Deal> deals;vector<int> value(n);for(int i=R(9);i--;){int u=R(n),w=R(14);deals.push_back({u,unsigned(w)});value[u]+=w;}
        int best=0;auto dfs=[&](auto&&self,int v,int seen,int net)->void{best=max(best,net-d[v][s]);for(int w=0;w<n;++w)if(!(seen>>w&1)&&value[w]&&d[v][w]!=inf)self(self,w,seen|(1<<w),net+value[w]-d[v][w]);};dfs(dfs,s,1<<s,value[s]);
        ck(A::maximum(n,roads,s,deals)==unsigned(best));
    }
}
void windows(){
    using A=ParallelWindowServicePlan;
    for(int z=0;z<650;++z){int n=R(5),m=R(4),t=1+R(5);vector<A::Job> jobs(n);for(auto&[a,b,d]:jobs){a=R(t+1);b=a+R(t-a+1);d=R(4);}
        vector<int> load(t);
        auto dfs=[&](auto&&self,int i)->bool{if(i==n)return true;auto[a,b,d]=jobs.at(static_cast<size_t>(i));for(int mask=0;mask<(1<<(b-a));++mask)if(popcount(unsigned(mask))==d){
            bool ok=true;for(int j=a;j<b;++j)if((mask>>(j-a)&1)&&++load[j]>m)ok=false;
            if(ok && self(self,i+1)) return true;
            for(int j=a;j<b;++j)if(mask>>(j-a)&1)--load[j];
        }
        return false;};
        bool possible=dfs(dfs,0);auto r=A::assign(jobs,m);ck(bool(r)==possible);
        if(r){fill(load.begin(),load.end(),0);ck(int(r->size())==n);for(int i=0;i<n;++i){int last=jobs[i].release,sum=0;for(auto[a,b]:(*r)[i]){ck(last<=a&&a<b&&b<=jobs[i].deadline);last=b;sum+=b-a;for(int j=a;j<b;++j)ck(++load[j]<=m);}ck(sum==jobs[i].amount);}}
    }
}
void express(){
    using A=OneExpressTicketRoute;
    for(int tr=0;tr<650;++tr){int n=1+R(6),s=R(n),t=R(n);vector<A::Edge>a,b;vector<vector<int>> d(2*n,vector<int>(2*n,inf)),ordinary(n,vector<int>(n,inf));
        for(int i=0;i<n*2;++i)d[i][i]=0;
        for(int j=R(18);j--;){int u=R(n),v=R(n),w=R(9);
            if(R(2)){a.push_back({u,v,unsigned(w)});ordinary[u][v]=ordinary[v][u]=min(ordinary[u][v],w);for(int off:{0,n})d[u+off][v+off]=d[v+off][u+off]=min(d[u+off][v+off],w);}
            else{b.push_back({u,v,unsigned(w)});d[u][v+n]=min(d[u][v+n],w);d[v][u+n]=min(d[v][u+n],w);}
        }
        d=floyd(d);int best=min(d[s][t],d[s][t+n]);auto r=A::shortest(n,a,b,s,t);
        ck(r?r->time==unsigned(best):best==inf);if(!r)continue;
        ck(r->stations.front()==s&&r->stations.back()==t);
        if(r->ticket<0){int cost=0;for(size_t j=1;j<r->stations.size();++j)cost+=ordinary[r->stations[j-1]][r->stations[j]];ck(cost==best&&r->board==-1);}
        else{auto e=b.at(r->ticket);bool valid=false;for(size_t cut=1;cut<r->stations.size();++cut){int x=r->stations[cut-1],y=r->stations[cut];if(x!=r->board||!((x==e.u&&y==e.v)||(x==e.v&&y==e.u)))continue;int cost=e.time;for(size_t j=1;j<r->stations.size();++j)if(j!=cut)cost+=ordinary[r->stations[j-1]][r->stations[j]];if(cost==best)valid=true;}ck(valid);}
    }
}
void shortcuts(){
    using A=TotalRoadDistanceShortcut;
    for(int tr=0;tr<300;++tr){int n=1+R(7);vector<A::Point>p(n);for(auto&[x,y]:p){x=R(17)-8;y=R(17)-8;}
        vector<pair<int,int>>roads;vector<vector<long double>> d(n,vector<long double>(n,1e15L));auto length=[&](int i,int j){return hypotl(p[i].first-p[j].first,p[i].second-p[j].second);};
        auto add=[&](int i,int j){d[i][j]=d[j][i]=length(i,j);roads.emplace_back(i,j);};
        for(int i=0;i<n;++i){d[i][i]=0;if(i)add(i,R(i));}
        for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(R(4)==0)add(i,j);
        auto sum=[&](const auto& x){auto f=floyd(x);long double total=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)total+=f[i][j];return total;};
        long double before=sum(d),best=1,bl=1e15;int u=-1,v=-1;
        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(d[i][j]>1e14){auto e=d;long double l=length(i,j);e[i][j]=e[j][i]=l;long double gain=before-sum(e);if(gain>1+1e-10L&&(gain>best+1e-10L||(abs(gain-best)<1e-10L&&l<bl-1e-10L))){best=gain;bl=l;u=i;v=j;}}
        auto r=A::choose(p,roads);ck(r?r->u==u&&r->v==v&&abs(r->saving-best)<1e-9L:u==-1);
    }
}
void station(){
    for(int tr=0;tr<700;++tr){int n=1+R(7);vector<vector<int>> l(R(6));vector<set<int>> membership(n);vector<vector<int>>d(n,vector<int>(n,inf));
        for(int i=0;i<n;++i)d[i][i]=0;
        for(int i=0;i<int(l.size());++i){auto& a=l[i];a.resize(R(9));int prev=-1;for(int&v:a){v=R(n);membership[v].insert(i);if(prev!=-1&&prev!=v)d[prev][v]=d[v][prev]=1;prev=v;}}
        d=floyd(d);int ans=-1,best=inf;for(int i=0;i<n;++i)if(membership[i].size()>1){int sum=0;for(int j=0;j<n;++j)if(membership[j].size()>1)sum+=d[i][j];if(sum<best){best=sum;ans=i;}}
        auto r=TransitTransferStationMedian::best(n,l);ck(r?r->station==ans&&r->sum==best:ans==-1);
    }
}
void metro(){
    using A=WalkingSubwayTransfers;using F=long double;
    for(int tr=0;tr<400;++tr){auto pt=[](){return A::Point{R(19)-9,R(19)-9};};auto s=pt(),t=pt();int slow=1+R(5),fast=1+R(10);
        vector<vector<A::Point>>l(R(5));vector<A::Point>p{s,t};vector<pair<int,int>> train;
        for(auto& line:l){int prev=-1;for(int h=R(5);h--;){line.push_back(pt());int i=int(p.size());p.push_back(line.back());if(prev>=0)train.emplace_back(prev,i);prev=i;}}
        int n=int(p.size());vector<vector<F>> d(n,vector<F>(n));auto len=[&](int a,int b){return hypotl(p[a].first-p[b].first,p[a].second-p[b].second);};
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=len(i,j)/slow;
        for(auto[i,j]:train)d[i][j]=d[j][i]=min(d[i][j],len(i,j)/fast);
        ck(abs(floyd(d)[0][1]-A::time(s,t,l,slow,fast))<1e-10L);
    }
}
void hotels(){
    using A=HotelOvernightDrivingPlan;
    for(int tr=0;tr<500;++tr){int n=1+R(7),s=R(n),t=R(n),lim=R(7);vector<int>h;vector<bool>hotel(n);for(int v=0;v<n;++v)if(R(2)){h.push_back(v);hotel[v]=true;}
        vector<A::Road>a;vector<vector<pair<int,int>>>g(n);vector<vector<int>> ds(n,vector<int>(n,inf));for(int j=0;j<n;++j)ds[j][j]=0;
        for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(R(2)){int w=R(8);a.push_back({i,j,unsigned(w)});g[i].emplace_back(j,w);g[j].emplace_back(i,w);ds[i][j]=ds[j][i]=w;}
        ds=floyd(ds);vector<vector<int>> d(n,vector<int>(lim+1,inf));d[s][0]=0;
        for(int k=0;k<n*(lim+1);++k)for(int v=0;v<n;++v)for(int used=0;used<=lim;++used){
            if(hotel[v])d[v][0]=min(d[v][0],d[v][used]+1);
            for(auto[j,w]:g[v])if(used+w<=lim)d[j][used+w]=min(d[j][used+w],d[v][used]);}
        int best=*min_element(d[t].begin(),d[t].end());auto r=A::stops(n,a,s,t,h,lim);ck(r?int(r->size())==best:best==inf);
        if(r){int prev=s;for(int v:*r){ck(hotel[v]&&ds[prev][v]<=lim);prev=v;}ck(ds[prev][t]<=lim);}
    }
}
void counts(){
    using A=UnrestrictedRoadWalkCounts;
    for(int tr=0;tr<600;++tr){int n=1+R(6),mod=1+R(12);vector<pair<int,int>>e;for(int h=R(12);h--;){int a=R(n),b=R(n);e.emplace_back(a,b);}
        auto r=A::table(n,e,mod);
        for(int s=0;s<n;++s){vector<unsigned long long> ways(n);ways[s]=1;vector<int> finite(n);vector<bool> endless(n);
            for(int len=1;len<=3*n;++len){vector<unsigned long long> v(n);for(auto[a,b]:e)v[b]+=ways[a];ways.swap(v);for(int j=0;j<n;++j){if(len<n)finite[j]=(finite[j]+ways[j])%mod;else if(ways[j])endless[j]=true;}}
            for(int j=0;j<n;++j)ck(r[s][j].infinite==endless[j]&&(endless[j]||r[s][j].count==unsigned(finite[j])));
        }
    }
}
void ids(){
    using A=SharedIdentifierTreeWitness;
    for(int tr=0;tr<500;++tr){int n=R(9);vector<vector<int64_t>> l(n);for(auto& row:l)for(int i=R(5);i--;)row.push_back(R(9)-4);
        vector<vector<int>>d(n,vector<int>(n,inf));for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(i==j)d[i][j]=0;for(auto x:l[i])for(auto y:l[j])if(x==y)d[i][j]=1;}d=floyd(d);bool ok=n==0||*max_element(d[0].begin(),d[0].end())<inf;
        auto z=A::build(l);ck(bool(z)==ok);if(z){ck(z->size()==(n?unsigned(n-1):0));UnionFind u(n);for(auto[a,b,x]:*z){ck(u.merge(a,b));ck(find(l[a].begin(),l[a].end(),x)!=l[a].end()&&find(l[b].begin(),l[b].end(),x)!=l[b].end());}}
    }
}
int main(){flights();shops();windows();express();shortcuts();station();metro();hotels();counts();ids();cout<<checks<<" independent oracle comparisons\n";}
