#include "../daily/math/AdaptiveRK45.hpp"
#include "../daily/math/ExtendedHammingCode.hpp"
#include <cassert>
#include <cstdint>
#include <random>

using namespace eez::daily;
using U=std::uint64_t;
using R=long double;

static void parity_checks(U w,unsigned bits) {
    unsigned total=0;
    for (unsigned j=0;j<bits;++j) total^=(w>>j)&1;
    assert(total==0);
    for (unsigned k=1;k<bits;k*=2) {
        unsigned check=0;
        for (unsigned j=1;j<bits;++j) if ((j&k)!=0) check^=(w>>(j-1))&1;
        assert(check==0);
    }
}

static void codec_case(const ExtendedHammingCode& code,U v,bool exhaustive_pairs) {
    const auto n=code.word_bits();
    const auto word=code.encode(v);
    parity_checks(word,n);
    const auto clean=code.decode(word);
    using Status=ExtendedHammingCode::Status;
    assert(clean.status==Status::clean && clean.word==word && clean.data==v && !clean.corrected_bit);
    for (unsigned i=0;i<n;++i) {
        const auto bad=word^(U{1}<<i);
        const auto one=code.decode(bad);
        assert(one.status==Status::corrected&&one.corrected_bit==i&&one.data==v&&one.word==word);
        if (exhaustive_pairs || i<3)
            for (unsigned j=i+1;j<n;++j) {
                const auto two=code.decode(bad^(U{1}<<j));
                assert(two.status==Status::uncorrectable&&!two.data&&!two.word&&!two.corrected_bit);
            }
    }
}

int main() {
    std::mt19937_64 rng(750748);
    for (unsigned bits=1;bits<=8;++bits) {
        const ExtendedHammingCode code(bits);
        for (U v=0;v<(U{1}<<bits);++v) {
            codec_case(code,v,true);
            if (v) assert(std::popcount(code.encode(v))>=4);
        }
    }
    for (unsigned bits=9;bits<=57;++bits) {
        const ExtendedHammingCode code(bits);
        for (int q=0;q<44;++q) codec_case(code,rng()&((U{1}<<bits)-1),q==0);
    }
    const ExtendedHammingCode wide(57);
    assert(wide.word_bits()==64);
    codec_case(wide,(U{1}<<57)-1,true);
    try { (void)wide.encode(U{1}<<57); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)ExtendedHammingCode(1).decode(16); assert(false); }
    catch (const std::invalid_argument&) {}

    std::size_t seen_rejections=0;
    RK45Options options;
    options.abs_tol=3e-12L;
    options.rel_tol=2e-12L;
    options.initial_step=2.0L;
    for (int trial=0;trial<1500;++trial) {
        const R a=(int(rng()%301)-150)/50.L;
        const R b=(int(rng()%301)-150)/50.L;
        const R u=(int(rng()%200)-100)/100.L;
        const R v=(int(rng()%200)-100)/100.L;
        const R lambda=(int(rng()%120)-60)/100.L;
        const auto f=[&](R t,std::span<const R> y,std::span<R> d) {
            assert(std::min(a,b)<=t&&t<=std::max(a,b));
            d[0]=y[1];d[1]=-y[0];
            d[2]=lambda*y[2];d[3]=t*t*t;
        };
        const auto got=adaptive_rk45(f,a,b,{u,v,u,0},options);
        assert(got.status==RK45Status::reached_end&&got.time==b);
        assert(got.evaluations==7*(got.accepted+got.rejected));
        seen_rejections+=got.rejected;
        const R dt=b-a;
        assert(std::abs(got.state[0]-(u*std::cos(dt)+v*std::sin(dt)))<1e-9L);
        assert(std::abs(got.state[1]-(v*std::cos(dt)-u*std::sin(dt)))<1e-9L);
        assert(std::abs(got.state[2]-u*std::exp(lambda*dt))<1e-9L);
        assert(std::abs(got.state[3]-(b*b*b*b-a*a*a*a)/4)<1e-9L);
    }
    assert(seen_rejections>1000);
    for (int i=1;i<100;++i) {
        const R u=i/100.L,t=(i%2?-1:1)*2.5L;
        const auto got=adaptive_rk45([](R,std::span<const R> y,std::span<R> d){d[0]=y[0]*(1-y[0]);},0,t,{u},options);
        assert(got.status==RK45Status::reached_end&&std::abs(got.state[0]-1/(1+(1/u-1)*std::exp(-t)))<1e-10L);
    }
    auto partial=adaptive_rk45([](R,std::span<const R>,std::span<R> d){d[0]=1;},0,5,{3},
                               {0.5L,1e-10L,1e-10L,1});
    assert(partial.status==RK45Status::attempt_limit&&partial.time==0.5L&&std::abs(partial.state[0]-3.5L)<1e-13L);
    const auto underflow=adaptive_rk45([](R,std::span<const R>,std::span<R>){assert(false);},1,2,{0},
        {std::numeric_limits<R>::epsilon()/8,1e-9L,0,100});
    assert(underflow.status==RK45Status::step_underflow&&underflow.evaluations==0);
    const auto bad=adaptive_rk45([](R,std::span<const R>,std::span<R>){},0,1,{3});
    assert(bad.status==RK45Status::nonfinite&&bad.evaluations==1&&bad.time==0);
    const auto noop=adaptive_rk45([](R,std::span<const R>,std::span<R>){assert(false);},0,0,{3});
    assert(noop.status==RK45Status::reached_end&&noop.evaluations==0&&noop.state[0]==3);
}
