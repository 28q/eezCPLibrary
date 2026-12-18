#include "../daily/dp/ExactSubsetProduct.hpp"
#include "../daily/math/BracketedRoot.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using U=std::uint64_t;
using R=long double;

int main() {
    std::mt19937 gen(978727);
    for (int z=0;z<3600;++z) {
        const std::size_t n=gen()%15;
        std::vector<U> a(n);
        for (auto& v:a) v=z%4?gen()%14:gen()%4+1;
        U target=gen()%2000;
        if (z%3==0) {
            target=1;
            for (const auto v:a) if (gen()%3==0) target*=v;
        }
        if (z%9==0) target=z%2;
        U count=0;
        for (U mask=0;mask<(U{1}<<n);++mask) {
            U v=1;
            // Maximum oracle product is 13^14, which fits in uint64_t.
            for (std::size_t i=0;i<n;++i) if ((mask>>i)&1) v*=a[i];
            if (v==target) ++count;
        }
        const auto got=exact_subset_product(a,target);
        assert(got.count==count&&bool(got.indices)==(count!=0));
        if (got.indices) {
            U v=1;
            for (std::size_t j=0;j<got.indices->size();++j) {
                const auto k=(*got.indices)[j];
                assert(k<n && (!j||(*got.indices)[j-1]<k));
                v*=a[k];
            }
            assert(v==target);
        }
    }
    const U max=std::numeric_limits<U>::max();
    const std::vector<U> huge{max,max,1,0,3,max/3,6};
    assert(exact_subset_product(huge,max).count==6);
    assert(exact_subset_product(std::vector<U>(63,1),1).count==(U{1}<<63));
    assert(exact_subset_product(std::vector<U>(63,0),0).count==(U{1}<<63)-1);
    try { (void)exact_subset_product(std::vector<U>(64,1),1); assert(false); }
    catch (const std::length_error&) {}

    for (int z=0;z<2600;++z) {
        const R root=(int(gen()%20001)-10000)/10000.L;
        const R sign=z%2?1:-1;
        const auto f=[&](R x){
            const auto d=x-root;
            if (z%3==0) return sign*d*(0.007L+d*d);
            if (z%3==1) return sign*d*std::exp(x);
            return sign*d/(0.001L+d*d);
        };
        std::size_t calls=0;
        const R left=root-(1+gen()%700)/100.L,right=root+(1+gen()%700)/100.L;
        const auto got=bracketed_root([&](R x){assert(left<=x&&x<=right);++calls;return f(x);},
                                     left,right,1e-14L,1e-14L);
        assert(got&&got->converged&&got->left<=root&&root<=got->right&&got->evaluations==calls);
        assert(std::abs(got->best-root)<1e-12L&&f(got->best)==got->f_best);
    }
    const auto pi=std::acos(-1.L);
    const auto sinus=bracketed_root([](R x){return std::sin(x);},3,4,0,1e-16L);
    assert(sinus&&sinus->converged&&std::abs(sinus->best-pi)<1e-15L);
    const auto wide=std::numeric_limits<R>::max();
    const auto linear=bracketed_root([](R x){return x;},-wide,wide);
    assert(linear&&linear->best==0&&linear->evaluations==3);
    const auto exhausted=bracketed_root([](R x){return x*x-2;},0,2,0,0,1);
    assert(exhausted&&!exhausted->converged&&exhausted->left<=std::sqrt(2.L)&&exhausted->right>=std::sqrt(2.L));
    assert(!bracketed_root([](R x){return x*x+1;},-1,1));
    const auto endpoint=bracketed_root([](R x){return x-2;},2,2);
    assert(endpoint&&endpoint->best==2&&endpoint->evaluations==1);
    const R adjacent=std::nextafter(1.L,2.L);
    const auto precision=bracketed_root([&](R x){return x==1?-1.L:1.L;},1,adjacent,0,0);
    assert(precision&&precision->converged&&precision->evaluations==2);
    try { (void)bracketed_root([](R){return std::numeric_limits<R>::infinity();},0,1); assert(false); }
    catch (const std::domain_error&) {}
    try { (void)bracketed_root([](R x){return x;},1,0); assert(false); }
    catch (const std::invalid_argument&) {}
}
