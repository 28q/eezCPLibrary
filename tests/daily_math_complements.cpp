#include "../daily/math/BatchInverse.hpp"
#include "../daily/math/LagrangeInterpolation.hpp"
#include "../daily/math/SegmentedPrimeSieve.hpp"
#include "../daily/dp/LinearRecurrence.hpp"
#include "../daily/convolution/WalshHadamard.hpp"
#include "../daily/fps/fps998.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

using namespace eez::daily;
using U = std::uint64_t;

struct F {
    static constexpr int P = 101;
    int v = 0;
    F() = default;
    F(long long x) : v((x % P + P) % P) {}
    friend bool operator==(F, F) = default;
    friend F operator+(F a, F b) { return a.v + b.v; }
    friend F operator-(F a, F b) { return a.v - b.v; }
    friend F operator*(F a, F b) { return a.v * b.v; }
    friend F operator/(F a, F b) {
        for(int c=0;c<P;++c) if (F(c)*b==1) return a*F(c);
        throw std::domain_error("inversion of zero");
    }
};

static bool trial(U a) {
    if (a < 2) return false;
    for (U d = 2; d <= a / d; ++d) if (a % d == 0) return false;
    return true;
}

static void sieve() {
    const SegmentedPrimeSieve p(100000);
    assert(p.flags(1,0).empty());
    assert((p.flags(0,2) == std::vector<bool>{false,false,true}));
    assert((p.primes(0,7) == std::vector<U>{2,3,5,7}));
    assert(p.primes(11,11)==std::vector<U>{11});
    assert(p.primes(121,121).empty());
    assert(SegmentedPrimeSieve(1).primes(0,3)==(std::vector<U>{2,3}));
    bool failed=false;
    try { (void)SegmentedPrimeSieve(1).flags(4,4); } catch(const std::out_of_range&) { failed=true; }
    assert(failed);
    std::mt19937_64 rng(1409);
    for (int t=0;t<400;++t) {
        const U a=rng()%(t%5==0 ? 9999999800ULL : t%5==1 ? 100ULL : 9999900ULL);
        const U m=rng()%90;
        const auto f=p.flags(a,a+m);
        assert(f.size()==m+1);
        for(U i=0;i<=m;++i) assert(f[i]==trial(a+i));
    }
    auto window=p.primes(9'999'999'800ULL,10'000'000'000ULL);
    for(U i=9'999'999'800ULL;i<=10'000'000'000ULL;++i)
        assert(std::binary_search(window.begin(),window.end(),i)==trial(i));
}

static void interpolation() {
    auto eval=[](const std::vector<F>& c,F x) {
        F ans;
        for(auto i=c.size();i>0;--i) ans=ans*x+c[i-1];
        return ans;
    };
    std::mt19937 rng(234);
    for(int z=0;z<300;++z) {
        const int n=z%101;
        std::vector<F> c(n),x,y,s(n);
        std::array<int,101> order;
        std::iota(order.begin(),order.end(),0);
        std::shuffle(order.begin(),order.end(),rng);
        for(auto& a:c) a=int(rng()%101);
        for(int i=0;i<n;++i) {
            x.emplace_back(order[i]);
            y.push_back(eval(c,x.back()));
            s[i]=eval(c,i);
        }
        const auto inv=batch_inverse(s);
        for(int i=0;i<n;++i) assert(inv[i] == (s[i]==0 ? F{} : F(1)/s[i]));
        const LagrangeInterpolation a(x,y);
        for(int i=-20;i<110;++i) if (z%4==0 || i%5==0) {
            F want = eval(c,i);
            assert(a.eval(i)==want && lagrange_consecutive(s,i)==want);
        }
    }
    std::vector<F> across_characteristic(101, F(7));
    assert(lagrange_consecutive(across_characteristic,102)==7);
    bool failed=false;
    across_characteristic.push_back(1);
    try { (void)lagrange_consecutive(across_characteristic,102); } catch(const std::invalid_argument&) { failed=true; }
    assert(failed);
    failed=false;
    try { (void)LagrangeInterpolation(std::vector<F>{1,102},std::vector<F>{2,3}); }
    catch(const std::invalid_argument&) { failed=true; }
    assert(failed);
}

static void recurrence() {
    std::mt19937 rng(1337);
    using M=fps998::mint;
    for (int t=0;t<250;++t) {
        const auto d=1+rng()%21;
        const auto n=rng()%400;
        std::vector<M> a(d),c(d);
        for(auto& x:a) x=rng();
        for(auto& x:c) x=rng();
        auto ref=a;
        while(ref.size()<=n) {
            M sum;
            for(std::size_t j=0;j<d;++j) sum+=ref[ref.size()-d+j]*c[j];
            ref.push_back(sum);
        }
        assert(linear_recurrence_nth(a,c,n)==ref[n]);
        if(t<30) {
            auto rev=c;
            std::reverse(rev.begin(),rev.end());
            const U k=(U(rng())<<32)|rng();
            assert(linear_recurrence_nth(a,c,k)==fps998::linear_recurrence(a,rev,k));
        }
    }
    constexpr int inf=1'000'000;
    auto add=[](int a,int b){ return std::min(a,b); };
    auto mul=[=](int a,int b){ return std::min(inf,a+b); };
    assert(linear_recurrence_nth(std::vector{0,10},std::vector{1,5},10,inf,0,add,mul)==5);
    assert(linear_recurrence_nth(std::vector<U>{7},std::vector<U>{1},std::numeric_limits<U>::max())==7);
    struct Opaque {
        unsigned v;
        explicit Opaque(unsigned value) : v(value) {}
    };
    const auto plus = [](Opaque a, Opaque b) { return Opaque(a.v + b.v); };
    const auto times = [](Opaque a, Opaque b) { return Opaque(a.v * b.v); };
    assert(linear_recurrence_nth(std::vector{Opaque(0),Opaque(1)},
        std::vector{Opaque(1),Opaque(1)},10,Opaque(0),Opaque(1),plus,times).v==55);

}

static void transforms() {
    std::mt19937 rng(217);
    for(int t=0;t<60;++t) {
        const std::size_t n=std::size_t{1}<<(rng()%8);
        std::vector<long long> a(n),b(n),want(n);
        for(auto& x:a) x=int(rng()%100)-50;
        for(auto& x:b) x=int(rng()%100)-50;
        for(std::size_t i=0;i<n;++i) for(std::size_t j=0;j<n;++j) want[i^j]+=a[i]*b[j];
        assert(xor_convolution(a,b)==want);
        auto f=a;
        walsh_hadamard(f);
        for(std::size_t s=0;s<n;++s) {
            long long k=0;
            for(std::size_t i=0;i<n;++i) k+=std::popcount(i&s)%2 ? -a[i] : a[i];
            assert(f[s]==k);
        }
        inverse_walsh_hadamard(f);
        assert(f==a);
    }
    assert(xor_convolution(std::vector<int>{},std::vector<int>{}).empty());
    bool failed=false;
    try { std::vector<int> a(3); walsh_hadamard(a); } catch(const std::invalid_argument&) { failed=true; }
    assert(failed);
}

int main() {
    sieve();
    interpolation();
    recurrence();
    transforms();
}
