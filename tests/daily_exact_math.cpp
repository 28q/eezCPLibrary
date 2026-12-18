#include "../daily/math/FiniteDifferenceSum.hpp"
#include "../daily/math/QuadraticSymbol.hpp"
#include "../daily/math/ModularOrder.hpp"
#include "../daily/math/Factor64.hpp"
#include "../daily/linear-algebra/BareissDeterminant.hpp"
#include "../daily/dp/BitsetSubsetSum.hpp"
#include "../daily/convolution/ntt998.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using I=std::int64_t;

static void differences() {
    using M=ntt998::mint;
    std::mt19937 rng(441);
    for(int t=0;t<160;++t) {
        const std::size_t d=rng()%24;
        std::vector<M> c(d),a(d);
        for(auto& x:c) x=rng();
        auto value=[&](M x) {
            M ans{};
            for(std::size_t j=c.size();j>0;--j) ans=ans*x+c[j-1];
            return ans;
        };
        for(std::size_t i=0;i<d;++i) a[i]=value(i);
        auto f=FiniteDifferenceSum(a);
        M run{};
        for(U i=0;i<600;++i) {
            assert(f.prefix(i)==run);
            run+=value(i);
        }
        assert(f.sum(590,600)==run-f.prefix(590));
        auto n=std::numeric_limits<U>::max();
        if (d>=1) {
            // Sum over one complete characteristic is zero (degree < P-1).
            assert(f.prefix(n)==f.prefix(n%ntt998::mod));
        }
    }
    const FiniteDifferenceSum square(std::vector<M>{0,1,4});
    U n=std::numeric_limits<U>::max();
    assert(square.prefix(n)==M(n)*M(n-1)*(M(n)*2-1)*M(6).inv());
    assert(square.differences()==(std::vector<M>{0,1,2}));
}

static int ref_symbol(I a,I n) {
    if(!n) return a==1 || a==-1;
    int result=1;
    if(n<0) { n=-n;if(a<0) result=-1; }
    for(I p=2;p<=n;++p) if(n%p==0) {
        auto x=(a%p+p)%p;
        int v=0;
        if(p==2) {
            I r=(a%8+8)%8;
            if(r&1) v=(r==1 || r==7) ? 1 : -1;
        } else if(x) {
            v=-1;
            for(I y=1;y<p;++y) if((y*y)%p==x) {v=1;break;}
        }
        do { n/=p;result*=v; } while(n%p==0);
    }
    return result;
}

static void symbols() {
    for(I a=-130;a<=130;++a) for(I b=-211;b<=211;++b) {
        auto want=ref_symbol(a,b);
        assert(kronecker_symbol(a,b)==want);
        if(b>0 && b%2) assert(jacobi_symbol(a,b)==want);
    }
    const I min=std::numeric_limits<I>::min();
    const U max=std::numeric_limits<U>::max();
    assert(jacobi_symbol(min,3)==1);
    assert(kronecker_symbol(3,min)==-1);
    assert(kronecker_symbol(-3,min)==1);
    assert(jacobi_symbol(max-1,max)==-1);
    assert(jacobi_symbol(max,max)==0);
    assert(jacobi_symbol(0,1)==1);
    bool bad=false;
    try { (void)jacobi_symbol(1,0); } catch(const std::invalid_argument&) { bad=true; }
    assert(bad);
}

static U ref_power(U a,U k,U m) {
    U r=1%m;
    for(;k;k>>=1,a=U(__uint128_t(a)*a%m)) if(k&1) r=U(__uint128_t(r)*a%m);
    return r;
}

static void orders() {
    for(std::uint32_t m=1;m<=170;++m) {
        const ModularOrder plan(m);
        U phi=0;
        for(U a=0;a<m;++a) phi+=std::gcd(a,U(m))==1;
        assert(plan.totient()==phi);
        std::optional<U> first;
        for(U a=0;a<m;++a) {
            auto r=plan.order(a);
            if(std::gcd(a,U(m))!=1) { assert(!r);continue; }
            U cur=a,k=1;
            while(cur!=U(1%m)) { cur=cur*a%m;++k; }
            assert(r==k);
            if(!first && k==phi) first=a;
        }
        assert(plan.primitive_root()==first);
    }
    constexpr U p=(U{1}<<61)-1;
    const auto f=factorize_64(p-1);
    const ModularOrder wide(p,{p},f);
    auto g=wide.primitive_root();
    assert(g && wide.order(*g)==p-1);
    for(U q:f) assert(ref_power(*g,(p-1)/q,p)!=1);
    assert(wide.order(p-1)==2);
    bool bad=false;
    try {(void)ModularOrder(100,{2},{2,5});} catch(const std::invalid_argument&) {bad=true;}
    assert(bad);
    bad = false;
    try { (void)ModularOrder(p); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
}

static I ref_det(const std::vector<std::vector<I>>& a) {
    std::vector<std::size_t> p(a.size());
    std::iota(p.begin(),p.end(),0);
    I answer=0;
    do {
        I term=1;
        for(std::size_t i=0;i<a.size();++i) {
            term*=a[i][p[i]];
            for(std::size_t j=0;j<i;++j) if(p[j]>p[i]) term=-term;
        }
        answer+=term;
    } while(std::next_permutation(p.begin(),p.end()));
    return answer;
}

static void determinants() {
    std::mt19937 rng(313);
    for(int t=0;t<3000;++t) {
        const std::size_t n=rng()%7;
        std::vector<std::vector<I>> a(n,std::vector<I>(n));
        for(auto& r:a) for(auto& x:r) x=I(rng()%15)-7;
        if(n>=2 && t%3==0) a[n-1]=a[0];
        if(n>=2 && t%5==0) a[0][0]=0;
        assert(bareiss_determinant(a)==ref_det(a));
    }
    assert(bareiss_determinant(std::vector<std::vector<I>>{{0,2},{3,5}})==-6);
    assert(bareiss_determinant(std::vector<std::vector<I>>{{1'000'000,1},{2,-1'000'000}})==-1'000'000'000'002LL);
    bool bad=false;
    try { (void)bareiss_determinant(std::vector<std::vector<I>>{{1,2}}); } catch(const std::invalid_argument&) { bad=true; }
    assert(bad);
}

static void sums() {
    std::mt19937 rng(519);
    for(int t=0;t<300;++t) {
        const std::size_t cap=t%5==0 ? std::size_t(64*(t%10+1)-1) : rng()%600;
        BitsetSubsetSum p(cap,true), light(cap);
        std::vector<char> want(cap+1);
        want[0]=1;
        std::vector<std::size_t> weight;
        for(int i=0;i<30;++i) {
            auto w=i%5==0 ? std::size_t(64*(i%4)) : i%3==0 ? rng()%700 : rng()%20;
            assert(p.add(w)==weight.size() && light.add(w)==weight.size());
            weight.push_back(w);
            if(w<=cap) for(std::size_t s=cap+1;s>w;--s) want[s-1]|=want[s-1-w];
            assert(!p.possible(cap+1));
            for(std::size_t s=0;s<=cap;++s) {
                assert(p.possible(s)==bool(want[s]) && p.possible(s)==light.possible(s));
                if ((s+i)%7 != 0) continue;
                auto got=p.witness(s);
                assert(bool(got)==bool(want[s]));
                if(got) {
                    std::size_t sum=0;
                    for(std::size_t j=0;j<got->size();++j) {
                        auto k=(*got)[j];
                        assert(k<weight.size() && (!j || (*got)[j-1]<k));
                        sum+=weight[k];
                    }
                    assert(sum==s);
                }
            }
        }
    }
    bool failed=false;
    try {(void)BitsetSubsetSum(0).witness(0);} catch(const std::logic_error&) {failed=true;}
    assert(failed);
}

int main() {
    differences();
    symbols();
    orders();
    determinants();
    sums();
}
