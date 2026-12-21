---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SegmentedPrimeSieve.hpp
    title: "\u533A\u9593\u7BE9\u30FB\u5927\u304D\u3044\u533A\u9593\u306E\u7D20\u6570\
      \u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/enumerate_primes
    links:
    - https://judge.yosupo.jp/problem/enumerate_primes
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_primes\"\n#line\
    \ 2 \"daily/math/SegmentedPrimeSieve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SegmentedPrimeSieve.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SegmentedPrimeSieve {\n    std::uint32_t limit_;\n\
    \    std::vector<std::uint32_t> primes_;\n\npublic:\n    explicit SegmentedPrimeSieve(std::uint32_t\
    \ root_limit) : limit_(root_limit) {\n        using U = std::uint64_t;\n     \
    \   std::vector<bool> composite;\n        if (U(limit_) >= composite.max_size())\
    \ throw std::length_error(\"base sieve too large\");\n        composite.resize(static_cast<std::size_t>(U(limit_)\
    \ + 1));\n        for (U p = 2; p <= limit_; ++p) {\n            if (composite[p])\
    \ continue;\n            primes_.push_back(static_cast<std::uint32_t>(p));\n \
    \           if (p > limit_ / p) continue;\n            for (U j = p * p; j <=\
    \ limit_; j += p) composite[j] = true;\n        }\n    }\n\n    std::uint32_t\
    \ root_limit() const { return limit_; }\n\n    std::vector<bool> flags(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        using U = std::uint64_t;\n        if\
    \ (lo > hi) return {};\n        const U next = U(limit_) + 1;\n        if (hi\
    \ / next >= next) throw std::out_of_range(\"base sieve limit is too small\");\n\
    \        std::vector<bool> prime;\n        const U delta = hi - lo;\n        if\
    \ (delta >= prime.max_size()) throw std::length_error(\"sieve interval too large\"\
    );\n        prime.resize(static_cast<std::size_t>(delta + 1), true);\n       \
    \ if (!lo) prime[0] = false;\n        if (lo <= 1 && 1 <= hi) prime[1 - lo] =\
    \ false;\n        for (U p : primes_) {\n            const U square = p * p;\n\
    \            if (square > hi) break;\n            const U rem = lo % p, offset\
    \ = rem ? p - rem : 0;\n            if (offset > delta) continue;\n          \
    \  U j = lo + offset;\n            if (j < square) j = square;\n            for\
    \ (;;) {\n                prime[static_cast<std::size_t>(j - lo)] = false;\n \
    \               if (hi - j < p) break;\n                j += p;\n            }\n\
    \        }\n        return prime;\n    }\n\n    std::vector<std::uint64_t> primes(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        const auto f = flags(lo, hi);\n     \
    \   std::vector<std::uint64_t> out;\n        for (std::size_t i = 0; i < f.size();\
    \ ++i) if (f[i]) out.push_back(lo + i);\n        return out;\n    }\n};\n\n} \
    \ // namespace eez::daily\n#line 3 \"verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp\"\
    \n#include <iostream>\nint main() {\n    std::ios::sync_with_stdio(false);\n \
    \   std::cin.tie(nullptr);\n    std::uint32_t n,a,b;\n    if (!(std::cin >> n\
    \ >> a >> b)) return 0;\n    const eez::daily::SegmentedPrimeSieve sieve(22360);\n\
    \    const auto mask=sieve.flags(0,n);\n    std::uint32_t count=0, next=b;\n \
    \   std::vector<std::uint32_t> pick;\n    for (std::uint32_t i=2;i<=n;++i) if\
    \ (mask[i]) {\n        if (count==next) { pick.push_back(i);next+=a; }\n     \
    \   ++count;\n    }\n    std::cout<<count<<' '<<pick.size()<<'\\n';\n    for(std::size_t\
    \ i=0;i<pick.size();++i) std::cout<<pick[i]<<(i+1==pick.size()?'\\n':' ');\n \
    \   if (pick.empty()) std::cout << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_primes\"\n#include\
    \ \"../../daily/math/SegmentedPrimeSieve.hpp\"\n#include <iostream>\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::uint32_t\
    \ n,a,b;\n    if (!(std::cin >> n >> a >> b)) return 0;\n    const eez::daily::SegmentedPrimeSieve\
    \ sieve(22360);\n    const auto mask=sieve.flags(0,n);\n    std::uint32_t count=0,\
    \ next=b;\n    std::vector<std::uint32_t> pick;\n    for (std::uint32_t i=2;i<=n;++i)\
    \ if (mask[i]) {\n        if (count==next) { pick.push_back(i);next+=a; }\n  \
    \      ++count;\n    }\n    std::cout<<count<<' '<<pick.size()<<'\\n';\n    for(std::size_t\
    \ i=0;i<pick.size();++i) std::cout<<pick[i]<<(i+1==pick.size()?'\\n':' ');\n \
    \   if (pick.empty()) std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/math/SegmentedPrimeSieve.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp.html
title: verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp
---
