---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareSumStackPrefix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareSumStackPrefix.hpp
  bundledCode: "#line 2 \"daily/algorithm/SquareSumStackPrefix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareSumStackPrefix.hpp.html\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct SquareSumPrefixPlan\
    \ {\n    unsigned count;\n    std::vector<std::vector<unsigned>> stacks;\n};\n\
    inline SquareSumPrefixPlan square_sum_stack_prefix(unsigned pegs) {\n    if (pegs\
    \ > 60)\n        throw std::out_of_range(\"peg limit\");\n    unsigned q = pegs\
    \ + 2, bound = q * q / 2 + 1 + pegs;\n    std::vector<std::vector<unsigned>> from(bound\
    \ + 1);\n    std::vector<unsigned> match(bound + 1), seen(bound + 1);\n    unsigned\
    \ used = 0, n = 0;\n    for (unsigned j = 1; j <= bound; ++j) {\n        for (unsigned\
    \ s = 2; s * s < 2 * j; ++s)\n            if (s * s > j)\n                from[j].push_back(s\
    \ * s - j);\n        auto augment = [&](auto &&rec, unsigned v) -> bool {\n  \
    \          for (auto u : from[v]) {\n                if (seen[u] == j)\n     \
    \               continue;\n                seen[u] = j;\n                if (!match[u]\
    \ || rec(rec, match[u])) {\n                    match[u] = v;\n              \
    \      return true;\n                }\n            }\n            return false;\n\
    \        };\n        if (augment(augment, j))\n            ++used;\n        if\
    \ (j - used > pegs)\n            break;\n        n = j;\n    }\n    std::vector<bool>\
    \ has_prev(n + 1);\n    for (unsigned i = 1; i <= n; ++i)\n        if (match[i])\n\
    \            has_prev[match[i]] = true;\n    SquareSumPrefixPlan z{n, {}};\n \
    \   for (unsigned i = 1; i <= n; ++i)\n        if (!has_prev[i]) {\n         \
    \   z.stacks.emplace_back();\n            for (auto x = i; x; x = match[x])\n\
    \                z.stacks.back().push_back(x);\n        }\n    return z;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareSumStackPrefix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SquareSumStackPrefix.hpp.html\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct SquareSumPrefixPlan\
    \ {\n    unsigned count;\n    std::vector<std::vector<unsigned>> stacks;\n};\n\
    inline SquareSumPrefixPlan square_sum_stack_prefix(unsigned pegs) {\n    if (pegs\
    \ > 60)\n        throw std::out_of_range(\"peg limit\");\n    unsigned q = pegs\
    \ + 2, bound = q * q / 2 + 1 + pegs;\n    std::vector<std::vector<unsigned>> from(bound\
    \ + 1);\n    std::vector<unsigned> match(bound + 1), seen(bound + 1);\n    unsigned\
    \ used = 0, n = 0;\n    for (unsigned j = 1; j <= bound; ++j) {\n        for (unsigned\
    \ s = 2; s * s < 2 * j; ++s)\n            if (s * s > j)\n                from[j].push_back(s\
    \ * s - j);\n        auto augment = [&](auto &&rec, unsigned v) -> bool {\n  \
    \          for (auto u : from[v]) {\n                if (seen[u] == j)\n     \
    \               continue;\n                seen[u] = j;\n                if (!match[u]\
    \ || rec(rec, match[u])) {\n                    match[u] = v;\n              \
    \      return true;\n                }\n            }\n            return false;\n\
    \        };\n        if (augment(augment, j))\n            ++used;\n        if\
    \ (j - used > pegs)\n            break;\n        n = j;\n    }\n    std::vector<bool>\
    \ has_prev(n + 1);\n    for (unsigned i = 1; i <= n; ++i)\n        if (match[i])\n\
    \            has_prev[match[i]] = true;\n    SquareSumPrefixPlan z{n, {}};\n \
    \   for (unsigned i = 1; i <= n; ++i)\n        if (!has_prev[i]) {\n         \
    \   z.stacks.emplace_back();\n            for (auto x = i; x; x = match[x])\n\
    \                z.stacks.back().push_back(x);\n        }\n    return z;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquareSumStackPrefix.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareSumStackPrefix.hpp
layout: document
title: "\u9023\u756A\u306E\u7403\u3092\u6C7A\u307E\u3063\u305F\u6570\u306E\u67F1\u306B\
  \u9806\u306B\u7A4D\u307F\u3001\u96A3\u540C\u58EB\u306E\u548C\u304C\u5E73\u65B9\u6570\
  \u306B\u306A\u308B\u6700\u9577\u63A5\u982D\u8F9E\u3092\u6C42\u3081\u308B"
---

球1,2,3,…をこの順に置く。空の柱への配置は自由、空でない柱では上に載せる球とその直下の球の和が完全平方数でなければならない。 置ける最大番号と、そこまで実現する各柱の球番号列を返す。

## API

`square_sum_stack_prefix(pegs)`。0〜60本。柱に置いた後の移動は不可。

~~~cpp
#include "daily/algorithm/SquareSumStackPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=square_sum_stack_prefix(4); assert(a.count==11 && a.stacks.size()==4);
}
~~~

## 正当性と計算量

番号を頂点とし、より大きい数と和が平方数なら辺を張る。接頭辞を $P$ 柱以下で覆える条件は二部最大マッチング数を $m$ として $N-m\le P$。番号を追加しても新しい増加路の終点は新しい右頂点だけ。$q=P+2$ とおくと $\lfloor q^2/2\rfloor+1$ から連続する $P+1$ 個の互いに異なる二数の和は $q^2$ と $(q+1)^2$ の間なので、これらを含む接頭辞は配置不可能。探索は必ず有限で止まる。

判定した最大番号を $N=O((P+1)^2)$ とすると、辺数 $O(N^{3/2})$、時間 $O(N^{5/2})$、空間 $O(N^{3/2})$。
