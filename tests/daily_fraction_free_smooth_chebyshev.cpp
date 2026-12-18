#include "../daily/linear-algebra/FractionFreeSolvePlan.hpp"
#include "../daily/math/SmoothNumberIndex.hpp"
#include "../daily/math/ChebyshevSeries.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;
using Mat=std::vector<std::vector<I>>;

static I laplace(const Mat& a) {
    if (a.empty()) return 1;
    I ans=0;
    for (std::size_t j=0;j<a.size();++j) {
        Mat b(a.begin()+1,a.end());
        for (auto& row:b) row.erase(row.begin()+j);
        ans+=(j%2?-1:1)*a[0][j]*laplace(b);
    }
    return ans;
}

static long double horner(const std::vector<long double>& c,long double x) {
    long double v=0;
    for (std::size_t k=c.size();k-->0;) v=v*x+c[k];
    return v;
}

int main() {
    std::mt19937 gen(548622);
    for (int z=0;z<2800;++z) {
        const std::size_t n=gen()%6;
        Mat a(n,std::vector<I>(n));
        for (auto& row:a) for (auto& v:row) v=I(gen()%9)-4;
        if (z%5==0&&n>1) a.back()=a.front();
        if (z%3==0&&n>1) a[0][0]=0;
        const auto det=laplace(a);
        const FractionFreeSolvePlan<I> plan(a);
        assert(det==plan.determinant());
        for (int q=0;q<3;++q) {
            std::vector<I> b(n);
            for (auto& v:b) v=I(gen()%17)-8;
            const auto solution=plan.solve(b);
            assert(bool(solution)==(det!=0));
            if (!solution) continue;
            assert(solution->denominator==(det<0?-det:det));
            for (std::size_t i=0;i<n;++i) {
                Mat c=a;
                for (std::size_t j=0;j<n;++j) c[j][i]=b[j];
                const auto num=laplace(c);
                assert(solution->numerators[i]==(det<0?-num:num));
            }
        }
    }
    try { (void)FractionFreeSolvePlan<I>(Mat{ {1,2} }); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)FractionFreeSolvePlan<I>(Mat{}).solve({1}); assert(false); }
    catch (const std::invalid_argument&) {}

    const std::vector<U> pool{2,3,5,7,11,13,17,19,23};
    for (int trial=0;trial<1600;++trial) {
        std::vector<U> primes;
        for (const auto p:pool) if (gen()%2) primes.push_back(p);
        if (!primes.empty()) primes.push_back(primes.front());
        const U limit=gen()%600;
        const SmoothNumberIndex index(primes,limit);
        std::vector<U> direct;
        for (U v=1;v<=limit;++v) {
            auto x=v;
            for (const auto p:primes) while (x%p==0) x/=p;
            if (x==1) direct.push_back(v);
            assert(index.count_leq(v)==direct.size());
        }
        for (std::size_t k=0;k<direct.size();++k) assert(index.kth(k)==direct[k]);
        assert(!index.kth(direct.size()));
        assert(index.count_range(0,limit)==direct.size());
        const U a=gen()%800,b=gen()%800;
        U c=0;
        for (const auto x:direct) if (a<=x&&x<=b) ++c;
        assert(index.count_range(a,b)==c);
    }
    const U max=std::numeric_limits<U>::max();
    const SmoothNumberIndex powers({2},max);
    assert(powers.count_leq(max)==64 && powers.kth(63)==(U(1)<<63) && !powers.kth(64));
    const SmoothNumberIndex near_max({18446744073709551557ULL},max);
    assert(near_max.kth(1)==18446744073709551557ULL && near_max.count_leq(max)==2);
    try { (void)SmoothNumberIndex({2,3},100,2); assert(false); }
    catch (const std::length_error&) {}

    for (int z=0;z<1000;++z) {
        const auto n=1+gen()%16;
        const long double a=I(gen()%15)-7,b=a+1+gen()%9;
        std::vector<long double> coef(n),deriv(n-1);
        for (auto& p:coef) p=(I(gen()%41)-20)/20.L;
        const long double half=(b-a)/2,mid=(a+b)/2;
        for (std::size_t k=1;k<n;++k) deriv[k-1]=coef[k]*k/half;
        const auto f=[&](long double x){return horner(coef,(x-mid)/half);};
        const auto q=ChebyshevSeries::interpolate(a,b,n,f);
        const auto d=q.derivative();
        for (int j=0;j<=24;++j) {
            const auto x=a+(b-a)*j/24;
            assert(std::abs(q.evaluate(x)-f(x))<5e-11L);
            assert(std::abs(d.evaluate(x)-horner(deriv,(x-mid)/half))<5e-10L);
        }
    }
    const auto q=ChebyshevSeries::interpolate(-4,4,32,[](long double x){return std::exp(x);});
    for (int i=-100;i<=100;++i) {
        const auto x=i/25.L;
        assert(std::abs(q.evaluate(x)-std::exp(x))<1e-10L);
        assert(std::abs(q.derivative().evaluate(x)-std::exp(x))<1e-9L);
    }
    try { (void)q.evaluate(5); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)ChebyshevSeries::interpolate(1,1,1,[](long double){return 1;}); assert(false); }
    catch (const std::invalid_argument&) {}
}
