---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> bounded_multiplicity_mean_spectrum(unsigned\
    \ n, unsigned k,\n                                                           \
    \          std::uint32_t mod) {\n    using U = std::uint64_t;\n    if (n > 100\
    \ || k > 100 || !mod)\n        throw std::out_of_range(\"bounded mean domain\"\
    );\n    std::vector<std::vector<std::uint32_t>> p(n);\n    if (!n)\n        return\
    \ {};\n    p[0] = {1 % mod};\n    for (unsigned d = 1; d < n; ++d) {\n       \
    \ const auto &prev = p[d - 1];\n        auto &cur = p[d];\n        cur.resize(prev.size()\
    \ + d * k);\n        for (unsigned s = 0; s < cur.size(); ++s) {\n           \
    \ U v = s < prev.size() ? prev[s] : 0;\n            if (s >= d)\n            \
    \    v += cur[s - d];\n            auto span = d * (k + 1);\n            if (s\
    \ >= span && s - span < prev.size())\n                v += mod - prev[s - span];\n\
    \            cur[s] = static_cast<std::uint32_t>(v % mod);\n        }\n    }\n\
    \    std::vector<std::uint32_t> z(n);\n    for (unsigned i = 0; i < n; ++i) {\n\
    \        auto &a = p[i];\n        auto &b = p[n - 1 - i];\n        U sum = 0;\n\
    \        for (unsigned t = 0; t < std::min(a.size(), b.size()); ++t)\n       \
    \     sum = (sum + U(a[t]) * b[t]) % mod;\n        z[i] = static_cast<std::uint32_t>((sum\
    \ * (k + 1) + mod - 1) % mod);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> bounded_multiplicity_mean_spectrum(unsigned\
    \ n, unsigned k,\n                                                           \
    \          std::uint32_t mod) {\n    using U = std::uint64_t;\n    if (n > 100\
    \ || k > 100 || !mod)\n        throw std::out_of_range(\"bounded mean domain\"\
    );\n    std::vector<std::vector<std::uint32_t>> p(n);\n    if (!n)\n        return\
    \ {};\n    p[0] = {1 % mod};\n    for (unsigned d = 1; d < n; ++d) {\n       \
    \ const auto &prev = p[d - 1];\n        auto &cur = p[d];\n        cur.resize(prev.size()\
    \ + d * k);\n        for (unsigned s = 0; s < cur.size(); ++s) {\n           \
    \ U v = s < prev.size() ? prev[s] : 0;\n            if (s >= d)\n            \
    \    v += cur[s - d];\n            auto span = d * (k + 1);\n            if (s\
    \ >= span && s - span < prev.size())\n                v += mod - prev[s - span];\n\
    \            cur[s] = static_cast<std::uint32_t>(v % mod);\n        }\n    }\n\
    \    std::vector<std::uint32_t> z(n);\n    for (unsigned i = 0; i < n; ++i) {\n\
    \        auto &a = p[i];\n        auto &b = p[n - 1 - i];\n        U sum = 0;\n\
    \        for (unsigned t = 0; t < std::min(a.size(), b.size()); ++t)\n       \
    \     sum = (sum + U(a[t]) * b[t]) % mod;\n        z[i] = static_cast<std::uint32_t>((sum\
    \ * (k + 1) + mod - 1) % mod);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp
layout: document
title: "\u5024\u3054\u3068\u306E\u500B\u6570\u306B\u4E0A\u9650\u304C\u3042\u308B\u591A\
  \u91CD\u96C6\u5408\u3092\u3001\u6574\u6570\u306E\u5E73\u5747\u3054\u3068\u306B\u6570\
  \u3048\u308B"
---

値 $1$ から $N$ のそれぞれを0個から $K$ 個まで選ぶ。同じ値の個体は区別しない。 空でない多重集合の平均が各 $x=1,\ldots,N$ にちょうど等しい場合の数を指定の法で返す。

## API

`bounded_multiplicity_mean_spectrum(n,k,mod)`。$N,K$ は100以下、法は正の32ビット（素数不要）。返値の添字0は平均1。

~~~cpp
#include "daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=bounded_multiplicity_mean_spectrum(3,1,998244353);assert((a==std::vector<std::uint32_t>{1,3,1}));
}
~~~

## 正当性と計算量

平均 $x$ になる条件は、左側の不足量の総和と右側の超過量の総和が等しいこと。距離 $1$〜$d$ の各品を高々 $K$ 個選ぶ和分布を全 $d$ で作る。各更新は距離を法とする累積窓で線形。左右分布の内積を取り、中央の個数の $K+1$ 通りを掛けて空集合一つを除く。

時間・空間 $O(N+KN^3)$。
