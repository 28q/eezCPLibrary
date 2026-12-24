---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformCooldownBag.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformCooldownBag.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformCooldownBag.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformCooldownBag.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_cooldown_time_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_cooldown_time_detail\ninline std::uint64_t minimum_cooldown_time(std::span<const\
    \ std::uint32_t> a,\n                                           std::uint32_t\
    \ cooldown) {\n    using namespace minimum_cooldown_time_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return 0;\n    std::map<std::uint32_t, U> f;\n  \
    \  U peak = 0;\n    for (auto x : a)\n        peak = std::max(peak, ++f[x]);\n\
    \    U count = 0;\n    for (auto [x, v] : f) {\n        (void)x;\n        count\
    \ += (v == peak);\n    }\n    return std::max<U>(a.size(), (peak - 1) * (U(cooldown)\
    \ + 1) + count);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformCooldownBag.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformCooldownBag.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_cooldown_time_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_cooldown_time_detail\ninline std::uint64_t minimum_cooldown_time(std::span<const\
    \ std::uint32_t> a,\n                                           std::uint32_t\
    \ cooldown) {\n    using namespace minimum_cooldown_time_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return 0;\n    std::map<std::uint32_t, U> f;\n  \
    \  U peak = 0;\n    for (auto x : a)\n        peak = std::max(peak, ++f[x]);\n\
    \    U count = 0;\n    for (auto [x, v] : f) {\n        (void)x;\n        count\
    \ += (v == peak);\n    }\n    return std::max<U>(a.size(), (peak - 1) * (U(cooldown)\
    \ + 1) + count);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformCooldownBag.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformCooldownBag.hpp
layout: document
title: "\u540C\u3058\u30E9\u30D9\u30EB\u306E\u9593\u306B\u4E00\u5B9A\u306E\u4F11\u6B62\
  \u3092\u7F6E\u3044\u3066\u5168\u4EF6\u3092\u6D88\u5316\u3059\u308B"
---

ラベルの多重集合から 1 単位時間あたり 1 件を選ぶか休む。同ラベルの 2 回の実行間には少なくとも $c$ 個の時間枠を挟む。 全件を実行するための最少時間を求める。

## API

名前空間は `eez::daily`。`minimum_cooldown_time(labels,cooldown)`。空なら 0。異なるラベル間には制約なし。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UniformCooldownBag.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_cooldown_time(A{1,1,1,2,2,2},2)==8);
}
~~~

## 正当性と計算量

最大頻度を $f$、その頻度のラベル数を $m$ とする。最多ラベル各々の最後の実行を考えると $m$ 番目の最終出現は $(f-1)(c+1)+m$ より早くできない。総実行数 $N$ も下界。これらは達成可能：各ブロックで残数の大きい順に異なる $c+1$ 件までを選ぶ。残数の同率は固定のラベル順。続くブロックで同じラベルは前のブロックでの位置以前には前進しない（未選択で追いついた他ラベルが間に入ることはある）。短いブロックが必要なときは最後以外を休みで埋める。各ブロックで $L=c+1$ 件に満たないときは、残る全種類を 1 個ずつ消費するので（最終ブロックを除いて）最大頻度の下界の方が支配し、その値はちょうど $L$ 減る。$L$ 件を消費できるブロックでは残り件数が $L$ 減る。元の最多色が $L$ 個以上なら最多色の下界も $L$ 減るか、件数の下界以下になる。最多色が $L$ 個未満なら全て 1 件減り、未選択の「元の最多より 1 少ない色」が新たに最多に並ぶ場合だけ最多色の下界の減りが小さい。その場合は、選択済み $L$ 色が元々少なくとも $f-1$ 件ずつと、未選択の同率候補があるため、残り件数がその下界以上となる。従って両下界の最大は各非最終ブロックで $L$ 減り、最終ブロックでは残った件数で一致する。

要素数 $N$、色数 $D$ に対して時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
