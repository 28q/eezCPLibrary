---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/WalshHadamard.hpp
    title: "Walsh\u2013Hadamard \u5909\u63DB\u30FBXOR \u7573\u307F\u8FBC\u307F"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/dp/LinearRecurrence.hpp
    title: "\u7DDA\u5F62\u6F38\u5316\u5F0F\u306E\u7B2C n \u9805\uFF08\u534A\u74B0\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/fps998.hpp
    title: "FPS \u9006\u5143\u3068\u7DDA\u5F62\u6F38\u5316\u5F0F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/math/BatchInverse.hpp
    title: "\u9006\u5143\u306E\u4E00\u62EC\u8A08\u7B97"
  - icon: ':warning:'
    path: daily/math/LagrangeInterpolation.hpp
    title: "\u30E9\u30B0\u30E9\u30F3\u30B8\u30E5\u88DC\u9593\u30FB\u9023\u7D9A\u70B9\
      \u4E0A\u306E\u591A\u9805\u5F0F\u8A55\u4FA1"
  - icon: ':heavy_check_mark:'
    path: daily/math/SegmentedPrimeSieve.hpp
    title: "\u533A\u9593\u7BE9\u30FB\u5927\u304D\u3044\u533A\u9593\u306E\u7D20\u6570\
      \u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/fps/fps998.hpp: line 2: #pragma once found in a non-first line\n"
  code: "#include \"../daily/math/BatchInverse.hpp\"\n#include \"../daily/math/LagrangeInterpolation.hpp\"\
    \n#include \"../daily/math/SegmentedPrimeSieve.hpp\"\n#include \"../daily/dp/LinearRecurrence.hpp\"\
    \n#include \"../daily/convolution/WalshHadamard.hpp\"\n#include \"../daily/fps/fps998.hpp\"\
    \n\n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing U = std::uint64_t;\n\n\
    struct F {\n    static constexpr int P = 101;\n    int v = 0;\n    F() = default;\n\
    \    F(long long x) : v((x % P + P) % P) {}\n    friend bool operator==(F, F)\
    \ = default;\n    friend F operator+(F a, F b) { return a.v + b.v; }\n    friend\
    \ F operator-(F a, F b) { return a.v - b.v; }\n    friend F operator*(F a, F b)\
    \ { return a.v * b.v; }\n    friend F operator/(F a, F b) {\n        for(int c=0;c<P;++c)\
    \ if (F(c)*b==1) return a*F(c);\n        throw std::domain_error(\"inversion of\
    \ zero\");\n    }\n};\n\nstatic bool trial(U a) {\n    if (a < 2) return false;\n\
    \    for (U d = 2; d <= a / d; ++d) if (a % d == 0) return false;\n    return\
    \ true;\n}\n\nstatic void sieve() {\n    const SegmentedPrimeSieve p(100000);\n\
    \    assert(p.flags(1,0).empty());\n    assert((p.flags(0,2) == std::vector<bool>{false,false,true}));\n\
    \    assert((p.primes(0,7) == std::vector<U>{2,3,5,7}));\n    assert(p.primes(11,11)==std::vector<U>{11});\n\
    \    assert(p.primes(121,121).empty());\n    assert(SegmentedPrimeSieve(1).primes(0,3)==(std::vector<U>{2,3}));\n\
    \    bool failed=false;\n    try { (void)SegmentedPrimeSieve(1).flags(4,4); }\
    \ catch(const std::out_of_range&) { failed=true; }\n    assert(failed);\n    std::mt19937_64\
    \ rng(1409);\n    for (int t=0;t<400;++t) {\n        const U a=rng()%(t%5==0 ?\
    \ 9999999800ULL : t%5==1 ? 100ULL : 9999900ULL);\n        const U m=rng()%90;\n\
    \        const auto f=p.flags(a,a+m);\n        assert(f.size()==m+1);\n      \
    \  for(U i=0;i<=m;++i) assert(f[i]==trial(a+i));\n    }\n    auto window=p.primes(9'999'999'800ULL,10'000'000'000ULL);\n\
    \    for(U i=9'999'999'800ULL;i<=10'000'000'000ULL;++i)\n        assert(std::binary_search(window.begin(),window.end(),i)==trial(i));\n\
    }\n\nstatic void interpolation() {\n    auto eval=[](const std::vector<F>& c,F\
    \ x) {\n        F ans;\n        for(auto i=c.size();i>0;--i) ans=ans*x+c[i-1];\n\
    \        return ans;\n    };\n    std::mt19937 rng(234);\n    for(int z=0;z<300;++z)\
    \ {\n        const int n=z%101;\n        std::vector<F> c(n),x,y,s(n);\n     \
    \   std::array<int,101> order;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::shuffle(order.begin(),order.end(),rng);\n        for(auto& a:c)\
    \ a=int(rng()%101);\n        for(int i=0;i<n;++i) {\n            x.emplace_back(order[i]);\n\
    \            y.push_back(eval(c,x.back()));\n            s[i]=eval(c,i);\n   \
    \     }\n        const auto inv=batch_inverse(s);\n        for(int i=0;i<n;++i)\
    \ assert(inv[i] == (s[i]==0 ? F{} : F(1)/s[i]));\n        const LagrangeInterpolation\
    \ a(x,y);\n        for(int i=-20;i<110;++i) if (z%4==0 || i%5==0) {\n        \
    \    F want = eval(c,i);\n            assert(a.eval(i)==want && lagrange_consecutive(s,i)==want);\n\
    \        }\n    }\n    std::vector<F> across_characteristic(101, F(7));\n    assert(lagrange_consecutive(across_characteristic,102)==7);\n\
    \    bool failed=false;\n    across_characteristic.push_back(1);\n    try { (void)lagrange_consecutive(across_characteristic,102);\
    \ } catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    \    failed=false;\n    try { (void)LagrangeInterpolation(std::vector<F>{1,102},std::vector<F>{2,3});\
    \ }\n    catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    }\n\nstatic void recurrence() {\n    std::mt19937 rng(1337);\n    using M=fps998::mint;\n\
    \    for (int t=0;t<250;++t) {\n        const auto d=1+rng()%21;\n        const\
    \ auto n=rng()%400;\n        std::vector<M> a(d),c(d);\n        for(auto& x:a)\
    \ x=rng();\n        for(auto& x:c) x=rng();\n        auto ref=a;\n        while(ref.size()<=n)\
    \ {\n            M sum;\n            for(std::size_t j=0;j<d;++j) sum+=ref[ref.size()-d+j]*c[j];\n\
    \            ref.push_back(sum);\n        }\n        assert(linear_recurrence_nth(a,c,n)==ref[n]);\n\
    \        if(t<30) {\n            auto rev=c;\n            std::reverse(rev.begin(),rev.end());\n\
    \            const U k=(U(rng())<<32)|rng();\n            assert(linear_recurrence_nth(a,c,k)==fps998::linear_recurrence(a,rev,k));\n\
    \        }\n    }\n    constexpr int inf=1'000'000;\n    auto add=[](int a,int\
    \ b){ return std::min(a,b); };\n    auto mul=[=](int a,int b){ return std::min(inf,a+b);\
    \ };\n    assert(linear_recurrence_nth(std::vector{0,10},std::vector{1,5},10,inf,0,add,mul)==5);\n\
    \    assert(linear_recurrence_nth(std::vector<U>{7},std::vector<U>{1},std::numeric_limits<U>::max())==7);\n\
    \    struct Opaque {\n        unsigned v;\n        explicit Opaque(unsigned value)\
    \ : v(value) {}\n    };\n    const auto plus = [](Opaque a, Opaque b) { return\
    \ Opaque(a.v + b.v); };\n    const auto times = [](Opaque a, Opaque b) { return\
    \ Opaque(a.v * b.v); };\n    assert(linear_recurrence_nth(std::vector{Opaque(0),Opaque(1)},\n\
    \        std::vector{Opaque(1),Opaque(1)},10,Opaque(0),Opaque(1),plus,times).v==55);\n\
    \n}\n\nstatic void transforms() {\n    std::mt19937 rng(217);\n    for(int t=0;t<60;++t)\
    \ {\n        const std::size_t n=std::size_t{1}<<(rng()%8);\n        std::vector<long\
    \ long> a(n),b(n),want(n);\n        for(auto& x:a) x=int(rng()%100)-50;\n    \
    \    for(auto& x:b) x=int(rng()%100)-50;\n        for(std::size_t i=0;i<n;++i)\
    \ for(std::size_t j=0;j<n;++j) want[i^j]+=a[i]*b[j];\n        assert(xor_convolution(a,b)==want);\n\
    \        auto f=a;\n        walsh_hadamard(f);\n        for(std::size_t s=0;s<n;++s)\
    \ {\n            long long k=0;\n            for(std::size_t i=0;i<n;++i) k+=std::popcount(i&s)%2\
    \ ? -a[i] : a[i];\n            assert(f[s]==k);\n        }\n        inverse_walsh_hadamard(f);\n\
    \        assert(f==a);\n    }\n    assert(xor_convolution(std::vector<int>{},std::vector<int>{}).empty());\n\
    \    bool failed=false;\n    try { std::vector<int> a(3); walsh_hadamard(a); }\
    \ catch(const std::invalid_argument&) { failed=true; }\n    assert(failed);\n\
    }\n\nint main() {\n    sieve();\n    interpolation();\n    recurrence();\n   \
    \ transforms();\n}\n"
  dependsOn:
  - daily/math/BatchInverse.hpp
  - daily/math/LagrangeInterpolation.hpp
  - daily/math/SegmentedPrimeSieve.hpp
  - daily/dp/LinearRecurrence.hpp
  - daily/convolution/WalshHadamard.hpp
  - daily/fps/fps998.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/daily_math_complements.cpp
  requiredBy: []
  timestamp: '2026-12-19 00:36:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_math_complements.cpp
layout: document
redirect_from:
- /library/tests/daily_math_complements.cpp
- /library/tests/daily_math_complements.cpp.html
title: tests/daily_math_complements.cpp
---
