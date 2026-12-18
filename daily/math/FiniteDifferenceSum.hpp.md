---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_math.cpp
    title: tests/daily_exact_math.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/FiniteDifferenceSum.hpp\"\n\n#include <cstddef>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass FiniteDifferenceSum {\n    std::vector<T> delta_,\
    \ inverse_;\npublic:\n    explicit FiniteDifferenceSum(std::vector<T> samples)\
    \ {\n        const auto n = samples.size();\n        delta_.reserve(n);\n    \
    \    for (std::size_t left = n; left > 0; --left) {\n            delta_.push_back(samples[0]);\n\
    \            for (std::size_t i = 1; i < left; ++i) samples[i - 1] = samples[i]\
    \ - samples[i - 1];\n        }\n        if (n >= inverse_.max_size()) throw std::length_error(\"\
    too many finite differences\");\n        inverse_.assign(n + 1, T{1});\n     \
    \   for (std::size_t i = 1; i <= n; ++i) inverse_[i] = inverse_[i - 1] * static_cast<T>(i);\n\
    \        const T fact = inverse_[n];\n        if (fact == T{}) throw std::invalid_argument(\"\
    sample count reaches field characteristic\");\n        T f;\n        if constexpr\
    \ (requires { fact.inv(); }) f = fact.inv();\n        else f = T{1} / fact;\n\
    \        for (std::size_t i = n; i > 0; --i) {\n            inverse_[i] = f *\
    \ inverse_[i - 1];\n            f = f * static_cast<T>(i);\n        }\n    }\n\
    \n    const std::vector<T>& differences() const { return delta_; }\n\n    T prefix(std::uint64_t\
    \ n) const {\n        T result{}, choose{1};\n        for (std::size_t i = 0;\
    \ i < delta_.size() && i < n; ++i) {\n            choose = choose * static_cast<T>(n\
    \ - i) * inverse_[i + 1];\n            result = result + delta_[i] * choose;\n\
    \        }\n        return result;\n    }\n\n    T sum(std::uint64_t l, std::uint64_t\
    \ r) const {\n        if (l > r) throw std::invalid_argument(\"reversed sum range\"\
    );\n        return prefix(r) - prefix(l);\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once\n\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FiniteDifferenceSum\
    \ {\n    std::vector<T> delta_, inverse_;\npublic:\n    explicit FiniteDifferenceSum(std::vector<T>\
    \ samples) {\n        const auto n = samples.size();\n        delta_.reserve(n);\n\
    \        for (std::size_t left = n; left > 0; --left) {\n            delta_.push_back(samples[0]);\n\
    \            for (std::size_t i = 1; i < left; ++i) samples[i - 1] = samples[i]\
    \ - samples[i - 1];\n        }\n        if (n >= inverse_.max_size()) throw std::length_error(\"\
    too many finite differences\");\n        inverse_.assign(n + 1, T{1});\n     \
    \   for (std::size_t i = 1; i <= n; ++i) inverse_[i] = inverse_[i - 1] * static_cast<T>(i);\n\
    \        const T fact = inverse_[n];\n        if (fact == T{}) throw std::invalid_argument(\"\
    sample count reaches field characteristic\");\n        T f;\n        if constexpr\
    \ (requires { fact.inv(); }) f = fact.inv();\n        else f = T{1} / fact;\n\
    \        for (std::size_t i = n; i > 0; --i) {\n            inverse_[i] = f *\
    \ inverse_[i - 1];\n            f = f * static_cast<T>(i);\n        }\n    }\n\
    \n    const std::vector<T>& differences() const { return delta_; }\n\n    T prefix(std::uint64_t\
    \ n) const {\n        T result{}, choose{1};\n        for (std::size_t i = 0;\
    \ i < delta_.size() && i < n; ++i) {\n            choose = choose * static_cast<T>(n\
    \ - i) * inverse_[i + 1];\n            result = result + delta_[i] * choose;\n\
    \        }\n        return result;\n    }\n\n    T sum(std::uint64_t l, std::uint64_t\
    \ r) const {\n        if (l > r) throw std::invalid_argument(\"reversed sum range\"\
    );\n        return prefix(r) - prefix(l);\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/FiniteDifferenceSum.hpp
  requiredBy:
  - tests/daily_exact_math.cpp
  timestamp: '2026-12-19 00:41:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/FiniteDifferenceSum.hpp
layout: document
title: "\u6709\u9650\u5DEE\u5206\u306B\u3088\u308B\u591A\u9805\u5F0F\u306E\u533A\u9593\
  \u548C"
---

多項式 $f$ の連続する値 $f(0),\ldots,f(D)$ に対して、$\sum_{l\le i<r} f(i)$ を求める。
$f$ の次数は $D$ 以下で、$r$ は標本の範囲を超えてよい。

## API

- `FiniteDifferenceSum(samples)`：順方向差分を前計算する。
- `prefix(n)`：$0$ 以上 $n$ 未満での和。
- `sum(l,r)`：半開区間 $[l,r)$ での和。$0\le l\le r$。境界は符号なし64ビット。
- `differences()`：$\Delta^j f(0)$ を $j$ の昇順に保持した配列を参照で返す。
- 標本が空なら零多項式。正の標数 $p$ の体では標本数が $p$ 未満であること。
  体の型は $0,1$、整数からの変換、加減乗算、逆元（`inv()` または除算）を提供する。

## 計算量

標本数 $N$ で前計算 $O(N^2)$ 演算・$O(N)$ 領域、照会1回 $O(N)$ 演算。
基底 $\binom{i}{j}$ の前置和が $\binom{n}{j+1}$ になることを使う。

~~~cpp
#include <cassert>
#include "daily/math/FiniteDifferenceSum.hpp"
#include "daily/convolution/ntt998.hpp"
int main() {
    using M = eez::daily::ntt998::mint;
    const eez::daily::FiniteDifferenceSum f(std::vector<M>{0,1,4}); // f(i)=i*i
    assert(f.prefix(5) == 30);
    assert(f.sum(2,5) == 29);
}
~~~
