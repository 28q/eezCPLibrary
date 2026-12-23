// Standalone numeric checks for deterministic sparse interpolation, including
// 64-bit carries, both field characteristics and unordered transforms.
#include "fast/convolution/detail/SparseProthPolynomial.hpp"
#include <array>
#include <cstdint>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>

namespace {
using namespace eez::fast::sparse_proth_detail;
using U=std::uint64_t;
void check(bool truth){if(!truth)throw std::runtime_error("incorrect sparse interpolation arithmetic");}
U128 slow_product(U128 a,U128 b) {
    U128 result=0;
    while(b) {if(b&1)result=(result+a)%F::P;a=(a+a)%F::P;b>>=1;}
    return result;
}
void word_oracle(Word a,Word b) {
    const U128 x=a.v,y=b.v,p=Word::P;
    check((a+b).v==(x+y)%p);check((a-b).v==(x+p-y)%p);check((a*b).v==x*y%p);
}
#if defined(__AVX2__)
void vector_oracles(std::mt19937_64& rng) {
    namespace v=word_simd;
    std::array<Word,v::lanes> a{},b{},c{};
    const auto at=[&]{
        const auto x=v::load(a.data()),y=v::load(b.data());
        v::put(c.data(),v::mul(x,y));
        for(std::size_t j=0;j<c.size();++j)check(c[j].v==U128(a[j].v)*b[j].v%Word::P);
        v::put(c.data(),v::add(x,y));
        for(std::size_t j=0;j<c.size();++j)check(c[j].v==(U128(a[j].v)+b[j].v)%Word::P);
        v::put(c.data(),v::sub(x,y));
        for(std::size_t j=0;j<c.size();++j)check(c[j].v==(U128(a[j].v)+Word::P-b[j].v)%Word::P);
    };
    for(std::size_t i=0;i<4096;++i) {
        for(std::size_t j=0;j<a.size();++j){a[j]=Word(rng());b[j]=Word(rng());}
        at();
    }
    for(U x:{U(0),U(1),Word::eps,Word::eps+1,Word::P-2,Word::P-1})
        for(U y:{U(0),U(1),Word::eps,Word::eps+1,Word::P-2,Word::P-1}) {
            for(std::size_t j=0;j<a.size();++j){a[j]=Word(x+j);b[j]=Word(y-j);}
            at();
        }
}
#endif
template<class E> void transforms(std::mt19937_64& rng) {
    for(unsigned lg=0;lg<=15;++lg) {
        std::vector<E> a(std::size_t(1)<<lg);for(auto& x:a)x=E(rng());
        const auto original=a;ntt(a,false);
        if(lg && lg<=7) {
            for(std::size_t j=0;j<a.size();++j) {
                const E step=E::stage_root(lg).pow(j); E v(0),power(1);
                for(auto x:original){v+=power*x;power*=step;}check(a[j]==v);
            }
        }
        ntt(a,true);check(a==original);
        ntt_unordered(a,false);ntt_unordered(a,true);check(a==original);
    }
}
}
int main() {
    std::mt19937_64 rng(196640);
    constexpr U p=Word::P,eps=Word::eps;
    const std::array<U,10> edge{0,1,eps-1,eps,eps+1,eps+2,p-2,p-1,p,U(-1)};
    for(U x:edge) for(U y:edge) word_oracle(Word(x),Word(y));
    for(unsigned i=0;i<50000;++i) {
        word_oracle(Word(rng()),Word(rng()));
        const F a=F::raw((U128(rng()%25)<<64)+rng()), b=F::raw((U128(rng()%25)<<64)+rng());
        const F got=F::mul_pre(a,b.pre());check(got==a*b);
        if(i<4000)check(got.v==slow_product(a.v,b.v));
    }
#if defined(__AVX2__)
    vector_oracles(rng);
#endif
    transforms<F>(rng);transforms<Word>(rng);
    std::cout<<"Sparse interpolation field and transform oracles passed.\n";
}
