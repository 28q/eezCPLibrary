#include "daily/algorithm/NoWaitDagMeetingTime.hpp"
#include "daily/algorithm/TreeRouteXorPairProfile.hpp"
#include "daily/algorithm/ListedThreeColorTreeStations.hpp"
#include "daily/algorithm/UniformSuccessorStationColors.hpp"
#include "daily/algorithm/SpacetimeOneShotPickups.hpp"
#include "daily/algorithm/BackwardTimeFlightArrivals.hpp"
#include "daily/algorithm/FirstVisitWeightedTreeService.hpp"
#include "daily/algorithm/LastGroupMemberDispatch.hpp"
#include "daily/algorithm/AlternatingPhaseParticlePairs.hpp"
#include "daily/algorithm/MovingLaneFrontlineObservation.hpp"
#include <cassert>
#include <bit>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;mt19937 rng(3301);int checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}
void graph(){for(int t=0;t<1200;++t){int n=2+R(7),lim=R(18);using P=NoWaitDagMeetingTime;vector<P::Road>e;vector<vector<P::Road>>g(n);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(2)){P::Road r{i,j,R(8),R(8)};e.push_back(r);g[i].push_back(r);}set<int>x,y;auto walk=[&](auto&&rec,int u,int a,int b)->void{if(u==n-1){x.insert(a);y.insert(b);}else for(auto r:g[u])rec(rec,r.to,a+r.time_a,b+r.time_b);};walk(walk,0,0,0);optional<int>z;for(int i:x)if(i<=lim&&y.count(i)){z=i;break;}ck(z==P::earliest(n,e,0,n-1,lim));}
    for(int t=0;t<1000;++t){int n=1+R(7);vector<int>p(n,-1),mask(n);vector<uint64_t>w(n);vector<vector<pair<int,uint64_t>>> g(n);for(int i=1;i<n;++i){p[i]=R(i);w[i]=(uint64_t(rng())<<32)|rng();g[i].emplace_back(p[i],w[i]);g[p[i]].emplace_back(i,w[i]);}for(int&i:mask)i=R(8);int mod=1+R(60);
        auto a=TreeRouteXorPairProfile::profile(p,w);array<uint64_t,64>freq{};uint64_t val=0;
        for(int i=0;i<n;++i){auto walk=[&](auto&&rec,int u,int par,uint64_t h)->void{if(u>i){for(int j=0;j<64;++j)freq[j]+=(h>>j)&1;val=(val+h%mod)%mod;}for(auto[v,x]:g[u])if(v!=par)rec(rec,v,u,h^x);};walk(walk,i,-1,0);}ck(a.one_pairs==freq&&a.sum_mod(mod)==val);
        vector<int>c(n);int count=0;auto rec=[&](auto&&f,int i)->void{if(i==n){++count;return;}for(int j=0;j<3;++j)if((mask[i]>>j&1)&&(p[i]<0||c[p[i]]!=j)){c[i]=j;f(f,i+1);}};rec(rec,0);ck(ListedThreeColorTreeStations::count(p,mask,mod)==count%mod);}
    for(int t=0;t<650;++t){int n=1+R(6);vector<E>e;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(R(4)==0)e.emplace_back(i,j);vector<int>p(n),ans;int best=-1;
        auto visit=[&](auto&&f,int i,int next)->void{if(i<n){for(int c=0;c<=next;++c){p[i]=c;f(f,i+1,max(c+1,next));}return;}vector<int>out(n,-1);for(auto[u,v]:e){int&x=out[p[u]];if(x>=0&&x!=p[v])return;x=p[v];}if(next>best){best=next;ans=p;}};visit(visit,0,0);ck(ans==UniformSuccessorStationColors::classify(n,e));}
}
void dispatch(){for(int t=0;t<1400;++t){using P=SpacetimeOneShotPickups;int m=R(8);vector<P::Event>e;vector<E>w,item;for(int j=0;j<m;++j){int tm=R(11),x=R(11)-5,k=1+R(2);bool worker=R(2);e.push_back({unsigned(tm),x,unsigned(k),worker});for(int i=0;i<k;++i)(worker?w:item).emplace_back(tm,x);}
        int best=0;auto dfs=[&](auto&&f,int i,int mask,int count)->void{if(i==int(w.size())){best=max(best,count);return;}f(f,i+1,mask,count);for(int j=0;j<int(item.size());++j)if(!(mask>>j&1)&&abs(item[j].second-w[i].second)<=item[j].first-w[i].first)f(f,i+1,mask|(1<<j),count+1);};dfs(dfs,0,0,0);ck(P::maximum(e)==unsigned(best));}
    for(int z=0;z<2200;++z){using P=BackwardTimeFlightArrivals;int n=1+R(7),m=R(22),s=R(n),start=R(11);vector<uint32_t>lag(n);for(auto&v:lag)v=R(7);vector<P::Flight>es;for(int i=0;i<m;++i)es.push_back({R(n),unsigned(R(18)),R(n),unsigned(R(18))});
        vector<bool>used(m);bool any=true;while(any){any=false;for(int i=0;i<m;++i)if(!used[i]){auto e=es[i];bool ok=e.from==s&&e.depart>=unsigned(start);for(int j=0;j<m&&!ok;++j)if(used[j]&&es[j].to==e.from&&es[j].arrive+lag[e.from]<=e.depart)ok=true;if(ok){used[i]=true;any=true;}}}
        vector<optional<uint32_t>>a(n);a[s]=start;for(int i=0;i<m;++i)if(used[i]){auto[e,r,v,time]=es[i];(void)e;(void)r;if(!a[v]||*a[v]>time)a[v]=time;}ck(a==P::earliest(lag,es,s,start));}
    for(int t=0;t<1000;++t){int n=2+R(7),m=R(9),initial=R(1<<n);vector<vector<int>>g;vector<int>masks,seed;for(int i=0;i<n;++i)if(initial>>i&1)seed.push_back(i);for(int j=0;j<m;++j){int mask=R(1<<n);if(popcount(unsigned(mask))<2)continue;vector<int>a;for(int i=0;i<n;++i)if(mask>>i&1)a.push_back(i);masks.push_back(mask);g.push_back(a);}
        int required=(1<<n)-1;for(int a=0;a<(1<<n);++a)if((a&initial)==initial){bool ok=true;for(int h:masks)if(popcount(unsigned(h&~a))==1)ok=false;if(ok)required&=a;}int got=0;for(int x:LastGroupMemberDispatch::members(n,g,seed))got|=1<<x;ck(required==got);}
}
void service(){for(int t=0;t<750;++t){int n=1+R(9),all=(1<<n)-1;vector<int>p(n,-1);vector<uint32_t>w(n);vector<vector<int>>g(n);for(int j=1;j<n;++j){p[j]=R(j);g[p[j]].push_back(j);g[j].push_back(p[j]);}for(auto&x:w)x=R(12);const int inf=1000000;
        vector<vector<int>>a(1<<n,vector<int>(n,inf));a[1][0]=0;int ot=-1,ct=-1,oc=0,cc=0;for(int tm=0;tm<=2*(n-1);++tm){int z=*min_element(a[all].begin(),a[all].end());if(z<inf&&ot<0){ot=tm;oc=z;}if(a[all][0]<inf&&ct<0){ct=tm;cc=a[all][0];}if(ct>=0)break;
            vector<vector<int>>b(1<<n,vector<int>(n,inf));for(int mask=1;mask<=all;++mask)for(int i=0;i<n;++i)if(a[mask][i]<inf)for(int v:g[i]){int k=mask|(1<<v),val=a[mask][i]+(k==mask?0:(tm+1)*int(w[v]));b[k][v]=min(b[k][v],val);}a.swap(b);}
        auto open=FirstVisitWeightedTreeService::minimum(p,w,false),closed=FirstVisitWeightedTreeService::minimum(p,w,true);ck(open.time==unsigned(ot)&&open.cost==unsigned(oc));ck(closed.time==unsigned(ct)&&closed.cost==unsigned(cc));}
}
void events(){for(int t=0;t<1300;++t){int n=2+2*R(5);vector<uint64_t>x(n);vector<uint32_t>s(n);vector<int>pos(n),vel(n),res(n);for(int i=0;i<n;++i){pos[i]=(i?pos[i-1]:0)+1+R(8);x[i]=pos[i];s[i]=1+R(6);vel[i]=int(s[i])*(i%2?-1:1);}int left=n;
        for(int step=1;step<160&&left;step++){vector<tuple<int,int,int,int>>hits;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!res[i]&&!res[j]&&vel[i]>vel[j]&&(i%2!=j%2)){int dx=pos[j]-pos[i],dv=vel[i]-vel[j];if(dx>=0&&dx<=step*dv)hits.emplace_back(dx,dv,i,j);}
            sort(hits.begin(),hits.end(),[](auto a,auto b){return get<0>(a)*get<1>(b)<get<0>(b)*get<1>(a);});
            for(auto[dx,dv,i,j]:hits){(void)dx;(void)dv;if(res[i]||res[j])continue;bool adjacent=true;for(int v=i+1;v<j;++v)if(!res[v])adjacent=false;if(adjacent){res[i]=res[j]=step;left-=2;}}
            for(int i=0;i<n;++i){pos[i]+=step*vel[i];vel[i]=-vel[i];}}
        auto got=AlternatingPhaseParticlePairs::rounds(x,s);ck(left==0&&equal(got.begin(),got.end(),res.begin(),[](auto a,int b){return a==uint64_t(b);}));}
    for(int t=0;t<1600;++t){using P=MovingLaneFrontlineObservation;int n=R(12);vector<P::Runner>a(n);vector<int>z(n);iota(z.begin(),z.end(),0);shuffle(z.begin(),z.end(),rng);for(int i=0;i<n;++i)a[i]={unsigned(1+R(12)),z[i],unsigned(1+R(6))};set<int>seen;
        for(int tm=0;tm<75;++tm){int best=-1;for(int i=0;i<n;++i){auto [b,y,r]=a[i];if((b-1)*r<=unsigned(tm)&&unsigned(tm)<b*r&&(best<0||y<a[best].depth))best=i;}if(best>=0)seen.insert(best);}auto got=P::visible(a);ck(got==vector<int>(seen.begin(),seen.end()));}
}
int main(){graph();dispatch();service();events();cout<<checks<<" independent oracle comparisons\n";}