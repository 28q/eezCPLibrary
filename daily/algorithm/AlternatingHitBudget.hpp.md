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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingHitBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingHitBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingHitBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingHitBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_last_hits_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_last_hits_detail\ninline std::uint64_t maximum_last_hits(std::span<const\
    \ std::uint32_t> hp, std::uint32_t a,\n                                      \
    \ std::uint32_t b, std::uint64_t skips) {\n    using namespace maximum_last_hits_detail;\n\
    \n    check(hp.size());\n    if (!a)\n        throw std::invalid_argument(\"zero\
    \ first hit\");\n    std::vector<U> cost;\n    for (U h : hp) {\n        if (!h)\n\
    \            throw std::invalid_argument(\"positive health required\");\n    \
    \    cost.push_back((h - 1) % (U(a) + b) / a);\n    }\n    std::sort(cost.begin(),\
    \ cost.end());\n    U ans = 0;\n    for (U c : cost) {\n        if (c > skips)\n\
    \            break;\n        skips -= c;\n        ++ans;\n    }\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingHitBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingHitBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_last_hits_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_last_hits_detail\ninline std::uint64_t maximum_last_hits(std::span<const\
    \ std::uint32_t> hp, std::uint32_t a,\n                                      \
    \ std::uint32_t b, std::uint64_t skips) {\n    using namespace maximum_last_hits_detail;\n\
    \n    check(hp.size());\n    if (!a)\n        throw std::invalid_argument(\"zero\
    \ first hit\");\n    std::vector<U> cost;\n    for (U h : hp) {\n        if (!h)\n\
    \            throw std::invalid_argument(\"positive health required\");\n    \
    \    cost.push_back((h - 1) % (U(a) + b) / a);\n    }\n    std::sort(cost.begin(),\
    \ cost.end());\n    U ans = 0;\n    for (U c : cost) {\n        if (c > skips)\n\
    \            break;\n        skips -= c;\n        ++ans;\n    }\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingHitBudget.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingHitBudget.hpp
layout: document
title: "\u4EA4\u4E92\u6E1B\u7B97\u306E\u76F8\u624B\u624B\u756A\u7701\u7565\u306B\u3088\
  \u308B\u6307\u5B9A\u5074\u306E\u6700\u7D42\u6E1B\u7B97\u56DE\u6570\u6700\u5927\u5316"
---

各山を独立に、先手が $a$、後手が $b$ ずつ減らす。0 以下になったら終了し、先手が最後なら 1 点。全体で $K$ 回、後手の番を飛ばせる。 獲得できる最大得点を求める。

## API

名前空間は `eez::daily`。`maximum_last_hits(health,a,b,skips)`。各 HP と先手ダメージは正。違反は `invalid_argument`。後手 0 は可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/AlternatingHitBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_last_hits(A{3,4,8},2,3,1)==1);
}
~~~

## 正当性と計算量

1 山に対する先手の手数を $u$、実行された後手番を $v$ とすれば、先手がとどめを刺すのに必要なスキップ数は $u-1-v$。スキップなしの完全な周期 $a+b$ は可能な限り消費してよい。後手攻撃を早く飛ばす必要はなく、後手がとどめになる直前に飛ばす方がそのダメージを先に利用できる。正の最終残量 $r=(h-1)\bmod(a+b)+1$ から必要なスキップは $\lfloor(r-1)/a\rfloor$。各山は独立なので小さい必要数から買う。

山数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
