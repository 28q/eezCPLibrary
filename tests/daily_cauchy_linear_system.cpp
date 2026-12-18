#include "../daily/linear-algebra/CauchyLinearSystem.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <random>

using namespace eez::daily;

template<class F>
F direct_det(std::vector<std::vector<F>> a) {
    F d{1};
    for (std::size_t i=0;i<a.size();++i) {
        auto j=i;
        while (j<a.size()&&a[j][i]==F{}) ++j;
        if (j==a.size()) return F{};
        if (i!=j) { a[i].swap(a[j]);d=-d; }
        d*=a[i][i];
        for (std::size_t j2=i+1;j2<a.size();++j2) {
            const auto c=a[j2][i]/a[i][i];
            for (std::size_t k=i;k<a.size();++k) a[j2][k]-=c*a[i][k];
        }
    }
    return d;
}

template<std::uint32_t P>
void check(unsigned trials,unsigned max_size,std::mt19937& rng) {
    using F=ModInt<P>;
    std::vector<F> pool;
    for (unsigned i=0;i<std::min(P,1000U);++i) pool.emplace_back(i);
    for (unsigned z=0;z<trials;++z) {
        const unsigned n=rng()%(max_size+1);
        std::shuffle(pool.begin(),pool.end(),rng);
        const std::vector<F> x(pool.begin(),pool.begin()+n),y(pool.begin()+n,pool.begin()+2*n);
        const CauchyLinearSystem<F> plan(x,y);
        std::vector<std::vector<F>> a(n,std::vector<F>(n));
        for (unsigned i=0;i<n;++i)
            for (unsigned j=0;j<n;++j) a[i][j]=F{1}/(x[i]-y[j]);
        assert(plan.determinant()==direct_det(a));
        for (unsigned i=0;i<n;++i) for (unsigned j=0;j<n;++j) {
            F d{};
            for (unsigned k=0;k<n;++k) d+=a[i][k]*plan.inverse_entry(k,j);
            assert(d==F(i==j?1:0));
        }
        for (unsigned q=0;q<3;++q) {
            std::vector<F> v(n),b(n);
            for (auto& e:v) e=rng();
            for (unsigned i=0;i<n;++i)
                for (unsigned j=0;j<n;++j) b[i]+=a[i][j]*v[j];
            assert(plan.solve(b)==v);
        }
    }
}

int main() {
    std::mt19937 rng(529291);
    check<2>(150,1,rng);
    check<3>(150,1,rng);
    check<7>(250,3,rng);
    check<43>(450,12,rng);
    check<998244353>(750,15,rng);
    using F=ModInt<998244353>;
    using V=std::vector<F>;
    constexpr int n=725;
    V x(n),y(n),rhs(n),expected(n);
    for (int i=0;i<n;++i) { x[i]=2*i+1;y[i]=2*i+2; }
    // Take numerator P(t)=t^2+1, then b_i=P(x_i)/Q(x_i) and
    // z_j=P(y_j)/Q'(y_j). Directly evaluate each independent product.
    for (int i=0;i<n;++i) {
        F b{1},d{1};
        for (int j=0;j<n;++j) {
            b*=x[i]-y[j];
            if (j!=i) d*=y[i]-y[j];
        }
        rhs[i]=(x[i]*x[i]+F{1})/b;
        expected[i]=(y[i]*y[i]+F{1})/d;
    }
    const CauchyLinearSystem<F> plan(x,y);
    assert(plan.solve(rhs)==expected);
    try { (void)CauchyLinearSystem<F>({0,0},{1,2});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)CauchyLinearSystem<F>({0,2},{1,1});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)CauchyLinearSystem<F>({0,2},{1,2});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)CauchyLinearSystem<F>({0},{});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)plan.solve({});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)plan.inverse_entry(n,0);assert(false); }
    catch (const std::out_of_range&) {}
}
