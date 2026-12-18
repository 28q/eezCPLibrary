#include "../daily/optimization/ConvexResourceAllocation.hpp"
#include "../daily/optimization/PrecedenceMaxCostSchedule.hpp"
#include "../daily/optimization/RectangularAssignment.hpp"
#include "../daily/optimization/WeightedTardiness.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using I=std::int64_t;

int main() {
    std::mt19937 rng(269170);
    for (int z=0;z<750;++z) {
        unsigned m=rng()%8, n=rng()%(m+1);
        std::vector<std::vector<I>> a(n,std::vector<I>(m));
        for (auto& r:a) for (auto& x:r) x=I(rng()%123)-61;
        auto got=rectangular_assignment(a);
        assert(got.column.size()==n);
        I best=std::numeric_limits<I>::max();
        std::vector<unsigned> perm(m);
        std::iota(perm.begin(),perm.end(),0);
        do {
            I sum=0;
            for (unsigned i=0;i<n;++i) sum+=a[i][perm[i]];
            best=std::min(best,sum);
        } while(std::next_permutation(perm.begin(),perm.end()));
        assert(got.cost==best);
        if (!n) continue;
        assert(got.row_dual.size()==n && got.column_dual.size()==m);
        std::vector<bool> used(m);
        I sum=0;
        for (unsigned i=0;i<n;++i) {
            const auto j=got.column[i];
            assert(j<m && !used[j]);
            used[j]=true;
            sum+=a[i][j];
            assert(got.row_dual[i]+got.column_dual[j]==a[i][j]);
            for (unsigned k=0;k<m;++k) assert(got.row_dual[i]+got.column_dual[k]<=a[i][k]);
        }
        for (unsigned j=0;j<m;++j) {
            assert(got.column_dual[j]<=0);
            if (!used[j]) assert(got.column_dual[j]==0);
        }
        assert(sum==best);
    }
    for (int z=0;z<540;++z) {
        unsigned n=rng()%8;
        std::vector<TardinessJob> jobs(n);
        std::vector<U> d(n);
        std::vector<I> offset(n);
        for (unsigned i=0;i<n;++i) {
            jobs[i]={rng()%7,rng()%23,rng()%20};
            d[i]=jobs[i].duration;
            offset[i]=I(rng()%29)-14;
        }
        std::vector<std::pair<std::size_t,std::size_t>> edges;
        std::vector<unsigned> perm(n);
        std::iota(perm.begin(),perm.end(),0);
        std::shuffle(perm.begin(),perm.end(),rng);
        for (unsigned i=0;i<n;++i) for (unsigned j=i+1;j<n;++j)
            if (rng()%4==0) edges.emplace_back(perm[i],perm[j]);
        const auto f=[&](std::size_t i,U t) {return I(t*jobs[i].weight)+offset[i];};
        const auto eval=[&](const auto& order,bool precedence) -> std::optional<I> {
            std::vector<std::size_t> pos(n);
            U now=0,sum=0;
            std::optional<I> maximum;
            for (std::size_t k=0;k<n;++k) {
                auto i=order[k];
                pos[i]=k;
                now+=d[i];
                if (now>jobs[i].due) sum+=(now-jobs[i].due)*jobs[i].weight;
                auto c=f(i,now);
                if (!maximum || c>*maximum) maximum=c;
            }
            if (!precedence) return I(sum);
            for (auto [i,j]:edges) if (pos[i]>=pos[j]) return std::nullopt;
            return maximum;
        };
        std::optional<I> a,b;
        std::sort(perm.begin(),perm.end());
        do {
            const auto x=eval(perm,false),y=eval(perm,true);
            if (x && (!a || *x<*a)) a=x;
            if (y && (!b || *y<*b)) b=y;
        } while(std::next_permutation(perm.begin(),perm.end()));
        const auto got_a=weighted_tardiness(jobs);
        const auto got_b=precedence_max_cost_schedule(d,edges,f);
        assert(got_a.cost==U(*a) && eval(got_a.order,false)==a);
        assert(got_b && got_b->maximum_cost==b && eval(got_b->order,true)==b);
        U now=0;
        for (auto i:got_b->order) {now+=d[i];assert(got_b->completion[i]==now);}
    }
    for (int z=0;z<1250;++z) {
        const unsigned n=rng()%7;
        const U total=rng()%25;
        std::vector<ResourceBounds> b(n);
        std::vector<std::vector<I>> marg(n);
        for (unsigned i=0;i<n;++i) {
            b[i].lower=rng()%4;
            b[i].upper=b[i].lower+rng()%6;
            for (U k=0;k<b[i].upper;++k) marg[i].push_back(I(rng()%24)-12);
            std::sort(marg[i].begin(),marg[i].end());
        }
        std::optional<I> best;
        const auto recur=[&](auto&& self,unsigned i,U need,I cost)->void {
            if (i==n) {
                if (!need && (!best || cost<*best)) best=cost;
                return;
            }
            I sum=0;
            for (U j=b[i].lower;j<=b[i].upper && j<=need;++j) {
                self(self,i+1,need-j,cost+sum);
                if (j<b[i].upper) sum+=marg[i][j];
            }
        };
        recur(recur,0,total,0);
        auto result=convex_resource_allocation(b,total,[&](std::size_t i,U j) {return marg[i][j];});
        assert(bool(result)==bool(best));
        if (!result) continue;
        U sum=0;
        I cost=0;
        std::optional<I> threshold;
        for (unsigned i=0;i<n;++i) {
            const auto x=result->amount[i];
            assert(b[i].lower<=x && x<=b[i].upper);
            sum+=x;
            for (U j=b[i].lower;j<x;++j) {
                cost+=marg[i][j];
                if (!threshold || *threshold<marg[i][j]) threshold=marg[i][j];
            }
        }
        assert(sum==total && cost==*best && threshold==result->last_marginal);
    }

    constexpr U umax=std::numeric_limits<U>::max();
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const ResourceBounds huge[]{{0,umax},{0,umax}};
    const auto cut=umax/2;
    const auto alloc=convex_resource_allocation(huge,umax,[&](std::size_t i,U x){return i==0 && x<cut ? lo : hi;});
    assert(alloc && alloc->amount[0]==umax && alloc->amount[1]==0 && alloc->last_marginal==hi);
    const ResourceBounds lower[]{{umax,umax},{1,1}};
    assert(!convex_resource_allocation(lower,umax,[](std::size_t,U){return 0;}));
    const TardinessJob severe[]{{0,0,0},{1,0,umax}};
    assert(weighted_tardiness(severe).cost==umax);
    // The ordering ending in the second job overflows; the opposite order fits.
    const TardinessJob alternative[]{{1,1,1},{1,0,umax-1}};
    assert(weighted_tardiness(alternative).cost==umax);
    const std::pair<std::size_t,std::size_t> loop[]{{0,1},{1,0}};
    const U zero[]{0,0};
    assert(!precedence_max_cost_schedule(zero,loop,[](auto,auto){return 0;}));
    const I lim=hi/8/3;
    const auto high=rectangular_assignment({{lim,-lim,lim},{-lim,lim,lim}});
    assert(high.cost==-2*lim);
}
