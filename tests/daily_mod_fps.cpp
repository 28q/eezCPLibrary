#include "../daily/fps/ModFPS.hpp"
#include <cassert>
#include <random>
#include <vector>

using namespace eez::daily;
static std::mt19937_64 rng(485303);

template<std::uint32_t M>
void products() {
    using F=ModInt<M>;
    using P=ModFPS<M>;
    for (int n:{1,31,32,33,64,65,128,201,512}) {
        int m=n+5;
        P a(n),b(m),c(n+m-1);
        for (auto& v:a) v=rng();
        for (auto& v:b) v=rng();
        for (int i=0; i<n; ++i)
            for (int j=0; j<m; ++j) c[i+j]+=a[i]*b[j];
        assert(a*b==c);
        c.assign(2*n-1,0);
        for (int i=0; i<n; ++i)
            for (int j=0; j<n; ++j) c[i+j]+=a[i]*a[j];
        assert(convolution_any_mod<M>(a,a)==c);
    }
    // Coefficient sums can exceed 64 bits even for short sequences.
    const int n=4097;
    P a(n,M-1);
    auto sq=a*a;
    for (int i=0; i<2*n-1; ++i) assert(sq[i]==F(std::min(i+1,2*n-1-i)));
    a[0]=1;
    assert(a.mul(a.inv(129),129)==P{1}.pre(129));
    assert(convolution_any_mod<M>({},a).empty());
}

int main() {
    products<2>();
    products<12>();
    products<167772161>();
    products<469762049>();
    products<998244353>();
    products<1000000007>();
    products<4294967295u>();
    using P=ModFPS<1000000007>;
    P f(351);
    for (auto& x:f) x=rng();
    f[0]=1;
    assert(f.log(f.size()).exp(f.size())==f);
    assert(f.pow(3,351)==(f*f*f).pre(351));
    assert(P{1}.nth(P({1,-1,-1}),9)==55);
    using C=ModFPS<12>;
    try { (void)C{6}.inv(10); assert(false); } catch (const std::domain_error&) {}
    try { (void)C({1,1}).log(6); assert(false); } catch (const std::domain_error&) {}
}
