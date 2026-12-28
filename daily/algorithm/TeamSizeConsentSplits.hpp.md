---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TeamSizeConsentSplits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeamSizeConsentSplits.hpp
  bundledCode: "#line 2 \"daily/algorithm/TeamSizeConsentSplits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TeamSizeConsentSplits.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\n#line 2 \"daily/math/PrimeCombinatorics.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#line 9 \"daily/math/PrimeCombinatorics.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PrimeCombinatorics {\n    using U = std::uint32_t;\n\
    \    using W = std::uint64_t;\n\n    U p_;\n    static bool is_prime(U p) {\n\
    \        if (p < 2) return false;\n        for (U d = 2; d <= p / d; ++d) if (p\
    \ % d == 0) return false;\n        return true;\n    }\n\n    U mul(U a, U b)\
    \ const { return W(a) * b % p_; }\n    U power(U a, U e) const {\n        U r\
    \ = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r = mul(r, a);\n\
    \        return r;\n    }\n\n    std::vector<U> fact_, inv_fact_;\n\npublic:\n\
    \    PrimeCombinatorics(U p, U n) : p_(p) {\n        if (!is_prime(p) || n >=\
    \ p) throw std::invalid_argument(\"need prime p and limit below p\");\n      \
    \  if (n >= fact_.max_size()) throw std::length_error(\"factorial table too large\"\
    );\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
    \        fact_[0] = 1;\n        for (U i = 1; i <= n; ++i) fact_[i] = mul(fact_[i\
    \ - 1], i);\n        inv_fact_[n] = power(fact_[n], p_ - 2);\n        for (U i\
    \ = n; i; --i) inv_fact_[i - 1] = mul(inv_fact_[i], i);\n    }\n\n    U modulus()\
    \ const { return p_; }\n    U limit() const { return static_cast<U>(fact_.size()\
    \ - 1); }\n    U factorial(U n) const {\n        assert(n <= limit());\n     \
    \   return fact_[n];\n    }\n    U inv_factorial(U n) const {\n        assert(n\
    \ <= limit());\n        return inv_fact_[n];\n    }\n    U inverse(U n) const\
    \ {\n        assert(n > 0 && n <= limit());\n        return mul(inv_fact_[n],\
    \ fact_[n - 1]);\n    }\n    U choose(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], mul(inv_fact_[k], inv_fact_[n - k])) :\
    \ 0;\n    }\n    U permute(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], inv_fact_[n - k]) : 0;\n    }\n    U multi_choose(U\
    \ n, U k) const {\n        if (k == 0) return 1;\n        if (n == 0) return 0;\n\
    \        assert(W(n) + k - 1 <= limit());\n        return choose(static_cast<U>(W(n)\
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 11 \"daily/algorithm/TeamSizeConsentSplits.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\nteam_size_consent_splits(std::span<const\
    \ std::pair<unsigned, unsigned>> intervals) {\n    if (intervals.size() > 200000)\n\
    \        throw std::length_error(\"consent count\");\n    unsigned n = static_cast<unsigned>(intervals.size());\n\
    \    std::vector<int> a(n + 2), b(n + 2), both(n + 2);\n    auto add = [](auto\
    \ &d, unsigned l, unsigned r) {\n        if (l <= r) {\n            ++d[l];\n\
    \            --d[r + 1];\n        }\n    };\n    for (auto [l, r] : intervals)\
    \ {\n        if (l > r || r > n)\n            throw std::invalid_argument(\"team\
    \ size interval\");\n        add(a, l, r);\n        add(b, n - r, n - l);\n  \
    \      add(both, std::max(l, n - r), std::min(r, n - l));\n    }\n    PrimeCombinatorics\
    \ c(998244353, n);\n    std::vector<std::uint32_t> out(n + 1);\n    int na = 0,\
    \ nb = 0, k = 0;\n    for (unsigned s = 0; s <= n; ++s) {\n        na += a[s];\n\
    \        nb += b[s];\n        k += both[s];\n        if (s && s < n && na + nb\
    \ - k == int(n) && int(s) >= na - k)\n            out[s] = c.choose(static_cast<unsigned>(k),\
    \ static_cast<unsigned>(int(s) - na + k));\n    }\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeamSizeConsentSplits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TeamSizeConsentSplits.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\n#include \"../math/PrimeCombinatorics.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\nteam_size_consent_splits(std::span<const\
    \ std::pair<unsigned, unsigned>> intervals) {\n    if (intervals.size() > 200000)\n\
    \        throw std::length_error(\"consent count\");\n    unsigned n = static_cast<unsigned>(intervals.size());\n\
    \    std::vector<int> a(n + 2), b(n + 2), both(n + 2);\n    auto add = [](auto\
    \ &d, unsigned l, unsigned r) {\n        if (l <= r) {\n            ++d[l];\n\
    \            --d[r + 1];\n        }\n    };\n    for (auto [l, r] : intervals)\
    \ {\n        if (l > r || r > n)\n            throw std::invalid_argument(\"team\
    \ size interval\");\n        add(a, l, r);\n        add(b, n - r, n - l);\n  \
    \      add(both, std::max(l, n - r), std::min(r, n - l));\n    }\n    PrimeCombinatorics\
    \ c(998244353, n);\n    std::vector<std::uint32_t> out(n + 1);\n    int na = 0,\
    \ nb = 0, k = 0;\n    for (unsigned s = 0; s <= n; ++s) {\n        na += a[s];\n\
    \        nb += b[s];\n        k += both[s];\n        if (s && s < n && na + nb\
    \ - k == int(n) && int(s) >= na - k)\n            out[s] = c.choose(static_cast<unsigned>(k),\
    \ static_cast<unsigned>(int(s) - na + k));\n    }\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: daily/algorithm/TeamSizeConsentSplits.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TeamSizeConsentSplits.hpp
layout: document
title: "\u5404\u4EBA\u304C\u8A31\u3059\u4EBA\u6570\u533A\u9593\u3092\u5B88\u3063\u3066\
  \u4E8C\u30C1\u30FC\u30E0\u306B\u5206\u304B\u308C\u308B\u65B9\u6CD5\u3092\u6570\u3048\
  \u308B"
---

各人には自分の所属チームに許容する人数の閉区間がある。人を区別し、全員を空でない名前付き二チームに分ける。 許容条件を全て満たす分け方を、第一チームの人数ごとに法998244353で返す。

## API

`team_size_consent_splits(intervals)`。人数20万以下、端点は0〜N、空チームは不可。返値の添字が第一チーム人数。

~~~cpp
#include "daily/algorithm/TeamSizeConsentSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,unsigned>>a{ {1,1},{1,2},{2,2} };auto z=team_size_consent_splits(a);assert(z[1]+z[2]==2);
}
~~~

## 正当性と計算量

第一チームが $s$ 人なら、各人の第ニチーム側の許容区間を $N-s$ を介して反転できる。それぞれの区間と交わりの点被覆数を差分で集計する。どちらにも入れない人がいれば0。片方だけの人を固定し、両方可の人から残席分を選ぶ。

時間・空間 $O(N)$。
