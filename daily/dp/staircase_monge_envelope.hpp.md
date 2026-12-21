---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/staircase_monge_envelope.cpp
    title: tests/staircase_monge_envelope.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/staircase_monge_envelope.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/staircase_monge_envelope.hpp
  bundledCode: "#line 2 \"daily/dp/staircase_monge_envelope.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/staircase_monge_envelope.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// cost(row, column): rows are numbered by insertion from zero. Each row\
    \ is\n// valid on [first, columns); first must be nondecreasing across insertions.\n\
    // Wherever both rows are valid, if a newer row ties or beats an older one,\n\
    // it must also tie or beat it at every greater column. Ties favor newer rows.\n\
    // Existing valid costs and their order must remain unchanged.\ntemplate<class\
    \ Cost>\nclass StaircaseMongeEnvelope {\n    using Id = std::size_t;\n    using\
    \ Value = std::decay_t<std::invoke_result_t<const Cost&, Id, int>>;\n    struct\
    \ Segment { int first; Id row; };\n    int columns_, last_ = 0;\n    Id rows_\
    \ = 0;\n    Cost cost_;\n    std::vector<Segment> segments_;\n\npublic:\n    StaircaseMongeEnvelope(int\
    \ columns, Cost cost)\n        : columns_(columns), cost_(std::move(cost)) {\n\
    \        if (columns < 0) throw std::invalid_argument(\"negative column count\"\
    );\n    }\n\n    // Return the inserted row ID. Amortized O(log(columns + 1))\
    \ comparisons.\n    Id add(int first) {\n        if (first < last_ || first >\
    \ columns_) throw std::out_of_range(\"invalid activation column\");\n        const\
    \ Id row = rows_;\n        auto accept_id = [&] { last_ = first; return rows_++;\
    \ };\n        if (first == columns_) return accept_id();\n        auto wins =\
    \ [&](Id old, int x) { return !(cost_(old, x) < cost_(row, x)); };\n        if\
    \ (!segments_.empty() && !wins(segments_.back().row, columns_ - 1)) return accept_id();\n\
    \n        auto keep = segments_.size();\n        while (keep && first <= segments_[keep\
    \ - 1].first &&\n               wins(segments_[keep - 1].row, segments_[keep -\
    \ 1].first))\n            --keep;\n\n        int lo = first;\n        if (keep)\
    \ {\n            const auto [start, old] = segments_[keep - 1];\n            lo\
    \ = std::max(first, start);\n            // The new row wins at the horizon; any\
    \ removed suffix could only\n            // have been better than this surviving\
    \ old row on its segments.\n            int hi = columns_ - 1;\n            while\
    \ (lo < hi) {\n                const int mid = lo + (hi - lo) / 2;\n         \
    \       if (wins(old, mid)) hi = mid;\n                else lo = mid + 1;\n  \
    \          }\n        }\n        segments_.resize(keep);\n        segments_.push_back({lo,\
    \ row});\n        return accept_id();\n    }\n\n    // Return (minimum cost, newest\
    \ argmin), or nullopt if no active row.\n    // O(log(rows + 1)) comparisons plus\
    \ one cost evaluation.\n    std::optional<std::pair<Value, Id>> query(int column)\
    \ const {\n        if (column < 0 || column >= columns_) throw std::out_of_range(\"\
    column index\");\n        auto it = std::upper_bound(segments_.begin(), segments_.end(),\
    \ column,\n                                   [](int x, Segment s) { return x\
    \ < s.first; });\n        if (it == segments_.begin()) return std::nullopt;\n\
    \        const Id row = (--it)->row;\n        return std::pair<Value, Id>{cost_(row,\
    \ column), row};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/staircase_monge_envelope.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/staircase_monge_envelope.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// cost(row, column): rows are numbered by insertion from zero. Each row\
    \ is\n// valid on [first, columns); first must be nondecreasing across insertions.\n\
    // Wherever both rows are valid, if a newer row ties or beats an older one,\n\
    // it must also tie or beat it at every greater column. Ties favor newer rows.\n\
    // Existing valid costs and their order must remain unchanged.\ntemplate<class\
    \ Cost>\nclass StaircaseMongeEnvelope {\n    using Id = std::size_t;\n    using\
    \ Value = std::decay_t<std::invoke_result_t<const Cost&, Id, int>>;\n    struct\
    \ Segment { int first; Id row; };\n    int columns_, last_ = 0;\n    Id rows_\
    \ = 0;\n    Cost cost_;\n    std::vector<Segment> segments_;\n\npublic:\n    StaircaseMongeEnvelope(int\
    \ columns, Cost cost)\n        : columns_(columns), cost_(std::move(cost)) {\n\
    \        if (columns < 0) throw std::invalid_argument(\"negative column count\"\
    );\n    }\n\n    // Return the inserted row ID. Amortized O(log(columns + 1))\
    \ comparisons.\n    Id add(int first) {\n        if (first < last_ || first >\
    \ columns_) throw std::out_of_range(\"invalid activation column\");\n        const\
    \ Id row = rows_;\n        auto accept_id = [&] { last_ = first; return rows_++;\
    \ };\n        if (first == columns_) return accept_id();\n        auto wins =\
    \ [&](Id old, int x) { return !(cost_(old, x) < cost_(row, x)); };\n        if\
    \ (!segments_.empty() && !wins(segments_.back().row, columns_ - 1)) return accept_id();\n\
    \n        auto keep = segments_.size();\n        while (keep && first <= segments_[keep\
    \ - 1].first &&\n               wins(segments_[keep - 1].row, segments_[keep -\
    \ 1].first))\n            --keep;\n\n        int lo = first;\n        if (keep)\
    \ {\n            const auto [start, old] = segments_[keep - 1];\n            lo\
    \ = std::max(first, start);\n            // The new row wins at the horizon; any\
    \ removed suffix could only\n            // have been better than this surviving\
    \ old row on its segments.\n            int hi = columns_ - 1;\n            while\
    \ (lo < hi) {\n                const int mid = lo + (hi - lo) / 2;\n         \
    \       if (wins(old, mid)) hi = mid;\n                else lo = mid + 1;\n  \
    \          }\n        }\n        segments_.resize(keep);\n        segments_.push_back({lo,\
    \ row});\n        return accept_id();\n    }\n\n    // Return (minimum cost, newest\
    \ argmin), or nullopt if no active row.\n    // O(log(rows + 1)) comparisons plus\
    \ one cost evaluation.\n    std::optional<std::pair<Value, Id>> query(int column)\
    \ const {\n        if (column < 0 || column >= columns_) throw std::out_of_range(\"\
    column index\");\n        auto it = std::upper_bound(segments_.begin(), segments_.end(),\
    \ column,\n                                   [](int x, Segment s) { return x\
    \ < s.first; });\n        if (it == segments_.begin()) return std::nullopt;\n\
    \        const Id row = (--it)->row;\n        return std::pair<Value, Id>{cost_(row,\
    \ column), row};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/staircase_monge_envelope.hpp
  requiredBy:
  - tests/staircase_monge_envelope.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/staircase_monge_envelope.hpp
layout: document
title: "\u968E\u6BB5\u578B Monge \u4E0B\u5074\u5305\u7D61"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 列 0,...,C−1 とコスト関数 C(i,x) があり、行 i が開始列 first[i] とともに順に追加されます。

### 求めるもの

- 照会列 x で有効な行の最小値と行番号を返します。同値なら最も後に追加した行、有効な行がなければ空です。

## 制約（適用条件）

- 各行の有効区間は [first[i], C)。開始列は非減少です。
- 新しい行が古い行以下になると、以後の共通有効列でもその順序を保つ必要があります。Monge は十分条件です。

## API

- `StaircaseMongeEnvelope env(columns, cost)`：列は 0 始まりで `[0, columns)`。
  `cost(row, column)` は行番号 `std::size_t` と列番号 `int` を受け取り、
  値を返す const 呼び出し可能オブジェクト。行番号は追加順の 0 始まり。
- `env.add(first)`：`[first, columns)` で有効な行を追加し、その行番号を返す。
  `first` は `[0, columns]` かつ非減少。末尾に等しい場合はどの列でも有効にならない。
- `env.query(column)`：有効行の最小値とその行番号を `optional<pair<値の型, size_t>>`
  で返す。同値なら最後に追加された行。有効な行がなければ `nullopt`。

列数が負なら `invalid_argument`、条件を外れた開始列や問い合わせ列なら
`out_of_range`。追加後に有効な要素の値・比較順が変わらないこと。

### 適用条件

古い行 $i$ と新しい行 $j$ の両方が有効な列 $x$ で
$C(j,x) \le C(i,x)$ なら、全ての後続列でもこの不等式を保つこと。
**同値も勝ちとみなす**条件なので、同値のあとに新しい行が負ける入力は使えない。
例えば両行が有効な $x<y$ で
$C(i,x)+C(j,y) \le C(i,y)+C(j,x)$
が成り立つ Monge 行列ならこの条件を満たす。

```cpp
#include "daily/dp/staircase_monge_envelope.hpp"

int main() {
    const int center[]{0, 4};
    eez::daily::StaircaseMongeEnvelope env(6, [&](std::size_t i, int x) {
        const int d = x - center[i];
        return d * d;
    });
    env.add(0);
    env.add(2);
    const auto at_tie = env.query(2);
    const auto before = env.query(1);
    return at_tie && at_tie->second == 1 && before && before->second == 0 ? 0 : 1;
}
```

## アルゴリズムと計算量

各列の最適行が切り替わる位置を区間として持つ。
新しい行で末尾から完全に置き換えられる区間を除き、
残った末尾で最初に新しい行が勝つ位置を二分探索する。
各区間は高々一度引き抜かれる。

定数時間の比較・値計算を仮定し、列数を $n$、行数を $m$ とすると、
追加は償却 $O(\log n)$、問い合わせは $O(\log m)$、
補助空間は $O(m)$。
