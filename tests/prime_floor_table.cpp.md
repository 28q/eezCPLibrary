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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/PrimeFloorTable.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html\n\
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
    #line 2 \"tests/prime_floor_table.cpp\"\n#include <cassert>\n#line 5 \"tests/prime_floor_table.cpp\"\
    \n#include <iostream>\n#include <limits>\n#include <random>\n#line 10 \"tests/prime_floor_table.cpp\"\
    \n\nusing eez::daily::PrimeFloorTable;\nusing eez::daily::prime_count;\nusing\
    \ U = std::uint64_t;\nusing W = __int128_t;\n\nstruct Moments {\n    W count,\
    \ linear, square;\n    Moments(W c, W l, W s) : count(c), linear(l), square(s)\
    \ {}\n    friend bool operator==(Moments, Moments) = default;\n    friend Moments\
    \ operator+(Moments a, Moments b) { return {a.count+b.count,a.linear+b.linear,a.square+b.square};\
    \ }\n    friend Moments operator-(Moments a, Moments b) { return {a.count-b.count,a.linear-b.linear,a.square-b.square};\
    \ }\n    friend Moments operator*(Moments a, Moments b) { return {a.count*b.count,a.linear*b.linear,a.square*b.square};\
    \ }\n};\n\nint main() {\n    constexpr int bound = 1200000;\n    std::vector<bool>\
    \ prime(bound + 1, true);\n    prime[0] = prime[1] = false;\n    for (int p =\
    \ 2; p*p <= bound; ++p)\n        if (prime[p]) for (int j = p*p; j <= bound; j\
    \ += p) prime[j] = false;\n    std::vector<Moments> expected(bound + 1, Moments(0,0,0));\n\
    \    std::vector<int> mod5(bound + 1), odd(bound + 1);\n    for (int i = 1; i\
    \ <= bound; ++i) {\n        expected[i] = expected[i-1];\n        mod5[i] = mod5[i-1];\n\
    \        odd[i] = odd[i-1];\n        if (prime[i]) {\n            expected[i]\
    \ = expected[i] + Moments(1,i,W(i)*i);\n            mod5[i] = (mod5[i]+i) % 5;\n\
    \            odd[i] += i % 2;\n        }\n    }\n    const auto weight = [](U\
    \ p) { return Moments(1,p,W(p)*p); };\n    const auto prefix = [](U v) {\n   \
    \     const W x = v;\n        return Moments(x-1,x*(x+1)/2-1,x*(x+1)*(2*x+1)/6-1);\n\
    \    };\n    const Moments zero(0,0,0);\n    std::size_t queries = 0;\n    std::mt19937\
    \ rng(138390);\n    for (int t = 0; t <= 1300; ++t) {\n        U n = t < 900 ?\
    \ t : rng() % (bound+1);\n        const PrimeFloorTable table(n, zero, weight,\
    \ prefix);\n        assert(table.at(0) == zero);\n        U last = n + 1;\n  \
    \      for (std::size_t i = 0; i < table.size(); ++i) {\n            const U x\
    \ = table.quotient_at(i);\n            assert(x && x < last && n / (n / x) ==\
    \ x);\n            assert(table.at(x) == expected[x]);\n            last = x;\n\
    \            ++queries;\n        }\n        assert(table.at(n) == expected[n]);\n\
    \        if (t % 8 == 0) assert(prime_count(n) == expected[n].count);\n      \
    \  if (t % 7 != 0) continue;\n        struct Z {\n            int x;\n       \
    \     explicit Z(int v) : x((v%5+5)%5) {}\n            Z operator-(Z y) const\
    \ { return Z(x-y.x); }\n            Z operator*(Z y) const { return Z(x*y.x);\
    \ }\n        };\n        const PrimeFloorTable mod(n, Z(0), [](U p) { return Z(p\
    \ % 5); },\n                                  [](U v) { return Z((v*(v+1)/2-1)\
    \ % 5); });\n        const PrimeFloorTable only_odd(n, 0, [](U p) { return int(p%2);\
    \ },\n                                      [](U v) { return int((v-1)/2); });\n\
    \        for (std::size_t i = 0; i < table.size(); ++i) {\n            const U\
    \ x = table.quotient_at(i);\n            assert(mod.at(x).x == mod5[x] && only_odd.at(x)\
    \ == odd[x]);\n        }\n    }\n    assert(prime_count(0,0) == 0 && prime_count(1,1)\
    \ == 0);\n    const PrimeFloorTable table(100, zero, weight, prefix, 19);\n  \
    \  assert(table.size() == 19 && table.at(100).count == 25);\n    bool bad = false;\n\
    \    try { (void)table.at(29); } catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n    bad = false;\n    try { (void)table.at(101); } catch\
    \ (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n\
    \    try { (void)table.quotient_at(19); } catch (const std::out_of_range&) { bad\
    \ = true; }\n    assert(bad);\n    bad = false;\n    try { (void)prime_count(std::numeric_limits<U>::max(),\
    \ 4); } catch (const std::length_error&) { bad = true; }\n    assert(bad);\n \
    \   assert(prime_count(100000000000ULL) == 4118054813ULL);\n    std::cout << queries\
    \ << \" quotient moment vectors matched direct sieve\\n\";\n}\n"
  code: "#include \"../daily/math/PrimeFloorTable.hpp\"\n#include <cassert>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n#include\
    \ <random>\n#include <stdexcept>\n#include <vector>\n\nusing eez::daily::PrimeFloorTable;\n\
    using eez::daily::prime_count;\nusing U = std::uint64_t;\nusing W = __int128_t;\n\
    \nstruct Moments {\n    W count, linear, square;\n    Moments(W c, W l, W s) :\
    \ count(c), linear(l), square(s) {}\n    friend bool operator==(Moments, Moments)\
    \ = default;\n    friend Moments operator+(Moments a, Moments b) { return {a.count+b.count,a.linear+b.linear,a.square+b.square};\
    \ }\n    friend Moments operator-(Moments a, Moments b) { return {a.count-b.count,a.linear-b.linear,a.square-b.square};\
    \ }\n    friend Moments operator*(Moments a, Moments b) { return {a.count*b.count,a.linear*b.linear,a.square*b.square};\
    \ }\n};\n\nint main() {\n    constexpr int bound = 1200000;\n    std::vector<bool>\
    \ prime(bound + 1, true);\n    prime[0] = prime[1] = false;\n    for (int p =\
    \ 2; p*p <= bound; ++p)\n        if (prime[p]) for (int j = p*p; j <= bound; j\
    \ += p) prime[j] = false;\n    std::vector<Moments> expected(bound + 1, Moments(0,0,0));\n\
    \    std::vector<int> mod5(bound + 1), odd(bound + 1);\n    for (int i = 1; i\
    \ <= bound; ++i) {\n        expected[i] = expected[i-1];\n        mod5[i] = mod5[i-1];\n\
    \        odd[i] = odd[i-1];\n        if (prime[i]) {\n            expected[i]\
    \ = expected[i] + Moments(1,i,W(i)*i);\n            mod5[i] = (mod5[i]+i) % 5;\n\
    \            odd[i] += i % 2;\n        }\n    }\n    const auto weight = [](U\
    \ p) { return Moments(1,p,W(p)*p); };\n    const auto prefix = [](U v) {\n   \
    \     const W x = v;\n        return Moments(x-1,x*(x+1)/2-1,x*(x+1)*(2*x+1)/6-1);\n\
    \    };\n    const Moments zero(0,0,0);\n    std::size_t queries = 0;\n    std::mt19937\
    \ rng(138390);\n    for (int t = 0; t <= 1300; ++t) {\n        U n = t < 900 ?\
    \ t : rng() % (bound+1);\n        const PrimeFloorTable table(n, zero, weight,\
    \ prefix);\n        assert(table.at(0) == zero);\n        U last = n + 1;\n  \
    \      for (std::size_t i = 0; i < table.size(); ++i) {\n            const U x\
    \ = table.quotient_at(i);\n            assert(x && x < last && n / (n / x) ==\
    \ x);\n            assert(table.at(x) == expected[x]);\n            last = x;\n\
    \            ++queries;\n        }\n        assert(table.at(n) == expected[n]);\n\
    \        if (t % 8 == 0) assert(prime_count(n) == expected[n].count);\n      \
    \  if (t % 7 != 0) continue;\n        struct Z {\n            int x;\n       \
    \     explicit Z(int v) : x((v%5+5)%5) {}\n            Z operator-(Z y) const\
    \ { return Z(x-y.x); }\n            Z operator*(Z y) const { return Z(x*y.x);\
    \ }\n        };\n        const PrimeFloorTable mod(n, Z(0), [](U p) { return Z(p\
    \ % 5); },\n                                  [](U v) { return Z((v*(v+1)/2-1)\
    \ % 5); });\n        const PrimeFloorTable only_odd(n, 0, [](U p) { return int(p%2);\
    \ },\n                                      [](U v) { return int((v-1)/2); });\n\
    \        for (std::size_t i = 0; i < table.size(); ++i) {\n            const U\
    \ x = table.quotient_at(i);\n            assert(mod.at(x).x == mod5[x] && only_odd.at(x)\
    \ == odd[x]);\n        }\n    }\n    assert(prime_count(0,0) == 0 && prime_count(1,1)\
    \ == 0);\n    const PrimeFloorTable table(100, zero, weight, prefix, 19);\n  \
    \  assert(table.size() == 19 && table.at(100).count == 25);\n    bool bad = false;\n\
    \    try { (void)table.at(29); } catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n    bad = false;\n    try { (void)table.at(101); } catch\
    \ (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n\
    \    try { (void)table.quotient_at(19); } catch (const std::out_of_range&) { bad\
    \ = true; }\n    assert(bad);\n    bad = false;\n    try { (void)prime_count(std::numeric_limits<U>::max(),\
    \ 4); } catch (const std::length_error&) { bad = true; }\n    assert(bad);\n \
    \   assert(prime_count(100000000000ULL) == 4118054813ULL);\n    std::cout << queries\
    \ << \" quotient moment vectors matched direct sieve\\n\";\n}\n"
  dependsOn:
  - daily/math/PrimeFloorTable.hpp
  isVerificationFile: false
  path: tests/prime_floor_table.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/prime_floor_table.cpp
layout: document
redirect_from:
- /library/tests/prime_floor_table.cpp
- /library/tests/prime_floor_table.cpp.html
title: tests/prime_floor_table.cpp
---
