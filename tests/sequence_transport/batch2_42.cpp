#include "daily/algorithm/ConvoyEntryBlackoutJourney.hpp"
#include "daily/algorithm/OneUnforcedMoveTerminals.hpp"
#include "daily/algorithm/SwitchableSquareBranchSupply.hpp"
#include "daily/algorithm/PartnerLossDepartureWaves.hpp"
#include "daily/algorithm/CurvedHighwayLaneDistance.hpp"
#include "daily/algorithm/FullyBookedDailyFlights.hpp"
#include "daily/algorithm/InheritanceAndMemberRelations.hpp"
#include "daily/algorithm/RegrowingCropsDailyReturnRadius.hpp"
#include "daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp"
#include "daily/algorithm/TerminalOnlyStationNetwork.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <bit>
using namespace std;using namespace eez::daily;
int checks=0;void ck(bool x){++checks;assert(x);}mt19937 rng(72198);int R(int n){return int(rng()%n);}
void convoy(){using A=ConvoyEntryBlackoutJourney;for(int tr=0;tr<420;tr++){
    int n=2+R(6),s=R(n),t=R(n),start=R(10);vector<A::Road>e;vector<vector<pair<int,int>>>g(n);vector<int>convoy;vector<pair<int,int>> blocked;
    for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(i==j+1||R(4)==0){int id=int(e.size()),w=1+R(5);g[i].emplace_back(j,id);g[j].emplace_back(i,id);e.push_back({i,j,unsigned(w)});blocked.emplace_back(-1,-1);}
    int cur=R(n),time=0;for(int j=R(n+1);j--;){vector<pair<int,int>>opts;for(auto [v,i]:g[cur])if(blocked[i].first<0)opts.emplace_back(v,i);if(opts.empty())break;auto[v,i]=opts[R(int(opts.size()))];convoy.push_back(i);blocked[i]={time,time+e[i].minutes};time=blocked[i].second;cur=v;}
    int cap=start+time+5*n;vector<vector<bool>> at(cap+1,vector<bool>(n));at[start][s]=true;int want=-1;
    for(int tm=start;tm<=cap;tm++){if(at[tm][t]){want=tm-start;break;}for(int v=0;v<n;v++)if(at[tm][v]){if(tm<cap)at[tm+1][v]=true;for(auto[u,i]:g[v]){auto[a,b]=blocked[i];int end=tm+int(e[i].minutes);if((tm<a||tm>=b)&&end<=cap)at[end][u]=true;}}}
    auto z=A::elapsed(n,e,convoy,s,t,start);ck(z&&int(*z)==want);}}
void robot(){for(int tr=0;tr<650;tr++){int n=1+R(9),s=R(n);vector<int>nx(n);for(int& x:nx)x=R(n+1)-1;vector<pair<int,int>> e;for(int j=R(20);j--;)e.emplace_back(R(n),R(n));
    vector<bool>ans(n);auto follow=[&](int start){vector<int>a;vector<bool>seen(n);for(int x=start;x>=0&&!seen[x];x=nx[x]){seen[x]=true;a.push_back(x);}return a;};
    auto main=follow(s);if(nx[main.back()]<0)ans[main.back()]=true;for(auto[u,v]:e)if(find(main.begin(),main.end(),u)!=main.end()){auto b=follow(v);if(nx[b.back()]<0)ans[b.back()]=true;}
    vector<int>want;for(int i=0;i<n;i++)if(ans[i])want.push_back(i);ck(OneUnforcedMoveTerminals::possible(nx,e,s)==want);}}
void pipes(){for(int tr=0;tr<400;tr++){int n=1+R(8);vector<int>p(n,-1),pct(n),sq(n);vector<long double>dem(n);vector<vector<int>>ch(n);for(int i=1;i<n;i++){p[i]=R(i);ch[p[i]].push_back(i);sq[i]=R(2);}
    for(int i=0;i<n;i++){if(ch[i].empty()){dem[i]=R(16)/3.L;continue;}int left=100;for(size_t j=0;j<ch[i].size();j++){int v=ch[i][j];int take=j+1==ch[i].size()?left:1+R(left-int(ch[i].size()-j-1));pct[v]=take;left-=take;}}
    auto valid=[&](long double x){vector<long double>a(n);a[0]=x;for(int i=0;i<n;i++){if(a[i]<dem[i])return false;for(int u:ch[i]){long double y=a[i]*pct[u]/100;a[u]=sq[u]?max(y,y*y):y;}}return true;};
    long double lo=0,hi=1;while(!valid(hi))hi*=2;for(int i=0;i<100;i++){long double mid=(lo+hi)/2;if(valid(mid))hi=mid;else lo=mid;}auto got=SwitchableSquareBranchSupply::required(p,pct,sq,dem);ck(abs(hi-got)<1e-10L*(1+hi));}}
void waves(){for(int tr=0;tr<600;tr++){int n=1+R(12);vector<pair<int,int>>e;vector<vector<int>>g(n);for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);}
    vector<int>seeds,time(n,-1);for(int i=0;i<n;i++)if(R(5)==0){seeds.push_back(i);time[i]=0;}
    for(int r=1;r<=n;r++){auto old=time;for(int v=0;v<n;v++)if(old[v]<0&&!g[v].empty()){int k=0;for(int u:g[v])k+=old[u]>=0;if(2*k>=int(g[v].size()))time[v]=r;}}
    ck(PartnerLossDepartureWaves::rounds(n,e,seeds)==time);}}
void lanes(){using A=CurvedHighwayLaneDistance;for(int tr=0;tr<650;tr++){int n=1+R(6),m=1+R(5),k=1+R(4),r=R(5),s=R(m),t=R(m);vector<int>l(n);for(int&x:l)x=R(9);vector<A::Curve> c(n-1);for(auto&[x,y]:c){y=R(9)-4;x=1+max(0,-m*y)+R(5);}
    int best=1000000;auto go=[&](auto&&self,int i,int v,int cost)->void{if(i==n){if(v==t)best=min(best,cost);return;}for(int u=0;u<m;u++)if(k*abs(v-u)<=l[i])self(self,i+1,u,cost+l[i]+r*abs(v-u)+(i+1<n?c[i].stretch+c[i].slope*(u+1):0));};
    go(go,0,s,0);auto z=A::minimum(m,l,c,k,r,s,t);ck(z?*z==best:best==1000000);}}
void airline(){using A=FullyBookedDailyFlights;for(int tr=0;tr<450;tr++){int n=2+R(2),d=1+R(3);vector<vector<uint32_t>>c(d,vector<uint32_t>(n));vector<A::Flight>f;for(auto& row:c)for(auto&x:row)x=R(2);
    for(int h=0;h<d;h++)for(int u=0;u<n;u++)for(int v=0;v<n;v++)if(u!=v&&R(5)==0)f.push_back({h,u,v,1});
    auto plan=[&](auto&&self,int day,vector<int>loc)->bool{if(day==d)return true;for(int v=0;v<n;v++)for(unsigned j=0;j<c[day][v];j++)loc.push_back(v);vector<A::Flight> work;for(auto e:f)if(e.day==day)work.push_back(e);
        auto assign=[&](auto&&rec,size_t k,unsigned used,vector<int>out)->bool{if(k==work.size())return self(self,day+1,out);
            for(size_t i=0;i<loc.size();i++)if(!(used>>i&1)&&loc[i]==work[k].from){auto b=out;b[i]=work[k].to;if(rec(rec,k+1,used|(1u<<i),b))return true;}
            return false;};return assign(assign,0,0,loc);};
    ck(bool(A::shortage(c,f))!=plan(plan,0,{}));}}
void relations(){using A=InheritanceAndMemberRelations;for(int tr=0;tr<400;tr++){int n=1+R(7);vector<A::Edge>e;vector<vector<bool>> pure(n,vector<bool>(n)),has=pure;for(int i=0;i<n;++i)pure[i][i]=true;
        for(int k=R(15);k--;){int u=R(n),v=R(n),h=R(2);e.push_back({u,v,h!=0});(h?has:pure)[u][v]=true;}bool changed=true;
        while(changed){changed=false;for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int k=0;k<n;k++){if(!pure[i][k]&&pure[i][j]&&pure[j][k]){pure[i][k]=true;changed=true;}
            if(!has[i][k]&&((has[i][j]&&(pure[j][k]||has[j][k]))||(pure[i][j]&&has[j][k]))){has[i][k]=true;changed=true;}}}
        A a(n,e);for(int i=0;i<n;i++)for(int j=0;j<n;j++){ck(a.is_a(i,j)==pure[i][j]);ck(a.has_a(i,j)==has[i][j]);}}}
void fruits(){using A=RegrowingCropsDailyReturnRadius;for(int tr=0;tr<360;tr++){int n=1+R(6),s=R(n),k=1+R(4),days=R(6);vector<int> crops;vector<A::Road> e;vector<vector<int>>dist(n,vector<int>(n,10000));
    for(int i=0;i<n;i++){dist[i][i]=0;if(R(2))crops.push_back(i);for(int j=0;j<i;j++)if(R(2)){int w=1+R(9);e.push_back({i,j,unsigned(w)});dist[i][j]=dist[j][i]=w;}}
    for(int z=0;z<n;z++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)dist[i][j]=min(dist[i][j],dist[i][z]+dist[z][j]);
    vector<int>next(n);int best=30000;auto dfs=[&](auto&&self,int h,int mx)->void{if(h==days){best=min(best,mx);return;}for(int v:crops)if(next[v]<=h&&dist[s][v]<10000){int back=next[v];next[v]=h+k;self(self,h+1,max(mx,2*dist[s][v]));next[v]=back;}};
    dfs(dfs,0,0);auto z=A::minimum(n,e,s,crops,k,days);ck(z?int(*z)==best:best==30000);}}
void promotion(){for(int tr=0;tr<180;tr++){int n=1+R(7);vector<pair<int,int>>e;for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0)e.emplace_back(j,i);
    auto z=GuaranteedPrecedencePromotionQuotas::analyze(n,e);vector<int> pos(n),lo(n,n+1),hi(n,-1);iota(pos.begin(),pos.end(),1);
    do{bool ok=true;for(auto[a,b]:e)if(pos[a]>=pos[b])ok=false;if(ok)for(int v=0;v<n;++v){lo[v]=min(lo[v],pos[v]);hi[v]=max(hi[v],pos[v]);}}while(next_permutation(pos.begin(),pos.end()));
    ck(z.earliest==lo&&z.latest==hi);for(int k=0;k<=n;k++){int a=0,b=0;for(int x:hi)a+=x<=k;for(int x:lo)b+=x>k;ck(a==z.certain[k]&&b==z.impossible[k]);}}}
void network(){using A=TerminalOnlyStationNetwork;for(int tr=0;tr<550;tr++){int n=1+R(6);vector<int>leaf(n);for(int&v:leaf)v=R(2);vector<A::Link>e;for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(R(2))e.push_back({i,j,unsigned(R(12))});
    auto price=[&](const vector<int>& ids){UnionFind uf(n);int cost=0;vector<int>d(n);for(int id:ids){auto[u,v,c]=e.at(id);if(!uf.merge(u,v))return 10000;++d[u];++d[v];cost+=c;}
        for(int i=0;i<n;i++)if(leaf[i]&&d[i]>1)return 10000;
        return uf.component_count()==1?cost:10000;};
    int best=10000;for(unsigned mask=0;mask<(1u<<e.size());mask++)if(popcount(mask)==n-1){vector<int>list;for(size_t i=0;i<e.size();i++)if(mask>>i&1)list.push_back(int(i));best=min(best,price(list));}
    auto z=A::minimum(leaf,e);ck(z?int(z->cost)==best&&price(z->edges)==best:best==10000);}}
int main(){convoy();robot();pipes();waves();lanes();airline();relations();fruits();promotion();network();cout<<checks<<" independent oracle comparisons\n";}
