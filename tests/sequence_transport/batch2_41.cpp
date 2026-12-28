#include "daily/algorithm/RootShortcutEccentricityProfile.hpp"
#include "daily/algorithm/TwiceTraversableTreeRewards.hpp"
#include "daily/algorithm/LongCycleOrIndependentStations.hpp"
#include "daily/algorithm/CyclicTwoHopTreeTour.hpp"
#include "daily/algorithm/FixedAncestorPileGameAllRoots.hpp"
#include "daily/algorithm/CommonDivisorTreeTrip.hpp"
#include "daily/algorithm/NoncrossingCircularTreePlacements.hpp"
#include "daily/algorithm/UniformSubtreeClearanceRounds.hpp"
#include "daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp"
#include "daily/algorithm/GrowingTreeSubtreeCredits.hpp"
#include <iostream>
#include <random>
#include <cassert>
#include <set>
#include <map>
#include <numeric>
#include <bit>
using namespace std;using namespace eez::daily;
int checks=0;void ck(bool x){++checks;assert(x);}mt19937 mt(38927);int R(int n){return int(mt()%n);}
struct Tree {int n;vector<int>p;vector<vector<int>>d,g;
    explicit Tree(int k):n(k),p(k,-1),d(k,vector<int>(k,99)),g(k){
        for(int i=0;i<n;i++){d[i][i]=0;if(i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);d[i][p[i]]=d[p[i]][i]=1;}}
        for(int h=0;h<n;h++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][h]+d[h][j]);}
    vector<int> root(int s)const{vector<int>r(n,-1),q{s};for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(u!=r[q[i]]){r[u]=q[i];q.push_back(u);}return r;}
};
void distance_tests(){
    for(int it=0;it<400;it++){Tree t(1+R(9));int n=t.n,s=R(n);auto p=t.root(s);
        auto a=RootShortcutEccentricityProfile::profile(p);for(int x=1;x<=n;x++){int want=99;
            for(int u=0;u<n;u++)for(int v=0;v<n;v++){int far=0;for(int z=0;z<n;z++)far=max(far,min({t.d[s][z],t.d[s][u]+x+t.d[v][z],t.d[s][v]+x+t.d[u][z]}));want=min(want,far);}
            ck(a[x-1]==want);}
        vector<uint32_t> labels(n);for(auto&v:labels)v=1+R(100);int longest=0;
        for(int u=0;u<n;u++)for(int v=0;v<n;v++){unsigned g=0;for(int z=0;z<n;z++)if(t.d[u][z]+t.d[z][v]==t.d[u][v])g=gcd(g,labels[z]);if(g>1)longest=max(longest,1+t.d[u][v]);}
        ck(CommonDivisorTreeTrip::longest(p,labels)==longest);
        auto extra=GrowingTreeDoubleCentroidDeficit::extra(t.p);for(int k=1;k<=n;k++){int want=k;for(int v=1;v<k;v++){int size=0;for(int u=0;u<k;u++){int w=u;while(w>=0&&w!=v)w=t.p[w];size+=w==v;}want=min(want,abs(k-2*size));}ck(extra[k-1]==want);}
    }
}
void profit(){
    for(int it=0;it<210;it++){Tree t(1+R(7));int n=t.n;vector<uint32_t>a(n),w(n);for(int v=0;v<n;v++){a[v]=R(11);w[v]=R(10);}
        TwiceTraversableTreeRewards q(t.p,w,a);
        for(int s=0;s<n;s++){vector<int>best(n,-10000),uses(n);auto dfs=[&](auto&&self,int v,int seen,int val)->void{best[v]=max(best[v],val);
            for(int u:t.g[v]){int k=max(u,v);if(uses[k]==2)continue;++uses[k];self(self,u,seen|(1<<u),val-int(w[k])+((seen>>u&1)?0:int(a[u])));--uses[k];}};
            dfs(dfs,s,1<<s,int(a[s]));for(int v=0;v<n;v++)ck(q.profit(s,v)==best[v]);}
    }
}
void certificates(){
    for(int it=0;it<410;it++){Tree t(5+R(12));int n=t.n;vector<pair<int,int>>e;vector<vector<bool>>adj(n,vector<bool>(n));
        for(int i=1;i<n;i++)for(int j=0;j<i;j++)if(t.p[i]==j||R(4)==0){e.emplace_back(i,j);adj[i][j]=adj[j][i]=true;}
        auto z=LongCycleOrIndependentStations::find(n,e);int k=1;while(k*k<n)++k;int m=int(z.vertices.size());
        ck(int(set<int>(z.vertices.begin(),z.vertices.end()).size())==m);ck(z.cycle?m>=k:m==k);
        for(int i=0;i<m;i++){if(z.cycle)ck(adj[z.vertices[i]][z.vertices[(i+1)%m]]);else for(int j=0;j<i;j++)ck(!adj[z.vertices[i]][z.vertices[j]]);}
    }
}
void tours(){
    for(int it=0;it<150;it++){Tree t(1+R(8));int n=t.n;vector<int>p(n);iota(p.begin(),p.end(),0);bool ok=false;int count=0;
        do{bool good=true;for(int i=0;i<n;i++)good&=t.d[p[i]][p[(i+1)%n]]<=2;ok|=good;
            bool safe=true;for(int u=1;u<n;u++)for(int v=u+1;v<n;v++){int f=t.p[u],h=t.p[v];if(f==v||h==u||h==f)continue;int lo=min(p[u],p[f]),hi=max(p[u],p[f]);bool a=lo<p[v]&&p[v]<hi,b=lo<p[h]&&p[h]<hi;if(a!=b)safe=false;}count+=safe;
        }while(next_permutation(p.begin(),p.end()));
        auto z=CyclicTwoHopTreeTour::tour(t.p);ck(bool(z)==ok);if(z){ck(int(set<int>(z->begin(),z->end()).size())==n);for(int i=0;i<n;i++)ck(t.d[(*z)[i]][(*z)[(i+1)%n]]<=2);}
        unsigned mod=1+R(12000);ck(NoncrossingCircularTreePlacements::count(t.p,mod)==unsigned(count)%mod);
    }
}
void game(){
    for(int it=0;it<140;it++){Tree t(1+R(6));int n=t.n,k=1+R(n+1);vector<uint64_t>a(n);for(int q=R(6);q--;)++a[R(n)];
        auto z=FixedAncestorPileGameAllRoots::first_wins(t.p,a,k);
        for(int s=0;s<n;s++){auto p=t.root(s);map<vector<uint64_t>,bool>memo;
            auto play=[&](auto&&self,vector<uint64_t> state)->bool{if(auto j=memo.find(state);j!=memo.end())return j->second;
                bool best=false;for(int v=0;v<n&&!best;v++){int w=v;for(int h=0;h<k&&w>=0;h++)w=p[w];if(w<0)continue;for(uint64_t j=1;j<=state[v];j++){auto b=state;b[v]-=j;b[w]+=j;if(!self(self,b)){best=true;break;}}}
                return memo.emplace(std::move(state),best).first->second;};ck(z[s]==play(play,a));}}
}
void clear_and_grow(){
    for(int it=0;it<210;it++){Tree t(1+R(8));int s=R(t.n);vector<long double> ex(1<<t.n);
        for(int mask=1;mask<(1<<t.n);mask++){for(int v=0;v<t.n;v++)if(mask>>v&1){int b=mask;for(int u=0;u<t.n;u++)if(t.d[s][v]+t.d[v][u]==t.d[s][u])b&=~(1<<u);ex[mask]+=1+ex[b];}ex[mask]/=popcount(unsigned(mask));}
        ck(abs(UniformSubtreeClearanceRounds::expected(t.root(s))-ex.back())<1e-11L);}
    for(int it=0;it<750;it++){using G=GrowingTreeSubtreeCredits;vector<G::Event>events;vector<int>p{-1};vector<int64_t>a{0};
        for(int q=R(60);q--;){int v=R(int(p.size()));if(R(3)==0){events.push_back(G::Event::leaf(v));p.push_back(v);a.push_back(0);}else{int w=R(41)-20;events.push_back(G::Event::add(v,w));for(int j=0;j<int(p.size());j++){int u=j;while(u>=0&&u!=v)u=p[u];if(u==v)a[j]+=w;}}}
        ck(G::balances(events)==a);}
}
int main(){distance_tests();profit();certificates();tours();game();clear_and_grow();cout<<checks<<" independent oracle comparisons\n";}
