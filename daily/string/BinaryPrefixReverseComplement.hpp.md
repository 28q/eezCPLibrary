---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_binary_prefix_reverse_complement.cpp
    title: tests/daily_binary_prefix_reverse_complement.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/BinaryPrefixReverseComplement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryPrefixReverseComplement.hpp
  bundledCode: "#line 2 \"daily/string/BinaryPrefixReverseComplement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BinaryPrefixReverseComplement.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Each returned length k reverses [0,k) and exchanges\
    \ its 0s and 1s.\n// All equal-length binary strings admit a plan; it need not\
    \ be shortest.\ninline std::optional<std::vector<std::size_t>> binary_prefix_reverse_complement_plan(\n\
    \    std::string_view source, std::string_view target) {\n    if (source.size()\
    \ != target.size()\n            || source.find_first_not_of(\"01\") != std::string_view::npos\n\
    \            || target.find_first_not_of(\"01\") != std::string_view::npos)\n\
    \        return std::nullopt;\n    std::vector<std::size_t> plan;\n    std::size_t\
    \ l = 0, r = source.size();\n    bool flipped = false;\n    while (l < r) {\n\
    \        const std::size_t k = r - l;\n        const bool want = target[k - 1]\
    \ == '1';\n        const bool back = (source[flipped ? l : r - 1] == '1') != flipped;\n\
    \        if (back == want) {\n            if (flipped) ++l; else --r;\n      \
    \      continue;\n        }\n        // After the full flip the old front becomes\
    \ the new back, complemented.\n        const bool front = (source[flipped ? r\
    \ - 1 : l] == '1') != flipped;\n        if (front == want) plan.push_back(1);\n\
    \        plan.push_back(k);\n        // The old front is now fixed and never examined\
    \ again. Its optional\n        // 1-flip therefore needs no mutation of the stored\
    \ source interval.\n        if (flipped) --r; else ++l;\n        flipped = !flipped;\n\
    \    }\n    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryPrefixReverseComplement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/BinaryPrefixReverseComplement.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Each returned length k reverses [0,k) and exchanges\
    \ its 0s and 1s.\n// All equal-length binary strings admit a plan; it need not\
    \ be shortest.\ninline std::optional<std::vector<std::size_t>> binary_prefix_reverse_complement_plan(\n\
    \    std::string_view source, std::string_view target) {\n    if (source.size()\
    \ != target.size()\n            || source.find_first_not_of(\"01\") != std::string_view::npos\n\
    \            || target.find_first_not_of(\"01\") != std::string_view::npos)\n\
    \        return std::nullopt;\n    std::vector<std::size_t> plan;\n    std::size_t\
    \ l = 0, r = source.size();\n    bool flipped = false;\n    while (l < r) {\n\
    \        const std::size_t k = r - l;\n        const bool want = target[k - 1]\
    \ == '1';\n        const bool back = (source[flipped ? l : r - 1] == '1') != flipped;\n\
    \        if (back == want) {\n            if (flipped) ++l; else --r;\n      \
    \      continue;\n        }\n        // After the full flip the old front becomes\
    \ the new back, complemented.\n        const bool front = (source[flipped ? r\
    \ - 1 : l] == '1') != flipped;\n        if (front == want) plan.push_back(1);\n\
    \        plan.push_back(k);\n        // The old front is now fixed and never examined\
    \ again. Its optional\n        // 1-flip therefore needs no mutation of the stored\
    \ source interval.\n        if (flipped) --r; else ++l;\n        flipped = !flipped;\n\
    \    }\n    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/BinaryPrefixReverseComplement.hpp
  requiredBy:
  - tests/daily_binary_prefix_reverse_complement.cpp
  timestamp: '2026-12-24 00:39:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/BinaryPrefixReverseComplement.hpp
layout: document
title: "\u4E8C\u9032\u5217\u3092\u63A5\u982D\u8F9E\u306E\u9006\u9806\u5316\u3068 0\u30FB\
  1 \u53CD\u8EE2\u3067\u5909\u63DB"
---

## 問題

等長の二進文字列 $P,Q$ に対し、$P$ を $Q$ に変える手順を一つ求める。
1 回の操作は、先頭 $k$ 文字を**逆順にし、さらにその全ビットを反転する**こと。例えば `00101` の先頭 3 文字に適用すると `01101` になる。逆順化だけ・ビット反転だけを選ぶことはできない。

## API

`binary_prefix_reverse_complement_plan(P, Q)` は、実行順に並んだ接頭辞の長さを `optional<vector<size_t>>` として返す。各要素 $k$ の範囲は $1\le k\le N$。等長の二進列は必ず変換できる。長さの不一致または `0`, `1` 以外の文字があれば `nullopt`。

戻り値の長さは実際に使う手数であり、**最小手数ではない**。例えば `001` から `000` へのこの手順は 4 手だが、接頭辞長 2, 3 を順に使えば 2 手で済む。

~~~cpp
#include "daily/string/BinaryPrefixReverseComplement.hpp"
#include <cassert>
#include <cstddef>
#include <vector>
int main() {
    const auto plan = eez::daily::binary_prefix_reverse_complement_plan("00001", "11101");
    assert(plan && *plan == std::vector<std::size_t>{3});
}
~~~

## 構成と計算量

末尾から順に 1 文字ずつ固定する。未確定の長さを $k$ とする。

1. 末尾が目標と一致すれば、何もしないでその位置を確定する。
2. 不一致なら、先頭のビットを調べる。目標の末尾と同じなら、まず長さ 1 の操作で反転する。
3. 長さ $k$ の操作を行うと、先頭のビットが反転して末尾に移り、目標と一致する。確定済みの接尾辞には触れない。

未確定部分は元の文字列の連続区間で、元の向きのままか、逆順かつ反転済みかのどちらかである。長さ 1 の事前操作で変えたビットは直後に確定されるため、残りの区間には影響しない。この性質で区間の両端と向きだけを管理し、毎回の書き換えを省く。

$N>0$ のとき、最後の 1 ビットには高々 1 手なので全体で高々 $2N-1$ 手。$N=0$ なら空の手順を返す。時間 $O(N)$、返す手順を除く追加領域 $O(1)$。
