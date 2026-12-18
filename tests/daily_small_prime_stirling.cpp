#include "../daily/math/SmallPrimeStirling.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>

using namespace eez::daily;
using U=std::uint64_t;
using V=std::vector<U>;
using Matrix=std::vector<V>;

static U second_matrix(U n,unsigned k,unsigned p) {
    const unsigned w=k+1;
    Matrix a(w,V(w)),r(w,V(w));
    for (unsigned j=0;j<w;++j) {
        a[j][j]=j;r[j][j]=1;
        if (j) a[j][j-1]=1;
    }
    const auto multiply=[&](const Matrix& x,const Matrix& y) {
        Matrix c(w,V(w));
        for (unsigned i=0;i<w;++i)
            for (unsigned j=0;j<w;++j)
                for (unsigned h=0;h<w;++h) c[i][j]=(c[i][j]+x[i][h]*y[h][j])%p;
        return c;
    };
    for (;n;n>>=1,a=multiply(a,a)) if (n&1) r=multiply(a,r);
    return r[k][0];
}

int main() {
    for (unsigned p:{2U,3U,5U,7U,11U,17U,31U,97U,251U}) {
        const SmallPrimeStirling plan(p);
        V f(502),s(502);
        f[0]=s[0]=1;
        for (unsigned n=0;n<=500;++n) {
            for (unsigned k=0;k<=n+1;++k) {
                const auto signed_ref=(k<=n&&(n-k)%2&&f[k])?p-f[k]:f[k];
                assert(plan.signed_first(n,k)==signed_ref);
                assert(plan.unsigned_first(n,k)==f[k]);
                assert(plan.second(n,k)==s[k]);
            }
            for (unsigned k=n+1;k>0;--k) {
                f[k]=(f[k-1]+n*f[k])%p;
                s[k]=(s[k-1]+k*s[k])%p;
            }
            f[0]=s[0]=0;
        }
    }
    std::mt19937_64 rng(337056117);
    const unsigned small[]{2,3,5,7,11,13,17,19,31,61,101,127,251};
    for (unsigned z=0;z<770;++z) {
        const auto p=small[rng()%13];
        const SmallPrimeStirling plan(p);
        const U n=rng()|(U{1}<<63);
        const unsigned k=rng()%9;
        assert(plan.second(n,k)==second_matrix(n,k,p));
        const U half=(n%2?(n-1)/2:n/2),other=(n%2?n:n-1);
        const U comb=(half%p)*(other%p)%p;
        assert(plan.signed_first(n,n)==1&&plan.second(n,n)==1);
        assert(plan.unsigned_first(n,n-1)==comb&&plan.second(n,n-1)==comb);
        assert(plan.signed_first(n,n-1)==(comb?p-comb:0));
    }
    const SmallPrimeStirling p2(2);
    const auto max=std::numeric_limits<U>::max();
    assert(p2.second(max,max)==1&&p2.second(max,1)==1);
    assert(p2.signed_first(max,max)==1&&p2.signed_first(max,max-1)==1);
    assert(p2.signed_first(0,0)==1&&p2.second(0,0)==1&&p2.second(1,0)==0);
    const SmallPrimeStirling first(5,StirlingPrimeTables::first);
    assert(first.signed_first(3,2)==2&&first.unsigned_first(3,2)==3);
    try { (void)first.second(1,1);assert(false); }
    catch (const std::logic_error&) {}
    try { (void)SmallPrimeStirling(15);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)SmallPrimeStirling(17,StirlingPrimeTables::both,22);assert(false); }
    catch (const std::length_error&) {}
}
