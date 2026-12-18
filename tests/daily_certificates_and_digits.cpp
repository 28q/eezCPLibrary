#include "../daily/fps/ReedSolomonDecode.hpp"
#include "../daily/linear-algebra/LinearConsistencyPlan.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/NonAdjacentForm.hpp"
#include "../daily/optimization/LargeTargetCoinChange.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <vector>

using namespace eez::daily;
using I=std::size_t;
using U=std::uint64_t;
using F=ModInt<101>;
using F3=ModInt<3>;
using F5=ModInt<5>;

template<class T>
T value(const std::vector<T>& a,T x) {
    T v=0;
    for(auto i=a.size();i-- >0;) v=v*x+a[i];
    return v;
}

void check_digits(U n,unsigned width) {
    const auto terms=non_adjacent_form(n,width);
    U low=0,high=0;
    unsigned previous=0;
    for(I i=0;i<terms.size();++i) {
        const auto [bit,d]=terms[i];
        assert(bit<=64 && (!i || bit-previous>=width));
        assert((d%2!=0) && d!=std::numeric_limits<std::int64_t>::min());
        const U mag=d<0?U{0}-static_cast<U>(d):static_cast<U>(d);
        assert(mag<(U{1}<<(width-1)));
        const U lo=bit>=64?0:mag<<bit;
        const U hi=bit>=64?mag<<(bit-64):bit?mag>>(64-bit):0;
        if(d>0) { low+=lo;high+=hi+(low<lo); }
        else { high-=hi+(low<lo);low-=lo; }
        previous=bit;
    }
    assert(low==n && high==0);
}

int main() {
    std::mt19937_64 rng(589273);
    constexpr auto max=std::numeric_limits<U>::max();
    for(int rep=0;rep<850;++rep) {
        const I n=rng()%8,m=rng()%7;
        using V=std::vector<F3>;
        std::vector<V> a(n,V(m));
        for(auto& row:a) for(auto& x:row) x=F3(rng());
        const LinearConsistencyPlan<F3> plan(m,a);
        const auto apply=[&](const V& x) {
            V y(n);
            for(I i=0;i<n;++i) y[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),F3(0));
            return y;
        };
        const auto left=plan.left_kernel(),right=plan.right_kernel();
        assert(left.size()+plan.rank()==n && right.size()+plan.rank()==m);
        for(const auto& x:right) assert(apply(x)==V(n));
        for(const auto& y:left) for(I j=0;j<m;++j) {
            F3 s=0;
            for(I i=0;i<n;++i) s+=y[i]*a[i][j];
            assert(s==F3(0));
        }
        for(int test=0;test<4;++test) {
            V b(n),x(m);
            for(auto& xj:x) xj=F3(rng());
            if(test&1) b=apply(x);
            else for(auto& v:b) v=F3(rng());
            U all=1,count=0;
            for(I i=0;i<m;++i) all*=3;
            for(U t=0;t<all;++t) {
                U w=t;
                for(auto& v:x) { v=F3(w%3);w/=3; }
                count+=apply(x)==b;
            }
            const auto s=plan.solve(b);
            assert(s.consistent==(count!=0));
            if(s.consistent) {
                assert(apply(s.particular)==b);
                U expected=1;
                for(I i=0;i<right.size();++i) expected*=3;
                assert(count==expected);
            } else {
                const auto& y=s.contradiction;
                assert(std::inner_product(y.begin(),y.end(),b.begin(),F3(0))==F3(1));
                for(I j=0;j<m;++j) {
                    F3 s0=0;
                    for(I i=0;i<n;++i) s0+=y[i]*a[i][j];
                    assert(s0==F3(0));
                }
            }
        }
    }

    for(int rep=0;rep<1100;++rep) {
        const I k=1+rng()%14,e=rng()%7,n=k+2*e+rng()%6;
        std::vector<F> x(n),y(n),a(k);
        std::iota(x.begin(),x.end(),0);
        std::shuffle(x.begin(),x.end(),rng);
        for(auto& v:a) v=F(rng());
        for(I i=0;i<n;++i) y[i]=value(a,x[i]);
        std::vector<I> ids(n);
        std::iota(ids.begin(),ids.end(),I{0});
        std::shuffle(ids.begin(),ids.end(),rng);
        ids.resize(rng()%(e+1));
        std::sort(ids.begin(),ids.end());
        for(auto i:ids) y[i]+=F(1+rng()%100);
        const auto got=reed_solomon_decode<F>(x,y,k,e).value();
        assert(got.coefficients==a && got.errors==ids);
    }
    {
        const std::vector<F5> x{0,1,2,3,4};
        std::vector<F5> y(5);
        for(U id=0;id<3125;++id) {
            U val=id;
            for(auto& a:y) { a=F5(val%5);val/=5; }
            std::optional<std::vector<F5>> want;
            for(unsigned i=0;i<5;++i) for(unsigned j=0;j<5;++j) {
                unsigned diff=0;
                for(I k=0;k<5;++k) diff+=F5(i)+F5(j)*x[k]!=y[k];
                if(diff<=1) { assert(!want);want=std::vector<F5>{F5(i),F5(j)}; }
            }
            const auto got=reed_solomon_decode<F5>(x,y,2,1);
            assert(bool(want)==bool(got));
            if(got) assert(got->coefficients==*want);
        }
    }

    for(int rep=0;rep<1200;++rep) {
        std::vector<U> coins(1+rng()%8);
        for(auto& c:coins) c=1+rng()%65;
        const U gcd=std::accumulate(coins.begin(),coins.end(),U{0},[](U x,U y){return std::gcd(x,y);});
        const auto maxc=*std::max_element(coins.begin(),coins.end())/gcd;
        const LargeTargetCoinChange index(coins,100,60);
        const I n=2900;
        std::vector<U> want(n+1,max);
        want[0]=0;
        for(I x=1;x<=n;++x) for(auto c:coins) if(c<=x && want[x-c]!=max)
            want[x]=std::min(want[x],want[x-c]+1);
        for(I x=0;x<=n;++x) {
            const auto got=index.minimum_count(x);
            if(got.status==CoinChangeStatus::OutsideBudget) {
                assert(x%gcd==0 && x>60*gcd && x/gcd<maxc*maxc);
                continue;
            }
            assert((got.status==CoinChangeStatus::Optimal)==(want[x]!=max));
            if(got.status==CoinChangeStatus::Optimal) {
                assert(got.count==want[x]);
                if(x%71==0) {
                    const auto plan=index.representation(x);
                    U amount=0,count=0;
                    for(const auto& [coin,k]:plan.denomination_counts) {
                        assert(std::find(coins.begin(),coins.end(),coin)!=coins.end());
                        amount+=coin*k;count+=k;
                    }
                    assert(amount==x && count==want[x]);
                }
            }
        }
    }
    {
        const LargeTargetCoinChange a({1,8,10},10,0);
        assert(a.minimum_count(2).status==CoinChangeStatus::OutsideBudget);
        const LargeTargetCoinChange b({1,2},2,0);
        const auto r=b.representation(max);
        assert(r.summary.count==(U{1}<<63));
        assert(r.denomination_counts.size()==2 && r.denomination_counts[0].second==1);
        const LargeTargetCoinChange c({max},1,0);
        assert(c.minimum_count(max).count==1 && c.minimum_count(max-1).status==CoinChangeStatus::Impossible);
    }

    std::vector<unsigned> shortest(10001);
    shortest[1]=1;
    for(U i=2;i<shortest.size();++i) {
        shortest[i]=i%2?1+std::min(shortest[i/2],shortest[i/2+1]):shortest[i/2];
        assert(non_adjacent_form(i).size()==shortest[i]);
    }
    for(unsigned width=2;width<=64;++width) {
        check_digits(0,width);check_digits(max,width);
        for(int t=0;t<210;++t) check_digits(rng(),width);
    }
}
