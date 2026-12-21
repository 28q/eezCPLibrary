---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/SignedLogNumber.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u5BFE\u6570\u30B9\u30B1\u30FC\u30EB\u306E\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/SignedLogNumber.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedLogNumber.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Stores sign\
    \ and log(abs(value)); zero has its own exact representation.\nclass SignedLogNumber\
    \ {\n    using R=long double;\n    int sign_=0;\n    R logarithm_=0;\n\n    static\
    \ SignedLogNumber pack(int sign,R logarithm) {\n        if (!std::isfinite(logarithm))\
    \ throw std::overflow_error(\"log magnitude out of range\");\n        SignedLogNumber\
    \ out;\n        out.sign_=sign;\n        out.logarithm_=logarithm;\n        return\
    \ out;\n    }\n\npublic:\n    SignedLogNumber()=default;\n    explicit SignedLogNumber(R\
    \ value) {\n        if (!std::isfinite(value)) throw std::invalid_argument(\"\
    nonfinite signed log input\");\n        if (value!=0) {\n            sign_=value<0?-1:1;\n\
    \            logarithm_=std::log(std::abs(value));\n        }\n    }\n\n    static\
    \ SignedLogNumber from_log(int sign,R log_abs) {\n        if (sign<-1||sign>1||std::isnan(log_abs)||log_abs==std::numeric_limits<R>::infinity())\n\
    \            throw std::invalid_argument(\"invalid signed log representation\"\
    );\n        if (!sign||log_abs==-std::numeric_limits<R>::infinity()) return {};\n\
    \        return pack(sign,log_abs);\n    }\n\n    int sign() const noexcept {\
    \ return sign_; }\n    R log_abs() const noexcept { return sign_?logarithm_:-std::numeric_limits<R>::infinity();\
    \ }\n\n    R value() const {\n        if (!sign_) return 0;\n        const R magnitude=std::exp(logarithm_);\n\
    \        return sign_<0?-magnitude:magnitude;\n    }\n\n    friend bool operator==(SignedLogNumber,SignedLogNumber)=default;\n\
    \    friend std::strong_ordering operator<=>(SignedLogNumber a,SignedLogNumber\
    \ b) noexcept {\n        if (a.sign_!=b.sign_) return a.sign_<=>b.sign_;\n   \
    \     if (a.logarithm_==b.logarithm_) return std::strong_ordering::equal;\n  \
    \      const bool smaller=(a.logarithm_<b.logarithm_)==(a.sign_>0);\n        return\
    \ smaller?std::strong_ordering::less:std::strong_ordering::greater;\n    }\n\n\
    \    SignedLogNumber operator-() const noexcept {\n        auto out=*this;\n \
    \       out.sign_=-out.sign_;\n        return out;\n    }\n\n    friend SignedLogNumber\
    \ operator+(SignedLogNumber a,SignedLogNumber b) {\n        if (!a.sign_) return\
    \ b;\n        if (!b.sign_) return a;\n        if (a.logarithm_<b.logarithm_)\
    \ std::swap(a,b);\n        const R delta=b.logarithm_-a.logarithm_;\n        if\
    \ (a.sign_==b.sign_)\n            return pack(a.sign_,a.logarithm_+std::log1p(std::exp(delta)));\n\
    \        if (delta==0) return {};\n        return pack(a.sign_,a.logarithm_+std::log(-std::expm1(delta)));\n\
    \    }\n    friend SignedLogNumber operator-(SignedLogNumber a,SignedLogNumber\
    \ b) { return a+(-b); }\n\n    friend SignedLogNumber operator*(SignedLogNumber\
    \ a,SignedLogNumber b) {\n        if (!a.sign_||!b.sign_) return {};\n       \
    \ return pack(a.sign_*b.sign_,a.logarithm_+b.logarithm_);\n    }\n    friend SignedLogNumber\
    \ operator/(SignedLogNumber a,SignedLogNumber b) {\n        if (!b.sign_) throw\
    \ std::domain_error(\"signed log division by zero\");\n        if (!a.sign_) return\
    \ {};\n        return pack(a.sign_*b.sign_,a.logarithm_-b.logarithm_);\n    }\n\
    \n    SignedLogNumber& operator+=(SignedLogNumber b) { return *this=*this+b; }\n\
    \    SignedLogNumber& operator-=(SignedLogNumber b) { return *this=*this-b; }\n\
    \    SignedLogNumber& operator*=(SignedLogNumber b) { return *this=*this*b; }\n\
    \    SignedLogNumber& operator/=(SignedLogNumber b) { return *this=*this/b; }\n\
    \n    SignedLogNumber power(std::int64_t exponent) const {\n        if (!exponent)\
    \ return pack(1,0);\n        if (!sign_) {\n            if (exponent<0) throw\
    \ std::domain_error(\"negative power of zero\");\n            return {};\n   \
    \     }\n        return pack(exponent%2?sign_:1,logarithm_*static_cast<R>(exponent));\n\
    \    }\n};\n\ninline std::vector<long double> normalize_log_weights(std::span<const\
    \ SignedLogNumber> weights) {\n    using R=long double;\n    R peak=-std::numeric_limits<R>::infinity();\n\
    \    for (const auto weight:weights) {\n        if (weight.sign()<0) throw std::invalid_argument(\"\
    negative log weight\");\n        if (weight.sign()) peak=std::max(peak,weight.log_abs());\n\
    \    }\n    if (!std::isfinite(peak)) throw std::domain_error(\"zero total log\
    \ weight\");\n    std::vector<R> result(weights.size());\n    R total=0,carry=0;\n\
    \    for (std::size_t i=0;i<weights.size();++i) {\n        if (weights[i].sign())\
    \ result[i]=std::exp(weights[i].log_abs()-peak);\n        const R term=result[i]-carry,next=total+term;\n\
    \        carry=(next-total)-term;\n        total=next;\n    }\n    for (auto&\
    \ x:result) x/=total;\n    return result;\n}\n\n} // namespace eez::daily\n#line\
    \ 2 \"tests/daily_signed_log_number.cpp\"\n#include <cassert>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing L=SignedLogNumber;\nusing R=long double;\n\
    using V=std::vector<L>;\n\nstatic bool within(R a,R b,R scale,R tol=4e-13L) {\n\
    \    return std::abs(a-b)<=tol*scale;\n}\n\nint main() {\n    std::mt19937 rng(92370);\n\
    \    for (int j=0;j<21000;++j) {\n        auto draw=[&] {\n            const R\
    \ coefficient=(int(rng()%200001)-100000)/10001.L;\n            return std::ldexp(coefficient,int(rng()%221)-110);\n\
    \        };\n        const R a=draw(),b=draw();\n        const L x(a),y(b);\n\
    \        const R scale=std::max(std::abs(a),std::abs(b));\n        assert(within((x+y).value(),a+b,scale));\n\
    \        assert(within((x-y).value(),a-b,scale));\n        assert(within((x*y).value(),a*b,std::abs(a*b)));\n\
    \        if (b) assert(within((x/y).value(),a/b,std::abs(a/b)));\n        assert((x<y)==(a<b)&&(x>y)==(a>b)&&(-x).sign()==-x.sign());\n\
    \        const std::int64_t e=int(rng()%9)-4;\n        if (a||e>=0) {\n      \
    \      const R v=std::pow(a,e);\n            assert(within(x.power(e).value(),v,std::abs(v)));\n\
    \        }\n    }\n    for (int j=0;j<3000;++j) {\n        V w(1+rng()%50);\n\
    \        std::vector<R> direct(w.size());\n        R total=0;\n        for (std::size_t\
    \ i=0;i<w.size();++i) {\n            direct[i]=(1+rng()%777)/17.L;\n         \
    \   w[i]=L(direct[i]);total+=direct[i];\n        }\n        const auto got=normalize_log_weights(w);\n\
    \        for (std::size_t i=0;i<w.size();++i) assert(within(got[i],direct[i]/total,1));\n\
    \    }\n    const auto tiny=L::from_log(-1,-20000),huge=L::from_log(1,20000);\n\
    \    assert(tiny.sign()==-1&&tiny.value()==0&&std::isinf(huge.value()));\n   \
    \ assert(tiny*huge==L(-1)&&huge/huge==L(1));\n    assert((huge+(-huge))==L{}&&(-tiny).sign()==1&&tiny<L{});\n\
    \    const auto almost=L::from_log(1,1e-18L)-L(1);\n    assert(almost.sign()==1&&within(almost.value(),std::expm1(1e-18L),1e-18L));\n\
    \    const auto max=std::numeric_limits<R>::max();\n    const auto big=L::from_log(1,max);\n\
    \    const auto normalized=normalize_log_weights(V{big,big,L{},L::from_log(1,-max)});\n\
    \    assert(normalized[0]==0.5L&&normalized[1]==0.5L&&normalized[2]==0&&normalized[3]==0);\n\
    \    assert(L{}.power(0)==L(1)&&L::from_log(1,-std::numeric_limits<R>::infinity())==L{});\n\
    \    try { (void)(L{1}/L{});assert(false); }\n    catch (const std::domain_error&)\
    \ {}\n    try { (void)(big*big);assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    try { (void)normalize_log_weights(V{L(-2),L(1)});assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)normalize_log_weights(V{L{},L{}});assert(false);\
    \ }\n    catch (const std::domain_error&) {}\n}\n"
  code: "#include \"../daily/math/SignedLogNumber.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nusing L=SignedLogNumber;\nusing R=long\
    \ double;\nusing V=std::vector<L>;\n\nstatic bool within(R a,R b,R scale,R tol=4e-13L)\
    \ {\n    return std::abs(a-b)<=tol*scale;\n}\n\nint main() {\n    std::mt19937\
    \ rng(92370);\n    for (int j=0;j<21000;++j) {\n        auto draw=[&] {\n    \
    \        const R coefficient=(int(rng()%200001)-100000)/10001.L;\n           \
    \ return std::ldexp(coefficient,int(rng()%221)-110);\n        };\n        const\
    \ R a=draw(),b=draw();\n        const L x(a),y(b);\n        const R scale=std::max(std::abs(a),std::abs(b));\n\
    \        assert(within((x+y).value(),a+b,scale));\n        assert(within((x-y).value(),a-b,scale));\n\
    \        assert(within((x*y).value(),a*b,std::abs(a*b)));\n        if (b) assert(within((x/y).value(),a/b,std::abs(a/b)));\n\
    \        assert((x<y)==(a<b)&&(x>y)==(a>b)&&(-x).sign()==-x.sign());\n       \
    \ const std::int64_t e=int(rng()%9)-4;\n        if (a||e>=0) {\n            const\
    \ R v=std::pow(a,e);\n            assert(within(x.power(e).value(),v,std::abs(v)));\n\
    \        }\n    }\n    for (int j=0;j<3000;++j) {\n        V w(1+rng()%50);\n\
    \        std::vector<R> direct(w.size());\n        R total=0;\n        for (std::size_t\
    \ i=0;i<w.size();++i) {\n            direct[i]=(1+rng()%777)/17.L;\n         \
    \   w[i]=L(direct[i]);total+=direct[i];\n        }\n        const auto got=normalize_log_weights(w);\n\
    \        for (std::size_t i=0;i<w.size();++i) assert(within(got[i],direct[i]/total,1));\n\
    \    }\n    const auto tiny=L::from_log(-1,-20000),huge=L::from_log(1,20000);\n\
    \    assert(tiny.sign()==-1&&tiny.value()==0&&std::isinf(huge.value()));\n   \
    \ assert(tiny*huge==L(-1)&&huge/huge==L(1));\n    assert((huge+(-huge))==L{}&&(-tiny).sign()==1&&tiny<L{});\n\
    \    const auto almost=L::from_log(1,1e-18L)-L(1);\n    assert(almost.sign()==1&&within(almost.value(),std::expm1(1e-18L),1e-18L));\n\
    \    const auto max=std::numeric_limits<R>::max();\n    const auto big=L::from_log(1,max);\n\
    \    const auto normalized=normalize_log_weights(V{big,big,L{},L::from_log(1,-max)});\n\
    \    assert(normalized[0]==0.5L&&normalized[1]==0.5L&&normalized[2]==0&&normalized[3]==0);\n\
    \    assert(L{}.power(0)==L(1)&&L::from_log(1,-std::numeric_limits<R>::infinity())==L{});\n\
    \    try { (void)(L{1}/L{});assert(false); }\n    catch (const std::domain_error&)\
    \ {}\n    try { (void)(big*big);assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    try { (void)normalize_log_weights(V{L(-2),L(1)});assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)normalize_log_weights(V{L{},L{}});assert(false);\
    \ }\n    catch (const std::domain_error&) {}\n}\n"
  dependsOn:
  - daily/math/SignedLogNumber.hpp
  isVerificationFile: false
  path: tests/daily_signed_log_number.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_signed_log_number.cpp
layout: document
redirect_from:
- /library/tests/daily_signed_log_number.cpp
- /library/tests/daily_signed_log_number.cpp.html
title: tests/daily_signed_log_number.cpp
---
