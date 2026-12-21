---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/AdaptiveRK45.hpp
    title: "\u5E38\u5FAE\u5206\u65B9\u7A0B\u5F0F\u306E\u9069\u5FDC\u523B\u307F\u6570\
      \u5024\u89E3"
  - icon: ':warning:'
    path: daily/math/ExtendedHammingCode.hpp
    title: "\u62E1\u5F35 Hamming \u7B26\u53F7"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/AdaptiveRK45.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/AdaptiveRK45.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RK45Options {\n    long\
    \ double initial_step=0.01L,abs_tol=1e-9L,rel_tol=1e-9L;\n    std::size_t max_attempts=100000;\n\
    };\n\nenum class RK45Status { reached_end, attempt_limit, step_underflow, nonfinite\
    \ };\n\nstruct RK45Solution {\n    long double time;\n    std::vector<long double>\
    \ state;\n    std::size_t accepted=0,rejected=0,evaluations=0;\n    RK45Status\
    \ status=RK45Status::reached_end;\n};\n\n// f(t, state, derivative) fills the\
    \ entire derivative span.\ntemplate<class Function>\nRK45Solution adaptive_rk45(Function&&\
    \ f,long double start,long double end,\n                           std::vector<long\
    \ double> state,RK45Options options={}) {\n    using R=long double;\n    using\
    \ V=std::vector<R>;\n    if (!std::isfinite(start)||!std::isfinite(end)||\n  \
    \      !std::isfinite(options.initial_step)||!(options.initial_step>0)||\n   \
    \     !std::isfinite(options.abs_tol)||!(options.abs_tol>0)||\n        !std::isfinite(options.rel_tol)||!(options.rel_tol>=0&&options.rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid RK45 options\");\n    const auto\
    \ finite=[](const V& v) {\n        return std::all_of(v.begin(),v.end(),[](R x){return\
    \ std::isfinite(x);});\n    };\n    if (!finite(state)) throw std::invalid_argument(\"\
    invalid RK45 state\");\n    RK45Solution out{start,std::move(state)};\n    if\
    \ (start==end) return out;\n\n    static constexpr std::array<R,7> c{0.L,1.L/5,3.L/10,4.L/5,8.L/9,1.L,1.L};\n\
    \    static constexpr R a[7][7]{\n        {},\n        {1.L/5},\n        {3.L/40,9.L/40},\n\
    \        {44.L/45,-56.L/15,32.L/9},\n        {19372.L/6561,-25360.L/2187,64448.L/6561,-212.L/729},\n\
    \        {9017.L/3168,-355.L/33,46732.L/5247,49.L/176,-5103.L/18656},\n      \
    \  {35.L/384,0.L,500.L/1113,125.L/192,-2187.L/6784,11.L/84}\n    };\n    static\
    \ constexpr std::array<R,7> b4{5179.L/57600,0.L,7571.L/16695,393.L/640,\n    \
    \                                    -92097.L/339200,187.L/2100,1.L/40};\n   \
    \ const auto n=out.state.size();\n    std::array<V,7> k;\n    for (auto& v:k)\
    \ v.resize(n);\n    V stage(n);\n    const R direction=start<end?1.L:-1.L;\n \
    \   R h=options.initial_step;\n    for (std::size_t attempt=0;attempt<options.max_attempts;++attempt)\
    \ {\n        const R t=out.time;\n        const R next=std::abs(end-t)<=h?end:\n\
    \            (direction>0?std::min(end,t+h):std::max(end,t-h));\n        const\
    \ R dt=next-t;\n        if (next==t||!std::isfinite(dt)) {\n            out.status=RK45Status::step_underflow;\n\
    \            return out;\n        }\n        for (std::size_t s=0;s<7;++s) {\n\
    \            for (std::size_t i=0;i<n;++i) {\n                R total=0;\n   \
    \             for (std::size_t j=0;j<s;++j) total+=a[s][j]*k[j][i];\n        \
    \        stage[i]=out.state[i]+dt*total;\n            }\n            if (!finite(stage))\
    \ { out.status=RK45Status::nonfinite; return out; }\n            std::fill(k[s].begin(),k[s].end(),std::numeric_limits<R>::quiet_NaN());\n\
    \            f(std::lerp(t,next,c[s]),std::span<const R>(stage),std::span<R>(k[s]));\n\
    \            ++out.evaluations;\n            if (!finite(k[s])) { out.status=RK45Status::nonfinite;\
    \ return out; }\n        }\n        // The last stage is the fifth-order estimate.\
    \ Form the embedded difference\n        // directly from coefficients rather than\
    \ subtracting two rounded states.\n        R error=0;\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            R diff=0;\n            for (std::size_t j=0;j<7;++j)\
    \ diff+=(a[6][j]-b4[j])*k[j][i];\n            const R scale=std::max(std::abs(out.state[i]),std::abs(stage[i]));\n\
    \            const R tol=options.abs_tol+options.rel_tol*scale;\n            const\
    \ R local=std::abs(dt*diff);\n            if (!std::isfinite(local)) { out.status=RK45Status::nonfinite;\
    \ return out; }\n            error=std::max(error,local/tol);\n        }\n   \
    \     if (error<=1) {\n            out.time=next;\n            out.state.swap(stage);\n\
    \            ++out.accepted;\n            if (next==end) return out;\n       \
    \ } else ++out.rejected;\n        const R factor=error==0?5.L:std::clamp(0.9L*std::pow(error,-0.2L),0.2L,5.L);\n\
    \        h=std::min(std::numeric_limits<R>::max(),std::abs(dt)*factor);\n    }\n\
    \    out.status=RK45Status::attempt_limit;\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/math/ExtendedHammingCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedHammingCode.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <optional>\n#line 7 \"daily/math/ExtendedHammingCode.hpp\"\
    \n\nnamespace eez::daily {\n\nclass ExtendedHammingCode {\n    using U=std::uint64_t;\n\
    \    unsigned data_bits_,body_bits_;\n\n    static unsigned syndrome(U word) noexcept\
    \ {\n        unsigned s=0;\n        for (;word;word&=word-1) s^=static_cast<unsigned>(std::countr_zero(word))+1;\n\
    \        return s;\n    }\n\npublic:\n    enum class Status { clean, corrected,\
    \ uncorrectable };\n    struct Decoded {\n        Status status;\n        std::optional<U>\
    \ data,word;\n        std::optional<unsigned> corrected_bit;\n    };\n\n    explicit\
    \ ExtendedHammingCode(unsigned data_bits):data_bits_(data_bits),body_bits_(0)\
    \ {\n        if (data_bits==0||data_bits>57) throw std::invalid_argument(\"Hamming\
    \ data width\");\n        unsigned checks=0;\n        while ((1U<<checks)<data_bits+checks+1)\
    \ ++checks;\n        body_bits_=data_bits+checks;\n    }\n\n    unsigned data_bits()\
    \ const noexcept { return data_bits_; }\n    unsigned word_bits() const noexcept\
    \ { return body_bits_+1; }\n\n    U encode(U data) const {\n        if (data>>data_bits_)\
    \ throw std::invalid_argument(\"Hamming data does not fit\");\n        U word=0;\n\
    \        for (unsigned p=1;p<=body_bits_;++p)\n            if (!std::has_single_bit(p))\
    \ {\n                word|=(data&1)<<(p-1);\n                data>>=1;\n     \
    \       }\n        const auto s=syndrome(word);\n        for (unsigned check=1;check<=body_bits_;check<<=1)\n\
    \            if (s&check) word|=U{1}<<(check-1);\n        if (std::popcount(word)%2)\
    \ word|=U{1}<<body_bits_;\n        return word;\n    }\n\n    Decoded decode(U\
    \ word) const {\n        if (word_bits()<64&&(word>>word_bits()))\n          \
    \  throw std::invalid_argument(\"Hamming word does not fit\");\n        const\
    \ auto s=syndrome(word&((U{1}<<body_bits_)-1));\n        const bool odd=std::popcount(word)%2;\n\
    \        if ((s&&!odd)||s>body_bits_)\n            return {Status::uncorrectable,std::nullopt,std::nullopt,std::nullopt};\n\
    \        std::optional<unsigned> corrected;\n        if (odd) {\n            corrected=s?s-1:body_bits_;\n\
    \            word^=U{1}<<*corrected;\n        }\n        U data=0;\n        unsigned\
    \ bit=0;\n        for (unsigned p=1;p<=body_bits_;++p)\n            if (!std::has_single_bit(p))\
    \ {\n                data|=((word>>(p-1))&1)<<bit;\n                ++bit;\n \
    \           }\n        return {odd?Status::corrected:Status::clean,data,word,corrected};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_rk45_hamming.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_rk45_hamming.cpp\"\n#include <random>\n\
    \nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing R=long double;\n\n\
    static void parity_checks(U w,unsigned bits) {\n    unsigned total=0;\n    for\
    \ (unsigned j=0;j<bits;++j) total^=(w>>j)&1;\n    assert(total==0);\n    for (unsigned\
    \ k=1;k<bits;k*=2) {\n        unsigned check=0;\n        for (unsigned j=1;j<bits;++j)\
    \ if ((j&k)!=0) check^=(w>>(j-1))&1;\n        assert(check==0);\n    }\n}\n\n\
    static void codec_case(const ExtendedHammingCode& code,U v,bool exhaustive_pairs)\
    \ {\n    const auto n=code.word_bits();\n    const auto word=code.encode(v);\n\
    \    parity_checks(word,n);\n    const auto clean=code.decode(word);\n    using\
    \ Status=ExtendedHammingCode::Status;\n    assert(clean.status==Status::clean\
    \ && clean.word==word && clean.data==v && !clean.corrected_bit);\n    for (unsigned\
    \ i=0;i<n;++i) {\n        const auto bad=word^(U{1}<<i);\n        const auto one=code.decode(bad);\n\
    \        assert(one.status==Status::corrected&&one.corrected_bit==i&&one.data==v&&one.word==word);\n\
    \        if (exhaustive_pairs || i<3)\n            for (unsigned j=i+1;j<n;++j)\
    \ {\n                const auto two=code.decode(bad^(U{1}<<j));\n            \
    \    assert(two.status==Status::uncorrectable&&!two.data&&!two.word&&!two.corrected_bit);\n\
    \            }\n    }\n}\n\nint main() {\n    std::mt19937_64 rng(750748);\n \
    \   for (unsigned bits=1;bits<=8;++bits) {\n        const ExtendedHammingCode\
    \ code(bits);\n        for (U v=0;v<(U{1}<<bits);++v) {\n            codec_case(code,v,true);\n\
    \            if (v) assert(std::popcount(code.encode(v))>=4);\n        }\n   \
    \ }\n    for (unsigned bits=9;bits<=57;++bits) {\n        const ExtendedHammingCode\
    \ code(bits);\n        for (int q=0;q<44;++q) codec_case(code,rng()&((U{1}<<bits)-1),q==0);\n\
    \    }\n    const ExtendedHammingCode wide(57);\n    assert(wide.word_bits()==64);\n\
    \    codec_case(wide,(U{1}<<57)-1,true);\n    try { (void)wide.encode(U{1}<<57);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)ExtendedHammingCode(1).decode(16);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    std::size_t\
    \ seen_rejections=0;\n    RK45Options options;\n    options.abs_tol=3e-12L;\n\
    \    options.rel_tol=2e-12L;\n    options.initial_step=2.0L;\n    for (int trial=0;trial<1500;++trial)\
    \ {\n        const R a=(int(rng()%301)-150)/50.L;\n        const R b=(int(rng()%301)-150)/50.L;\n\
    \        const R u=(int(rng()%200)-100)/100.L;\n        const R v=(int(rng()%200)-100)/100.L;\n\
    \        const R lambda=(int(rng()%120)-60)/100.L;\n        const auto f=[&](R\
    \ t,std::span<const R> y,std::span<R> d) {\n            assert(std::min(a,b)<=t&&t<=std::max(a,b));\n\
    \            d[0]=y[1];d[1]=-y[0];\n            d[2]=lambda*y[2];d[3]=t*t*t;\n\
    \        };\n        const auto got=adaptive_rk45(f,a,b,{u,v,u,0},options);\n\
    \        assert(got.status==RK45Status::reached_end&&got.time==b);\n        assert(got.evaluations==7*(got.accepted+got.rejected));\n\
    \        seen_rejections+=got.rejected;\n        const R dt=b-a;\n        assert(std::abs(got.state[0]-(u*std::cos(dt)+v*std::sin(dt)))<1e-9L);\n\
    \        assert(std::abs(got.state[1]-(v*std::cos(dt)-u*std::sin(dt)))<1e-9L);\n\
    \        assert(std::abs(got.state[2]-u*std::exp(lambda*dt))<1e-9L);\n       \
    \ assert(std::abs(got.state[3]-(b*b*b*b-a*a*a*a)/4)<1e-9L);\n    }\n    assert(seen_rejections>1000);\n\
    \    for (int i=1;i<100;++i) {\n        const R u=i/100.L,t=(i%2?-1:1)*2.5L;\n\
    \        const auto got=adaptive_rk45([](R,std::span<const R> y,std::span<R> d){d[0]=y[0]*(1-y[0]);},0,t,{u},options);\n\
    \        assert(got.status==RK45Status::reached_end&&std::abs(got.state[0]-1/(1+(1/u-1)*std::exp(-t)))<1e-10L);\n\
    \    }\n    auto partial=adaptive_rk45([](R,std::span<const R>,std::span<R> d){d[0]=1;},0,5,{3},\n\
    \                               {0.5L,1e-10L,1e-10L,1});\n    assert(partial.status==RK45Status::attempt_limit&&partial.time==0.5L&&std::abs(partial.state[0]-3.5L)<1e-13L);\n\
    \    const auto underflow=adaptive_rk45([](R,std::span<const R>,std::span<R>){assert(false);},1,2,{0},\n\
    \        {std::numeric_limits<R>::epsilon()/8,1e-9L,0,100});\n    assert(underflow.status==RK45Status::step_underflow&&underflow.evaluations==0);\n\
    \    const auto bad=adaptive_rk45([](R,std::span<const R>,std::span<R>){},0,1,{3});\n\
    \    assert(bad.status==RK45Status::nonfinite&&bad.evaluations==1&&bad.time==0);\n\
    \    const auto noop=adaptive_rk45([](R,std::span<const R>,std::span<R>){assert(false);},0,0,{3});\n\
    \    assert(noop.status==RK45Status::reached_end&&noop.evaluations==0&&noop.state[0]==3);\n\
    }\n"
  code: "#include \"../daily/math/AdaptiveRK45.hpp\"\n#include \"../daily/math/ExtendedHammingCode.hpp\"\
    \n#include <cassert>\n#include <cstdint>\n#include <random>\n\nusing namespace\
    \ eez::daily;\nusing U=std::uint64_t;\nusing R=long double;\n\nstatic void parity_checks(U\
    \ w,unsigned bits) {\n    unsigned total=0;\n    for (unsigned j=0;j<bits;++j)\
    \ total^=(w>>j)&1;\n    assert(total==0);\n    for (unsigned k=1;k<bits;k*=2)\
    \ {\n        unsigned check=0;\n        for (unsigned j=1;j<bits;++j) if ((j&k)!=0)\
    \ check^=(w>>(j-1))&1;\n        assert(check==0);\n    }\n}\n\nstatic void codec_case(const\
    \ ExtendedHammingCode& code,U v,bool exhaustive_pairs) {\n    const auto n=code.word_bits();\n\
    \    const auto word=code.encode(v);\n    parity_checks(word,n);\n    const auto\
    \ clean=code.decode(word);\n    using Status=ExtendedHammingCode::Status;\n  \
    \  assert(clean.status==Status::clean && clean.word==word && clean.data==v &&\
    \ !clean.corrected_bit);\n    for (unsigned i=0;i<n;++i) {\n        const auto\
    \ bad=word^(U{1}<<i);\n        const auto one=code.decode(bad);\n        assert(one.status==Status::corrected&&one.corrected_bit==i&&one.data==v&&one.word==word);\n\
    \        if (exhaustive_pairs || i<3)\n            for (unsigned j=i+1;j<n;++j)\
    \ {\n                const auto two=code.decode(bad^(U{1}<<j));\n            \
    \    assert(two.status==Status::uncorrectable&&!two.data&&!two.word&&!two.corrected_bit);\n\
    \            }\n    }\n}\n\nint main() {\n    std::mt19937_64 rng(750748);\n \
    \   for (unsigned bits=1;bits<=8;++bits) {\n        const ExtendedHammingCode\
    \ code(bits);\n        for (U v=0;v<(U{1}<<bits);++v) {\n            codec_case(code,v,true);\n\
    \            if (v) assert(std::popcount(code.encode(v))>=4);\n        }\n   \
    \ }\n    for (unsigned bits=9;bits<=57;++bits) {\n        const ExtendedHammingCode\
    \ code(bits);\n        for (int q=0;q<44;++q) codec_case(code,rng()&((U{1}<<bits)-1),q==0);\n\
    \    }\n    const ExtendedHammingCode wide(57);\n    assert(wide.word_bits()==64);\n\
    \    codec_case(wide,(U{1}<<57)-1,true);\n    try { (void)wide.encode(U{1}<<57);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)ExtendedHammingCode(1).decode(16);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    std::size_t\
    \ seen_rejections=0;\n    RK45Options options;\n    options.abs_tol=3e-12L;\n\
    \    options.rel_tol=2e-12L;\n    options.initial_step=2.0L;\n    for (int trial=0;trial<1500;++trial)\
    \ {\n        const R a=(int(rng()%301)-150)/50.L;\n        const R b=(int(rng()%301)-150)/50.L;\n\
    \        const R u=(int(rng()%200)-100)/100.L;\n        const R v=(int(rng()%200)-100)/100.L;\n\
    \        const R lambda=(int(rng()%120)-60)/100.L;\n        const auto f=[&](R\
    \ t,std::span<const R> y,std::span<R> d) {\n            assert(std::min(a,b)<=t&&t<=std::max(a,b));\n\
    \            d[0]=y[1];d[1]=-y[0];\n            d[2]=lambda*y[2];d[3]=t*t*t;\n\
    \        };\n        const auto got=adaptive_rk45(f,a,b,{u,v,u,0},options);\n\
    \        assert(got.status==RK45Status::reached_end&&got.time==b);\n        assert(got.evaluations==7*(got.accepted+got.rejected));\n\
    \        seen_rejections+=got.rejected;\n        const R dt=b-a;\n        assert(std::abs(got.state[0]-(u*std::cos(dt)+v*std::sin(dt)))<1e-9L);\n\
    \        assert(std::abs(got.state[1]-(v*std::cos(dt)-u*std::sin(dt)))<1e-9L);\n\
    \        assert(std::abs(got.state[2]-u*std::exp(lambda*dt))<1e-9L);\n       \
    \ assert(std::abs(got.state[3]-(b*b*b*b-a*a*a*a)/4)<1e-9L);\n    }\n    assert(seen_rejections>1000);\n\
    \    for (int i=1;i<100;++i) {\n        const R u=i/100.L,t=(i%2?-1:1)*2.5L;\n\
    \        const auto got=adaptive_rk45([](R,std::span<const R> y,std::span<R> d){d[0]=y[0]*(1-y[0]);},0,t,{u},options);\n\
    \        assert(got.status==RK45Status::reached_end&&std::abs(got.state[0]-1/(1+(1/u-1)*std::exp(-t)))<1e-10L);\n\
    \    }\n    auto partial=adaptive_rk45([](R,std::span<const R>,std::span<R> d){d[0]=1;},0,5,{3},\n\
    \                               {0.5L,1e-10L,1e-10L,1});\n    assert(partial.status==RK45Status::attempt_limit&&partial.time==0.5L&&std::abs(partial.state[0]-3.5L)<1e-13L);\n\
    \    const auto underflow=adaptive_rk45([](R,std::span<const R>,std::span<R>){assert(false);},1,2,{0},\n\
    \        {std::numeric_limits<R>::epsilon()/8,1e-9L,0,100});\n    assert(underflow.status==RK45Status::step_underflow&&underflow.evaluations==0);\n\
    \    const auto bad=adaptive_rk45([](R,std::span<const R>,std::span<R>){},0,1,{3});\n\
    \    assert(bad.status==RK45Status::nonfinite&&bad.evaluations==1&&bad.time==0);\n\
    \    const auto noop=adaptive_rk45([](R,std::span<const R>,std::span<R>){assert(false);},0,0,{3});\n\
    \    assert(noop.status==RK45Status::reached_end&&noop.evaluations==0&&noop.state[0]==3);\n\
    }\n"
  dependsOn:
  - daily/math/AdaptiveRK45.hpp
  - daily/math/ExtendedHammingCode.hpp
  isVerificationFile: false
  path: tests/daily_rk45_hamming.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rk45_hamming.cpp
layout: document
redirect_from:
- /library/tests/daily_rk45_hamming.cpp
- /library/tests/daily_rk45_hamming.cpp.html
title: tests/daily_rk45_hamming.cpp
---
