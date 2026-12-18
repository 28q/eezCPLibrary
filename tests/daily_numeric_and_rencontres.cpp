#include "../daily/linear-algebra/LeastSquaresQR.hpp"
#include "../daily/math/AdaptiveSimpson.hpp"
#include "../daily/math/MonotoneCubicSpline.hpp"
#include "../daily/math/RencontresNumbers.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <numeric>
#include <random>
#include <vector>

using namespace eez::daily;

int main() {
    std::mt19937 rng(1783);
    for (int test=0; test<1000; ++test) {
        const auto m = 4 + rng()%15, n = 1 + rng()%4;
        std::vector<std::vector<long double>> a(m, std::vector<long double>(n));
        std::vector<long double> b(m);
        for (auto& row : a) for (auto& x : row) x = static_cast<int>(rng()%101)-50;
        for (auto& x : b) x = static_cast<int>(rng()%21)-10;
        const auto sol = least_squares_qr(a, b);
        assert(sol.rank == n);
        std::vector<long double> residual(m);
        for (std::size_t i=0; i<m; ++i)
            residual[i] = std::inner_product(a[i].begin(), a[i].end(), sol.x.begin(), -b[i]);
        const auto norm = std::sqrt(std::inner_product(residual.begin(), residual.end(), residual.begin(), 0.0L));
        assert(std::abs(norm-sol.residual_norm)<1e-10L);
        for (std::size_t j=0; j<n; ++j) {
            long double dot=0;
            for (std::size_t i=0; i<m; ++i) dot+=a[i][j]*residual[i];
            assert(std::abs(dot)<1e-9L);
        }
    }
    const auto dep = least_squares_qr({ {1,3,0}, {2,6,0}, {-1,-3,0} }, {4,8,-4});
    assert(dep.rank==1 && dep.residual_norm<1e-15L && std::abs(dep.x[1]-4.0L/3)<1e-14L);
    const auto wide = least_squares_qr({ {1,3,0}, {0,0,2} }, {4,8});
    assert(wide.rank==2 && wide.residual_norm==0 && std::abs(wide.x[2]-4.0L)<1e-14L);
    const auto zero = least_squares_qr({ {0,0}, {0,0} }, {3,4});
    assert(zero.rank==0 && zero.residual_norm==5 && zero.x==std::vector<long double>(2,0));
    assert(least_squares_qr({},{}).rank==0);
    const auto huge = std::numeric_limits<long double>::max()/2;
    assert(std::abs(least_squares_qr({ {huge} }, {huge}).x[0]-1)<1e-15L);

    for (int i=0; i<120; ++i) {
        const auto a = static_cast<int>(rng()%80)/10.0L-4, b = static_cast<int>(rng()%80)/10.0L-4;
        const auto exact = std::atan(b)-std::atan(a);
        const auto got = adaptive_simpson([](long double x){ return 1/(1+x*x); },a,b,1e-11L);
        assert(got.converged && std::abs(exact-got.value)<1e-11L && got.evaluations <= 100001);
        const auto cubic=adaptive_simpson([](long double x){ return 2*x*x*x-3*x; },a,b,1e-11L);
        assert(cubic.converged && std::abs((b*b*b*b-a*a*a*a)/2-1.5L*(b*b-a*a)-cubic.value)<1e-11L);
    }
    const auto no_budget = adaptive_simpson([](long double x){ return std::exp(x); },0,1,1e-20L,4);
    assert(!no_budget.converged && std::isinf(no_budget.estimated_error) && no_budget.evaluations==3);
    const auto no_depth = adaptive_simpson([](long double x){ return std::exp(x); },0,1,1e-20L,7,0);
    assert(!no_depth.converged && no_depth.evaluations==5);
    bool rejected=false;
    try {
        (void)adaptive_simpson([](long double x){ return 1/x; },-1,1,1e-7L);
    } catch(const std::domain_error&) { rejected=true; }
    assert(rejected);

    for (int i=0; i<1300; ++i) {
        const auto n = 2 + rng()%16;
        std::vector<long double> x(n), y(n);
        for (std::size_t j=1; j<n; ++j) {
            x[j] = x[j-1]+1+rng()%12;
            y[j] = y[j-1]+static_cast<int>(rng()%17)-8;
        }
        const MonotoneCubicSpline s(x,y);
        for (std::size_t j=1; j<n; ++j) {
            assert(s.value(x[j-1])==y[j-1] && s.value(x[j])==y[j]);
            auto prev=y[j-1];
            for (int k=1; k<=30; ++k) {
                const auto z=std::lerp(x[j-1],x[j],k/30.0L), cur=s.value(z);
                if (y[j]>=y[j-1]) assert(prev<=cur+1e-14L);
                if (y[j]<=y[j-1]) assert(prev>=cur-1e-14L);
                if (k<30) {
                    constexpr auto dx=1e-5L;
                    assert(std::abs((s.value(z+dx)-s.value(z-dx))/(2*dx)-s.derivative(z))<1e-7L);
                }
                prev=cur;
            }
        }
    }

    const auto d = derangement_numbers<long long>(14);
    for (std::size_t n=0; n<=9; ++n) {
        std::vector<std::size_t> p(n);
        std::vector<long long> want(n+1);
        std::iota(p.begin(),p.end(),0);
        do {
            std::size_t f=0;
            for (std::size_t i=0;i<n;++i) f+=p[i]==i;
            ++want[f];
        } while (std::next_permutation(p.begin(),p.end()));
        assert(d[n]==want[0] && rencontres_numbers<long long>(n)==want);
    }
}
