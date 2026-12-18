#include "../daily/math/FornbergStencil.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using F=ModInt<998244353>;
using R=long double;

template<class T>
T horner(const std::vector<T>& c,T x) {
    T answer{};
    for (std::size_t i=c.size();i-->0;) answer=answer*x+c[i];
    return answer;
}

template<class T>
void differentiate(std::vector<T>& c) {
    for (std::size_t i=1;i<c.size();++i) c[i-1]=T(i)*c[i];
    c.pop_back();
}

int main() {
    std::mt19937 rng(585634);
    for (int z=0;z<2100;++z) {
        const std::size_t n=1+rng()%18,m=rng()%n;
        std::vector<F> nodes(n),coeff(n),samples(n);
        for (std::size_t i=0;i<n;++i) nodes[i]=F(3*i+10+rng()%3);
        std::shuffle(nodes.begin(),nodes.end(),rng);
        const auto x=z%3?F(rng()):nodes[rng()%n];
        for (auto& c:coeff) c=rng();
        for (std::size_t i=0;i<n;++i) samples[i]=horner(coeff,nodes[i]);
        const FornbergStencil<F> st(nodes,x,m);
        assert(st.size()==n&&st.max_order()==m);
        for (std::size_t k=0;k<=m;++k) {
            assert(st.apply(samples,k)==horner(coeff,x));
            differentiate(coeff);
        }
    }
    for (int z=0;z<1300;++z) {
        const std::size_t n=1+rng()%11,m=rng()%n;
        const R center=(int(rng()%21)-10)*1024.L;
        const R at=(int(rng()%49)-24)/16.L;
        std::vector<R> nodes(n),coeff(n),samples(n);
        for (std::size_t i=0;i<n;++i)
            nodes[i]=center+(static_cast<R>(i)-static_cast<R>(n-1)/2)/3+static_cast<R>(rng()%3)/48;
        std::shuffle(nodes.begin(),nodes.end(),rng);
        for (auto& v:coeff) v=(int(rng()%81)-40)/40.L;
        for (std::size_t i=0;i<n;++i) samples[i]=horner(coeff,nodes[i]-center);
        const FornbergStencil<R> st(nodes,center+at,m);
        for (std::size_t k=0;k<=m;++k) {
            const R estimate=st.apply(samples,k),want=horner(coeff,at);
            assert(std::abs(estimate-want)<3e-7L*std::max(1.L,std::abs(want)));
            differentiate(coeff);
        }
    }
    const std::vector<R> x{-1,0,1};
    const FornbergStencil<R> centered(x,0,2);
    assert(centered.weights(1)[0]==-0.5L&&centered.weights(1)[1]==0&&centered.weights(1)[2]==0.5L);
    assert(centered.weights(2)[0]==1&&centered.weights(2)[1]==-2&&centered.weights(2)[2]==1);
    for (const R scale:{1e-100L,1e100L}) {
        std::vector<R> points,samples,quadratic;
        for (int i=-7;i<=7;++i) {
            const R x0=i*scale;
            points.push_back(x0);
            samples.push_back(x0);
            quadratic.push_back(x0*x0);
        }
        const FornbergStencil<R> scaled(points,0,2);
        assert(std::abs(scaled.apply(samples,1)-1)<1e-10L);
        assert(std::abs(scaled.apply(quadratic,2)-2)<1e-10L);
    }
    try { (void)FornbergStencil<R>(std::vector<R>{0,0},0,1);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)FornbergStencil<R>(x,0,3);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)centered.weights(3);assert(false); }
    catch (const std::out_of_range&) {}
}
