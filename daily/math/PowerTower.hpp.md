---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-tetration-mod.test.cpp
    title: verify/verify-yosupo-math/yosupo-tetration-mod.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PowerTower.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PowerTower.hpp
  bundledCode: "#line 2 \"daily/math/PowerTower.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PowerTower.hpp.html\n\
    #line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline\
    \ constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\n\
    inline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a,\
    \ U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U\
    \ a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n   \
    \     if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s)\
    \ {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 7 \"daily/math/PowerTower.hpp\"\
    \n#include <span>\n#line 10 \"daily/math/PowerTower.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass PowerTowerModulus {\n    using U = std::uint64_t;\n    std::vector<U>\
    \ chain_;\n\npublic:\n    explicit PowerTowerModulus(U modulus) {\n        if\
    \ (!modulus) throw std::invalid_argument(\"power tower modulus must be positive\"\
    );\n        chain_.push_back(modulus);\n        while (modulus > 1) {\n      \
    \      U phi = modulus, last = 0;\n            for (U p : factorize_64(modulus))\n\
    \                if (p != last) { phi -= phi / p; last = p; }\n            chain_.push_back(phi);\n\
    \            modulus = phi;\n        }\n    }\n\n    U modulus() const { return\
    \ chain_.front(); }\n    std::span<const U> totient_chain() const { return chain_;\
    \ }\n};\n\nnamespace power_tower_detail {\nusing U = std::uint64_t;\nusing W =\
    \ __uint128_t;\n\n// Only recurse to the exponent threshold necessary to saturate\
    \ at cap.\ntemplate<class Base, class IsZero>\nU capped(U l, U r, U cap, const\
    \ Base& base, const IsZero& is_zero) {\n    if (!cap) return 0;\n    if (l ==\
    \ r) return 1;\n    if (cap == 1 || base(l) <= 1) return is_zero(l, r) ? 0 : 1;\n\
    \    const U b = base(l);\n    U threshold = 0, product = 1;\n    while (product\
    \ < cap) {\n        ++threshold;\n        if (product > (cap - 1) / b) break;\n\
    \        product *= b;\n    }\n    U exponent = capped(l + 1, r, threshold, base,\
    \ is_zero);\n    if (exponent == threshold) return cap;\n    product = 1;\n  \
    \  for (; exponent; --exponent) product *= b;\n    return product;\n}\n\ninline\
    \ U power(U b, W e, U m) {\n    U result = 1;\n    for (b %= m; e; e >>= 1, b\
    \ = static_cast<U>(W(b) * b % m))\n        if (e & 1) result = static_cast<U>(W(result)\
    \ * b % m);\n    return result;\n}\n\ntemplate<class Base, class IsZero>\nU mod(U\
    \ l, U r, std::span<const U> chain, const Base& base, const IsZero& is_zero) {\n\
    \    const U m = chain.front();\n    if (m == 1) return 0;\n    if (l == r) return\
    \ 1;\n    const U b = base(l);\n    if (b <= 1) return is_zero(l, r) ? 0 : 1;\n\
    \    if (l + 1 == r) return b % m;\n    const auto rest = chain.subspan(1);\n\
    \    const U phi = rest.front();\n    W e = mod(l + 1, r, rest, base, is_zero);\n\
    \    // Preserve the exact small exponent, or lift the residue into [phi, 2*phi).\n\
    \    if (capped(l + 1, r, phi, base, is_zero) == phi) e += phi;\n    return power(b,\
    \ e, m);\n}\n\nstruct Repeated {\n    U value;\n    U operator()(U) const { return\
    \ value; }\n    bool zero(U l, U r) const { return value == 0 && (r - l) % 2;\
    \ }\n};\n} // namespace power_tower_detail\n\nclass PowerTowerIndex {\n    using\
    \ U = std::uint64_t;\n    using Size = std::size_t;\n    std::vector<U> bases_;\n\
    \    std::vector<Size> nonzero_;\n\n    void check(Size l, Size r) const {\n \
    \       if (l > r || r > bases_.size()) throw std::out_of_range(\"power tower\
    \ range outside index\");\n    }\n    auto base() const { return [this](U i) {\
    \ return bases_[i]; }; }\n    auto is_zero() const {\n        return [this](U\
    \ l, U r) { return (std::min<U>(r, nonzero_[l]) - l) % 2 != 0; };\n    }\n\npublic:\n\
    \    explicit PowerTowerIndex(std::span<const U> bases) : bases_(bases.begin(),\
    \ bases.end()) {\n        nonzero_.resize(bases_.size() + 1);\n        nonzero_.back()\
    \ = bases_.size();\n        for (Size i = bases_.size(); i-- > 0;)\n         \
    \   nonzero_[i] = bases_[i] ? i : nonzero_[i + 1];\n    }\n\n    U mod(Size l,\
    \ Size r, const PowerTowerModulus& plan) const {\n        check(l, r);\n     \
    \   return power_tower_detail::mod(l, r, plan.totient_chain(), base(), is_zero());\n\
    \    }\n\n    U capped(Size l, Size r, U cap) const {\n        check(l, r);\n\
    \        return power_tower_detail::capped(l, r, cap, base(), is_zero());\n  \
    \  }\n};\n\ninline std::uint64_t tetration_mod(std::uint64_t base, std::uint64_t\
    \ height,\n                                  const PowerTowerModulus& plan) {\n\
    \    const power_tower_detail::Repeated repeated{base};\n    return power_tower_detail::mod(0,\
    \ height, plan.totient_chain(), repeated,\n                                  \
    \ [&](auto l, auto r) { return repeated.zero(l, r); });\n}\n\ninline std::uint64_t\
    \ tetration_capped(std::uint64_t base, std::uint64_t height, std::uint64_t cap)\
    \ {\n    const power_tower_detail::Repeated repeated{base};\n    return power_tower_detail::capped(0,\
    \ height, cap, repeated,\n                                      [&](auto l, auto\
    \ r) { return repeated.zero(l, r); });\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PowerTower.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PowerTower.hpp.html\n#include\
    \ \"Factor64.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass PowerTowerModulus {\n    using U = std::uint64_t;\n    std::vector<U>\
    \ chain_;\n\npublic:\n    explicit PowerTowerModulus(U modulus) {\n        if\
    \ (!modulus) throw std::invalid_argument(\"power tower modulus must be positive\"\
    );\n        chain_.push_back(modulus);\n        while (modulus > 1) {\n      \
    \      U phi = modulus, last = 0;\n            for (U p : factorize_64(modulus))\n\
    \                if (p != last) { phi -= phi / p; last = p; }\n            chain_.push_back(phi);\n\
    \            modulus = phi;\n        }\n    }\n\n    U modulus() const { return\
    \ chain_.front(); }\n    std::span<const U> totient_chain() const { return chain_;\
    \ }\n};\n\nnamespace power_tower_detail {\nusing U = std::uint64_t;\nusing W =\
    \ __uint128_t;\n\n// Only recurse to the exponent threshold necessary to saturate\
    \ at cap.\ntemplate<class Base, class IsZero>\nU capped(U l, U r, U cap, const\
    \ Base& base, const IsZero& is_zero) {\n    if (!cap) return 0;\n    if (l ==\
    \ r) return 1;\n    if (cap == 1 || base(l) <= 1) return is_zero(l, r) ? 0 : 1;\n\
    \    const U b = base(l);\n    U threshold = 0, product = 1;\n    while (product\
    \ < cap) {\n        ++threshold;\n        if (product > (cap - 1) / b) break;\n\
    \        product *= b;\n    }\n    U exponent = capped(l + 1, r, threshold, base,\
    \ is_zero);\n    if (exponent == threshold) return cap;\n    product = 1;\n  \
    \  for (; exponent; --exponent) product *= b;\n    return product;\n}\n\ninline\
    \ U power(U b, W e, U m) {\n    U result = 1;\n    for (b %= m; e; e >>= 1, b\
    \ = static_cast<U>(W(b) * b % m))\n        if (e & 1) result = static_cast<U>(W(result)\
    \ * b % m);\n    return result;\n}\n\ntemplate<class Base, class IsZero>\nU mod(U\
    \ l, U r, std::span<const U> chain, const Base& base, const IsZero& is_zero) {\n\
    \    const U m = chain.front();\n    if (m == 1) return 0;\n    if (l == r) return\
    \ 1;\n    const U b = base(l);\n    if (b <= 1) return is_zero(l, r) ? 0 : 1;\n\
    \    if (l + 1 == r) return b % m;\n    const auto rest = chain.subspan(1);\n\
    \    const U phi = rest.front();\n    W e = mod(l + 1, r, rest, base, is_zero);\n\
    \    // Preserve the exact small exponent, or lift the residue into [phi, 2*phi).\n\
    \    if (capped(l + 1, r, phi, base, is_zero) == phi) e += phi;\n    return power(b,\
    \ e, m);\n}\n\nstruct Repeated {\n    U value;\n    U operator()(U) const { return\
    \ value; }\n    bool zero(U l, U r) const { return value == 0 && (r - l) % 2;\
    \ }\n};\n} // namespace power_tower_detail\n\nclass PowerTowerIndex {\n    using\
    \ U = std::uint64_t;\n    using Size = std::size_t;\n    std::vector<U> bases_;\n\
    \    std::vector<Size> nonzero_;\n\n    void check(Size l, Size r) const {\n \
    \       if (l > r || r > bases_.size()) throw std::out_of_range(\"power tower\
    \ range outside index\");\n    }\n    auto base() const { return [this](U i) {\
    \ return bases_[i]; }; }\n    auto is_zero() const {\n        return [this](U\
    \ l, U r) { return (std::min<U>(r, nonzero_[l]) - l) % 2 != 0; };\n    }\n\npublic:\n\
    \    explicit PowerTowerIndex(std::span<const U> bases) : bases_(bases.begin(),\
    \ bases.end()) {\n        nonzero_.resize(bases_.size() + 1);\n        nonzero_.back()\
    \ = bases_.size();\n        for (Size i = bases_.size(); i-- > 0;)\n         \
    \   nonzero_[i] = bases_[i] ? i : nonzero_[i + 1];\n    }\n\n    U mod(Size l,\
    \ Size r, const PowerTowerModulus& plan) const {\n        check(l, r);\n     \
    \   return power_tower_detail::mod(l, r, plan.totient_chain(), base(), is_zero());\n\
    \    }\n\n    U capped(Size l, Size r, U cap) const {\n        check(l, r);\n\
    \        return power_tower_detail::capped(l, r, cap, base(), is_zero());\n  \
    \  }\n};\n\ninline std::uint64_t tetration_mod(std::uint64_t base, std::uint64_t\
    \ height,\n                                  const PowerTowerModulus& plan) {\n\
    \    const power_tower_detail::Repeated repeated{base};\n    return power_tower_detail::mod(0,\
    \ height, plan.totient_chain(), repeated,\n                                  \
    \ [&](auto l, auto r) { return repeated.zero(l, r); });\n}\n\ninline std::uint64_t\
    \ tetration_capped(std::uint64_t base, std::uint64_t height, std::uint64_t cap)\
    \ {\n    const power_tower_detail::Repeated repeated{base};\n    return power_tower_detail::capped(0,\
    \ height, cap, repeated,\n                                      [&](auto l, auto\
    \ r) { return repeated.zero(l, r); });\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: daily/math/PowerTower.hpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-tetration-mod.test.cpp
documentation_of: daily/math/PowerTower.hpp
layout: document
title: "\u51AA\u5854\u306E\u5270\u4F59\u3068\u4E0A\u9650\u4ED8\u304D\u8A55\u4FA1"
---

非負整数の底の列に対して、右結合の冪塔の剰余、または指定上限で打ち切った値を、巨大整数を作らずに求める。
底が異なる列や、同じ底を巨大な高さまで繰り返すテトレーションに対応します。
空の冪塔は 1、`0^0` は 1 と定義します。

## API

`eez::daily` 名前空間にあります。底・法・高さ・上限・数値の戻り値は `uint64_t`。区間の添字だけは `size_t`。

- `PowerTowerModulus(m)`：法 m のオイラーの φ 関数を 1 まで繰り返した列を構築します。
  m=0 は `std::invalid_argument`。同じ法の照会に使い回せます。
  `modulus()` は元の法、`totient_chain()` は元の法から始まり、1で終わる読み取り専用の `span`。法1なら列は `{1}`。span の有効範囲は元のオブジェクトの保持領域に従う。
- `PowerTowerIndex(bases)`：底の `std::span<const uint64_t>` をコピーします。
  `mod(l,r,plan)` は半開区間 `[l,r)` の法ごとの剰余、
  `capped(l,r,cap)` は同区間の値と cap の小さい方を返します。
  添字は0始まり。区間が不正なら `out_of_range`。`mod` は正の法の最小非負剰余で、法1なら常に0。`capped` は上限0なら常に0、上限1なら冪塔が0か正かを返す。
- `tetration_mod(base,height,plan)` / `tetration_capped(base,height,cap)`：
  同じ底を `height` 個並べた冪塔を評価する。高さ0は空の冪塔。底が0なら偶数の高さで1、奇数の高さで0（指定された法または上限を適用する前の値）。底の列は作らない。

```cpp
#include "daily/math/PowerTower.hpp"
#include <cassert>
#include <cstdint>

int main() {
    using namespace eez::daily;
    const std::uint64_t a[]{2, 3, 2, 0, 0};
    const PowerTowerIndex index(a);
    const PowerTowerModulus plan(100);
    assert(index.mod(0, 3, plan) == 12); // 2^(3^2) = 512
    assert(index.capped(0, 3, 255) == 255);
    assert(index.mod(3, 5, plan) == 1); // 0^0
    assert(tetration_mod(2, 3, plan) == 16);
}
```

## アルゴリズムと計算量

法 m の指数は φ(m) を法として再帰的に求めます。
元の指数が φ(m) 以上かは上限付き評価で確かめ、その場合だけ剰余に φ(m) を足します。
m の各素数冪について、底がその素数と互いに素なら通常の Euler の定理が適用できます。
そうでなければ、φ(m) 以上の指数は素数冪の指数以上なので、元の冪と持ち上げた冪はともに0です。
法をまたいで正しいことは中国剰余定理から従います。

底の列の前処理は長さ $N>0$ で時間・領域 $O(N)$。$N=0$ は定数。
法 $m\ge2$ の前処理では、長さ $O(\log m)$ の $\varphi$ の列を保持する（$m=1$ なら1要素）。各法の素因数分解を `daily/math/Factor64.hpp` で行う。
この前処理後の剰余評価は $m\ge2$ で $O(\log^2 m)$ ワード演算。上限 $C\ge2$ の打ち切り評価は $O(\log C)$ ワード演算。法1・上限0/1の照会は定数時間。
上限付き評価では底ごとに必要な最小の指数へ上限を縮め、底が0のときは先頭の連続 0 の偶奇だけを見ます。
高さに比例する再帰はありません。積と持ち上げた指数には GCC / Clang の128ビット整数拡張を使います。

検証：[Tetration Mod](https://judge.yosupo.jp/problem/tetration_mod)（同じ底の剰余）。
異なる底と上限付き評価は独立した整数オラクルで検証します。
