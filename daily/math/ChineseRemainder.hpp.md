---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_number_algebra.cpp
    title: tests/daily_number_algebra.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/ChineseRemainder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/ChineseRemainder.hpp
  bundledCode: "#line 2 \"daily/math/ChineseRemainder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ChineseRemainder.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline\
    \ Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I = std::int64_t;\n\
    \    constexpr I min = std::numeric_limits<I>::min();\n    if (a == min || b ==\
    \ min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\");\n    I r =\
    \ a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0, v = 1;\n   \
    \ while (s) {\n        const I q = r / s, rem = r % s;\n        const I nx = x\
    \ - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u = nx;\n\
    \        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ? -y : y};\n\
    }\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t a, std::int64_t\
    \ m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n\
    \    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] = extended_gcd(a,\
    \ m);\n    if (g != 1) return std::nullopt;\n    return x < 0 ? x + m : x;\n}\n\
    \n}  // namespace eez::daily\n#line 7 \"daily/math/ChineseRemainder.hpp\"\n#include\
    \ <span>\n#line 9 \"daily/math/ChineseRemainder.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct Congruence64 {\n    std::int64_t residue, modulus;\n};\nstruct CRT64Result\
    \ {\n    enum class Status { ok, inconsistent, overflow };\n    Status status;\n\
    \    Congruence64 value{};\n};\n\nnamespace crt64_detail {\ninline std::int64_t\
    \ norm(std::int64_t x, std::int64_t m) {\n    x %= m;\n    return x < 0 ? x +\
    \ m : x;\n}\ninline std::int64_t mul(std::int64_t a, std::int64_t b, std::int64_t\
    \ m) {\n    auto add = [m](std::int64_t x, std::int64_t y) {\n        return x\
    \ < m - y ? x + y : x - (m - y);\n    };\n    std::int64_t r = 0;\n    for (;\
    \ b; b >>= 1, a = add(a, a)) if (b & 1) r = add(r, a);\n    return r;\n}\n}  //\
    \ namespace crt64_detail\n\ninline CRT64Result chinese_remainder(Congruence64\
    \ a, Congruence64 b) {\n    using S = CRT64Result::Status;\n    using crt64_detail::norm;\n\
    \    if (a.modulus <= 0 || b.modulus <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a.residue = norm(a.residue, a.modulus);\n    b.residue = norm(b.residue,\
    \ b.modulus);\n    const auto [g, u, v] = extended_gcd(a.modulus, b.modulus);\n\
    \    const auto d = b.residue - a.residue;\n    if (d % g) return {S::inconsistent};\n\
    \    const auto q = b.modulus / g;\n    if (a.modulus > std::numeric_limits<std::int64_t>::max()\
    \ / q) return {S::overflow};\n    const auto k = crt64_detail::mul(norm(u, q),\
    \ norm(d / g, q), q);\n    return {S::ok, {a.residue + a.modulus * k, a.modulus\
    \ * q}};\n}\n\ninline CRT64Result chinese_remainder(std::span<const Congruence64>\
    \ constraints) {\n    CRT64Result r{CRT64Result::Status::ok, {0, 1}};\n    for\
    \ (auto c : constraints) {\n        r = chinese_remainder(r.value, c);\n     \
    \   if (r.status != CRT64Result::Status::ok) break;\n    }\n    return r;\n}\n\
    \ninline CRT64Result linear_congruence(std::int64_t a, std::int64_t b, std::int64_t\
    \ m) {\n    using S = CRT64Result::Status;\n    using crt64_detail::norm;\n  \
    \  if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n    a =\
    \ norm(a, m);\n    b = norm(b, m);\n    const auto [g, u, v] = extended_gcd(a,\
    \ m);\n    if (b % g) return {S::inconsistent};\n    m /= g;\n    return {S::ok,\
    \ {crt64_detail::mul(norm(u, m), b / g, m), m}};\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ChineseRemainder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/ChineseRemainder.hpp.html\n\n\
    #include \"ExtendedGcd.hpp\"\n#include <cstdint>\n#include <limits>\n#include\
    \ <span>\n#include <stdexcept>\n\nnamespace eez::daily {\n\nstruct Congruence64\
    \ {\n    std::int64_t residue, modulus;\n};\nstruct CRT64Result {\n    enum class\
    \ Status { ok, inconsistent, overflow };\n    Status status;\n    Congruence64\
    \ value{};\n};\n\nnamespace crt64_detail {\ninline std::int64_t norm(std::int64_t\
    \ x, std::int64_t m) {\n    x %= m;\n    return x < 0 ? x + m : x;\n}\ninline\
    \ std::int64_t mul(std::int64_t a, std::int64_t b, std::int64_t m) {\n    auto\
    \ add = [m](std::int64_t x, std::int64_t y) {\n        return x < m - y ? x +\
    \ y : x - (m - y);\n    };\n    std::int64_t r = 0;\n    for (; b; b >>= 1, a\
    \ = add(a, a)) if (b & 1) r = add(r, a);\n    return r;\n}\n}  // namespace crt64_detail\n\
    \ninline CRT64Result chinese_remainder(Congruence64 a, Congruence64 b) {\n   \
    \ using S = CRT64Result::Status;\n    using crt64_detail::norm;\n    if (a.modulus\
    \ <= 0 || b.modulus <= 0) throw std::invalid_argument(\"nonpositive modulus\"\
    );\n    a.residue = norm(a.residue, a.modulus);\n    b.residue = norm(b.residue,\
    \ b.modulus);\n    const auto [g, u, v] = extended_gcd(a.modulus, b.modulus);\n\
    \    const auto d = b.residue - a.residue;\n    if (d % g) return {S::inconsistent};\n\
    \    const auto q = b.modulus / g;\n    if (a.modulus > std::numeric_limits<std::int64_t>::max()\
    \ / q) return {S::overflow};\n    const auto k = crt64_detail::mul(norm(u, q),\
    \ norm(d / g, q), q);\n    return {S::ok, {a.residue + a.modulus * k, a.modulus\
    \ * q}};\n}\n\ninline CRT64Result chinese_remainder(std::span<const Congruence64>\
    \ constraints) {\n    CRT64Result r{CRT64Result::Status::ok, {0, 1}};\n    for\
    \ (auto c : constraints) {\n        r = chinese_remainder(r.value, c);\n     \
    \   if (r.status != CRT64Result::Status::ok) break;\n    }\n    return r;\n}\n\
    \ninline CRT64Result linear_congruence(std::int64_t a, std::int64_t b, std::int64_t\
    \ m) {\n    using S = CRT64Result::Status;\n    using crt64_detail::norm;\n  \
    \  if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n    a =\
    \ norm(a, m);\n    b = norm(b, m);\n    const auto [g, u, v] = extended_gcd(a,\
    \ m);\n    if (b % g) return {S::inconsistent};\n    m /= g;\n    return {S::ok,\
    \ {crt64_detail::mul(norm(u, m), b / g, m), m}};\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/math/ChineseRemainder.hpp
  requiredBy:
  - tests/daily_number_algebra.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/ChineseRemainder.hpp
layout: document
title: "\u4E2D\u56FD\u5270\u4F59\u5B9A\u7406\u30FB\u4E00\u6B21\u5408\u540C\u5F0F"
---

複数の合同条件 $x\equiv r_i\pmod {m_i}$ に対して、すべてを満たす整数をひとつの剰余類として求める。
法は互いに素でなくてよい。加えて、一次合同式 $ax\equiv b\pmod m$ を1つの剰余類に変換できる。

## API

- `eez::daily::chinese_remainder(a,b)`：2個の `Congruence64{residue, modulus}` を併合する。
- `eez::daily::chinese_remainder(constraints)`：`std::span<const Congruence64>` を先頭から逐次併合する。空列の答えは $0\pmod 1$。
- `eez::daily::linear_congruence(a,b,m)`：$ax\equiv b\pmod m$ を解く。$g=\gcd(a,m)$ として、解が存在するとき返す法は $m/g$。$a=0$ で全整数が解なら $0\pmod1$ を返す。
- 結果は `status` と `value`。成功時の剰余は $[0,\text{modulus})$ に正規化され、返った剰余類はすべての解を表す。
  解なしは `inconsistent`、併合された法が符号付き64ビットに収まらなければ `overflow`。
  複数条件では最初の失敗を返すため、`overflow` 後の矛盾は判定しない。

法は正の `int64_t`。処理した条件の法が正でなければ `invalid_argument`。剰余・一次合同式の係数は `INT64_MIN` を含む `int64_t` 全域を使える。

## 計算量

1回の併合または一次合同式は、法の最大値 $M\ge2$ に対して $O(\log M)$ 時間。$M=1$ なら定数時間。
$Q$ 条件の列を併合する場合は最悪 $O(Q\log M)$ 時間。法がすべて1の場合は条件の個数に比例する。この場合の $M$ は、入力の法に加えて中間の併合結果の法も含む最大値。追加領域は $O(1)$。
積の剰余計算には繰り返し加算を使う。

~~~cpp
#include <cassert>
#include "daily/math/ChineseRemainder.hpp"
int main() {
    auto c = eez::daily::chinese_remainder({1,4},{3,6});
    assert(c.status == eez::daily::CRT64Result::Status::ok);
    assert(c.value.residue == 9 && c.value.modulus == 12);
    auto s = eez::daily::linear_congruence(4, 2, 6);
    assert(s.value.residue == 2 && s.value.modulus == 3);
}
~~~
