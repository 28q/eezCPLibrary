#include "../daily/fps/PadeApproximant.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <cstdint>
#include <random>

using namespace eez::daily;

template<class F>
std::vector<F> mul(std::span<const F> a,std::span<const F> b) {
    if (a.empty()||b.empty()) return {};
    std::vector<F> c(a.size()+b.size()-1);
    for (std::size_t i=0;i<a.size();++i)
        for (std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];
    while (!c.empty()&&c.back()==F{}) c.pop_back();
    return c;
}

template<class F>
bool matches(const std::vector<F>& f,const std::vector<F>& p,const std::vector<F>& q,
             std::size_t L,std::size_t M) {
    if (q.empty()||q.front()!=F{1}||q.size()>M+1||p.size()>L+1) return false;
    for (std::size_t i=0;i<=L+M;++i) {
        F c{};
        for (std::size_t j=0;j<q.size()&&j<=i;++j) c+=q[j]*f[i-j];
        if (c!=(i<p.size()?p[i]:F{})) return false;
    }
    return true;
}

template<std::uint32_t Prime>
void exhaustive(std::size_t max_degree) {
    using F=ModInt<Prime>;
    for (std::size_t L=0;L<=max_degree;++L)
        for (std::size_t M=0;L+M<=max_degree;++M) {
            const auto n=L+M+1;
            std::size_t inputs=1,options=1;
            for (std::size_t i=0;i<n;++i) inputs*=Prime;
            for (std::size_t i=0;i<M;++i) options*=Prime;
            for (std::size_t s=0;s<inputs;++s) {
                std::vector<F> f(n);
                auto x=s;
                for (auto& v:f) { v=F(x%Prime);x/=Prime; }
                const auto got=pade_approximant<F>(f,L,M);
                if (got) assert(matches(f,got->numerator,got->denominator,L,M));
                bool found=false;
                for (std::size_t mask=0;mask<options;++mask) {
                    std::vector<F> q(M+1),p(L+1);
                    q[0]=1;
                    auto y=mask;
                    for (std::size_t j=1;j<=M;++j) { q[j]=F(y%Prime);y/=Prime; }
                    for (std::size_t i=0;i<=L;++i)
                        for (std::size_t j=0;j<=M&&j<=i;++j) p[i]+=q[j]*f[i-j];
                    if (!matches(f,p,q,L,M)) continue;
                    found=true;
                    assert(got&&mul<F>(p,got->denominator)==mul<F>(got->numerator,q));
                    break;
                }
                assert(found==bool(got));
            }
        }
}

int main() {
    exhaustive<2>(8);
    exhaustive<3>(5);
    using F=ModInt<998244353>;
    std::mt19937 rng(2487019);
    for (int z=0;z<3000;++z) {
        const auto L=rng()%36,M=rng()%36;
        std::vector<F> p(L+1),q(M+1),f(L+M+5);
        for (auto& x:p) x=rng()%23;
        for (auto& x:q) x=rng()%23;
        q[0]=1;
        if (z%5==0) for (auto& x:p) x=0;
        if (z%7==0 && M) q.back()=0;
        for (std::size_t i=0;i<f.size();++i) {
            if (i<p.size()) f[i]=p[i];
            for (std::size_t j=1;j<q.size()&&j<=i;++j) f[i]-=f[i-j]*q[j];
        }
        const auto got=pade_approximant<F>(f,L,M);
        assert(got&&matches(f,got->numerator,got->denominator,L,M));
        assert(mul<F>(p,got->denominator)==mul<F>(got->numerator,q));
    }
    assert(!pade_approximant<F>(std::vector<F>{0,1},0,1));
    try { (void)pade_approximant<F>(std::vector<F>{1},1,1); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)pade_approximant<F>({},0,std::numeric_limits<std::size_t>::max()); assert(false); }
    catch (const std::length_error&) {}
}
