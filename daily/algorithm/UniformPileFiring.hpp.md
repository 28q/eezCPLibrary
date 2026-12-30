---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPileFiring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformPileFiring.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformPileFiring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPileFiring.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace complete_pile_stabilization_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace complete_pile_stabilization_detail\ninline std::pair<std::uint64_t,\
    \ std::vector<std::uint32_t>>\ncomplete_pile_stabilization(std::span<const std::uint32_t>\
    \ a) {\n    using namespace complete_pile_stabilization_detail;\n\n    check(a.size());\n\
    \    U n = a.size();\n    if (!n)\n        return {0, {}};\n    U mod = n + 1;\n\
    \    if (mod > std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    residue table too large\");\n    std::vector<U> rem(static_cast<std::size_t>(mod));\n\
    \    U c = 0;\n    for (U x : a) {\n        c += (x + 1) / mod;\n        ++rem[(x\
    \ + 1) % mod];\n    }\n    U best = std::numeric_limits<U>::max();\n    for (U\
    \ r = 0; r <= n; ++r) {\n        if (r)\n            c += rem[mod - r];\n    \
    \    U q = c > r ? c - r : 0;\n        best = std::min(best, q * mod + r);\n \
    \   }\n    std::vector<std::uint32_t> out;\n    out.reserve(a.size());\n    for\
    \ (U x : a)\n        out.push_back(static_cast<std::uint32_t>((x + best) % mod));\n\
    \    return {best, out};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformPileFiring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPileFiring.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace complete_pile_stabilization_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace complete_pile_stabilization_detail\ninline std::pair<std::uint64_t,\
    \ std::vector<std::uint32_t>>\ncomplete_pile_stabilization(std::span<const std::uint32_t>\
    \ a) {\n    using namespace complete_pile_stabilization_detail;\n\n    check(a.size());\n\
    \    U n = a.size();\n    if (!n)\n        return {0, {}};\n    U mod = n + 1;\n\
    \    if (mod > std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    residue table too large\");\n    std::vector<U> rem(static_cast<std::size_t>(mod));\n\
    \    U c = 0;\n    for (U x : a) {\n        c += (x + 1) / mod;\n        ++rem[(x\
    \ + 1) % mod];\n    }\n    U best = std::numeric_limits<U>::max();\n    for (U\
    \ r = 0; r <= n; ++r) {\n        if (r)\n            c += rem[mod - r];\n    \
    \    U q = c > r ? c - r : 0;\n        best = std::min(best, q * mod + r);\n \
    \   }\n    std::vector<std::uint32_t> out;\n    out.reserve(a.size());\n    for\
    \ (U x : a)\n        out.push_back(static_cast<std::uint32_t>((x + best) % mod));\n\
    \    return {best, out};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformPileFiring.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformPileFiring.hpp
layout: document
title: "\u4E00\u8981\u7D20\u304B\u3089 N \u6E1B\u7B97\u3057\u4ED6\u306E\u5168\u8981\
  \u7D20\u3078 1 \u52A0\u7B97\u3059\u308B\u5B89\u5B9A\u5316"
---

山が $N$ 個ある。$N$ 個以上ある山を一つ選び $N$ 個を取り、他の $N-1$ 山へ 1 個ずつ配る。 全山が $N$ 未満になるまでの手数と最終各山を求める。

## API

名前空間は `eez::daily`。`complete_pile_stabilization(piles)`。結果は `(手数, 元添字順の最終山)`。空なら 0 手。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UniformPileFiring.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=complete_pile_stabilization(A{3,0}); assert(r.first==1 && (r.second==A{1,1}));
}
~~~

## 正当性と計算量

各手で総量が 1 減るので、合法手を続ければ停止する。合計 $T$ 回、山 $i$ を $k_i$ 回選ぶと山は $p_i+T-(N+1)k_i$ になる。各山を $N$ 未満にするには $k_i\ge f_i(T)=\lfloor(p_i+T+1)/(N+1)\rfloor$。逆に $\sum f_i(T)\le T$ なら、合計 $T$ の非負回数ベクトルまで増やして各山を $N$ 未満にできる（最終値が負でもこの上界証明では構わない）。合法手の列はこのベクトルをどの成分でも超えない。初めて超える直前には、その山を上界回数だけ操作済み・他山は上界以下で、対象山は既に $N$ 未満となり矛盾。従って停止手数は上の不等式を満たす最小 $T$、順序に依らない。$T=(N+1)q+r$ と分け、各 $r$ で $q\ge\sum f_i(r)-r$ の最小値を計算する。剰余ヒストグラムで隣り合う $r$ の更新は定数時間。最終各山は $p_i+T$ を $N+1$ で割った余り（合法な停止解なので $N$ にはならない）。

山数 $N$ に対し時間・追加空間とも $O(N)$。初期総量に比例する逐次シミュレーションは不要。
