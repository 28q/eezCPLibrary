#include "daily/algorithm/SwappableBatteryRuntime.hpp"
#include "daily/algorithm/TwoTariffEviction.hpp"
#include "daily/algorithm/DyadicBulkCoverCost.hpp"
#include "daily/algorithm/ForbiddenMenuPairs.hpp"
#include "daily/algorithm/OverlappingApprovalQuotas.hpp"
#include "daily/algorithm/TeamEfficiencyPerformance.hpp"
#include "daily/algorithm/MaxMexInsertGrowth.hpp"
#include "daily/algorithm/BoundedTeamWidths.hpp"
#include "daily/algorithm/ChainExtensionOutlets.hpp"
#include "daily/algorithm/HeaviestStoneCollisions.hpp"
#include "daily/algorithm/BalanceSockSides.hpp"
#include "daily/algorithm/DescendingLedgerPairing.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <vector>
using namespace eez::daily;
using U=std::uint32_t; using Wide=std::uint64_t; using A=std::vector<U>;
Wide tests=0;
void check(bool x){if(!x) throw std::runtime_error("oracle mismatch at "+std::to_string(tests)); ++tests;}
constexpr U INF=1000000;
template<class F> void each_vec(A& v,unsigned n,U radix,F&& visit){
    if(v.size()==n){visit(v);return;}
    for(U x=0;x<radix;++x){v.push_back(x);each_vec(v,n,radix,visit);v.pop_back();}
}
U battery(A a,U k,std::map<A,U>& memo){
    std::sort(a.begin(),a.end()); if(memo.contains(a)) return memo[a];
    U ans=0; for(U mask=0;mask<(1U<<a.size());++mask) if(U(std::popcount(mask))==k){
        A b=a; bool ok=true;
        for(U i=0;i<a.size();++i) if(mask>>i&1){if(!b[i]){ok=false;break;} --b[i];}
        if(ok) ans=std::max(ans,1+battery(b,k,memo));
    }
    return memo[a]=ans;
}
bool ledger(A a,std::optional<Wide> target={}){
    if(a.empty()) return true;
    for(U i=0;i<a.size();++i) for(U j=i+1;j<a.size();++j){
        if(target && Wide(a[i])+a[j]!=*target) continue;
        A b=a; b.erase(b.begin()+j); b.erase(b.begin()+i);
        if(ledger(b,std::max(a[i],a[j]))) return true;
    }
    return false;
}
U partition(const A& v,U lo,U hi,std::vector<A>& groups,U at=0){
    if(at==v.size()){
        U ans=0;
        for(auto& g:groups){
            if(g.size()<lo || g.size()>hi) return INF;
            auto [a,b]=std::minmax_element(g.begin(),g.end()); ans+=*b-*a;
        } return ans;
    }
    U ans=INF; for(U i=0;i<groups.size();++i) if(groups[i].size()<hi){
        groups[i].push_back(v[at]); ans=std::min(ans,partition(v,lo,hi,groups,at+1));groups[i].pop_back();
    }
    groups.push_back(A{v[at]}); ans=std::min(ans,partition(v,lo,hi,groups,at+1));groups.pop_back();
    return ans;
}
void batteries_and_sets(){
    for(U k=1;k<=5;++k){std::map<A,U> memo; A v;
        for(U n=0;n<=5;++n) each_vec(v,n,4,[&](auto& a){check(synchronized_battery_minutes(a,k)==battery(a,k,memo));});
    }
    A v;
    for(U n=0;n<=5;++n) each_vec(v,n,4,[&](const A& a){
        std::set<U> s(a.begin(),a.end());
        for(U k=0;k<7;++k){
            check(max_mex_cardinality(a,k)==s.size());
            U m=0;while(s.count(m)) ++m;
            s.insert(s.empty()?0:(*s.rbegin()+m+1)/2);
        }
        A b=a;
        while(b.size()>1){
            std::sort(b.begin(),b.end()); auto x=b.back(); b.pop_back();
            auto y=b.back(); b.pop_back(); if(x>y) b.push_back(x-y);
        }
        check(heaviest_collision_remainder(a)==(b.empty()?0:b[0]));
    });
}
void dfs_socks(std::array<U,6>& a,U left,U at,std::vector<std::array<U,6>>& all){
    if(at==5){a[at]=left;all.push_back(a);return;}
    for(U x=0;x<=left;++x){a[at]=x;dfs_socks(a,left-x,at+1,all);}
}
void socks(){
    for(U n=0;n<=8;++n){
        std::array<U,6> v{}; std::vector<decltype(v)> all;dfs_socks(v,n,0,all);
        std::queue<decltype(v)> q;std::map<decltype(v),U> d;
        for(auto a:all) if(a[0]==a[3]&&a[1]==a[4]&&a[2]==a[5]){q.push(a);d[a]=0;}
        while(!q.empty()){
            auto p=q.front();q.pop();
            for(U i=0;i<6;++i) if(p[i]) for(U j=0;j<6;++j) if(i!=j && (i/3==j/3 || i%3==j%3)){
                auto a=p;--a[i];++a[j];if(d.emplace(a,d[p]+1).second) q.push(a);
            }
        }
        for(auto a:all){
            A l,r;for(U i=0;i<6;++i) (i<3?l:r).insert((i<3?l:r).end(),a[i],i%3);
            auto got=minimum_sock_side_edits(l,r);
            check(d.contains(a)?got==d[a]:!got);
        }
    }
}
int main(){
    batteries_and_sets();socks();
    std::mt19937 rng(123671);
    auto pick=[&](unsigned m){return U(rng()%m);};
    for(unsigned t=0;t<2500;++t){
        U n=pick(9);A a(n),b(pick(9)); for(auto& x:a)x=pick(12);for(auto& x:b)x=pick(12);
        std::vector<std::pair<std::size_t,std::size_t>> forbidden;
        std::optional<Wide> pairmax;
        for(U i=0;i<n;++i) for(U j=0;j<b.size();++j) {
            if(pick(3)==0){forbidden.emplace_back(i,j);if(!pick(5))forbidden.emplace_back(i,j);}
            else if(!pairmax||a[i]+b[j]>*pairmax) pairmax=a[i]+b[j];
        }
        auto best=best_allowed_menu_pair(a,b,forbidden);
        check(bool(pairmax)==bool(best));
        if(best){check(best->total==*pairmax);check(a.at(best->left)+b.at(best->right)==*pairmax);
            check(std::find(forbidden.begin(),forbidden.end(),std::pair{best->left,best->right})==forbidden.end());}
        U target=pick(26),k=pick(7),l=pick(5),r=pick(5);
        std::vector<EvictionItem> ev;std::vector<ApprovalItem> ap;std::vector<PerformanceWorker> workers;
        for(auto x:a){ev.push_back({x,1+pick(2)});ap.push_back({x,bool(pick(2)),bool(pick(2))});workers.push_back({x,pick(20)});}
        std::optional<Wide> ec,ac;Wide perf=0;
        U initial=pick(4);std::optional<std::size_t> mc;
        for(U mask=0;mask<(1U<<n);++mask){
            U sp=0,cost=0,yes1=0,yes2=0,fee=0,speed=0,eff=~U(0);
            int net=initial;
            for(U i=0;i<n;++i) if(mask>>i&1){
                sp+=ev[i].space;cost+=ev[i].cost;fee+=ap[i].cost;yes1+=ap[i].first;yes2+=ap[i].second;
                speed+=workers[i].speed;eff=std::min(eff,workers[i].efficiency);
                net+=int(a[i])-1;
            }
            auto use=U(std::popcount(mask));
            if(sp>=target && (!ec||cost<*ec)) ec=cost;
            if(yes1>=l && yes2>=r && (!ac||fee<*ac)) ac=fee;
            if(use<=k) perf=std::max(perf,Wide(speed)*eff);
            if((!mask||initial) && net>=int(target) && (!mc||use<*mc)) mc=use;
        }
        check(minimum_two_tariff_eviction(ev,target)==ec);
        check(minimum_approval_quota_cost(ap,l,r)==ac);
        check(maximum_team_performance(workers,k)==perf);
        check(minimum_extension_strips(a,initial,target)==mc);
        U lo=1+pick(4),hi=lo+pick(4); std::vector<A> groups;
        auto expected=partition(a,lo,hi,groups);auto p=minimum_bounded_team_widths(a,lo,hi);
        check(expected==INF?!p:p&&p->cost==expected);
        if(p){
            A seen(n);Wide w=0;for(auto& g:p->teams){
                check(g.size()>=lo&&g.size()<=hi);U mn=~U(0),mx=0;
                for(auto i:g){++seen.at(i);mn=std::min(mn,a.at(i));mx=std::max(mx,a.at(i));}w+=mx-mn;
            }
            check(w==p->cost && std::all_of(seen.begin(),seen.end(),[](auto x){return x==1;}));
        }
        for(auto& x:a) ++x;
        auto seq=descending_ledger_pairs(a);check(bool(seq)==ledger(a));
        if(seq){
            std::multiset<U> bag(a.begin(),a.end());std::optional<Wide> prev;
            for(auto [x,y]:*seq){check(!prev || Wide(x)+y==*prev);prev=std::max(x,y);
                for(auto z:{x,y}){auto it=bag.find(z);check(it!=bag.end());bag.erase(it);}
            }check(bag.empty());
        }
        U count=pick(7);A prices(count);for(auto& x:prices)x=pick(20);
        std::vector<U> dp(target+1,INF);dp[0]=0;
        for(U z=0;z<target;++z) for(U i=0;i<count;++i){
            auto end=std::min(target,z+(1U<<i));dp[end]=std::min(dp[end],dp[z]+prices[i]);}
        auto cover=minimum_dyadic_cover_cost(prices,target);
        check(dp[target]==INF?!cover:cover==dp[target]);
    }
    A large(200000,UINT32_MAX);
    check(synchronized_battery_minutes(large,200000)==UINT32_MAX);
    check(max_mex_cardinality(A{0,1},UINT32_MAX)==Wide(UINT32_MAX)+2);
    check(minimum_dyadic_cover_cost(A{UINT32_MAX},UINT32_MAX)==Wide(UINT32_MAX)*UINT32_MAX);
    auto p=minimum_bounded_team_widths(large,3,5);check(p&&p->cost==0);
    bool overflow=false;
    try {std::vector<PerformanceWorker> w(2,PerformanceWorker{UINT32_MAX,UINT32_MAX}); (void)maximum_team_performance(w,2);}
    catch(std::overflow_error&){overflow=true;} check(overflow);
    std::cout << tests << " independent and boundary checks passed\n";
}
