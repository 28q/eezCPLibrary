---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/LehmerPrimeCounter.hpp
    title: "Lehmer \u6CD5\u306B\u3088\u308B\u7D20\u6570\u306E\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/LehmerPrimeCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LehmerPrimeCounter.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <unordered_map>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass LehmerPrimeCounter {\n    using U=std::uint64_t;\n\
    \    using P=std::uint32_t;\n    static constexpr std::size_t phi_width=32768,\
    \ phi_rows=64;\n    static constexpr std::array<U,7> period{1,2,6,30,210,2310,30030};\n\
    \    U max_;\n    std::size_t cache_limit_;\n    std::vector<P> primes_,prefix_,small_phi_;\n\
    \    std::unordered_map<U,U> memo_;\n\n    static U isqrt(U x) {\n        U z=static_cast<U>(std::sqrt(static_cast<long\
    \ double>(x)));\n        while (z&&z>x/z) --z;\n        while (z+1<=x/(z+1)) ++z;\n\
    \        return z;\n    }\n    static U icbrt(U x) {\n        U z=static_cast<U>(std::cbrt(static_cast<long\
    \ double>(x)));\n        while (z&&z>x/z/z) --z;\n        while (z+1<=x/(z+1)/(z+1))\
    \ ++z;\n        return z;\n    }\n\n    U table_phi(U x,std::size_t a) const {\
    \ return small_phi_[a*phi_width+x]; }\n\n    U phi(U x,std::size_t a) const {\n\
    \        if (!a||!x) return x;\n        if (x<phi_width&&a<phi_rows) return table_phi(x,a);\n\
    \        if (a<period.size()) {\n            const auto p=period[a];\n       \
    \     return (x/p)*table_phi(p,a)+table_phi(x%p,a);\n        }\n        if (x<prefix_.size())\
    \ {\n            const U pi=prefix_[x];\n            if (a>=pi) return 1;\n  \
    \          const U p=primes_[a-1];\n            if (p>x/p) return pi-a+1;\n  \
    \      }\n        return phi(x,a-1)-phi(x/primes_[a-1],a-1);\n    }\n\n    U count_impl(U\
    \ x) {\n        if (x<prefix_.size()) return prefix_[x];\n        if (const auto\
    \ it=memo_.find(x);it!=memo_.end()) return it->second;\n        const auto a=count_impl(isqrt(isqrt(x))),b=count_impl(isqrt(x)),c=count_impl(icbrt(x));\n\
    \        const auto v=b-a+1,w=b+a-2;\n        const U triangular=v%2?v*(w/2):(v/2)*w;\n\
    \        U ans=phi(x,a)+triangular;\n        for (U i=a;i<b;++i) {\n         \
    \   const U q=x/primes_[i];\n            ans-=count_impl(q);\n            if (i<c)\
    \ {\n                const U stop=count_impl(isqrt(q));\n                for (U\
    \ j=i;j<stop;++j) ans-=count_impl(q/primes_[j])-j;\n            }\n        }\n\
    \        if (memo_.size()<cache_limit_) memo_.emplace(x,ans);\n        return\
    \ ans;\n    }\n\npublic:\n    // All queries use a common upper bound; max_sieve\
    \ caps initialization memory.\n    explicit LehmerPrimeCounter(U max_value,std::size_t\
    \ max_sieve=4000000,\n                                std::size_t max_cache=65536):max_(max_value),cache_limit_(max_cache)\
    \ {\n        const U limit=std::min(max_,std::max<U>(512,isqrt(max_)));\n    \
    \    if (limit>max_sieve || limit>=prefix_.max_size())\n            throw std::length_error(\"\
    prime count sieve budget\");\n        prefix_.resize(static_cast<std::size_t>(limit)+1);\n\
    \        std::vector<bool> composite(prefix_.size());\n        for (U p=2;p<=limit;++p)\
    \ {\n            if (!composite[p]) {\n                primes_.push_back(static_cast<P>(p));\n\
    \                if (p<=limit/p)\n                    for (U x=p*p;x<=limit;x+=p)\
    \ composite[x]=true;\n            }\n            prefix_[p]=static_cast<P>(primes_.size());\n\
    \        }\n        if (max_==limit) return;\n        small_phi_.resize(phi_width*phi_rows);\n\
    \        for (std::size_t x=0;x<phi_width;++x) small_phi_[x]=static_cast<P>(x);\n\
    \        for (std::size_t a=1;a<phi_rows;++a)\n            for (std::size_t x=0;x<phi_width;++x)\n\
    \                small_phi_[a*phi_width+x]=static_cast<P>(table_phi(x,a-1)-table_phi(x/primes_[a-1],a-1));\n\
    \    }\n\n    U count(U x) {\n        if (x>max_) throw std::out_of_range(\"prime\
    \ count outside universe\");\n        return count_impl(x);\n    }\n\n    U count_range(U\
    \ first,U last) {\n        if (last<first) return 0;\n        return count(last)-(first?count(first-1):0);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_lehmer_prime_counter.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ U=std::uint64_t;\n\nint main() {\n    constexpr unsigned limit=5000000;\n  \
    \  // Sieve with smallest prime factor, independent of the tested wheel/recursion\
    \ and prime sieve.\n    std::vector<unsigned> sp(limit+1),primes,pi(limit+1);\n\
    \    for (unsigned n=2;n<=limit;++n) {\n        if (!sp[n]) { sp[n]=n;primes.push_back(n);\
    \ }\n        for (const auto p:primes) {\n            if (p>sp[n]||p>limit/n)\
    \ break;\n            sp[n*p]=p;\n        }\n        pi[n]=static_cast<unsigned>(primes.size());\n\
    \    }\n    LehmerPrimeCounter a(1000000000ULL),uncached(1000000000ULL,4000000,0),\n\
    \                       tiny(63,63,2),empty(0,0);\n    for (U n=0;n<=63;++n) assert(tiny.count(n)==pi[n]);\n\
    \    assert(empty.count(0)==0&&empty.count_range(0,0)==0);\n    assert(tiny.count_range(12,12)==0&&tiny.count_range(13,13)==1);\n\
    \    const auto cache_guard=a.count(999999937);\n    std::mt19937 rng(888730);\n\
    \    for (int z=0;z<2600;++z) {\n        const U x=rng()%(limit+1),y=rng()%(limit+1);\n\
    \        assert(a.count(x)==pi[x]);\n        assert(a.count_range(x,y)==(x<=y?pi[y]-(x?pi[x-1]:0):0));\n\
    \        if (z%13==0) assert(uncached.count(x)==pi[x]);\n    }\n    assert(a.count(999999937)==cache_guard&&a.count(1000000000)==50847534);\n\
    \    LehmerPrimeCounter wide(100000000000ULL,4000000,7);\n    assert(wide.count(1000000000)==50847534);\n\
    \    assert(wide.count(10000000000ULL)==455052511);\n    assert(wide.count(100000000000ULL)==4118054813);\n\
    \    assert(wide.count_range(10000000001ULL,100000000000ULL)==4118054813ULL-455052511);\n\
    \    try { (void)tiny.count(64);assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n    try { (void)LehmerPrimeCounter(100000000000ULL,10);assert(false); }\n\
    \    catch (const std::length_error&) {}\n}\n"
  code: "#include \"../daily/math/LehmerPrimeCounter.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\nint main()\
    \ {\n    constexpr unsigned limit=5000000;\n    // Sieve with smallest prime factor,\
    \ independent of the tested wheel/recursion and prime sieve.\n    std::vector<unsigned>\
    \ sp(limit+1),primes,pi(limit+1);\n    for (unsigned n=2;n<=limit;++n) {\n   \
    \     if (!sp[n]) { sp[n]=n;primes.push_back(n); }\n        for (const auto p:primes)\
    \ {\n            if (p>sp[n]||p>limit/n) break;\n            sp[n*p]=p;\n    \
    \    }\n        pi[n]=static_cast<unsigned>(primes.size());\n    }\n    LehmerPrimeCounter\
    \ a(1000000000ULL),uncached(1000000000ULL,4000000,0),\n                      \
    \ tiny(63,63,2),empty(0,0);\n    for (U n=0;n<=63;++n) assert(tiny.count(n)==pi[n]);\n\
    \    assert(empty.count(0)==0&&empty.count_range(0,0)==0);\n    assert(tiny.count_range(12,12)==0&&tiny.count_range(13,13)==1);\n\
    \    const auto cache_guard=a.count(999999937);\n    std::mt19937 rng(888730);\n\
    \    for (int z=0;z<2600;++z) {\n        const U x=rng()%(limit+1),y=rng()%(limit+1);\n\
    \        assert(a.count(x)==pi[x]);\n        assert(a.count_range(x,y)==(x<=y?pi[y]-(x?pi[x-1]:0):0));\n\
    \        if (z%13==0) assert(uncached.count(x)==pi[x]);\n    }\n    assert(a.count(999999937)==cache_guard&&a.count(1000000000)==50847534);\n\
    \    LehmerPrimeCounter wide(100000000000ULL,4000000,7);\n    assert(wide.count(1000000000)==50847534);\n\
    \    assert(wide.count(10000000000ULL)==455052511);\n    assert(wide.count(100000000000ULL)==4118054813);\n\
    \    assert(wide.count_range(10000000001ULL,100000000000ULL)==4118054813ULL-455052511);\n\
    \    try { (void)tiny.count(64);assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n    try { (void)LehmerPrimeCounter(100000000000ULL,10);assert(false); }\n\
    \    catch (const std::length_error&) {}\n}\n"
  dependsOn:
  - daily/math/LehmerPrimeCounter.hpp
  isVerificationFile: false
  path: tests/daily_lehmer_prime_counter.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_lehmer_prime_counter.cpp
layout: document
redirect_from:
- /library/tests/daily_lehmer_prime_counter.cpp
- /library/tests/daily_lehmer_prime_counter.cpp.html
title: tests/daily_lehmer_prime_counter.cpp
---
