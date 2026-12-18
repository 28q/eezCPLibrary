#include "../daily/dp/FunctionalGraphIndependentSet.hpp"
#include "../daily/optimization/IsotonicL1.hpp"
#include "../daily/optimization/MaximumSumRectangle.hpp"
#include "../daily/optimization/MinimumCapitalSchedule.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main() {
    std::mt19937 rng(216777);
    for (int z=0;z<1000;++z) {
        const unsigned h=rng()%8,w=rng()%8;
        std::vector<std::vector<I>> a(h,std::vector<I>(w));
        for (auto& r:a) for (auto& x:r) x=I(rng()%15)-7;
        std::optional<std::tuple<I,unsigned,unsigned,unsigned,unsigned>> best;
        for (unsigned i=0;i<h;++i) for (unsigned j=0;j<w;++j)
            for (unsigned r=i+1;r<=h;++r) for (unsigned c=j+1;c<=w;++c) {
                I x=0;
                for (unsigned k=i;k<r;++k) for (unsigned p=j;p<c;++p) x+=a[k][p];
                const auto choice=std::tuple{-x,i,j,r,c};
                if (!best || choice<*best) best=choice;
            }
        const auto got=maximum_sum_rectangle(a);
        assert(bool(got)==bool(best));
        if (got) {
            const auto b=*got;
            assert((std::tuple{-b.sum,b.top,b.left,b.bottom,b.right} == *best));
        }
    }
    for (int z=0;z<850;++z) {
        const unsigned n=rng()%9;
        std::vector<I> a(n);
        for (auto& x:a) x=I(rng()%7)-3;
        U best=std::numeric_limits<U>::max();
        const auto rec=[&](auto&& self,unsigned i,I bound,U d)->void {
            if (i==n) {best=std::min(best,d);return;}
            for (I j=bound;j<=3;++j) self(self,i+1,j,d+std::llabs(j-a[i]));
        };
        rec(rec,0,-3,0);
        const auto got=isotonic_l1(a);
        assert(got.cost==best && got.values.size()==n && std::is_sorted(got.values.begin(),got.values.end()));
        U total=0;
        for (unsigned i=0;i<n;++i) total+=std::llabs(a[i]-got.values[i]);
        assert(total==best);
    }
    for (int z=0;z<1700;++z) {
        const unsigned n=rng()%13;
        std::vector<std::size_t> to(n);
        std::vector<I> weight(n);
        for (unsigned i=0;i<n;++i) {
            to[i]=rng()%n;
            weight[i]=I(rng()%21)-9;
        }
        I best=0;
        for (unsigned mask=0;mask<(1U<<n);++mask) {
            I val=0;bool ok=true;
            for (unsigned i=0;i<n;++i) if (mask&(1U<<i)) {
                if (mask&(1U<<to[i])) {ok=false;break;}
                val+=weight[i];
            }
            if (ok) best=std::max(best,val);
        }
        const auto got=functional_graph_independent_set(to,weight);
        assert(got.weight==U(best) && got.selected.size()==n);
        I sum=0;
        for (unsigned i=0;i<n;++i) if (got.selected[i]) {
            assert(!got.selected[to[i]]);
            sum+=weight[i];
        }
        assert(sum==best);
    }
    for (int z=0;z<650;++z) {
        const unsigned n=rng()%8;
        std::vector<CapitalTransaction> t(n);
        for (auto& x:t) x={rng()%17,rng()%17};
        const auto need=[&](const auto& p) {
            I cash=0,lowest=0;
            for (auto i:p) {
                cash-=I(t[i].payment);
                lowest=std::min(lowest,cash);
                cash+=I(t[i].cashback);
            }
            return U(-lowest);
        };
        std::vector<unsigned> perm(n);
        std::iota(perm.begin(),perm.end(),0);
        U best=std::numeric_limits<U>::max();
        do {best=std::min(best,need(perm));} while(std::next_permutation(perm.begin(),perm.end()));
        const auto got=minimum_capital_schedule(t);
        assert(got.capital==best && need(got.order)==best);
        auto order=got.order;
        std::sort(order.begin(),order.end());
        for (unsigned i=0;i<n;++i) assert(order[i]==i);
    }
    constexpr I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();
    constexpr U umax=std::numeric_limits<U>::max();
    assert(maximum_sum_rectangle({{lo}})->sum==lo);
    assert(maximum_sum_rectangle({{0,-2,0},{0,-2,0}})->left==0);
    const I fit[]{hi,lo};
    assert(isotonic_l1(fit).cost==umax);
    const CapitalTransaction extreme[]{{1,umax},{umax-1,0}};
    assert(minimum_capital_schedule(extreme).capital==1);
    std::vector<std::size_t> path(210000);
    std::vector<I> weight(path.size(),1);
    for (std::size_t i=0;i<path.size();++i) path[i]=std::min(i+1,path.size()-1);
    assert(functional_graph_independent_set(path,weight).weight==105000);
    path.back()=0;
    assert(functional_graph_independent_set(path,weight).weight==105000);
}
