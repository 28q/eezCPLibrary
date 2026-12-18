#include "../daily/math/BinomialValuationHistogram.hpp"
#include "../daily/math/IntegerPartitionIndex.hpp"
#include "../daily/math/PermutationKthRoot.hpp"
#include "../daily/optimization/DiscreteConvexMinimum.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using I=std::size_t;
using U=std::uint64_t;
using S=std::int64_t;
using P=std::vector<I>;

P power(P p,U e) {
    P q(p.size()),aux(p.size());
    std::iota(q.begin(),q.end(),I{0});
    while(e) {
        if(e&1) {
            for(I i=0;i<q.size();++i) aux[i]=p[q[i]];
            q.swap(aux);
        }
        e>>=1;
        if(e) {
            for(I i=0;i<p.size();++i) aux[i]=p[p[i]];
            p.swap(aux);
        }
    }
    return q;
}

int main() {
    constexpr auto max=std::numeric_limits<U>::max();
    std::mt19937_64 rng(28899);
    for(I n=0;n<=7;++n) for(const U exponent:{U{0},U{1},U{2},U{3},U{4},U{6},U{8},U{12},max,max-1}) {
        P p(n);
        std::iota(p.begin(),p.end(),I{0});
        std::set<P> image;
        do { image.insert(power(p,exponent)); } while(std::next_permutation(p.begin(),p.end()));
        do {
            const auto q=permutation_kth_root(p,exponent);
            assert(q.has_value()==image.contains(p));
            if(q) {
                auto sorted=*q;
                std::sort(sorted.begin(),sorted.end());
                for(I i=0;i<n;++i) assert(sorted[i]==i);
                assert(power(*q,exponent)==p);
            }
        } while(std::next_permutation(p.begin(),p.end()));
    }
    for(int rep=0;rep<350;++rep) {
        P q(3+rng()%600);
        std::iota(q.begin(),q.end(),I{0});std::shuffle(q.begin(),q.end(),rng);
        const U k=rng();
        const auto p=power(q,k),root=permutation_kth_root(p,k).value();
        assert(power(root,k)==p);
    }
    {
        P p(1000000);
        for(I i=0;i<p.size();++i) p[i]=i^1;
        const auto q=permutation_kth_root(p,2);
        assert(q && power(*q,2)==p);
        bool bad=false;
        try { (void)permutation_kth_root(P{0,0},2); }
        catch(const std::invalid_argument&) { bad=true; }
        assert(bad);
    }

    for(U n=0;n<=500;++n) for(const U p:{2,3,5,7,11,19,97,499,1009}) {
        std::vector<U> want(64);
        const auto v=[&](U x) {
            U r=0;
            while(x) { x/=p;r+=x; }
            return r;
        };
        const auto vn=v(n);
        for(U k=0;k<=n;++k) ++want[vn-v(k)-v(n-k)];
        const auto got=binomial_valuation_histogram(n,p);
        for(I i=0;i<want.size();++i) {
            if(i<got.size()) assert(!got[i].two_to_64 && got[i].value==want[i]);
            else assert(want[i]==0);
        }
    }
    const auto all=binomial_valuation_histogram(max,2);
    assert(all.size()==1 && all[0].two_to_64);
    for(int rep=0;rep<420;++rep) {
        const U n=rep<6?max-U(rep):rng();
        for(const U p:{U{2},U{5},U{19},U{65537},U{4294967291},U{18446744073709551557ULL}}) {
            U zero=1,high=0;
            for(U d=n;d;d/=p) {
                const auto mult=d%p+1;
                if(high || zero>max/mult) { high=1;zero=0; }
                else zero*=mult;
            }
            const auto got=binomial_valuation_histogram(n,p);
            assert(got[0].two_to_64==bool(high) && got[0].value==zero);
            U lo=0,hi=0;
            for(const auto v:got) {
                lo+=v.value;
                hi+=v.two_to_64+(lo<v.value);
            }
            assert(lo==n+1 && hi==(n==max));
        }
    }
    bool rejected=false;
    try { (void)binomial_valuation_histogram(99,49); }
    catch(const std::invalid_argument&) { rejected=true; }
    assert(rejected);

    for(I n=0;n<=25;++n) for(I cap=0;cap<=n+2;++cap)
        for(bool distinct:{false,true}) {
            std::vector<P> want;
            P cur;
            const auto dfs=[&](auto&& self,I remain,I limit)->void {
                if(!remain) { want.push_back(cur);return; }
                for(I j=1;j<=std::min(remain,limit);++j) {
                    cur.push_back(j);
                    self(self,remain-j,distinct?j-1:j);
                    cur.pop_back();
                }
            };
            dfs(dfs,n,cap);
            const IntegerPartitionIndex index(n,cap,distinct);
            assert(index.count().value==want.size() && !index.count().at_least_two_to_64);
            assert(std::is_sorted(want.begin(),want.end()));
            for(I i=0;i<want.size();++i) {
                assert(index.kth(i).value()==want[i]);
                assert(index.rank(want[i]).value()==i);
            }
            assert(!index.kth(want.size()));
            if(n) assert(!index.rank(P{}));
        }
    {
        const IntegerPartitionIndex index(600);
        assert(index.count().at_least_two_to_64);
        assert(index.rank(index.kth(max).value())==max);
        assert(index.rank(index.kth(0).value())==0);
        assert(!index.rank(P{600,1}));
    }

    constexpr auto lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();
    const auto dist=[](S x,S l,S r) {
        if(x<l) return U(l)-U(x);
        if(x>r) return U(x)-U(r);
        return U{0};
    };
    for(int rep=0;rep<4000;++rep) {
        S l=static_cast<S>(rng()),r=static_cast<S>(rng());
        if(l>r) std::swap(l,r);
        unsigned calls=0;
        const auto got=discrete_convex_minimum(lo,hi,[&](S x){++calls;return dist(x,l,r);});
        assert(got.first==l && got.last==r && got.value==0 && calls<=257);
    }
    for(const S boundary:{lo,lo+1,hi-1,hi}) {
        const auto got=discrete_convex_minimum(lo,hi,[&](S x){return dist(x,boundary,boundary);});
        assert(got.first==boundary && got.last==boundary);
    }
    const auto flat=discrete_convex_minimum(lo,hi,[](S){return 0;});
    assert(flat.first==lo && flat.last==hi && flat.value==0);
}
