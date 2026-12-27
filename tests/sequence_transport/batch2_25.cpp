#include "daily/algorithm/BestArrivalBeforeWindowClose.hpp"
#include "daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp"
#include "daily/algorithm/MostIncreasingTourStops.hpp"
#include "daily/algorithm/TwoTreeChainAntichainStations.hpp"
#include "daily/algorithm/EditableDownwardAndDepotRoads.hpp"
#include "daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp"
#include "daily/algorithm/TiedInterviewServerPossibilities.hpp"
#include "daily/algorithm/BestNoWorseGiftRedistribution.hpp"
#include "daily/algorithm/ExpectedRandomPreorderStationTime.hpp"
#include "daily/algorithm/LargestRootRankByLeafPermutation.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;using namespace eez::daily;using V=vector<int>;using M=vector<V>;using U=uint64_t;using I=int64_t;
int main(){int checks=0;auto ck=[&](bool x){assert(x);++checks;};mt19937 gen(174276);auto R=[&](int n){return int(gen()%n);};
    for(int q=0;q<800;++q){U s=R(10),d=1+R(5),end=s+R(15);vector<U> arrivals(R(9));for(auto& x:arrivals)x=R(22);sort(arrivals.begin(),arrivals.end());
        optional<tuple<U,U,U>> expected;for(U t=0;t<=end;++t){U f=s;for(auto x:arrivals)if(x<=t)f=max(f,x)+d;U at=max(t,f);
            if(at+d<=end){tuple v{at-t,t,at};if(!expected || v<*expected)expected=v;}}
        auto z=best_arrival_before_window_close(s,end,d,arrivals);ck(bool(z)==bool(expected));if(z)ck(tuple{z->wait,z->arrival,z->start}==*expected);}
    for(int t=0;t<195;++t){int n=1+R(8);V p(n,-1),other(n,-1),mark(n),ops(n);vector<I> val(n);M g(n),ch(n);for(int v=0;v<n;++v){
            mark[v]=R(2);ops[v]=R(2);val[v]=R(13)-6;if(v){other[v]=R(v);p[v]=R(v);g[v].push_back(p[v]);g[p[v]].push_back(v);ch[p[v]].push_back(v);}}
        int limit=R(6);auto z=consecutive_mark_limited_leaf_arrivals(p,mark,limit);V possible;for(int v=0;v<n;++v)if(ch[v].empty()){
            int longest=0,last=0;for(int u=v;u>=0;u=p[u]){last=mark[u]?last+1:0;longest=max(last,longest);}if(longest<=limit)possible.push_back(v);}
        sort(z.begin(),z.end());ck(z==possible);
        auto path=[&](int s,int t){V prev(n,-1),q{s};prev[s]=s;for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(prev[u]<0){prev[u]=q[i];q.push_back(u);}V result{t};while(result.back()!=s)result.push_back(prev[result.back()]);reverse(result.begin(),result.end());return result;};
        int bestlen=0;for(int s=0;s<n;++s)for(int e=0;e<n;++e){auto cand=path(s,e);int len=int(cand.size());for(int mask=1;mask<(1<<len);++mask){
                    I last=numeric_limits<I>::min();bool ok=true;for(int j=0;j<len;++j)if(mask>>j&1){if(val[cand[j]]<=last)ok=false;last=val[cand[j]];}if(ok)bestlen=max(bestlen,popcount(unsigned(mask)));}}
        auto lis=most_increasing_tour_stops(p,val);ck(int(lis.size())==bestlen);auto route=path(lis.front(),lis.back());size_t h=0;for(int x:route)if(h<lis.size() && lis[h]==x)++h;ck(h==lis.size());for(size_t j=1;j<lis.size();++j)ck(val[lis[j-1]]<val[lis[j]]);
        auto anc=[&](const V& pr,int a,int b){while(b>=0 && b!=a)b=pr[b];return b==a;};auto chainanti=[&](int mask){for(int a=0;a<n;++a)if(mask>>a&1)for(int b=a+1;b<n;++b)if(mask>>b&1){
                    if(!anc(p,a,b) && !anc(p,b,a))return false;
                    if(anc(other,a,b) || anc(other,b,a))return false;}
            return true;};
        int width=0;for(int mask=0;mask<(1<<n);++mask)if(chainanti(mask))width=max(width,popcount(unsigned(mask)));auto both=two_tree_chain_antichain_stations(p,other);int used=0;for(int x:both)used|=1<<x;
        ck(width==int(both.size()) && width==popcount(unsigned(used)) && chainanti(used));
        const uint32_t mod=1+R(17);auto caps=one_unrepaired_road_capital_plans(p,mod);for(int s=0;s<n;++s){int count=0;for(int mask=0;mask<(1<<(n-1));++mask){
                bool ok=true;for(int e=0;e<n && ok;++e){int bad=0;auto way=path(s,e);for(size_t j=1;j<way.size();++j){int u=way[j],v=way[j-1];bad+=mask>>((p[u]==v?u:v)-1)&1;}if(bad>1)ok=false;}count+=ok;}
            ck(caps[s]==U(count)%mod);}
        // Enumerate all independent local child permutations, then compute the real preorder.
        V sums(n);int ways=0;auto visit=[&](auto&& self,int j)->void{if(j==n){int clock=0;auto dfs=[&](auto&& f,int v)->void{sums[v]+=++clock;for(int u:ch[v])f(f,u);};dfs(dfs,0);++ways;return;}
            do{self(self,j+1);}while(next_permutation(ch[j].begin(),ch[j].end()));};visit(visit,0);auto twice=expected_random_preorder_station_time(p);for(int v=0;v<n;++v)ck(twice[v]*ways==2*sums[v]);
        V leaves;for(int v=0;v<n;++v)if(ch[v].empty())leaves.push_back(v);V rank(leaves.size());iota(rank.begin(),rank.end(),1);
        auto eval=[&](V a){for(int v=n-1;v>=0;--v)if(!ch[v].empty()){a[v]=a[ch[v][0]];for(int u:ch[v])a[v]=ops[v]?max(a[v],a[u]):min(a[v],a[u]);}return a[0];};
        int best=0;do{V a(n);for(size_t j=0;j<leaves.size();++j)a[leaves[j]]=rank[j];best=max(best,eval(a));}while(next_permutation(rank.begin(),rank.end()));auto res=largest_root_rank_by_leaf_permutation(p,ops);
        V actual;for(int v:leaves)actual.push_back(res.second[v]);sort(actual.begin(),actual.end());ck(res.first==best && eval(res.second)==best && actual==rank);}
    for(int r=0;r<180;++r){int n=2+R(8);V p(n,-1);vector<uint32_t>down(n),back(n);for(int i=1;i<n;++i){p[i]=R(i);down[i]=R(12);back[i]=R(13);}EditableDownwardAndDepotRoads idx(p,down,back);
        for(int q=0;q<8;++q){int v=1+R(n-1);if(R(2)){down[v]=R(30);idx.set_down(v,down[v]);}else{back[v]=R(30);idx.set_back(v,back[v]);}
            M d(n,V(n,99999));for(int i=0;i<n;++i)d[i][i]=0;for(int i=1;i<n;++i){d[p[i]][i]=int(down[i]);d[i][0]=int(back[i]);}
            for(int k=0;k<n;++k)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][k]+d[k][b]);
            for(int a=0;a<n;++a)for(int b=0;b<n;++b)ck(idx.fare(a,b)==U(d[a][b]));}}
    for(int r=0;r<260;++r){int n=1+R(8),k=1+R(n);vector<uint32_t> d(n);for(auto& x:d)x=1+R(5);set<V> states{V(d.begin(),d.begin()+k)};
        for(int i=k;i<n;++i){set<V> more;for(const auto& times:states){int earliest=*min_element(times.begin(),times.end());for(int j=0;j<k;++j)if(times[j]==earliest){auto next=times;next[j]+=d[i];more.insert(next);}}states=std::move(more);}
        int time=*min_element(states.begin()->begin(),states.begin()->end());V possible;for(int j=0;j<k;++j)if(any_of(states.begin(),states.end(),[&](const V& x){return x[j]==time;}))possible.push_back(j);
        auto v=tied_interview_server_possibilities(d,k);ck(v.start==U(time) && v.servers==possible);}
    for(int r=0;r<170;++r){int n=1+R(7);V gifts(n);iota(gifts.begin(),gifts.end(),0);M pref(n,gifts),position(n,V(n));for(int i=0;i<n;++i){shuffle(pref[i].begin(),pref[i].end(),gen);for(int j=0;j<n;++j)position[i][pref[i][j]]=j;}
        V best(n,n);do{bool ok=true;for(int i=0;i<n;++i)if(position[i][gifts[i]]>position[i][i])ok=false;if(ok)for(int i=0;i<n;++i)best[i]=min(best[i],position[i][gifts[i]]);
        }while(next_permutation(gifts.begin(),gifts.end()));auto ans=best_no_worse_gift_redistribution(pref);for(int i=0;i<n;++i)ck(position[i][ans[i]]==best[i]);}
    cout<<checks<<" comparisons\n";
}