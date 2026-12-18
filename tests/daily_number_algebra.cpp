#include "../daily/math/ExtendedGcd.hpp"
#include "../daily/math/ChineseRemainder.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/IntegerKthRoot.hpp"
#include "../daily/linear-algebra/DenseMatrix.hpp"
#include "../daily/linear-algebra/FieldLinearSystem.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

using namespace eez::daily;
using I = std::int64_t;
using U = std::uint64_t;
// Independent wide oracle for the GCC/Clang test runners only.
using W = __int128_t;
using S = CRT64Result::Status;

static void check_congruences() {
    auto rem = [](I x, I m) { return (x % m + m) % m; };
    for (I a = -12; a <= 12; ++a) for (I b = -12; b <= 12; ++b) {
        const auto [g,x,y] = extended_gcd(a,b);
        assert(a*x+b*y == g && g == std::gcd(a,b));
        for (I m=1; m<=12; ++m) {
            std::vector<I> expected;
            for (I z=0; z<m; ++z) if (rem(a*z-b,m)==0) expected.push_back(z);
            auto r = linear_congruence(a,b,m);
            if (expected.empty()) assert(r.status == S::inconsistent);
            else {
                assert(r.status == S::ok && r.value.residue == expected[0]);
                assert(r.value.modulus == m / static_cast<I>(expected.size()));
            }
            if (b == 1) assert(modular_inverse(a,m) == (expected.empty() ? std::nullopt : std::optional<I>(expected[0])));
        }
        for (I m=1; m<=9; ++m) for (I n=1; n<=9; ++n) {
            const I mod=std::lcm(m,n);
            I want=0;
            while (want < mod && (rem(want-a,m) || rem(want-b,n))) ++want;
            auto r=chinese_remainder({a,m},{b,n});
            if (want == mod) assert(r.status == S::inconsistent);
            else assert(r.status == S::ok && r.value.residue == want && r.value.modulus == mod);
        }
    }
    const I max=std::numeric_limits<I>::max(), min=std::numeric_limits<I>::min();
    assert(chinese_remainder({1,max},{1,max-1}).status == S::overflow);
    assert(chinese_remainder({1,max-1},{0,max-3}).status == S::inconsistent);
    auto r=chinese_remainder({min,max},{max-1,max});
    assert(r.status == S::ok && r.value.residue == max-1 && r.value.modulus == max);
    r=chinese_remainder({-1,max/2},{-1,2});
    assert(r.status == S::ok && r.value.modulus == max-1 && r.value.residue == max-2);
    std::mt19937_64 rng(171);
    for (int i=0;i<12000;++i) {
        const I a = static_cast<I>(rng() >> 1) * (i&1 ? -1 : 1);
        const I b = static_cast<I>(rng() >> 1) * (i&2 ? -1 : 1);
        const auto [g,x,y] = extended_gcd(a,b);
        assert(g == std::gcd(a,b) && W(a)*x + W(b)*y == g);
        const I m = static_cast<I>(rng() >> 1) | 1;
        auto sol=linear_congruence(a,b,m);
        const I d=std::gcd(a,m);
        if (b % d) assert(sol.status == S::inconsistent);
        else {
            assert(sol.status == S::ok && sol.value.modulus == m/d);
            assert(0 <= sol.value.residue && sol.value.residue < m/d);
            assert((W(a)*sol.value.residue-b)%m == 0);
        }
    }
}

static void check_modint_and_root() {
    using M = ModInt<4294967291U>;
    constexpr U p=M::modulus();
    constexpr U max=std::numeric_limits<U>::max();
    constexpr I min=std::numeric_limits<I>::min();
    static_assert((M(p-1)*M(p-2)).value() == 2);
    static_assert((M(p-1)+M(p-2)).value() == p-3);
    static_assert(M(max).value() == max%p);
    static_assert(integer_kth_root(max,2) == 4294967295U);
    static_assert(integer_kth_root(max,64) == 1);
    assert((W(M(min).value())-min)%p == 0);
    assert(M(0).pow(0)==1 && M(17).pow(123)==M(17).pow(120)*M(17).pow(3));
    assert((ModInt<12>(7)/5).value() == 11);
    bool rejected=false;
    try { (void)ModInt<12>(6).inv(); } catch(const std::domain_error&) { rejected=true; }
    assert(rejected);
    std::mt19937_64 rng(213);
    auto pow = [](U a,unsigned k) {
        __uint128_t r=1;
        for (unsigned j=0;j<k;++j) {
            r*=a;
            if (r > std::numeric_limits<U>::max()) break;
        }
        return r;
    };
    for (unsigned k=1;k<=66;++k) for (int j=0;j<400;++j) {
        const U n=j==0 ? 0 : j==1 ? 1 : j==2 ? max : j==3 ? max-1 : j<=170 ? j-4 : rng();
        const U a=integer_kth_root(n,k);
        assert(pow(a,k)<=n && (a==max || pow(a+1,k)>n));
    }
}

static void check_matrix() {
    DenseMatrix<int> u(2,0), v(0,4);
    auto prod=matrix_product(u,v);
    assert(prod.rows()==2 && prod.cols()==4 && prod(1,3)==0);
    DenseMatrix<int> g(3,3,1000);
    g(0,1)=3;g(1,2)=4;g(0,2)=20;
    auto minplus=matrix_power(g,2,1000,0,[](int a,int b){return std::min(a,b);},std::plus<int>{});
    assert(minplus(0,2)==7);
    DenseMatrix<bool> t(2,2);
    t(0,1)=t(1,0)=true;
    auto r=matrix_power(t,2,false,true,std::logical_or<bool>{},std::logical_and<bool>{});
    assert(r(0,0) && r(1,1) && !r(0,1) && !r(1,0));
    using F=ModInt<101>;
    DenseMatrix<F> fib(2,2);
    fib(0,0)=fib(0,1)=fib(1,0)=1;
    F a=0,b=1;
    for (U i=0;i<200;++i) {
        assert(matrix_power(fib,i)(1,0)==a);
        F c=a+b;a=b;b=c;
    }
}

static void check_field() {
    using F=ModInt<3>;
    for (int mat=0;mat<729;++mat) {
        int code=mat;
        DenseMatrix<F> a(2,3);
        int h[2][3]{};
        for (int i=0;i<2;++i) for (int j=0;j<3;++j) {
            h[i][j]=code%3; code/=3;a(i,j)=h[i][j];
        }
        int buckets[3][3]{};
        for (int x=0;x<3;++x) for(int y=0;y<3;++y) for (int z=0;z<3;++z)
            ++buckets[(h[0][0]*x+h[0][1]*y+h[0][2]*z)%3][(h[1][0]*x+h[1][1]*y+h[1][2]*z)%3];
        auto image = [&](const auto& x, int i) {return a(i,0)*x[0]+a(i,1)*x[1]+a(i,2)*x[2]; };
        for(int u=0;u<3;++u) for(int v=0;v<3;++v) {
            auto sol=field_solve(a,std::vector<F>{u,v});
            assert(bool(sol)==(buckets[u][v]!=0));
            if(!sol) continue;
            assert(image(sol->particular,0)==u && image(sol->particular,1)==v);
            int count=1;
            for(auto& x:sol->nullspace) {
                assert(image(x,0)==0 && image(x,1)==0);
                count*=3;
            }
            assert(count==buckets[u][v]);
        }
    }
    for (int i=0;i<81;++i) {
        DenseMatrix<F> a(2,2);
        for (int j=0,p=i;j<4;++j,p/=3) a(j/2,j%2)=p%3;
        const F d=a(0,0)*a(1,1)-a(1,0)*a(0,1);
        assert(field_rref(a).determinant == d);
        auto inv=field_inverse(a);
        assert(bool(inv)==(d != 0));
        if (inv) {
            auto prod=matrix_product(a,*inv);
            for (int j=0;j<4;++j) assert(prod(j/2,j%2) == (j%3==0));
        }
    }
    assert(field_rref(DenseMatrix<F>(0,0)).determinant==1);
    assert(field_solve(DenseMatrix<F>(0,3),{})->nullspace.size()==3);
    assert(!field_solve(DenseMatrix<F>(1,0),{1}));
}

int main() {
    check_congruences();
    check_modint_and_root();
    check_matrix();
    check_field();
}
