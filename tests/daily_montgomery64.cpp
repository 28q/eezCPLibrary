#include "../daily/math/Montgomery64.hpp"
#include <cassert>
#include <limits>
#include <numeric>
#include <random>

using namespace eez::daily;
using U=std::uint64_t;

int main() {
    static_assert(Montgomery64(9).decode(*Montgomery64(9).inverse(Montgomery64(9).encode(2)))==5);
    for (U mod=1;mod<210;mod+=2) {
        const Montgomery64 ctx(mod);
        for (U a=0;a<mod;++a) {
            const auto x=ctx.encode(a);
            assert(ctx.decode(x)==a);
            const auto inv=ctx.inverse(x);
            assert(bool(inv)==(std::gcd(a,mod)==1));
            if (inv) assert(ctx.decode(*inv)*a%mod==1%mod);
            for (U b=0;b<mod;++b) {
                const auto y=ctx.encode(b);
                assert(ctx.decode(ctx.add(x,y))==(a+b)%mod);
                assert(ctx.decode(ctx.subtract(x,y))==(a+mod-b)%mod);
                assert(ctx.decode(ctx.multiply(x,y))==a*b%mod);
            }
        }
    }
    std::mt19937_64 rng(7084034);
    const auto reference_add=[](U a,U b,U m) {
        // Independent wrap-aware formulation for already reduced arguments.
        const U s=a+b;
        if (s<a) return s+(U{0}-m);
        return s%m;
    };
    for (int z=0;z<21000;++z) {
        const U m=rng()|1,a=rng(),b=rng(),k=rng()%173;
        const Montgomery64 ctx(m);
        const auto x=ctx.encode(a),y=ctx.encode(b);
        const auto mul=[&](U a0,U b0) {
            U c=0;
            for (a0%=m,b0%=m;b0;b0>>=1,a0=reference_add(a0,a0,m))
                if (b0&1) c=reference_add(c,a0,m);
            return c;
        };
        assert(ctx.decode(ctx.multiply(x,y))==mul(a,b));
        U expected=1%m;
        for (U i=0;i<k;++i) expected=mul(expected,a);
        assert(ctx.decode(ctx.power(x,k))==expected);
        const auto inv=ctx.inverse(y);
        assert(bool(inv)==(std::gcd(b,m)==1));
        if (inv) assert(mul(b,ctx.decode(*inv))==1%m);
    }
    const U max=std::numeric_limits<U>::max();
    const Montgomery64 full(max);
    const auto a=full.encode(max-1),b=full.encode(U{1}<<63);
    assert(full.decode(full.multiply(a,a))==1);
    assert(full.decode(full.multiply(b,full.encode(2)))==1);
    assert(full.decode(full.encode_signed(std::numeric_limits<std::int64_t>::min()))==(U{1}<<63)-1);
    assert(!full.inverse(full.encode(3)));
    try { (void)Montgomery64(0);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)Montgomery64(2);assert(false); }
    catch (const std::invalid_argument&) {}
}
