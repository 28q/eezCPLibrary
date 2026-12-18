#include "../daily/fps/CyclotomicPolynomial.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <cstdint>
#include <limits>

using I=std::int64_t;
using V=std::vector<I>;
using namespace eez::daily;

static V quotient(V f,const V& g) {
    assert(g.back()==1&&f.size()>=g.size());
    V q(f.size()+1-g.size());
    for (auto i=q.size();i-->0;) {
        q[i]=f[i+g.size()-1];
        for (std::size_t j=0;j<g.size();++j) f[i+j]-=q[i]*g[j];
    }
    for (const auto v:f) assert(v==0);
    return q;
}

int main() {
    std::vector<V> known(701);
    for (std::uint32_t n=1;n<known.size();++n) {
        V p(n+1);
        p[0]=-1;
        p.back()=1;
        for (std::uint32_t d=1;d<n;++d)
            if (n%d==0) p=quotient(std::move(p),known[d]);
        known[n]=p;
        assert(cyclotomic_polynomial<I>(n)==p);
        const auto mod=cyclotomic_polynomial<ModInt<8>>(n);
        assert(mod.size()==p.size());
        for (std::size_t k=0;k<p.size();++k) assert(mod[k]==ModInt<8>(p[k]));
    }
    assert(known[105][7]==-2);
    const auto prime=cyclotomic_polynomial<I>(65537);
    assert(prime.size()==65537);
    for (const auto v:prime) assert(v==1);
    const auto pow=cyclotomic_polynomial<I>(257*257);
    assert(pow.size()==257*256+1);
    for (std::size_t i=0;i<pow.size();++i) assert(pow[i]==(i%257==0?1:0));
    const auto two=cyclotomic_polynomial<I>(1U<<20);
    assert(two.size()==(1U<<19)+1&&two.front()==1&&two.back()==1);
    for (std::size_t i=1;i+1<two.size();++i) assert(two[i]==0);
    try { (void)cyclotomic_polynomial<I>(0); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)cyclotomic_polynomial<I>(std::numeric_limits<std::uint32_t>::max()); assert(false); }
    catch (const std::length_error&) {}
    try { (void)cyclotomic_polynomial<I>(1,0); assert(false); }
    catch (const std::length_error&) {}
}
