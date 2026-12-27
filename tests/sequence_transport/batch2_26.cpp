#include "daily/algorithm/MandatoryTwoStopEndpointPairs.hpp"
#include "daily/algorithm/HeaviestRoadPathFrequencies.hpp"
#include "daily/algorithm/NonshorteningRoadAdditions.hpp"
#include "daily/algorithm/DisjointTwoRoadExcursions.hpp"
#include "daily/algorithm/IncreasingTimeAndFareItinerary.hpp"
#include "daily/algorithm/ConnectedStationBagLineColors.hpp"
#include "daily/algorithm/FlatFareLocalTaxiRelays.hpp"
#include "daily/algorithm/MostBalancedOneWayStations.hpp"
#include "daily/algorithm/MonotoneLabelAlternatingMarbles.hpp"
#include "daily/algorithm/SmallestJoinedRoadNumber.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <string>
using namespace std;using namespace eez::daily;
using E=pair<int,int>;using Mat=vector<vector<int>>;
constexpr int INF=1000000;
int checks=0;void ck(bool b){assert(b);++checks;}
Mat matrix(int n){Mat d(n,vector<int>(n,INF));for(int i=0;i<n;++i)d[i][i]=0;return d;}
void floyd(Mat &d){int n=int(d.size());for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);}
Mat graph(int n,const vector<E>& e,int skip=-1){auto d=matrix(n);for(auto [a,b]:e)if(a!=skip&&b!=skip){d[a][b]=1;d[b][a]=1;}floyd(d);return d;}
int maxpairs(const vector<E>&e,int mask,vector<int>&memo){if(!mask)return 0;int &v=memo[mask];if(v>=0)return v;
    int i=0;while(!(mask>>i&1))++i;mask^=1<<i;v=maxpairs(e,mask,memo);
    for(int j=i+1;j<int(e.size());++j)if((mask>>j&1)&&(e[i].first==e[j].first||e[i].first==e[j].second||e[i].second==e[j].first||e[i].second==e[j].second))
        v=max(v,1+maxpairs(e,mask^(1<<j),memo));
    return v;
}
void graphs(){for(int n=2;n<=5;++n){vector<E> all;for(int i=0;i<n;++i)for(int j=0;j<i;++j)all.emplace_back(j,i);
    for(int m=0;m<(1<<all.size());++m){vector<E> e;for(int j=0;j<int(all.size());++j)if(m>>j&1)e.push_back(all[j]);
        auto d=graph(n,e);if(find(d[0].begin(),d[0].end(),INF)==d[0].end()){
            vector<Mat> miss;for(int u=0;u<n;++u)miss.push_back(graph(n,e,u));
            vector<Mat> adds;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(d[i][j]>1){auto f=e;f.emplace_back(i,j);adds.push_back(graph(n,f));}
            for(int a=0;a<n;++a)for(int b=0;b<a;++b){
                set<E> good;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(i!=a&&j!=a&&i!=b&&j!=b&&miss[a][i][j]==INF&&miss[b][i][j]==INF)good.emplace(j,i);
                auto q=MandatoryTwoStopEndpointPairs::solve(n,e,a,b);set<E> res;for(int x:q.left)for(int y:q.right)res.emplace(min(x,y),max(x,y));
                ck(q.count()==good.size()&&res==good);uint64_t safe=0;for(const auto &p:adds)safe+=p[a][b]==d[a][b];ck(NonshorteningRoadAdditions::count(n,e,a,b)==safe);
            }
        }
        int k=int(e.size());vector<int>memo(1<<k,-1);auto z=DisjointTwoRoadExcursions::solve(n,e);ck(int(z.size())==maxpairs(e,(1<<k)-1,memo));
        set<int> used;for(auto t:z){ck(t.first>=0&&t.first<k&&t.second>=0&&t.second<k&&used.insert(t.first).second&&used.insert(t.second).second);
            ck(e[t.first]==E(min(t.start,t.via),max(t.start,t.via))&&e[t.second]==E(min(t.end,t.via),max(t.end,t.via)));}
        auto r=MostBalancedOneWayStations::solve(n,e);int best=-1;
        for(int mask=0;mask<(1<<k);++mask){vector<int> bal(n);for(int i=0;i<k;++i){auto [a,b]=e[i];if(mask>>i&1)swap(a,b);++bal[a];--bal[b];}best=max(best,int(count(bal.begin(),bal.end(),0)));}
        vector<int> bal(n);ck(r.oriented.size()==e.size());for(int i=0;i<k;++i){auto [a,b]=r.oriented[i];ck(E(min(a,b),max(a,b))==e[i]);++bal[a];--bal[b];}
        ck(best==r.count&&best==count(bal.begin(),bal.end(),0));
    }
}}
void treeweights(mt19937 &rng){for(int z=0;z<450;++z){int n=1+int(rng()%11);vector<HeaviestRoadPathFrequencies::Road> e;
    vector<vector<E>> g(n);for(int i=1;i<n;++i){int p=int(rng()%i);e.push_back({p,i,int(rng()%5)-2});g[p].emplace_back(i,i-1);g[i].emplace_back(p,i-1);}
    vector<uint64_t> ans(n-1);for(int s=0;s<n;++s){vector<int> path;auto dfs=[&](auto&& self,int u,int p)->void{
        if(!path.empty()){auto maxw=e[path[0]].weight;for(int id:path)maxw=max(maxw,e[id].weight);for(int id:path)ans[id]+=e[id].weight==maxw;}
        for(auto [v,id]:g[u])if(v!=p){path.push_back(id);self(self,v,u);path.pop_back();}
    };dfs(dfs,s,-1);}ck(HeaviestRoadPathFrequencies::solve(n,e)==ans);
}}
void ordered(mt19937&rng){for(int z=0;z<450;++z){int n=1+int(rng()%6),k=int(rng()%13);vector<IncreasingTimeAndFareItinerary::Road> e;
    for(int i=0;i<k;++i)e.push_back({int(rng()%n),int(rng()%n),int(rng()%6)-3});
    auto valid=[&](const vector<int>&p){for(size_t i=0;i<p.size();++i){
        if(p[i]<0||p[i]>=k)return false;
        if(i&&(p[i-1]>=p[i]||e[p[i-1]].to!=e[p[i]].from||e[p[i-1]].weight>=e[p[i]].weight))return false;
    }return true;};
    size_t best=0;for(int mask=0;mask<(1<<k);++mask){vector<int> p;for(int i=0;i<k;++i)if(mask>>i&1)p.push_back(i);if(valid(p))best=max(best,p.size());}
    auto r=IncreasingTimeAndFareItinerary::solve(n,e);ck(valid(r)&&r.size()==best);
}}
void colors(mt19937&rng){for(int z=0;z<350;++z){int n=1+int(rng()%7),m=int(rng()%7);
    vector<int> p(n,-1);for(int i=1;i<n;++i)p[i]=int(rng()%i);
    vector<vector<int>> bags(n);for(int t=0;t<m;++t){if(rng()%7==0)continue;int top=int(rng()%n);vector<int> ok(n);ok[top]=1;
        for(int i=top;i<n;++i){if(i>top)ok[i]=ok[p[i]]&&rng()%3;if(ok[i])bags[i].push_back(t);}
    }
    auto r=ConnectedStationBagLineColors::solve(p,m,bags);vector<int> a(m);
    auto valid=[&](const vector<int>& v){for(auto &bag:bags){set<int> col;for(int id:bag)if(!col.insert(v[id]).second)return false;}return true;};
    ck(valid(r.line));for(int c:r.line)ck(0<=c&&c<r.colors);
    int b=0;for(;b<=m;++b){auto f=[&](auto&& self,int i)->bool{if(i==m)return valid(a);
            for(int c=0;c<b;++c){a[i]=c;if(self(self,i+1))return true;}return false;};
        if(f(f,0))break;}ck(r.colors==b);
}}
void taxis(mt19937&rng){for(int z=0;z<240;++z){int n=1+int(rng()%9);auto d=matrix(n);vector<FlatFareLocalTaxiRelays::Road> e;
    for(int k=0;k<2*n;++k){int u=int(rng()%n),v=int(rng()%n),w=int(rng()%9);e.push_back({u,v,unsigned(w)});d[u][v]=d[v][u]=min(d[u][v],w);}
    floyd(d);auto f=matrix(n);vector<FlatFareLocalTaxiRelays::Taxi> cars;
    for(int i=0;i<n;++i){unsigned radius=unsigned(rng()%11),fare=unsigned(rng()%12);cars.push_back({radius,fare});
        for(int j=0;j<n;++j)if(i!=j&&unsigned(d[i][j])<=radius)f[i][j]=int(fare);}
    floyd(f);for(int s=0;s<n;++s)for(int t=0;t<n;++t){auto r=FlatFareLocalTaxiRelays::solve(cars,e,s,t);if(f[s][t]==INF){ck(!r);continue;}
        ck(r&&r->cost==unsigned(f[s][t])&&r->stops.front()==s&&r->stops.back()==t);uint64_t fare=0;
        for(size_t i=1;i<r->stops.size();++i){int u=r->stops[i-1],v=r->stops[i];ck(unsigned(d[u][v])<=cars[u].radius);fare+=cars[u].fare;}ck(fare==r->cost);}
}}
void marbles(mt19937&rng){for(int z=0;z<400;++z){int n=1+int(rng()%8);vector<MonotoneLabelAlternatingMarbles::Road> e;
    for(int j=0;j<n;++j)for(int i=0;i<j;++i)if(rng()%3==0)e.push_back({j,i,int(rng()%4)});
    auto r=MonotoneLabelAlternatingMarbles::solve(n,e);
    auto win=[&](auto&& self,int a,int b,int k)->bool{for(auto [u,v,w]:e)if(a==u&&w>=k&&!self(self,b,v,w))return true;return false;};
    for(int a=0;a<n;++a)for(int b=0;b<n;++b)for(int k=0;k<=4;++k)ck((r[a][b]>=k)==win(win,a,b,k));
}}
void route_digits(mt19937&rng){for(int z=0;z<400;++z){int n=1+int(rng()%8),m=int(rng()%25),s=int(rng()%n);unsigned mod=1+rng()%997;
    vector<E> e;for(int i=0;i<m;++i)e.emplace_back(int(rng()%n),int(rng()%n));auto r=SmallestJoinedRoadNumber::solve(n,e,s,mod);
    vector<string> d(n,"!");d[s]="";for(int it=1;it<n;++it){auto next=d;for(int i=0;i<m;++i){auto [a,b]=e[i];for(int j=0;j<2;++j){if(d[a]!="!"){
        string cand=d[a]+to_string(i+1);if(next[b]=="!"||cand.size()<next[b].size()||(cand.size()==next[b].size()&&cand<next[b]))next[b]=cand;}swap(a,b);}}d.swap(next);}
    for(int j=0;j<n;++j){if(d[j]=="!"){ck(r[j].digits==-1);continue;}unsigned val=0;for(char c:d[j])val=(val*10+unsigned(c-'0'))%mod;ck(r[j].residue==val&&r[j].digits==int(d[j].size()));}
}}
int main(){
    mt19937 rng(271229);graphs();treeweights(rng);ordered(rng);colors(rng);taxis(rng);marbles(rng);route_digits(rng);
    auto rejects=[](auto f){try{f();}catch(const invalid_argument&){return true;}return false;};
    ck(rejects([]{(void)ConnectedStationBagLineColors::solve(vector<int>{-1,0,1},1,vector<vector<int>>{{0},{},{0}});}));
    ck(rejects([]{(void)NonshorteningRoadAdditions::count(2,vector<E>{{0,1},{0,1}},0,1);}));
    ck(rejects([]{(void)MonotoneLabelAlternatingMarbles::solve(1,vector<MonotoneLabelAlternatingMarbles::Road>{{0,0,0}});}));
    auto multi=MostBalancedOneWayStations::solve(2,vector<E>{{0,1},{0,1},{1,1}});ck(multi.count==2);
    cout<<checks<<" comparisons\n";
}
