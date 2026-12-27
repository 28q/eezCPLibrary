#include "daily/algorithm/ExactCountStationLampEdgeFlips.hpp"
#include "daily/algorithm/FairFrontRequeueSurvival.hpp"
#include "daily/algorithm/ProportionalTeamMergeWinCounts.hpp"
#include "daily/algorithm/NoncollinearThreeStopTreeTrips.hpp"
#include "daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp"
#include "daily/algorithm/ExactStepTreeStopWitness.hpp"
#include "daily/algorithm/OrderedTrainCouplingYard.hpp"
#include "daily/algorithm/MinimumFrustrationDeliveryOrder.hpp"
#include "daily/algorithm/LargestOtherTownTripExpense.hpp"
#include "daily/algorithm/NeighborBroadcastLabelHistory.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using M=vector<V>;using P=pair<int,int>;using U=uint64_t;
int main(){int checks=0;auto ck=[&](bool test){assert(test);++checks;};mt19937 gen(387913);auto R=[&](int n){return int(gen()%n);};
    for(int t=0;t<260;++t){int n=1+R(8),m=R(10);vector<P>e;for(int i=0;i<m;++i)e.emplace_back(R(n),R(n));
        V attainable(n+1);for(int mask=0;mask<(1<<m);++mask){V on(n);for(int j=0;j<m;++j)if(mask>>j&1){on[e[j].first]^=1;on[e[j].second]^=1;}attainable[accumulate(on.begin(),on.end(),0)]=1;}
        for(int k=0;k<=n;++k){auto r=exact_count_station_lamp_edge_flips(n,e,k);ck(bool(r)==bool(attainable[k]));if(r){V on(n),used(m);for(int j:*r){ck(j>=0 && j<m && !used[j]++);on[e[j].first]^=1;on[e[j].second]^=1;}ck(accumulate(on.begin(),on.end(),0)==k);}}
        vector<int64_t> init(n),sent;for(auto& v:init)v=R(25)-12;auto final=init;V ops;for(int i=0;i<18;++i){int x=R(n);ops.push_back(x);auto z=final[x];sent.push_back(z);
            for(auto[a,b]:e){if(a==x)final[b]=z;if(b==x)final[a]=z;}}auto history=neighbor_broadcast_label_history(init,e,ops);ck(history.final==final && history.transmitted==sent);}
    const U mod=998244353;auto power=[&](U a,U e){U r=1;while(e){if(e%2)r=r*a%mod;a=a*a%mod;e/=2;}return r;};vector<U> old{1};
    for(int n=1;n<=35;++n){vector<U> ans(n);if(n==1)ans[0]=1;else for(int gone=0;gone<n;++gone){
            U probability=power(2,n-1-gone)*power((power(2,n)+mod-1)%mod,mod-2)%mod;
            for(int pos=0;pos<n-1;++pos){int original=(gone+1+pos)%n;ans[original]=(ans[original]+probability*old[pos])%mod;}}
        auto actual=fair_front_requeue_survival(n);ck(equal(ans.begin(),ans.end(),actual.begin()));old=ans;}
    for(int z=0;z<350;++z){int n=1+R(12),m=R(n);M groups;for(int i=0;i<n;++i)groups.push_back({i});vector<P> matches;vector<uint32_t> expected(n);
        while(m--){int a=R(int(groups.size())),b=R(int(groups.size())-1);b+=b>=a;matches.emplace_back(groups[a][R(int(groups[a].size()))],groups[b][R(int(groups[b].size()))]);
            U inv=power(groups[a].size()+groups[b].size(),mod-2);for(int k:{a,b})for(int v:groups[k])expected[v]=uint32_t((expected[v]+groups[k].size()*inv)%mod);
            groups[a].insert(groups[a].end(),groups[b].begin(),groups[b].end());groups.erase(groups.begin()+b);}
        ck(proportional_team_merge_win_counts(n,matches)==expected);}
    for(int r=0;r<310;++r){int n=1+R(10);M d(n,V(n,999)),weight=d;V p(n,-1);vector<uint32_t>len(n),fee(n);for(int i=0;i<n;++i){d[i][i]=weight[i][i]=0;fee[i]=R(18);
            if(i){p[i]=R(i);len[i]=R(8);d[i][p[i]]=d[p[i]][i]=1;weight[i][p[i]]=weight[p[i]][i]=int(len[i]);}}
        for(int h=0;h<n;++h)for(int a=0;a<n;++a)for(int b=0;b<n;++b){d[a][b]=min(d[a][b],d[a][h]+d[h][b]);weight[a][b]=min(weight[a][b],weight[a][h]+weight[h][b]);}
        int triples=0;for(int a=0;a<n;++a)for(int b=0;b<a;++b)for(int c=0;c<b;++c){int x=d[a][b],y=d[a][c],z=d[b][c];triples+=x+y!=z && x+z!=y && y+z!=x;}
        ck(noncollinear_three_stop_tree_trips(p)==U(triples));auto expense=largest_other_town_trip_expense(p,len,fee);vector<pair<int,uint32_t>> queries;
        for(int a=0;a<n;++a){int best=-1;for(int b=0;b<n;++b)if(b!=a)best=max(best,weight[a][b]+int(fee[b]));
            ck(bool(expense[a])==(best>=0));if(expense[a]){auto[f,to]=*expense[a];ck(to!=a && f==U(best) && f==weight[a][to]+U(fee[to]));}
            for(int k=0;k<=n;++k)queries.emplace_back(a,k);}
        auto target=exact_step_tree_stop_witness(p,queries);for(size_t j=0;j<queries.size();++j){auto[a,k]=queries[j];int v=target[j];
            ck(v<0?find(d[a].begin(),d[a].end(),int(k))==d[a].end():v<n && d[a][v]==int(k));}}
    for(int t=0;t<200;++t){int left=1+R(5),right=1+R(5),n=left+right;vector<P> e;for(int i=1;i<left;++i)e.emplace_back(i,R(i));for(int i=1;i<right;++i)e.emplace_back(left+i,left+R(i));
        for(int j=0;j<6;++j){if(R(2))e.emplace_back(R(left),R(left));else e.emplace_back(left+R(right),left+R(right));}
        auto test=[&](int x,int y){M g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}g[x].push_back(y);g[y].push_back(x);V d(n,-1),q{0};d[0]=0;
            for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=d[q[i]]+1;q.push_back(u);}
            return d.back();};int best=0;for(int a=0;a<left;++a)for(int b=left;b<n;++b)best=max(best,test(a,b));
        auto r=longest_link_between_disjoint_networks(n,e,0,n-1);ck(r.length==best && test(r.left,r.right)==best);}
    for(int t=0;t<220;++t){int n=1+R(8);M trains;for(int i=0;i<n;++i)trains.push_back({i});OrderedTrainCouplingYard yard(n);
        auto which=[&](int v){for(int j=0;j<int(trains.size());++j)if(find(trains[j].begin(),trains[j].end(),v)!=trains[j].end())return j;return -1;};
        for(int i=0;i<36;++i){int a=R(n),b=R(n),x=which(a),y=which(b);if(R(2)){bool ok=x!=y && trains[x].back()==a && trains[y].front()==b;ck(yard.couple(a,b)==ok);
                if(ok){trains[x].insert(trains[x].end(),trains[y].begin(),trains[y].end());trains.erase(trains.begin()+y);}}
            else{auto it=find(trains[x].begin(),trains[x].end(),a);bool ok=x==y && next(it)!=trains[x].end() && *next(it)==b;ck(yard.uncouple(a,b)==ok);
                if(ok){V rest(next(it),trains[x].end());trains[x].erase(next(it),trains[x].end());trains.push_back(rest);}}
            int v=R(n);ck(yard.train(v)==trains[which(v)]);}}
    for(int r=0;r<190;++r){int n=1+R(8);V want(n),order(n);vector<uint32_t> cost(n);iota(order.begin(),order.end(),0);for(int i=0;i<n;++i){want[i]=R(n);cost[i]=R(20);}
        auto score=[&](const V& plan){V seen(n);int sum=0;for(int v:plan){if(seen[want[v]])sum+=cost[v];seen[v]=1;}return sum;};
        int best=999;do{best=min(best,score(order));}while(next_permutation(order.begin(),order.end()));auto [total,seq]=minimum_frustration_delivery_order(want,cost);
        ck(total==U(best) && score(seq)==best);sort(seq.begin(),seq.end());ck(seq==order);}
    std::cout<<checks<<" comparisons\n";
}