#include "../daily/fps/BivariateSeriesInverse.hpp"
#include "../daily/convolution/ntt998.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <numeric>
#include <random>

using namespace eez::daily;

template<class F>
std::vector<F> slow_conv(std::span<const F> a,std::span<const F> b) {
    if (a.empty()||b.empty()) return {};
    std::vector<F> out(a.size()+b.size()-1);
    for (std::size_t i=0;i<a.size();++i)
        for (std::size_t j=0;j<b.size();++j) out[i+j]+=a[i]*b[j];
    return out;
}

template<unsigned mod>
void cases(std::mt19937& rng,unsigned count) {
    using F=ModInt<mod>;
    for (unsigned z=0;z<count;++z) {
        const auto n=1+rng()%13,m=1+rng()%13;
        std::vector<F> f(n*m),g(n*m);
        for (auto& v:f) v=rng()%mod;
        do { f[0]=1+rng()%(mod-1); } while (std::gcd(f[0].value(),mod)!=1);
        const auto reciprocal=f[0].inv();
        for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<m;++j) {
            F sum=(i==0&&j==0)?F{1}:F{};
            for (std::size_t p=0;p<=i;++p) for (std::size_t q=0;q<=j;++q)
                if (p||q) sum-=f[p*m+q]*g[(i-p)*m+j-q];
            g[i*m+j]=sum*reciprocal;
        }
        assert(bivariate_series_inverse<F>(f,n,m,slow_conv<F>)==g);
    }
}

int main() {
    std::mt19937 rng(844378);
    cases<2>(rng,580);
    cases<12>(rng,420);
    cases<998244353>(rng,1100);
    using F=ntt998::mint;
    for (const auto& [n,m]:{std::pair{543U,432U},std::pair{7U,8000U},std::pair{9000U,2U}}) {
        std::vector<F> f(n*m),expect(n*m);
        f[0]=1;f[1]=-1;f[m]=-1;
        // 1/(1-x-y): independent binomial recursion in the rectangle.
        for (unsigned i=0;i<n;++i) for (unsigned j=0;j<m;++j)
            expect[i*m+j]=i||j?(i?expect[(i-1)*m+j]:F{})+(j?expect[i*m+j-1]:F{}):F{1};
        assert(bivariate_series_inverse<F>(f,n,m,ntt998::convolution)==expect);
    }
    assert(bivariate_series_inverse<F>({},0,1,ntt998::convolution).empty());
    try { (void)bivariate_series_inverse<F>({},1,1,ntt998::convolution);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)bivariate_series_inverse<F>(std::vector<F>{0,1},1,2,ntt998::convolution);assert(false); }
    catch (const std::domain_error&) {}
    try {
        using R=ModInt<12>;
        (void)bivariate_series_inverse<R>(std::vector<R>{2},1,1,slow_conv<R>);
        assert(false);
    } catch (const std::domain_error&) {}
    try { (void)bivariate_series_inverse<F>({},std::size_t(-1),2,ntt998::convolution);assert(false); }
    catch (const std::length_error&) {}
}
