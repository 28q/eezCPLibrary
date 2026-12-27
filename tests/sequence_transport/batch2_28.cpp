#include "daily/algorithm/SameGenerationAncestorCohorts.hpp"
#include "daily/algorithm/DownstreamFillUpstreamDrain.hpp"
#include "daily/algorithm/SingleRoadRemovalsForTwoZones.hpp"
#include "daily/algorithm/FarthestTourAfterStationExclusions.hpp"
#include "daily/algorithm/AcyclicFunctionalRoadReversals.hpp"
#include "daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp"
#include "daily/algorithm/HistoricalUpwardDocumentItineraries.hpp"
#include "daily/algorithm/EditableRandomThreeStopPerimeter.hpp"
#include "daily/algorithm/RewindClockStationCoverTour.hpp"
#include "daily/algorithm/AlternatingDepthSubtreeCredits.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <queue>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;
int checks=0;void ck(bool b){assert(b);++checks;}
vector<int> dist(const G& g,int u,const vector<int>& off){vector<int>d(g.size(),-1),q{u};d[u]=0;
    for(size_t j=0;j<q.size();++j)for(int v:g[q[j]])if(!off[v]&&d[v]<0){d[v]=d[q[j]]+1;q.push_back(v);}
    return d;}
int ancestor(const vector<int>&p,int u,int k){while(u>=0&&k--)u=p[u];return u;}
bool within(const vector<int>&p,int u,int v){while(v>=0&&v!=u)v=p[v];return v==u;}
void cohorts(mt19937&r){for(int z=0;z<350;++z){int n=1+int(r()%13);vector<int>p(n,-1);for(int i=1;i<n;++i)if(r()%4)p[i]=int(r()%i);
    SameGenerationAncestorCohorts t(p);for(int v=0;v<n;++v)for(int k=0;k<=n;++k){int a=ancestor(p,v,k),ans=0;if(a>=0)for(int u=0;u<n;++u)ans+=u!=v&&ancestor(p,u,k)==a;ck(ans==t.count(v,k));}
}}
void ops(mt19937&r){for(int z=0;z<240;++z){int n=1+int(r()%12);vector<int>p(n,-1);G g(n);vector<int>dep(n);for(int i=1;i<n;++i){
        p[i]=r()%i;dep[i]=dep[p[i]]+1;g[i].push_back(p[i]);g[p[i]].push_back(i);}
    FarthestTourAfterStationExclusions t(p);DownstreamFillUpstreamDrain water(p);vector<int> wet(n);
    vector<int32_t>a(n);for(auto &x:a)x=int(r()%21)-10;
    AlternatingDepthSubtreeCredits credits(p,a);vector<long long> v(a.begin(),a.end());
    for(int j=0;j<50;++j){int u=int(r()%n),op=int(r()%4),x=int(r()%21)-10;
        if(op==0){water.fill(u);for(int l=0;l<n;++l)if(within(p,u,l))wet[l]=1;}
        if(op==1){water.drain(u);for(int l=u;l>=0;l=p[l])wet[l]=0;}
        if(op==2){credits.add(u,x);for(int l=0;l<n;++l)if(within(p,u,l))v[l]+=((dep[u]^dep[l])&1)?-x:x;}
        if(op==3){vector<int>off(n),ban;for(int l=0;l<n;++l)if(l!=u&&r()%4==0){off[l]=1;ban.push_back(l);if(r()%4==0)ban.push_back(l);}
            auto d=dist(g,u,off);auto best=t.query(u,ban);ck(best.distance==*max_element(d.begin(),d.end())&&d[best.station]==best.distance);}
        ck(water.full(u)==bool(wet[u])&&credits.get(u)==v[u]);
    }
    auto tour=RewindClockStationCoverTour::solve(p);set<E> uniq(tour.visits.begin(),tour.visits.end());set<int> reached;int bound=0,actual=0;
    for(const auto &row:g)bound=max(bound,int(row.size()));
    for(size_t j=0;j<tour.visits.size();++j){auto[u,b]=tour.visits[j];ck(0<=u&&u<n&&0<=b&&b<=bound);actual=max(actual,b);reached.insert(u);
        if(j){auto[w,a0]=tour.visits[j-1];ck((u==w&&b<a0)||((p[w]==u||p[u]==w)&&b==a0+1));}}
    ck(actual==bound&&actual==tour.maximum&&uniq.size()==tour.visits.size()&&tour.visits.front()==E(0,0)&&tour.visits.back().first==0&&int(reached.size())==n);
}}
void bip(mt19937&r){for(int z=0;z<650;++z){int n=1+int(r()%7),m=r()%11;vector<E> e;for(int i=0;i<m;++i)e.emplace_back(r()%n,r()%n);
    vector<int>ans;for(int j=0;j<m;++j){bool feasible=false;for(int c=0;c<(1<<n)&&!feasible;++c){bool ok=true;for(int i=0;i<m;++i)if(i!=j){auto[u,v]=e[i];ok&=bool(((c>>u)^(c>>v))&1);}feasible=ok;}if(feasible)ans.push_back(j);}
    ck(ans==SingleRoadRemovalsForTwoZones::solve(n,e));
}}
void reversal(mt19937&r){for(int z=0;z<330;++z){int n=1+r()%8;vector<int> a(n);for(int &x:a)x=int(r()%n);unsigned mod=1+r()%97,ans=0;
    for(int m=0;m<(1<<n);++m){G g(n);vector<int> in(n),q;for(int i=0;i<n;++i){int u=i,v=a[i];if(m>>i&1)swap(u,v);g[u].push_back(v);++in[v];}
        for(int i=0;i<n;++i)if(in[i]==0)q.push_back(i);
        for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(--in[v]==0)q.push_back(v);
        ans+=int(q.size())==n;}
    ck(AcyclicFunctionalRoadReversals::count(a,mod)==ans%mod);
}}
void cargo(mt19937&r){for(int z=0;z<210;++z){int n=1+r()%7;vector<int>p(n,-1),a(n),b(n),sub(n);vector<uint32_t>w(n);int start=0,goal=0;
    for(int u=1;u<n;++u)p[u]=int(r()%u);
    for(int u=0;u<n;++u){w[u]=r()%8;a[u]=r()%2;b[u]=r()%2;start|=a[u]<<u;goal|=b[u]<<u;for(int j=u;j>=0;j=p[j])sub[j]|=1<<u;}
    int lim=1<<n;vector<int>d(lim,9999);d[start]=0;priority_queue<E,vector<E>,greater<E>>q;q.emplace(0,start);
    while(!q.empty()){auto[c,x]=q.top();q.pop();if(d[x]!=c)continue;
        for(int y=0;y<lim;++y)if(popcount(unsigned(x))==popcount(unsigned(y))){int diff=x^y;for(int u=0;u<n;++u)if(!(diff&~sub[u])){
            int zc=c+int(w[u])*popcount(unsigned(diff));if(zc<d[y]){d[y]=zc;q.emplace(zc,y);}}}}
    auto ans=BinaryCargoSubtreeReshuffleCost::solve(p,w,a,b);ck((!ans&&d[goal]==9999)||(ans&&int(*ans)==d[goal]));
}}
void docs(mt19937&r){using R=HistoricalUpwardDocumentItineraries;using T=R::Event;
    for(int z=0;z<330;++z){int n=1+r()%11;vector<int>p(n,-1);vector<T> q;vector<bool> ans;vector<set<int>> hist;
        for(int j=0;j<35;++j){int u=r()%n,v=r()%n;if(r()%3==0&&u!=v&&p[u]<0&&!within(p,u,v)){q.push_back(T::link(u,v));p[u]=v;}
            else if(hist.empty()||r()%2){q.push_back(T::dispatch(u));set<int>a;for(int k=u;k>=0;k=p[k])a.insert(k);hist.push_back(a);}
            else{int id=int(r()%hist.size());q.push_back(T::ask(u,id));ans.push_back(hist[id].contains(u));}}
        ck(R::solve(n,q)==ans);
    }
}
void mean(mt19937&r){for(int z=0;z<130;++z){int n=3+r()%8;vector<int>p(n,-1);vector<uint32_t>w(n);for(int i=1;i<n;++i){p[i]=int(r()%i);w[i]=r()%22;}
    EditableRandomThreeStopPerimeter t(p,w);for(int it=0;it<9;++it){int v=1+r()%(n-1);w[v]=r()%22;t.set(v,w[v]);G d(n,vector<int>(n));
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)for(int k=1;k<n;++k)if(within(p,k,i)!=within(p,k,j))d[i][j]+=int(w[k]);
        unsigned total=0,trip=0,triples=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j){total+=d[i][j];for(int k=0;k<j;++k){trip+=d[i][j]+d[j][k]+d[k][i];++triples;}}
        ck(total==t.pair_sum()&&abs(t.expectation()-static_cast<long double>(trip)/triples)<1e-12L);}
}}
int main(){mt19937 r(2081904);cohorts(r);ops(r);bip(r);reversal(r);cargo(r);docs(r);mean(r);
    bool bad=false;try{(void)SameGenerationAncestorCohorts(vector<int>{1,0});}catch(const invalid_argument&){bad=true;}ck(bad);
    cout<<checks<<" comparisons\n";
}
