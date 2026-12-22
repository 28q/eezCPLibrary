---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_string_combinatorial.cpp
    title: tests/daily_string_combinatorial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/EditDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditDistance.hpp
  bundledCode: "#line 2 \"daily/string/EditDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/EditDistance.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <optional>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class A, class B>\nstd::size_t\
    \ edit_distance(const A& a, const B& b) {\n    const std::size_t n = a.size(),\
    \ m = b.size();\n    if (!n || !m) return std::max(n, m);\n    std::vector<std::size_t>\
    \ row(m + 1);\n    std::iota(row.begin(), row.end(), std::size_t{0});\n    for\
    \ (std::size_t i = 0; i < n; ++i) {\n        auto diag = row[0]++;\n        for\
    \ (std::size_t j = 0; j < m; ++j) {\n            const auto above = row[j + 1];\n\
    \            row[j + 1] = std::min({above + 1, row[j] + 1, diag + !(a[i] == b[j])});\n\
    \            diag = above;\n        }\n    }\n    return row.back();\n}\n\ntemplate<class\
    \ A, class B>\nstd::optional<std::size_t> edit_distance_at_most(const A& a, const\
    \ B& b, std::size_t limit) {\n    const std::size_t n = a.size(), m = b.size();\n\
    \    if (std::max(n, m) - std::min(n, m) > limit) return std::nullopt;\n    if\
    \ (!n || !m) return std::max(n, m);\n    if (limit >= std::max(n, m)) return edit_distance(a,\
    \ b);\n    const auto bad = limit + 1, width = limit >= m / 2 ? m + 1 : 2 * limit\
    \ + 1;\n    const auto plus = [bad](std::size_t x, bool cost) { return x < bad\
    \ ? x + cost : bad; };\n    std::vector<std::size_t> prev(width, bad), row(width,\
    \ bad);\n    std::size_t lo = 0, hi = std::min(m, limit);\n    for (std::size_t\
    \ j = 0; j <= hi; ++j) prev[j] = j;\n    for (std::size_t i = 1; i <= n; ++i)\
    \ {\n        const auto nl = i - std::min(i, limit);\n        const auto nr =\
    \ i >= m ? m : i + std::min(limit, m - i);\n        auto old = [&](std::size_t\
    \ j) { return j < lo || hi < j ? bad : prev[j - lo]; };\n        for (std::size_t\
    \ j = nl; j <= nr; ++j) {\n            if (!j) row[0] = i;\n            else row[j\
    \ - nl] = std::min({\n                plus(old(j), true),\n                plus(j\
    \ == nl ? bad : row[j - nl - 1], true),\n                plus(old(j - 1), !(a[i\
    \ - 1] == b[j - 1]))\n            });\n        }\n        prev.swap(row);\n  \
    \      lo = nl;\n        hi = nr;\n    }\n    const auto ans = prev[m - lo];\n\
    \    if (ans > limit) return std::nullopt;\n    return ans;\n}\n\nenum class EditOp\
    \ { Match, Replace, Erase, Insert };\nstruct EditAlignment {\n    std::size_t\
    \ distance;\n    std::vector<EditOp> operations;\n};\n\ntemplate<class A, class\
    \ B>\nEditAlignment edit_alignment(const A& a, const B& b) {\n    const std::size_t\
    \ n = a.size(), m = b.size();\n    std::vector<std::vector<std::size_t>> dp(n\
    \ + 1, std::vector<std::size_t>(m + 1));\n    std::iota(dp[0].begin(), dp[0].end(),\
    \ std::size_t{0});\n    for (std::size_t i = 1; i <= n; ++i) {\n        dp[i][0]\
    \ = i;\n        for (std::size_t j = 1; j <= m; ++j) {\n            dp[i][j] =\
    \ std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,\n                            \
    \     dp[i - 1][j - 1] + !(a[i - 1] == b[j - 1])});\n        }\n    }\n    EditAlignment\
    \ out{dp[n][m], {}};\n    for (auto i = n, j = m; i || j;) {\n        if (i &&\
    \ j) {\n            const bool match = a[i - 1] == b[j - 1];\n            if (dp[i][j]\
    \ == dp[i - 1][j - 1] + !match) {\n                out.operations.push_back(match\
    \ ? EditOp::Match : EditOp::Replace);\n                --i;\n                --j;\n\
    \                continue;\n            }\n        }\n        if (i && dp[i][j]\
    \ == dp[i - 1][j] + 1) {\n            out.operations.push_back(EditOp::Erase);\n\
    \            --i;\n        } else {\n            out.operations.push_back(EditOp::Insert);\n\
    \            --j;\n        }\n    }\n    std::reverse(out.operations.begin(),\
    \ out.operations.end());\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/EditDistance.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <optional>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class A, class B>\nstd::size_t\
    \ edit_distance(const A& a, const B& b) {\n    const std::size_t n = a.size(),\
    \ m = b.size();\n    if (!n || !m) return std::max(n, m);\n    std::vector<std::size_t>\
    \ row(m + 1);\n    std::iota(row.begin(), row.end(), std::size_t{0});\n    for\
    \ (std::size_t i = 0; i < n; ++i) {\n        auto diag = row[0]++;\n        for\
    \ (std::size_t j = 0; j < m; ++j) {\n            const auto above = row[j + 1];\n\
    \            row[j + 1] = std::min({above + 1, row[j] + 1, diag + !(a[i] == b[j])});\n\
    \            diag = above;\n        }\n    }\n    return row.back();\n}\n\ntemplate<class\
    \ A, class B>\nstd::optional<std::size_t> edit_distance_at_most(const A& a, const\
    \ B& b, std::size_t limit) {\n    const std::size_t n = a.size(), m = b.size();\n\
    \    if (std::max(n, m) - std::min(n, m) > limit) return std::nullopt;\n    if\
    \ (!n || !m) return std::max(n, m);\n    if (limit >= std::max(n, m)) return edit_distance(a,\
    \ b);\n    const auto bad = limit + 1, width = limit >= m / 2 ? m + 1 : 2 * limit\
    \ + 1;\n    const auto plus = [bad](std::size_t x, bool cost) { return x < bad\
    \ ? x + cost : bad; };\n    std::vector<std::size_t> prev(width, bad), row(width,\
    \ bad);\n    std::size_t lo = 0, hi = std::min(m, limit);\n    for (std::size_t\
    \ j = 0; j <= hi; ++j) prev[j] = j;\n    for (std::size_t i = 1; i <= n; ++i)\
    \ {\n        const auto nl = i - std::min(i, limit);\n        const auto nr =\
    \ i >= m ? m : i + std::min(limit, m - i);\n        auto old = [&](std::size_t\
    \ j) { return j < lo || hi < j ? bad : prev[j - lo]; };\n        for (std::size_t\
    \ j = nl; j <= nr; ++j) {\n            if (!j) row[0] = i;\n            else row[j\
    \ - nl] = std::min({\n                plus(old(j), true),\n                plus(j\
    \ == nl ? bad : row[j - nl - 1], true),\n                plus(old(j - 1), !(a[i\
    \ - 1] == b[j - 1]))\n            });\n        }\n        prev.swap(row);\n  \
    \      lo = nl;\n        hi = nr;\n    }\n    const auto ans = prev[m - lo];\n\
    \    if (ans > limit) return std::nullopt;\n    return ans;\n}\n\nenum class EditOp\
    \ { Match, Replace, Erase, Insert };\nstruct EditAlignment {\n    std::size_t\
    \ distance;\n    std::vector<EditOp> operations;\n};\n\ntemplate<class A, class\
    \ B>\nEditAlignment edit_alignment(const A& a, const B& b) {\n    const std::size_t\
    \ n = a.size(), m = b.size();\n    std::vector<std::vector<std::size_t>> dp(n\
    \ + 1, std::vector<std::size_t>(m + 1));\n    std::iota(dp[0].begin(), dp[0].end(),\
    \ std::size_t{0});\n    for (std::size_t i = 1; i <= n; ++i) {\n        dp[i][0]\
    \ = i;\n        for (std::size_t j = 1; j <= m; ++j) {\n            dp[i][j] =\
    \ std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,\n                            \
    \     dp[i - 1][j - 1] + !(a[i - 1] == b[j - 1])});\n        }\n    }\n    EditAlignment\
    \ out{dp[n][m], {}};\n    for (auto i = n, j = m; i || j;) {\n        if (i &&\
    \ j) {\n            const bool match = a[i - 1] == b[j - 1];\n            if (dp[i][j]\
    \ == dp[i - 1][j - 1] + !match) {\n                out.operations.push_back(match\
    \ ? EditOp::Match : EditOp::Replace);\n                --i;\n                --j;\n\
    \                continue;\n            }\n        }\n        if (i && dp[i][j]\
    \ == dp[i - 1][j] + 1) {\n            out.operations.push_back(EditOp::Erase);\n\
    \            --i;\n        } else {\n            out.operations.push_back(EditOp::Insert);\n\
    \            --j;\n        }\n    }\n    std::reverse(out.operations.begin(),\
    \ out.operations.end());\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/EditDistance.hpp
  requiredBy:
  - tests/daily_string_combinatorial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/EditDistance.hpp
layout: document
title: "\u7DE8\u96C6\u8DDD\u96E2\u3068\u7DE8\u96C6\u624B\u9806"
---

## 問題

列 $A$、$B$ に対して、$A$ を $B$ に変える挿入・削除・置換の最小回数を求める。
各操作の費用は $1$。隣接交換は使わない。

## API

名前空間は `eez::daily`。

- `edit_distance(a, b)`：最小回数（Levenshtein 距離）。
- `edit_distance_at_most(a, b, d)`：非負の上限 `std::size_t d` を渡す。距離が $d$ 以下なら正確な値を `std::optional<std::size_t>` で返し、超える場合は `std::nullopt`。小さい上限では、添字差が $d$ を超える DP 状態を計算しない。
- `edit_alignment(a, b)`：`distance` と `operations` を返す。`Match` / `Replace` は両方を 1 要素、`Erase` は a だけ、`Insert` は b だけを 1 要素ずつ左から消費する。操作列は一致の `Match` も含むため、`operations.size()` は編集距離ではない。
- 入力は `size()` と添字アクセスを備える。要素比較は `==`、空列も可。

~~~cpp
#include "daily/string/EditDistance.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    using namespace eez::daily;
    assert(edit_distance("kitten"sv, "sitting"sv) == 3);
    assert(!edit_distance_at_most("kitten"sv, "sitting"sv, 2));
    auto result = edit_alignment("a"sv, "ba"sv);
    assert(result.distance == 1 && result.operations[0] == EditOp::Insert);
}
~~~

## 計算量

$$N=\lvert A\rvert$$、$$M=\lvert B\rvert$$、許容距離を $$D$$ とする。

- 距離のみ：時間 $O(NM)$、空間 $O(M)$。空列は定数時間。
- 上限付き：$$\lvert N-M\rvert>D$$ または片方が空なら定数時間。それ以外は、時間 $$O(N\min(M,D+1))$$、空間 $$O(\min(M,D+1))$$。この式の $$D+1$$ は $$D=0$$ の対角状態も含める。
- 復元あり：両方が非空なら時間・空間 $O(NM)$。片方が空の場合も残りの挿入・削除列を出力するので、長い側に対して時間・空間は線形（両方が空なら定数）。距離のみでよければ表全体は不要。
