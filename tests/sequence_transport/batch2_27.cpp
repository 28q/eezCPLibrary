#include "daily/algorithm/FibonacciTerritoryCuts.hpp"
#include "daily/algorithm/SimultaneousDirectedTripDemands.hpp"
#include "daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp"
#include "daily/algorithm/MaximumDistanceTerminalPairing.hpp"
#include "daily/algorithm/RootReturnBudgetFullTreeTour.hpp"
#include "daily/algorithm/RoadClosuresAndPrizeCollection.hpp"
#include "daily/algorithm/TreePathStationMexProfile.hpp"
#include "daily/algorithm/UniformChargeRoadRepairOrder.hpp"
#include "daily/algorithm/ShortestCommutePassengerCoverage.hpp"
#include "daily/algorithm/FirstRoadPrefixForStationBand.hpp"
#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;
int checks=0;void ck(bool b){assert(b);++checks;}
int cnt(int m){return std::popcount(unsigned(m));}
G graph(int n,const vector<E>&e,int omit=0){G g(n);for(int i=0;i<int(e.size());++i)if(!(omit>>i&1)){auto [a,b]=e[i];g[a].push_back(b);g[b].push_back(a);}return g;}
vector<int> bfs(const G&g,int s,int mask=-1){vector<int> d(g.size(),-1),q{s};d[s]=0;for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0&&(mask>>v&1)){d[v]=d[q[i]]+1;q.push_back(v);}return d;}
bool fib(int n){int a=1,b=2;while(a<n){int c=a+b;a=b;b=c;}return n==a;}
bool possiblefib(const G&g,int mask,vector<int>& memo){int &r=memo[mask];if(r>=0)return r;int k=cnt(mask);if(k==1){r=1;return true;}
    r=0;if(!fib(k))return false;
    for(int a=(mask-1)&mask;a;a=(a-1)&mask){int b=mask^a;if(!fib(cnt(a))||!fib(cnt(b)))continue;
        auto da=bfs(g,std::countr_zero(unsigned(a)),a),db=bfs(g,std::countr_zero(unsigned(b)),b);
        if(int(count(da.begin(),da.end(),-1))+cnt(a)!=int(g.size())||int(count(db.begin(),db.end(),-1))+cnt(b)!=int(g.size()))continue;
        if(possiblefib(g,a,memo)&&possiblefib(g,b,memo)){r=1;return true;}
    }return false;
}
int rootwalk(const G&g,int k){int n=int(g.size()),all=(1<<n)-1;vector<int>d((k+1)*n*(1<<n),999);
    auto enc=[&](int m,int u,int h){return (h*n+u)*(1<<n)+m;};using State=array<int,3>;deque<State> q{{1,0,0}};d[enc(1,0,0)]=0;
    while(!q.empty()){auto [m,u,h]=q.front();q.pop_front();int cost=d[enc(m,u,h)];if(m==all)return cost;
        for(int v:g[u]){int z=m|(1<<v);if(d[enc(z,v,h)]>cost+1){d[enc(z,v,h)]=cost+1;q.push_back({z,v,h});}}
        if(h<k&&u&&d[enc(m,0,h+1)]>cost){d[enc(m,0,h+1)]=cost;q.push_front({m,0,h+1});}
    }return -1;
}
void trees(mt19937&rng){for(int z=0;z<330;++z){int n=1+int(rng()%9);vector<int>p(n,-1);vector<E>e;
    for(int v=1;v<n;++v){p[v]=int(rng()%v);e.emplace_back(p[v],v);}auto g=graph(n,e);auto f=FibonacciTerritoryCuts::solve(p);
    vector<int>memo(1<<n,-1);ck(bool(f)==possiblefib(g,(1<<n)-1,memo));
    if(f){int omit=0;ck(int(f->size())==n-1);for(int u:*f){ck(u>0&&u<n&&!(omit>>(u-1)&1));omit|=1<<(u-1);
        auto left=graph(n,e,omit);for(int v:{u,p[u]}){auto d=bfs(left,v);ck(fib(n-int(count(d.begin(),d.end(),-1))));}}}
    RootReturnBudgetFullTreeTour tour(p);for(int k=0;k<=3;++k)ck(tour.steps(k)==rootwalk(g,k));
    vector<uint64_t> mex(n+1);G dt(n);for(int u=0;u<n;++u)dt[u]=bfs(g,u);for(int u=0;u<n;++u)for(int v=u+1;v<n;++v){int j=0;
        while(j<n&&dt[u][j]+dt[j][v]==dt[u][v])++j;
        ++mex[j];}
    ck(mex==TreePathStationMexProfile::solve(n,e));
    vector<int> a(n);iota(a.begin(),a.end(),0);shuffle(a.begin(),a.end(),rng);a.resize(2*(rng()%(n/2+1)));vector<uint32_t> w(n);for(auto&x:w)x=rng()%8;
    G weight(n,vector<int>(n));for(int u=0;u<n;++u)for(int v=0;v<n;++v)for(int i=1;i<n;++i)
        if((dt[u][p[i]]+1+dt[i][v]==dt[u][v])||(dt[v][p[i]]+1+dt[i][u]==dt[u][v]))weight[u][v]+=int(w[i]);
    auto pairbest=[&](auto&&self,int m)->int{if(!m)return 0;int i=std::countr_zero(unsigned(m)),best=0;m^=1<<i;
        for(int j=i+1;j<int(a.size());++j)if(m>>j&1)best=max(best,weight[a[i]][a[j]]+self(self,m^(1<<j)));
        return best;};
    auto r=MaximumDistanceTerminalPairing::solve(p,a,w);ck(int(r.total)==pairbest(pairbest,(1<<a.size())-1));int pay=0;vector<int> all;
    for(auto [u,v]:r.pairs){all.push_back(u);all.push_back(v);pay+=weight[u][v];}sort(a.begin(),a.end());sort(all.begin(),all.end());ck(a==all&&pay==int(r.total));
}}
void orient(mt19937&rng){for(int rep=0;rep<360;++rep){int n=2+int(rng()%5),m=int(rng()%9);vector<E> e,q;
    for(int i=0;i<m;++i)e.emplace_back(int(rng()%n),int(rng()%n));
    int k=int(rng()%6);for(int i=0;i<k;++i)q.emplace_back(int(rng()%n),int(rng()%n));
    auto ok=[&](const vector<E>&f){G g(n);for(auto[a,b]:f)g[a].push_back(b);
        for(auto[a,b]:q)if(bfs(g,a)[b]<0)return false;
        return true;};
    bool exists=false;for(int mask=0;mask<(1<<m)&&!exists;++mask){auto f=e;for(int i=0;i<m;++i)if(mask>>i&1)swap(f[i].first,f[i].second);exists=ok(f);}
    auto r=SimultaneousDirectedTripDemands::solve(n,e,q);ck(bool(r)==exists);if(r){ck(ok(*r));for(int i=0;i<m;++i){auto[a,b]=(*r)[i];ck(E(a,b)==e[i]||E(b,a)==e[i]);}}
    int s=int(rng()%n),t=(s+1+int(rng()%(n-1)))%n,ds=int(rng()%(n+1)),dd=int(rng()%(n+1));
    auto valid=[&](const vector<int>&ids){if(int(ids.size())!=n-1)return false;vector<E> f;int a=0,b=0;
        for(int i:ids){if(i<0||i>=m)return false;f.push_back(e[i]);auto[u,v]=e[i];a+=(u==s)+(v==s);b+=(u==t)+(v==t);}
        auto d=bfs(graph(n,f),0);return find(d.begin(),d.end(),-1)==d.end()&&a<=ds&&b<=dd;};
    bool any=false;for(int mask=0;mask<(1<<m)&&!any;++mask)if(cnt(mask)==n-1){vector<int>v;
        for(int i=0;i<m;++i)if(mask>>i&1)v.push_back(i);
        any=valid(v);}
    auto a=TwoHubDegreeBudgetRoadTree::solve(n,e,s,t,ds,dd);ck(bool(a)==any&&(!a||valid(*a)));
}}
void projects(mt19937&rng){for(int z=0;z<270;++z){int n=1+int(rng()%6),m=int(rng()%9),price=int(rng()%9);vector<uint32_t> stock(n);for(auto &v:stock)v=rng()%12;
    vector<E> e;for(int i=0;i<m;++i)e.emplace_back(int(rng()%n),int(rng()%n));
    auto step=[&](int id,vector<int>&c,vector<int>&x){auto [a,b]=e[id];a=c[a];b=c[b];if(a==b||x[a]+x[b]<price)return false;
        x[a]+=x[b]-price;for(int &u:c)if(u==b)u=a;return true;};
    auto rec=[&](auto&& self,vector<int> c,vector<int>x)->bool{if(count(c.begin(),c.end(),c[0])==n)return true;
        for(int i=0;i<m;++i){auto d=c,y=x;if(step(i,d,y)&&self(self,d,y))return true;}return false;};
    vector<int> c(n),x(stock.begin(),stock.end());iota(c.begin(),c.end(),0);auto r=UniformChargeRoadRepairOrder::solve(stock,e,price);
    ck(bool(r)==rec(rec,c,x));if(r){ck(int(r->size())==n-1);for(int i:*r)ck(i>=0&&i<m&&step(i,c,x));ck(count(c.begin(),c.end(),c[0])==n);}
    using P=RoadClosuresAndPrizeCollection;vector<P::Event> q;vector<E> alive=e;int mask=0;set<int> remaining;
    for(int i=0;i<n;++i)remaining.insert(i);
    vector<E> want;
    for(int i=0;i<16;++i){int id=m?int(rng()%m):-1;if(id>=0&&!(mask>>id&1)&&rng()%3==0){mask|=1<<id;q.push_back({P::Kind::close,id});}
        else{int u=int(rng()%n);q.push_back({P::Kind::collect,u});auto d=bfs(graph(n,alive,mask),u);E best{-1,0};for(int v:remaining)if(d[v]>=0)best=max(best,E(stock[v],-v));
            want.push_back(best);if(best.first>=0)remaining.erase(-best.second);}}
    auto got=P::solve(stock,e,q);ck(got.size()==want.size());for(size_t i=0;i<got.size();++i){if(!got[i])ck(want[i].first<0);else ck(E(got[i]->value,-got[i]->station)==want[i]);}
    FirstRoadPrefixForStationBand h(n,e);for(int a=0;a<n;++a)for(int b=a;b<n;++b){optional<int> k;
        for(int j=0;j<=m;++j){auto d=bfs(graph(n,vector<E>(e.begin(),e.begin()+j)),a);if(find(d.begin()+a,d.begin()+b+1,-1)==d.begin()+b+1){k=j;break;}}ck(h.first(a,b)==k);}
}}
void riders(mt19937&rng){for(int z=0;z<350;++z){int n=1+int(rng()%7);vector<E>e;for(int i=1;i<n;++i)e.emplace_back(i,int(rng()%i));
    for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(rng()%6==0)e.emplace_back(i,j);
    auto g=graph(n,e);int s=int(rng()%n),k=int(rng()%5),f=int(rng()%4);vector<int> h(f),a(k);
    for(auto&v:h)v=int(rng()%n);
    for(auto&v:a)v=int(rng()%n);
    vector<vector<int>> paths(f);for(int i=0;i<f;++i){auto d=bfs(g,h[i]);auto walk=[&](auto&& self,int u,int mask)->void{
        for(int j=0;j<k;++j)if(a[j]==u)mask|=1<<j;
        if(u==h[i])paths[i].push_back(mask);else for(int v:g[u])if(d[v]+1==d[u])self(self,v,mask);
    };walk(walk,s,0);}
    int initial=0;for(int j=0;j<k;++j)if(a[j]==s)initial|=1<<j;
    auto brute=[&](auto&&self,int i,int mask)->int{if(i==f)return k-cnt(mask);int ans=k;for(int v:paths[i])ans=min(ans,self(self,i+1,mask|v));return ans;};
    ck(ShortestCommutePassengerCoverage::solve(n,e,s,h,a)==brute(brute,0,initial));
}}
int main(){mt19937 r(19990727);trees(r);orient(r);projects(r);riders(r);
    bool bad=false;try{(void)RoadClosuresAndPrizeCollection::solve(vector<uint32_t>{0},vector<E>{{0,0}},
        vector<RoadClosuresAndPrizeCollection::Event>(2,{RoadClosuresAndPrizeCollection::Kind::close,0}));}catch(const invalid_argument&){bad=true;}ck(bad);
    cout<<checks<<" comparisons\n";
}
