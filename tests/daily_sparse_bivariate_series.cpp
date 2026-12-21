#include "../daily/fps/SparseBivariateSeries.hpp"
#include "../daily/fps/MultivariateSeries.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

using F=eez::daily::ntt998::mint;
using P=std::vector<F>;
using S=eez::daily::SparseBivariateSeries<F>;

P mul(const P& a,const P& b,std::size_t h,std::size_t w) {
    P r(h*w);
    for (std::size_t x=0;x<h;++x) for (std::size_t y=0;y<w;++y)
        for (std::size_t i=0;i+x<h;++i) for (std::size_t j=0;j+y<w;++j)
            r[(i+x)*w+j+y]+=a[x*w+y]*b[i*w+j];
    return r;
}
template<class Ex,class Fn> bool throws(Fn fn) { try {fn();} catch(const Ex&) {return true;} return false; }
int main() {
    using eez::daily::fps998::MultivariateSeries;
    std::mt19937_64 rng(73);
    int trials=0;
    for (std::size_t h=1;h<=6;++h) for (std::size_t w=1;w<=6;++w) for (int t=0;t<10;++t) {
        P a(h*w),one(h*w),num(h*w); one[0]=1;
        std::vector<S::Term> terms;
        for (std::size_t i=1;i<h*w;++i) if (rng()%3==0) {
            a[i]=int(rng()%13)-6;
            terms.push_back({i/w,i%w,a[i]-3}); terms.push_back({i/w,i%w,3});
        }
        std::shuffle(terms.begin(),terms.end(),rng);
        terms.push_back({0,0,2}); terms.push_back({0,0,-2});
        for (auto& v:num) v=F(rng()%17);
        S nil(h,w,terms);
        P power=one,e=one,l(h*w);
        F fact=1;
        for (std::size_t k=1;k<=h+w-2;++k) {
            power=mul(power,a,h,w);
            fact*=F(k);
            const auto ef=fact.inv(),lf=(k%2?F(1):F(-1))*F(k).inv();
            for (std::size_t j=0;j<h*w;++j) { e[j]+=power[j]*ef;l[j]+=power[j]*lf; }
        }
        assert(nil.exp()==e);
        terms.push_back({0,0,1});
        assert(S(h,w,terms).log()==l);
        terms.push_back({0,0,8}); a[0]=9;
        S f(h,w,terms);
        assert(mul(f.inverse(),a,h,w)==one); assert(mul(f.divide(num),a,h,w)==num);
        const auto k=int(rng()%8);
        power=one;
        for (int z=0;z<k;++z) power=mul(power,a,h,w);
        assert(f.unit_power(k)==power);assert(mul(f.unit_power(-k),power,h,w)==one);
        auto rt=f.unit_root(2,3); assert(rt && mul(*rt,*rt,h,w)==a && rt->at(0)==3);
        assert(!f.unit_root(2,4));
        // Dense and sparse agree on the branch even when the selected constant root is negative.
        MultivariateSeries box({h,w});
        auto dense=box.unit_root(a,2,-F(3)); auto neg=f.unit_root(2,-F(3));
        assert(dense && neg && *dense==*neg);
        auto automatic=box.unit_sqrt(a); assert(automatic && mul(*automatic,*automatic,h,w)==a);
        ++trials;
    }
    using G=eez::daily::ModInt<5>; using T=eez::daily::SparseBivariateSeries<G>;
    std::vector<T::Term> xy{{1,0,1},{0,1,1}};
    auto exp=T(5,5,xy).exp();
    std::vector<G> fact(5,1);
    for (int i=1;i<5;++i) fact[i]=fact[i-1]*G(i);
    for (int i=0;i<5;++i) for (int j=0;j<5;++j) assert(exp[i*5+j]==(fact[i]*fact[j]).inv());
    xy.push_back({0,0,1});
    assert(throws<std::domain_error>([&]{T(6,5,xy).log();}));
    assert(throws<std::domain_error>([&]{T(5,5,xy).unit_root(5,G(1));}));
    assert(throws<std::invalid_argument>([&]{T(5,5,xy).exp();}));
    assert(throws<std::invalid_argument>([&]{T(1,1,xy);}));
    using R=eez::daily::ModInt<12>; using B=eez::daily::SparseBivariateSeries<R>;
    const B q(1,4,std::vector<B::Term>{{0,0,5},{0,1,1}});
    assert(q.inverse()==std::vector<R>({5,11,5,11})); // No division by an index.
    assert(throws<std::domain_error>([]{B(1,1,std::vector<B::Term>{{0,0,6}}).inverse();}));
    S empty(0,7,{}); assert(empty.exp().empty() && empty.inverse().empty() && empty.unit_root(2,0)->empty());
    assert(throws<std::invalid_argument>([&]{empty.unit_root(0,1);}));
    assert(throws<std::invalid_argument>([&]{empty.divide(P(1));}));
    assert(throws<std::length_error>([]{S bad(std::numeric_limits<std::size_t>::max(),2,{});}));
    eez::daily::fps998::MultivariateSeries box({2,2});
    assert(throws<std::domain_error>([&]{box.unit_sqrt({0,1,0,0});}));
    assert(!box.unit_sqrt({3,0,0,0}));
    const S scalar(2,3,std::vector<S::Term>{{0,0,4}});
    assert(scalar.unit_power(std::numeric_limits<std::int64_t>::min())[0]==F(4).inv().pow(std::uint64_t(1)<<63));
    {
        constexpr int h=350,w=800;
        const auto g=S(h,w,std::vector<S::Term>{{0,0,1},{1,0,-1},{0,1,-1}}).inverse();
        for(int i=0;i<h;++i)for(int j=0;j<w;++j) {
            F expect=(i||j)?F(0):F(1);
            if(i)expect+=g[(i-1)*w+j];
            if(j)expect+=g[i*w+j-1];
            assert(g[i*w+j]==expect);
        }
    }
    std::cout<<trials<<" dense-oracle rectangles; small-characteristic and domain cases; 280000 sparse coefficients\n";
}
