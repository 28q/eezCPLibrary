#include "../daily/math/RationalCompare.hpp"
#include "../daily/linear-algebra/RingCharacteristicPolynomial.hpp"
#include "../daily/fps/TaylorShift.hpp"
#include "../daily/math/IntegerPartitions.hpp"
#include "../daily/math/StirlingNumbers.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using namespace eez::daily;
using I = std::int64_t;
using U = std::uint64_t;

std::pair<I,U> mul_wide(I a, I b) {
    const auto mag=[](I x){ return x<0 ? U{0}-U(x) : U(x); };
    const U x=mag(a), y=mag(b), mask=0xffffffff;
    const U p0=(x&mask)*(y&mask), p1=(x>>32)*(y&mask),
            p2=(x&mask)*(y>>32), p3=(x>>32)*(y>>32);
    const U mid=(p0>>32)+(p1&mask)+(p2&mask);
    U lo=(mid<<32)|(p0&mask), hi=p3+(p1>>32)+(p2>>32)+(mid>>32);
    if ((a<0)!=(b<0)) { hi=~hi+(lo==0); lo=U{0}-lo; }
    return {std::bit_cast<I>(hi),lo};
}

void test_rational(std::mt19937_64& rng) {
    constexpr I lo=std::numeric_limits<I>::min(), hi=std::numeric_limits<I>::max();
    auto check=[](I a,I b,I c,I d) {
        auto x=mul_wide(a,d), y=mul_wide(c,b);
        int sign=(b<0)!=(d<0) ? -1 : 1;
        assert(rational_compare(a,b,c,d)==sign*((x>y)-(x<y)));
    };
    for (I a:{lo,lo+1,I{-4},I{-1},I{0},I{1},I{4},hi-1,hi})
        for (I b:{lo,lo+1,I{-4},I{-1},I{1},I{4},hi-1,hi})
            for (I c:{lo,lo+1,I{-4},I{-1},I{0},I{1},I{4},hi-1,hi})
                for (I d:{lo,lo+1,I{-4},I{-1},I{1},I{4},hi-1,hi}) check(a,b,c,d);
    const auto random_signed=[&]{ return std::bit_cast<I>(rng()); };
    for (int trial=0; trial<150000; ++trial) {
        I a=random_signed(), b=random_signed(), c=random_signed(), d=random_signed();
        if (b&&d) check(a,b,c,d);
    }
    check(7540113804746346429LL,4660046610375530309LL,
          4660046610375530309LL,2880067194370816120LL);
    bool rejected=false;
    try { rational_compare(0,0,1,1); } catch (const std::invalid_argument&) { rejected=true; }
    assert(rejected);
}

template<class R>
std::vector<R> brute_char_poly(int n,const std::vector<R>& a) {
    std::vector<int> sigma(n);
    std::iota(sigma.begin(),sigma.end(),0);
    std::vector<R> ans(n+1,R{0});
    do {
        int inv=0;
        std::vector<R> cur{R{1}};
        for (int i=0; i<n; ++i) {
            inv += std::count_if(sigma.begin(),sigma.begin()+i,[&](int j){ return j>sigma[i]; });
            std::vector<R> next(cur.size()+1,R{0});
            for (std::size_t j=0; j<cur.size(); ++j) {
                next[j] = next[j] - a[i*n+sigma[i]]*cur[j];
                if (i==sigma[i]) next[j+1] = next[j+1] + cur[j];
            }
            cur=std::move(next);
        }
        for (int j=0; j<=n; ++j) ans[j]=inv%2 ? ans[j]-cur[j] : ans[j]+cur[j];
    } while(std::next_permutation(sigma.begin(),sigma.end()));
    return ans;
}

struct Ring7 {
    int v;
    constexpr explicit Ring7(int x):v((x%7+7)%7) {}
    friend constexpr Ring7 operator+(Ring7 a,Ring7 b) { return Ring7(a.v+b.v); }
    friend constexpr Ring7 operator-(Ring7 a,Ring7 b) { return Ring7(a.v-b.v); }
    friend constexpr Ring7 operator*(Ring7 a,Ring7 b) { return Ring7(a.v*b.v); }
    friend constexpr bool operator==(Ring7,Ring7)=default;
};

void test_ring(std::mt19937_64& rng) {
    using Z=ModInt<6>;
    for (int t=0;t<1200;++t) {
        const int n=t%7;
        std::vector<Z> a(n*n);
        for (auto& x:a) x=Z{rng()%6};
        assert(ring_characteristic_polynomial<Z>(n,a,Z{0},Z{1})==brute_char_poly(n,a));
    }
    std::vector<Ring7> a{Ring7{4},Ring7{1},Ring7{2},Ring7{3}};
    assert(ring_characteristic_polynomial<Ring7>(2,a,Ring7{0},Ring7{1})==brute_char_poly(2,a));
}

void test_shift(std::mt19937_64& rng) {
    using Z=ModInt<998244353>;
    auto conv=[](auto& a,auto& b){
        std::vector<Z> c(a.size()+b.size()-1);
        for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];
        while(!c.empty() && c.back()==Z{0}) c.pop_back();
        return c;
    };
    for(int t=0;t<2000;++t) {
        const int n=t%35;
        std::vector<Z> f(n);
        for(auto& x:f) x=Z{rng()};
        if(t%11==0) std::fill(f.begin(),f.end(),Z{0});
        Z c=t%7==0?Z{0}:Z{rng()};
        std::vector<Z> ans(n);
        for(int i=n-1;i>=0;--i) {
            for(int j=n-1;j>0;--j) ans[j]=ans[j]*c+ans[j-1];
            ans[0]=ans[0]*c+f[i];
        }
        assert(taylor_shift<Z>(f,c,0,1,conv,[](Z x){return x.inv();})==ans);
    }
    bool rejected=false;
    try {
        const std::vector<Ring7> a(8,Ring7{1});
        taylor_shift<Ring7>(a,Ring7{1},Ring7{0},Ring7{1},
            [](auto&,auto&){return std::vector<Ring7>{};},[](auto x){return x;});
    } catch (const std::invalid_argument&) { rejected=true; }
    assert(rejected);
}

void test_partitions() {
    assert(partition_numbers(1000,ModInt<1009>{0},ModInt<1009>{1})==
           integer_partitions(1000,1000,ModInt<1009>{0},ModInt<1009>{1}));
    auto all=partition_numbers(27,I{0},I{1});
    for(int n=0;n<=27;++n) {
        std::vector<I> counts(n+1), largest(n+1);
        const auto dfs=[&](auto self,int s,int next,int k,int mx)->void {
            if(s==0) { ++counts[k]; ++largest[mx]; return; }
            for(int x=next;x<=s;++x) self(self,s-x,x,k+1,x);
        };
        dfs(dfs,n,1,0,0);
        assert(all[n]==std::accumulate(counts.begin(),counts.end(),I{0}));
        for (int cap=0;cap<=n+1;++cap) {
            const auto x=integer_partitions(n,cap,I{0},I{1});
            I tot=0;
            for(int i=0;i<=std::min(n,cap);++i) tot+=largest[i];
            assert(x[n]==tot);
            auto expected=counts;
            expected.resize(std::min(n,cap)+1);
            assert(integer_partitions_by_count(n,cap,I{0},I{1})==expected);
        }
    }
}

void test_stirling() {
    for(int n=0;n<=8;++n) {
        std::vector<I> by_cycles(n+1), by_groups(n+1);
        std::vector<int> p(n);
        std::iota(p.begin(),p.end(),0);
        do {
            int cycles=0; std::vector<bool> seen(n);
            for(int i=0;i<n;++i) if(!seen[i]) {
                ++cycles;
                for(int j=i;!seen[j];j=p[j]) seen[j]=true;
            }
            ++by_cycles[cycles];
        } while(std::next_permutation(p.begin(),p.end()));
        const auto dfs=[&](auto self,int i,int k)->void {
            if(i==n) { ++by_groups[k]; return; }
            for(int j=0;j<=k;++j) self(self,i+1,k+(j==k));
        };
        dfs(dfs,0,0);
        assert(stirling_row(n,n,StirlingKind::unsigned_first,I{0},I{1})==by_cycles);
        assert(stirling_row(n,n,StirlingKind::second,I{0},I{1})==by_groups);
        for(int k=0;k<=n;++k) if((n-k)%2) by_cycles[k]=-by_cycles[k];
        assert(stirling_row(n,n,StirlingKind::signed_first,I{0},I{1})==by_cycles);
        for (int cap=0;cap<n;++cap) {
            const auto truncated=stirling_row(n,cap,StirlingKind::second,I{0},I{1});
            assert(std::equal(truncated.begin(),truncated.end(),by_groups.begin()));
        }
    }
}

int main() {
    std::mt19937_64 rng(20261219);
    test_rational(rng); test_ring(rng); test_shift(rng); test_partitions(); test_stirling();
}
