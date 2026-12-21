---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeFloorTable.hpp
    title: "\u5546\u5217\u306B\u304A\u3051\u308B\u7D20\u6570\u306E\u91CD\u307F\u4ED8\
      \u304D\u7D2F\u7A4D\u548C"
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
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-counting-primes.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/counting_primes\"\n#line 2\
    \ \"daily/math/PrimeFloorTable.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass PrimeFloorTable {\n    using U = std::uint64_t;\n\
    \    using Size = std::size_t;\n    U n_, root_, high_;\n    T zero_;\n    std::vector<T>\
    \ sum_;\n\n    static U isqrt(U n) {\n        U l = 0, r = U(1) << 32;\n     \
    \   while (r - l > 1) {\n            const U mid = l + (r - l) / 2;\n        \
    \    if (mid <= n / mid) l = mid;\n            else r = mid;\n        }\n    \
    \    return l;\n    }\n\npublic:\n    // weight is completely multiplicative;\
    \ prefix2(x) is sum_{2<=j<=x} weight(j).\n    template<class Weight, class Prefix>\n\
    \    PrimeFloorTable(U n, T zero, Weight weight, Prefix prefix2,\n           \
    \         Size max_entries = 4'000'000)\n        : n_(n), root_(isqrt(n)), high_(n\
    \ / (root_ + 1)), zero_(std::move(zero)) {\n        const U total = root_ + high_;\n\
    \        if (total > max_entries || total > sum_.max_size())\n            throw\
    \ std::length_error(\"prime floor table budget exceeded\");\n        sum_.reserve(static_cast<Size>(total));\n\
    \        for (U i = 1; i <= high_; ++i) sum_.push_back(prefix2(n_ / i));\n   \
    \     for (U x = root_; x; --x) sum_.push_back(x == 1 ? zero_ : prefix2(x));\n\
    \n        std::vector<bool> composite(static_cast<Size>(root_) + 1);\n       \
    \ for (U p = 2; p <= root_; ++p) {\n            if (composite[p]) continue;\n\
    \            const U square = p * p;\n            if (square <= root_)\n     \
    \           for (U x = square; x <= root_; x += p) composite[x] = true;\n\n  \
    \          const T coeff = weight(p), before = sum_[total - (p - 1)];\n      \
    \      const U last = std::min(high_, n_ / square);\n            const U high_source\
    \ = std::min(last, high_ / p);\n            U i = 1;\n            for (; i <=\
    \ high_source; ++i)\n                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[i\
    \ * p - 1] - before);\n            for (; i <= last; ++i) {\n                const\
    \ U v = n_ / (i * p);\n                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[total\
    \ - v] - before);\n            }\n            for (U v = root_; v >= square; --v)\n\
    \                sum_[total - v] = sum_[total - v] - coeff * (sum_[total - v /\
    \ p] - before);\n        }\n    }\n\n    Size size() const { return sum_.size();\
    \ }\n\n    U quotient_at(Size i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    prime floor table index outside range\");\n        return i < high_ ? n_ / (i\
    \ + 1) : high_ + root_ - i;\n    }\n\n    T at(U v) const {\n        if (!v) return\
    \ zero_;\n        if (v <= root_) return sum_[high_ + root_ - v];\n        const\
    \ U i = n_ / v;\n        if (!i || i > high_ || n_ / i != v)\n            throw\
    \ std::out_of_range(\"value is not a prime floor table quotient\");\n        return\
    \ sum_[i - 1];\n    }\n};\n\ninline std::uint64_t prime_count(std::uint64_t n,\
    \ std::size_t max_entries = 4'000'000) {\n    using U = std::uint64_t;\n    const\
    \ PrimeFloorTable<U> table(\n        n, 0, [](U) { return U(1); }, [](U v) { return\
    \ v - 1; }, max_entries);\n    return table.at(n);\n}\n\n} // namespace eez::daily\n\
    #line 4 \"verify/verify-yosupo-math/yosupo-counting-primes.test.cpp\"\n#include\
    \ <iostream>\n\nint main() {\n    std::uint64_t n;\n    if (std::cin >> n) std::cout\
    \ << eez::daily::prime_count(n) << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/counting_primes\"\n#include\
    \ \"../../daily/math/PrimeFloorTable.hpp\"\n#include <cstdint>\n#include <iostream>\n\
    \nint main() {\n    std::uint64_t n;\n    if (std::cin >> n) std::cout << eez::daily::prime_count(n)\
    \ << '\\n';\n}\n"
  dependsOn:
  - daily/math/PrimeFloorTable.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-counting-primes.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-counting-primes.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-counting-primes.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-counting-primes.test.cpp.html
title: verify/verify-yosupo-math/yosupo-counting-primes.test.cpp
---
