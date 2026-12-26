#include "daily/algorithm/TwoExplorerStampThreshold.hpp"
#include "daily/algorithm/FourDirectionPrescribedJumps.hpp"
#include "daily/algorithm/OneUseInspectionBridges.hpp"
#include "daily/algorithm/MandatorySubsequenceRoadLabels.hpp"
#include "daily/algorithm/MaximumTreeMetricItinerary.hpp"
#include "daily/algorithm/OptionalAirportPortNetwork.hpp"
#include "daily/algorithm/AlternatingLotusLeaps.hpp"
#include "daily/algorithm/SingleBonusMealReturn.hpp"
#include "daily/algorithm/AncestorReturnPasses.hpp"
#include "daily/algorithm/CapacityFeeRouteRatio.hpp"
#include <cassert>
#include <bit>
#include <numeric>
#include <iostream>
#include <random>
#include <set>
#include <tuple>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(){mt19937 rng(271149);auto rr=[&](int n){return int(rng()%n);};int checks=0;auto ok=[&](bool v){assert(v);++checks;};const int inf=100000;
    for(int rep=0;rep<450;++rep){
        int n=1+rr(6),s=rr(n);vector<P>e;for(int i=0;i<rr(5)+2;++i)e.emplace_back(rr(n),rr(n));
        vector<StampVisit>query;for(int i=0;i<8;++i)query.push_back({rr(n),rr(n),rr(n+2)});
        auto stamps=two_explorer_thresholds(n,e,query);
        for(int i=0;i<8;++i){auto [a,b,k]=query[i];int ans=-1;for(int day=0;day<=int(e.size());++day){
                int seen=1<<a|1<<b;for(int z=0;z<n;++z)for(int j=0;j<day;++j){auto [u,v]=e[j];if(seen&(1<<u|1<<v))seen|=1<<u|1<<v;}
                if(popcount(unsigned(seen))>=k){ans=day;break;}}ok(ans==stamps[i]);}
        V mark;int goal=0;for(int i=0;i<int(e.size());++i)if(rr(2)){mark.push_back(i);goal|=1<<i;}
        // State: current city, mask of special edges used at most once. Start anywhere.
        vector<pair<int,int>>q;set<P>states;for(int i=0;i<n;++i){q.emplace_back(i,0);states.emplace(i,0);}bool can=false;
        for(size_t k=0;k<q.size();++k){auto [u,mask]=q[k];if(mask==goal){can=true;break;}for(int id=0;id<int(e.size());++id){
                auto [a,b]=e[id];if(b==u)swap(a,b);if(a!=u||(mask>>id&1))continue;P to{b,mask|(goal&(1<<id))};
                if(states.insert(to).second)q.push_back(to);}}
        auto route=one_use_inspection_bridges(n,e,mark);ok(can==bool(route));
        if(route){UnionFind free(n);for(int i=0;i<int(e.size());++i)if(!(goal>>i&1))free.merge(e[i].first,e[i].second);
            int at=-1,used=0;for(auto [id,rev]:*route){auto [a,b]=e[id];if(rev)swap(a,b);ok((goal>>id&1)&&!(used>>id&1)&&(at==-1||free.same(a,at)));used|=1<<id;at=b;}ok(used==goal);}
        V label(n),pat(rr(6));for(auto&x:label)x=rr(3);for(auto&x:pat)x=rr(3);V expected(n,-1);
        auto walk=[&](auto&& self,int u,int seen,int k)->void{k+=k<int(pat.size())&&label[u]==pat[k];
            expected[u]=expected[u]<0?k:min(expected[u],k);for(auto [a,b]:e)if(a==u&&!(seen>>b&1))self(self,b,seen|(1<<b),k);};
        walk(walk,s,1<<s,0);ok(mandatory_road_prefix(label,e,s,pat)==expected);
        int N=2+rr(12);vector<int32_t>val(N);for(auto&v:val)v=rr(15)-7;
        auto simulate=[&](int A,int B)->optional<int64_t>{int at=0,mask=1;int64_t score=0;
            for(int i=0;i<=N;++i){at+=i%2?-B:A;if(at==N-1)return score;if(at<0||at>=N||(mask>>at&1))return {};mask|=1<<at;score+=val[at];}return {};};
        int64_t best=0;for(int A=1;A<N;++A)for(int B=1;B<N;++B){auto score=simulate(A,B);if(score)best=max(best,*score);}
        auto lotus=alternating_lotus_leaps(val);ok(lotus.score==best&&simulate(lotus.forward,lotus.backward)==lotus.score);
        V parent(n,-1);vector<TreeMetricRoad>tree;vector<V>dis(n,V(n,inf));vector<P>direct;
        for(int i=0;i<n;++i)dis[i][i]=0;
        for(int i=1;i<n;++i){parent[i]=rr(i);int w=rr(9);tree.push_back({i,parent[i],unsigned(w)});dis[i][parent[i]]=dis[parent[i]][i]=w;direct.emplace_back(parent[i],i);}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)dis[i][j]=min(dis[i][j],dis[i][k]+dis[k][j]);
        V perm(n);iota(perm.begin(),perm.end(),0);int far=0;do{int sum=0;for(int i=1;i<n;++i)sum+=dis[perm[i-1]][perm[i]];far=max(far,sum);}while(next_permutation(perm.begin(),perm.end()));ok(maximum_tree_metric_itinerary(n,tree)==unsigned(far));
        AncestorReturnPasses ret(parent);for(int j=0;j<8;++j){int v=rr(n),a=v;while(a!=0&&rr(2))a=parent[a];ret.add_return(v,a);direct.emplace_back(v,a);
            for(int x=0;x<n;++x){int mask=1<<x;for(int round=0;round<n;++round)for(auto [l,r]:direct)if(mask>>l&1)mask|=1<<r;ok(ret.least(x)==int(countr_zero(unsigned(mask))));}}
        vector<MealRoad>meal;vector<V>f(n,V(n,inf));for(int i=0;i<n;++i)f[i][i]=0;for(auto [a,b]:e){int w=rr(8);f[a][b]=f[b][a]=min(f[a][b],w);meal.push_back({a,b,unsigned(w)});}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)f[i][j]=min(f[i][j],f[i][k]+f[k][j]);
        vector<MealStop>p;for(int i=0;i<n;++i)if(rr(2))p.push_back({i,unsigned(rr(11))});auto v=meal_return_savings(n,meal,p,s);
        for(int i=0;i<n;++i){optional<int> want;for(auto [u,bb]:p)if(f[i][u]<inf&&f[u][s]<inf){int w=f[i][s]-f[i][u]-f[u][s]+int(bb);if(!want||*want<w)want=w;}ok(v[i]==want);}
        if(n>=2){vector<FreightPipe>pipes;for(auto [a,b]:e)pipes.push_back({a,b,unsigned(1+rr(8)),unsigned(1+rr(20))});
            int num=0,den=1;auto dfs=[&](auto&& self,int u,int mask,int sum,int cap)->void{
                if(u==n-1){if(cap*den>num*sum){num=cap;den=sum;}return;}
                for(auto [a,b,w,c]:pipes){if(b==u)swap(a,b);if(a==u&&!(mask>>b&1))self(self,b,mask|1<<b,sum+w,min(cap,int(c)));}};
            dfs(dfs,0,1,0,inf);auto z=capacity_fee_ratio(n,pipes,0,n-1);ok(num?z&&z->first*den==num*z->second:!z);}
    }
    for(int rep=0;rep<350;++rep){int n=1+rr(4);vector<uint32_t>a(n),b(n);for(auto&v:a)v=rr(8);for(auto&v:b)v=rr(8);
        vector<FacilityBridge>e;for(int i=0;i<4;++i)e.push_back({rr(n),rr(n),unsigned(rr(8))});
        int best=inf;for(int air=0;air<(1<<n);++air)for(int sea=0;sea<(1<<n);++sea)for(int r=0;r<16;++r){
            int cost=0;V adj(n);for(int i=0;i<n;++i){adj[i]=1<<i;if(air>>i&1){adj[i]|=air;cost+=a[i];}if(sea>>i&1){adj[i]|=sea;cost+=b[i];}}
            for(int j=0;j<4;++j)if(r>>j&1){auto [u,v,w]=e[j];adj[u]|=1<<v;adj[v]|=1<<u;cost+=w;}
            for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(adj[i]>>k&1)adj[i]|=adj[k];
            if(adj[0]==(1<<n)-1)best=min(best,cost);}
        ok(optional_terminal_network(a,b,e)==unsigned(best));}
    for(int rep=0;rep<200;++rep){int n=rr(7);vector<uint32_t>a(n);for(auto&x:a)x=rr(5);set<P>can{{0,0}};for(int d:a){set<P> nxt;
            for(auto [x,y]:can)for(auto [dx,dy]:{P{0,d},P{0,-d},P{d,0},P{-d,0}})nxt.emplace(x+dx,y+dy);
            can=std::move(nxt);}
        for(int x=-10;x<=10;++x)for(int y=-10;y<=10;++y){auto r=prescribed_compass_jumps(a,x,y);ok(bool(r)==can.contains({x,y}));
            if(r){int tx=0,ty=0;ok(int(r->size())==n);for(int i=0;i<n;++i){char c=(*r)[i];tx+=int(a[i])*((c=='R')-(c=='L'));ty+=int(a[i])*((c=='U')-(c=='D'));}ok(tx==x&&ty==y);}}}
    cout<<checks<<" independent checks\n";
}
