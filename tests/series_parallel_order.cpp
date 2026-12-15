#include "../fast/optimization/SeriesParallelOrder.hpp"

#include <cassert>
#include <functional>
#include <numeric>
#include <random>

using namespace eez::fast::series_order;
struct Capital { int need, delta; };
struct CapitalRule {
    Capital concat(Capital a,Capital b) const {
        return {std::max(a.need,b.need-a.delta),a.delta+b.delta};
    }
    bool before(Capital a,Capital b) const {
        if ((a.delta>=0)!=(b.delta>=0)) return a.delta>=0;
        return a.delta>=0 ? a.need<b.need : a.need+a.delta>b.need+b.delta;
    }
};

int main() {
    auto inv = InversionRule{};
    auto reg = schedule(std::vector<Inversion>{{-1,0},{1,0},{0,1}},
                        {{0,1,false},{3,2,false}},inv);
    assert((reg.order==std::vector<int>{1,2,0}) && reg.total->cost==-1);
    auto empty=schedule_forest(std::vector<Inversion>{},{},inv);
    assert(empty.order.empty() && empty.cuts==std::vector<int>{0} && !empty.total);
    int bad=0;
    try { (void)schedule(std::vector<Inversion>(2),{},inv); }
    catch(const std::invalid_argument&) { ++bad; }
    try { (void)schedule(std::vector<Inversion>(3),{{0,1,false},{0,2,true}},inv); }
    catch(const std::invalid_argument&) { ++bad; }
    try { (void)schedule_forest(std::vector<Inversion>(2),{1,0},inv); }
    catch(const std::invalid_argument&) { ++bad; }
    assert(bad==3);
    const auto wide = schedule(std::vector<Inversion>{{LLONG_MAX,0},{0,LLONG_MAX}},
                               {{1,0,true}},inv);
    assert(wide.total->cost==__int128_t(LLONG_MAX)*LLONG_MAX);
    std::mt19937 rng(878097);
    for (int tc=0;tc<1100;++tc) {
        int n=1+rng()%8;
        std::vector<int> roots(n),mask(2*n-1),prereq(n),pa(n,-1);
        std::iota(roots.begin(),roots.end(),0);
        std::vector<Inversion> jobs(n);
        std::vector<Capital> cash(n);
        for(int i=0;i<n;++i) {
            mask[i]=1<<i;
            jobs[i]={int(rng()%31)-15,int(rng()%7),0};
            int need=rng()%20;
            cash[i]={need,int(rng()%31)-need};
        }
        std::vector<Join> expr;
        bool forest=tc%4==0;
        if(forest) {
            std::shuffle(roots.begin(),roots.end(),rng);
            for(int i=1;i<n;++i) if(rng()%2) {
                pa[roots[i]]=roots[rng()%i];
                prereq[roots[i]]=1<<pa[roots[i]];
            }
        } else {
            for(int i=n;i<2*n-1;++i) {
                auto take=[&] {
                    unsigned k=rng()%roots.size();int v=roots[k];
                    roots[k]=roots.back();roots.pop_back();return v;
                };
                int a=take(),b=take();bool s=rng()%2;
                expr.push_back({a,b,s});
                roots.push_back(i);mask[i]=mask[a]|mask[b];
                if(s)for(int t=0;t<n;++t)if(mask[b]>>t&1)prereq[t]|=mask[a];
            }
        }
        auto a=forest?schedule_forest(jobs,pa,inv):schedule(jobs,expr,inv);
        auto b=forest?schedule_forest(cash,pa,CapitalRule{}):schedule(cash,expr,CapitalRule{});
        auto check=[&](const std::vector<int>& order,const std::vector<int>& cuts) {
            assert(cuts.front()==0 && cuts.back()==n && int(order.size())==n);
            for(size_t i=1;i<cuts.size();++i)assert(cuts[i-1]<cuts[i]);
            int used=0;
            for(int v:order) {
                assert(0<=v && v<n && !(used>>v&1) && (prereq[v]&used)==prereq[v]);
                used|=1<<v;
            }
        };
        check(a.order,a.cuts);check(b.order,b.cuts);
        int best=INT_MAX;__int128_t best_inv=__int128_t(1)<<120;
        auto enumerate=[&](auto&& self,int used,int val,int depth,int need,int delta)->void {
            if(used==(1<<n)-1) {best=std::min(best,need);best_inv=std::min(best_inv,__int128_t(val));return;}
            for(int t=0;t<n;++t)if(!(used>>t&1)&&(prereq[t]&used)==prereq[t])
                self(self,used|(1<<t),val+depth*jobs[t].c,depth+jobs[t].d,
                     std::max(need,cash[t].need-delta),delta+cash[t].delta);
        };
        enumerate(enumerate,0,0,0,0,0);
        int need=0, delta=0;
        for(int t:b.order){need=std::max(need,cash[t].need-delta);delta+=cash[t].delta;}
        assert(b.total->need==best && need==best && b.total->delta==delta);
        __int128_t objective=0, duration=0;
        for(int t:a.order){objective+=duration*jobs[t].c;duration+=jobs[t].d;}
        assert(a.total->cost==best_inv && objective==best_inv);
    }
    int n=100001;
    std::vector<int> path(n,-1);
    for(int i=0;i+1<n;++i) path[i]=i+1;
    auto p=schedule_forest(std::vector<Inversion>(n,{1,1}),path,inv);
    for(int i=0;i<n;++i)assert(p.order[i]==n-1-i);
    assert(p.total->cost==__int128_t(n)*(n-1)/2);
}
