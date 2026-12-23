---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_single_sequence_splice.cpp
    title: tests/daily_single_sequence_splice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSequenceSplice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleSequenceSplice.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleSequenceSplice.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSequenceSplice.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Every valid start of one contiguous deletion is\
    \ in the inclusive interval [first,last].\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\nsingle_block_deletion_positions(const P& p, const Q& q) {\n \
    \   const std::size_t n = p.size(), m = q.size();\n    if (n < m) return std::nullopt;\n\
    \    std::size_t prefix = 0, suffix = 0;\n    while (prefix < m && p[prefix] ==\
    \ q[prefix]) ++prefix;\n    while (suffix < m && p[n - suffix - 1] == q[m - suffix\
    \ - 1]) ++suffix;\n    if (m - suffix > prefix) return std::nullopt;\n    return\
    \ std::pair{m - suffix, prefix};\n}\n\n// Insert q[g,g+q.size()-p.size()) at gap\
    \ g in p. Both bounds are inclusive.\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\nsingle_block_insertion_positions(const P& p, const Q& q) {\n\
    \    return single_block_deletion_positions(q, p);\n}\n\nstruct SingleElementMoveBox\
    \ {\n    std::size_t removed_first, removed_last;\n    std::size_t final_first,\
    \ final_last;\n};\n\n// Remove one element of p and reinsert it at its final 0-based\
    \ position in q.\n// The disjoint closed rectangles describe all (removed index,\
    \ final index) choices.\ntemplate<class P, class Q>\nstd::vector<SingleElementMoveBox>\
    \ single_element_moves(const P& p, const Q& q) {\n    const std::size_t n = p.size();\n\
    \    if (q.size() != n) return {};\n    std::size_t a = 0;\n    while (a < n &&\
    \ p[a] == q[a]) ++a;\n    std::vector<SingleElementMoveBox> answer;\n    if (a\
    \ == n) {\n        // Staying within a maximal run of equal elements makes exactly\
    \ no change.\n        for (std::size_t l = 0; l < n;) {\n            std::size_t\
    \ r = l + 1;\n            while (r < n && p[l] == p[r]) ++r;\n            answer.push_back({l,\
    \ r - 1, l, r - 1});\n            l = r;\n        }\n        return answer;\n\
    \    }\n    std::size_t b = n - 1;\n    while (p[b] == q[b]) --b;\n    auto add_extensions\
    \ = [&](std::size_t source, bool to_right) {\n        std::size_t l = a, r = b;\n\
    \        while (l && p[l - 1] == p[source]) --l;\n        while (r + 1 < n &&\
    \ p[r + 1] == p[source]) ++r;\n        if (to_right) answer.push_back({l, a, b,\
    \ r});\n        else answer.push_back({b, r, l, a});\n    };\n    if (p[a] ==\
    \ q[b]) {\n        auto t = a;\n        while (t < b && p[t + 1] == q[t]) ++t;\n\
    \        if (t == b) add_extensions(a, true);\n    }\n    if (p[b] == q[a]) {\n\
    \        auto t = a;\n        while (t < b && p[t] == q[t + 1]) ++t;\n       \
    \ if (t == b) add_extensions(b, false);\n    }\n    return answer;\n}\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleSequenceSplice.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSequenceSplice.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Every valid start of one contiguous deletion is\
    \ in the inclusive interval [first,last].\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\nsingle_block_deletion_positions(const P& p, const Q& q) {\n \
    \   const std::size_t n = p.size(), m = q.size();\n    if (n < m) return std::nullopt;\n\
    \    std::size_t prefix = 0, suffix = 0;\n    while (prefix < m && p[prefix] ==\
    \ q[prefix]) ++prefix;\n    while (suffix < m && p[n - suffix - 1] == q[m - suffix\
    \ - 1]) ++suffix;\n    if (m - suffix > prefix) return std::nullopt;\n    return\
    \ std::pair{m - suffix, prefix};\n}\n\n// Insert q[g,g+q.size()-p.size()) at gap\
    \ g in p. Both bounds are inclusive.\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\nsingle_block_insertion_positions(const P& p, const Q& q) {\n\
    \    return single_block_deletion_positions(q, p);\n}\n\nstruct SingleElementMoveBox\
    \ {\n    std::size_t removed_first, removed_last;\n    std::size_t final_first,\
    \ final_last;\n};\n\n// Remove one element of p and reinsert it at its final 0-based\
    \ position in q.\n// The disjoint closed rectangles describe all (removed index,\
    \ final index) choices.\ntemplate<class P, class Q>\nstd::vector<SingleElementMoveBox>\
    \ single_element_moves(const P& p, const Q& q) {\n    const std::size_t n = p.size();\n\
    \    if (q.size() != n) return {};\n    std::size_t a = 0;\n    while (a < n &&\
    \ p[a] == q[a]) ++a;\n    std::vector<SingleElementMoveBox> answer;\n    if (a\
    \ == n) {\n        // Staying within a maximal run of equal elements makes exactly\
    \ no change.\n        for (std::size_t l = 0; l < n;) {\n            std::size_t\
    \ r = l + 1;\n            while (r < n && p[l] == p[r]) ++r;\n            answer.push_back({l,\
    \ r - 1, l, r - 1});\n            l = r;\n        }\n        return answer;\n\
    \    }\n    std::size_t b = n - 1;\n    while (p[b] == q[b]) --b;\n    auto add_extensions\
    \ = [&](std::size_t source, bool to_right) {\n        std::size_t l = a, r = b;\n\
    \        while (l && p[l - 1] == p[source]) --l;\n        while (r + 1 < n &&\
    \ p[r + 1] == p[source]) ++r;\n        if (to_right) answer.push_back({l, a, b,\
    \ r});\n        else answer.push_back({b, r, l, a});\n    };\n    if (p[a] ==\
    \ q[b]) {\n        auto t = a;\n        while (t < b && p[t + 1] == q[t]) ++t;\n\
    \        if (t == b) add_extensions(a, true);\n    }\n    if (p[b] == q[a]) {\n\
    \        auto t = a;\n        while (t < b && p[t] == q[t + 1]) ++t;\n       \
    \ if (t == b) add_extensions(b, false);\n    }\n    return answer;\n}\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleSequenceSplice.hpp
  requiredBy:
  - tests/daily_single_sequence_splice.cpp
  timestamp: '2026-12-24 00:37:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleSequenceSplice.hpp
layout: document
title: "1 \u56DE\u306E\u30D6\u30ED\u30C3\u30AF\u524A\u9664\u30FB\u633F\u5165\u3001\
  \u307E\u305F\u306F 1 \u8981\u7D20\u306E\u79FB\u52D5\u3067\u5217\u3092\u4E00\u81F4\
  \u3055\u305B\u308B"
---

2 列 $P,Q$ が与えられる。$P$ から連続する 1 ブロックを削除して $Q$ を得る開始位置を、すべて求める。挿入は逆向きに扱える。
両列が同じ長さなら、1 要素だけを抜き取り、別の位置に挿し直して $Q$ を得る方法も求められる。

**例**：`aaab → aab` は、先頭の 3 個の `a` のどれを消してもよい。答えは開始位置の範囲 $[0,2]$。
`aaba → abaa` では、先頭側の `a` を後ろへ動かす方法と、`b` を前へ動かす方法の両方がある。

## API

名前空間は `eez::daily`。列は `size()`、添字アクセス、要素の等値比較に対応するもの。入力は変更しない。
列の長さをそれぞれ $N,M$ とする。**結果で返す位置の範囲は両端を含む**。削除・挿入されるブロック自体は半開区間で表す。

| 関数 | 結果 |
|---|---|
| `single_block_deletion_positions(p,q)` | $d=N-M$ とする。$P[g,g+d)$ を削除すると $Q$ になる $g$ の全範囲を `optional<pair<size_t,size_t>>` で返す。解がない、または $d<0$ なら `nullopt`。 |
| `single_block_insertion_positions(p,q)` | $d=M-N$ とする。$P$ の位置 $g$ の直前（$g=N$ なら末尾）に $Q[g,g+d)$ を挿すことで一致する $g$ の全範囲。同じ戻り値型。 |
| `single_element_moves(p,q)` | 解の組 $(i,j)$ を重複しない長方形の `vector<SingleElementMoveBox>` で返す。$i$ は抜く前の $P$ での要素番号、$j$ は挿した**後**の最終位置。解なしなら空。 |

各長方形は `removed_first <= i <= removed_last` と `final_first <= j <= final_last` の直積。
全操作を列挙せずに、例を 1 つ取ったり、各方向に何通りあるかを数えたりできる。通り数を積和するときは型の上限に注意。

- $P=Q$ の削除・挿入：空ブロックを許し、正しい開始位置は $0$ から $\lvert P\rvert$ まで。
- $P=Q$ の 1 要素移動：同じ位置に戻すことも許す。空列には動かす要素がなく解は空。
- $P\ne Q$ の 1 要素移動：長方形は高々 2 個。長さが違えば解は空。

## 使用例

```cpp
#include "daily/algorithm/SingleSequenceSplice.hpp"
#include <cassert>
#include <string>

int main() {
    using namespace eez::daily;
    const std::string p = "aaba", q = "abaa";
    for (auto box : single_element_moves(p, q)) {
        auto copy = p;
        char c = copy[box.removed_first];
        copy.erase(box.removed_first, 1);
        copy.insert(box.final_first, 1, c);
        assert(copy == q);
    }
    auto gaps = single_block_deletion_positions(std::string("aaab"), std::string("aab"));
    assert(gaps && gaps->first == 0 && gaps->second == 2);
}
```

## なぜ位置の範囲だけでよいか

**削除**：$m=\lvert Q\rvert$ とし、共通接頭辞の長さを $x$、共通接尾辞の長さを $y$ とする。
開始位置 $g$ に対し、前半の一致は $g\le x$、後半の一致は $m-g\le y$ と同値。
したがって解は $m-y\le g\le x$ の全整数である。挿入は $P,Q$ を交換した削除になる。

**1 要素移動**：違う位置の最初を $a$、最後を $b$ とする。右へ動かした要素は、同じ値の上を通過しても見た目が変わらない。
そこで両端の変わらない位置を除くと、$P[a]$ を最終位置 $b$ へ移した場合に限られる。
$P[a]=Q[b]$ かつ $P[t+1]=Q[t]\ (a\le t<b)$ を確かめた後、両側で移動値と等しい連続部分の長さだけ出発点と到着点を独立に広げられる。
左へ動かす場合も同様。全く同じ列の場合、出発点と到着点は同じ等値ランに属するとき、かつそのときに限って有効である。

## 計算量

削除・挿入は $O(\min(\lvert P\rvert,\lvert Q\rvert))$ 時間、補助領域 $O(1)$。
1 要素移動は同長 $N$ なら $O(N)$ 時間、結果を除く補助領域 $O(1)$。一致済みのときだけ結果の長さが最大 $N$ になり得る。
