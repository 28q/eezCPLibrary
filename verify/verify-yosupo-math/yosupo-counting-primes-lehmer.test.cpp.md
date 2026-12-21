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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/counting_primes
    links:
    - https://judge.yosupo.jp/problem/counting_primes
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/counting_primes\"\n#line 2\
    \ \"daily/math/LehmerPrimeCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LehmerPrimeCounter.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::uint64_t n;\n    if (!(std::cin>>n))\
    \ return 0;\n    eez::daily::LehmerPrimeCounter counter(n);\n    std::cout<<counter.count(n)<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/counting_primes\"\n#include\
    \ \"../../daily/math/LehmerPrimeCounter.hpp\"\n#include <cstdint>\n#include <iostream>\n\
    \nint main() {\n    std::uint64_t n;\n    if (!(std::cin>>n)) return 0;\n    eez::daily::LehmerPrimeCounter\
    \ counter(n);\n    std::cout<<counter.count(n)<<'\\n';\n}\n"
  dependsOn:
  - daily/math/LehmerPrimeCounter.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp.html
title: verify/verify-yosupo-math/yosupo-counting-primes-lehmer.test.cpp
---
