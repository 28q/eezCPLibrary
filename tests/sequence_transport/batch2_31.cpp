#include "daily/algorithm/ConcaveFareReassignmentLoss.hpp"
#include "daily/algorithm/CyclicGroupCapacityRides.hpp"
#include "daily/algorithm/LateSectionAccelerations.hpp"
#include "daily/algorithm/NoPassingCruiseSpeed.hpp"
#include "daily/algorithm/BracketPathAttendancePurchases.hpp"
#include "daily/algorithm/IrredundantPositiveRoadMetric.hpp"
#include "daily/algorithm/LeafDeparturesUntilTarget.hpp"
#include "daily/algorithm/OneWayTransferExitOnLine.hpp"
#include "daily/algorithm/PriorityPrefixServiceLineup.hpp"
#include "daily/algorithm/CircularCapacityUnitHandoffs.hpp"
#include <cassert>
#include <bit>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;int checks=0;mt19937 rng(31137);int R(int n){return int(rng()%n);}void ck(bool x){assert(x);++checks;}
void fares(){using F=ConcaveFareReassignmentLoss;for(int t=0;t<1300;++t){int n=2+R(7),g=R(7),mod=1+R(60);
        vector<F::Group>a;vector<int>board,end;int orig=0;auto fare=[&](int d){return n*d-d*(d-1)/2;};for(int i=0;i<g;++i){int s=R(n-1),v=s+1+R(n-1-s);a.push_back({s,v,1});board.push_back(s);end.push_back(v);orig+=fare(v-s);}
        int best=orig;sort(board.begin(),board.end());do{int cost=0;bool ok=true;for(int i=0;i<g;++i){if(board[i]>end[i])ok=false;cost+=fare(end[i]-board[i]);}if(ok)best=min(best,cost);}while(next_permutation(board.begin(),board.end()));ck(F::loss(n,a,mod)==(orig-best)%mod);}
    for(int t=0;t<1900;++t){int n=1+R(10),cap=1+R(16),k=R(80);vector<uint32_t>a(n);for(auto&x:a)x=1+R(cap);int total=0,h=0;
        for(int j=0;j<k;++j){int gain=0,c=0;while(c<n&&gain+int(a[h])<=cap){gain+=a[h];h=(h+1)%n;++c;}total+=gain;}
        auto got=CyclicGroupCapacityRides::run(a,cap,k);ck(got.boardings==unsigned(total)&&got.next==h);}
    vector<uint32_t>one{1};ck(CyclicGroupCapacityRides::run(one,1,UINT64_MAX).boardings==UINT64_MAX);vector<uint32_t>two{2};
    bool overflow=false;try{(void)CyclicGroupCapacityRides::run(two,2,UINT64_MAX);}catch(const overflow_error&){overflow=true;}ck(overflow);
}
void speeds(){for(int t=0;t<1300;++t){int n=R(9),time=R(35),k=R(n+2);vector<uint32_t>a(n);for(auto&i:a)i=1+R(10);int best=INT32_MAX;
        for(int b=0;b<(1<<n);++b)if(popcount(unsigned(b))<=k){int clock=0;for(int i=0;i<n;++i){int length=4*int(a[i]);if(b>>i&1){int early=clamp(2*time-clock,0,length);clock+=early+(length-early)/2;}else clock+=length;}best=min(best,clock);}
        ck(LateSectionAccelerations::twice_time(a,time,k)==unsigned(best));}
    using C=NoPassingCruiseSpeed;for(int t=0;t<1800;++t){int d=1+R(80),n=1+R(8);vector<C::Leader>a(n);for(auto&[x,s]:a){x=R(d);s=1+R(20);}auto f=C::maximum(d,a);bool tight=false;
        for(auto[x,s]:a){auto atGoal=f->first*(d-x),limit=uint64_t(d)*f->second*s;ck(atGoal<=limit);tight|=atGoal==limit;
            for(int z=0;z<=d;++z)ck(uint64_t(z)*f->second*s+uint64_t(x)*f->first>=uint64_t(z)*f->first);}
        ck(tight&&gcd(f->first,f->second)==1);}
    using B=BracketPathAttendancePurchases;for(int t=0;t<900;++t){int h=R(4),n=1<<h;vector<int>m(n);for(auto&x:m)x=R(h+1);vector<uint32_t>cost(n-1);for(auto&x:cost)x=R(11);int best=INT32_MAX;
        for(int mask=0;mask<(1<<(n-1));++mask){int price=0;for(int i=1;i<n;++i)if(mask>>(i-1)&1)price+=cost[i-1];bool ok=true;for(int j=0;j<n;++j){int miss=0;for(int p=(j+n)/2;p;p/=2)miss+=!(mask>>(p-1)&1);if(miss>m[j])ok=false;}if(ok)best=min(best,price);}ck(B::minimum(m,cost)==unsigned(best));}
}
using U=uint64_t;using Matrix=vector<vector<U>>;Matrix shortest(Matrix a){for(size_t k=0;k<a.size();++k)for(size_t i=0;i<a.size();++i)for(size_t j=0;j<a.size();++j)a[i][j]=min(a[i][j],a[i][k]+a[k][j]);return a;}
void networks(){using P=IrredundantPositiveRoadMetric;for(int t=0;t<750;++t){int n=1+R(5);Matrix d(n,vector<U>(n));for(int i=0;i<n;++i)for(int j=0;j<i;++j)d[i][j]=d[j][i]=1+R(11);
        if(t%2)d=shortest(d);
        vector<pair<int,int>> e;for(int i=0;i<n;++i)for(int j=0;j<i;++j)e.emplace_back(i,j);
        U best=UINT64_MAX;for(int mask=0;mask<(1<<e.size());++mask){Matrix a(n,vector<U>(n,100000));U w=0;for(int i=0;i<n;++i)a[i][i]=0;for(size_t j=0;j<e.size();++j)if(mask>>j&1){auto[u,v]=e[j];a[u][v]=a[v][u]=d[u][v];w+=d[u][v];}if(w<best&&shortest(a)==d)best=w;}
        auto got=P::realize(d);ck(bool(got)==(best!=UINT64_MAX));if(got){ck(got->total==best);Matrix a(n,vector<U>(n,100000));for(int i=0;i<n;++i)a[i][i]=0;for(auto[u,v,w]:got->edges)a[u][v]=a[v][u]=w;ck(shortest(a)==d);}}
    for(int t=0;t<1100;++t){int n=1+R(9);vector<int>par(n,-1),adj(n);for(int v=1;v<n;++v){int u=R(v);par[v]=u;adj[v]|=1<<u;adj[u]|=1<<v;}auto got=LeafDeparturesUntilTarget::counts(par);
        vector<int>best(n,n),live(1<<n);live.back()=1;for(int b=(1<<n)-1;b>0;--b)if(live[b])for(int i=0;i<n;++i)if((b>>i&1)&&popcount(unsigned(adj[i]&b))<=1){best[i]=min(best[i],n-popcount(unsigned(b))+1);live[b^(1<<i)]=1;}ck(got==best);}
}
void line(){using T=OneWayTransferExitOnLine;for(int t=0;t<2100;++t){int n=R(9);vector<T::Trip>a(n);for(auto&[x,y]:a){x=R(31)-15;y=R(31)-15;}auto got=T::minimum(a);
        auto bill=[&](int y){int s=0;for(auto[x,b]:a)s+=min(abs(x-b),abs(x)+abs(y-b));return s;};int best=bill(0);for(int y=-48;y<=48;++y)best=min(best,bill(y));ck(got.total==best&&bill(int(got.exit))==best);}
    for(int t=0;t<550;++t){int n=1+R(7),m=R(7);vector<vector<int>>obs(m);for(auto&r:obs){r.resize(R(5));for(int&i:r)i=R(n);}vector<int>p(n);iota(p.begin(),p.end(),0);int best=-1;vector<int>answer;
        do{vector<int>rank(n);for(int i=0;i<n;++i)rank[p[i]]=i;int prefix=0;for(auto&r:obs){bool good=true;for(size_t j=1;j<r.size();++j)if(rank[r[j-1]]>=rank[r[j]])good=false;if(!good)break;++prefix;}if(prefix>best){best=prefix;answer=p;}}while(next_permutation(p.begin(),p.end()));
        auto got=PriorityPrefixServiceLineup::solve(n,obs);ck(got.prefix==unsigned(best)&&got.order==answer);}
    for(int t=0;t<3700;++t){int n=1+R(10),k=R(40);vector<uint32_t>cap(n);string dir(n,'L');for(int i=0;i<n;++i){cap[i]=1+R(8);if(R(2))dir[i]='R';}auto a=cap;for(int j=0;j<k;++j){vector<uint32_t>b=a;for(int i=0;i<n;++i)if(a[i]){--b[i];++b[(i+(dir[i]=='R'?1:-1)+n)%n];}for(int i=0;i<n;++i)a[i]=min(b[i],cap[i]);}ck(CircularCapacityUnitHandoffs::remaining(cap,dir,k)==accumulate(a.begin(),a.end(),U(0)));}
}
int main(){fares();speeds();networks();line();cout<<checks<<" independent oracle comparisons\n";}