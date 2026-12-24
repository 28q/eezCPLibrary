---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_row_column_toggle_plan.cpp
    title: tests/daily_row_column_toggle_plan.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnTogglePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnTogglePlan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RowColumnTogglePlan.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnTogglePlan.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnTogglePlan.hpp\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    // Only operation: complement one entire row or one entire column of a binary\
    \ board.\nstruct RowColumnTogglePlan {\n    using Index = std::size_t;\n    using\
    \ Price = std::uint64_t;\n    using Board = std::vector<std::string>;\n    struct\
    \ Cell { Index row, col; bool before, after; };\n    struct Plan {\n        Price\
    \ cost = 0;\n        Index moves = 0;\n        std::vector<unsigned char> rows,\
    \ cols; // selected flags in board order\n        bool after(Index i, Index j,\
    \ bool before) const {\n            return before ^ (rows.at(i) != 0) ^ (cols.at(j)\
    \ != 0);\n        }\n        Board apply_to(Board p) const {\n            if (p.size()\
    \ != rows.size()) throw std::invalid_argument(\"row count\");\n            for\
    \ (Index i = 0; i < rows.size(); ++i) {\n                if (p[i].size() != cols.size())\
    \ throw std::invalid_argument(\"column count\");\n                for (Index j\
    \ = 0; j < cols.size(); ++j) {\n                    const char x = p[i][j];\n\
    \                    if (x != '0' && x != '1') throw std::invalid_argument(\"\
    nonbinary cell\");\n                    p[i][j] = after(i, j, x == '1') ? '1'\
    \ : '0';\n                }\n            }\n            return p;\n        }\n\
    \    };\n\nprivate:\n    using Prices = std::span<const Price>;\n    struct Score\
    \ {\n        bool overflow = false;\n        Price cost = 0;\n        Index moves\
    \ = 0;\n        void add(Price value) {\n            if (value > std::numeric_limits<Price>::max()\
    \ - cost) overflow = true;\n            else cost += value;\n        }\n     \
    \   auto key() const { return std::tuple(overflow, cost, moves); }\n    };\n \
    \   static void shape(Index h, Index w, Prices r, Prices c) {\n        if (w >\
    \ std::numeric_limits<Index>::max() - h) throw std::length_error(\"too many lines\"\
    );\n        if ((!r.empty() && r.size() != h) || (!c.empty() && c.size() != w))\n\
    \            throw std::invalid_argument(\"price count\");\n    }\n    static\
    \ Index width(const Board& b) {\n        const Index w = b.empty() ? 0 : b[0].size();\n\
    \        for (const auto& row : b) {\n            if (row.size() != w) throw std::invalid_argument(\"\
    ragged board\");\n            if (row.find_first_not_of(\"01\") != std::string::npos)\n\
    \                throw std::invalid_argument(\"nonbinary cell\");\n        }\n\
    \        return w;\n    }\n    static Price price(Prices a, Index i) { return\
    \ a.empty() ? Price(1) : a[i]; }\n    static void tally(Score (&score)[2], unsigned\
    \ bit, Price p) {\n        auto& taking = score[bit ^ 1U]; // alternative 0 uses\
    \ bit; alternative 1 its complement\n        taking.add(p);\n        ++taking.moves;\n\
    \    }\n    static unsigned choose(const Score (&score)[2], Score& total) {\n\
    \        const unsigned flip = score[1].key() < score[0].key();\n        total.add(score[flip].cost);\n\
    \        total.overflow = total.overflow || score[flip].overflow;\n        total.moves\
    \ += score[flip].moves;\n        return flip;\n    }\n    static void finish(Plan&\
    \ out, const Score& total) {\n        if (total.overflow) throw std::overflow_error(\"\
    minimum toggle cost exceeds uint64_t\");\n        out.cost = total.cost;\n   \
    \     out.moves = total.moves;\n    }\n\npublic:\n    // Empty prices mean unit\
    \ costs for that axis. Lexicographically minimize (cost,moves).\n    static std::optional<Plan>\
    \ solve(const Board& p, const Board& q,\n                                    \
    \ Prices row_prices = {}, Prices col_prices = {}) {\n        const Index h = p.size(),\
    \ w = width(p), qw = width(q);\n        shape(h, w, row_prices, col_prices);\n\
    \        if (h != q.size() || w != qw) return std::nullopt;\n        Plan out{0,\
    \ 0, std::vector<unsigned char>(h), std::vector<unsigned char>(w)};\n        if\
    \ (!h || !w) return out;\n        for (Index j = 0; j < w; ++j) out.cols[j] =\
    \ p[0][j] != q[0][j];\n        Score scores[2]{}, total{};\n        for (Index\
    \ i = 0; i < h; ++i) {\n            out.rows[i] = (p[i][0] != q[i][0]) ^ out.cols[0];\n\
    \            for (Index j = 0; j < w; ++j)\n                if ((out.rows[i] ^\
    \ out.cols[j]) != (p[i][j] != q[i][j])) return std::nullopt;\n            tally(scores,\
    \ out.rows[i], price(row_prices, i));\n        }\n        for (Index j = 0; j\
    \ < w; ++j) tally(scores, out.cols[j], price(col_prices, j));\n        if (choose(scores,\
    \ total)) {\n            for (auto& a : out.rows) a ^= 1U;\n            for (auto&\
    \ b : out.cols) b ^= 1U;\n        }\n        finish(out, total);\n        return\
    \ out;\n    }\n\n    // Only listed before->after cells constrain the output,\
    \ including their duplicates.\n    static std::optional<Plan> solve_observed(Index\
    \ h, Index w, std::span<const Cell> cells,\n                                 \
    \             Prices row_prices = {}, Prices col_prices = {}) {\n        shape(h,\
    \ w, row_prices, col_prices);\n        struct Neighbor { Index other; unsigned\
    \ char label; };\n        const Index n = h + w;\n        std::vector<std::vector<Neighbor>>\
    \ neighbors(n);\n        for (const auto& c : cells) {\n            if (c.row\
    \ >= h || c.col >= w) throw std::out_of_range(\"observed cell\");\n          \
    \  const auto d = static_cast<unsigned char>(c.before != c.after);\n         \
    \   neighbors[c.row].push_back({h + c.col, static_cast<unsigned char>((c.before\
    \ << 1) | d)});\n            neighbors[h + c.col].push_back({c.row, d});\n   \
    \     }\n        // Multiple readings of one cell must describe the same source\
    \ board.\n        {\n            std::vector<Index> seen(w, h);\n            std::vector<unsigned\
    \ char> before(w);\n            for (Index i = 0; i < h; ++i) {\n            \
    \    for (auto [v, label] : neighbors[i]) {\n                    const Index j\
    \ = v - h;\n                    if (seen[j] == i && before[j] != (label >> 1))\
    \ return std::nullopt;\n                    seen[j] = i;\n                   \
    \ before[j] = static_cast<unsigned char>(label >> 1);\n                }\n   \
    \         }\n        }\n        std::vector<unsigned char> color(n, 2);\n    \
    \    std::vector<Index> component;\n        Plan out{0, 0, std::vector<unsigned\
    \ char>(h), std::vector<unsigned char>(w)};\n        Score total{};\n        for\
    \ (Index start = 0; start < n; ++start) {\n            if (color[start] != 2 ||\
    \ neighbors[start].empty()) continue;\n            color[start] = 0;\n       \
    \     component.assign(1, start);\n            Score scores[2]{};\n          \
    \  for (Index at = 0; at < component.size(); ++at) {\n                const Index\
    \ v = component[at];\n                tally(scores, color[v], v < h ? price(row_prices,\
    \ v) : price(col_prices, v - h));\n                for (auto [u, label] : neighbors[v])\
    \ {\n                    const auto next = static_cast<unsigned char>(color[v]\
    \ ^ (label & 1U));\n                    if (color[u] == 2) { color[u] = next;\
    \ component.push_back(u); }\n                    else if (color[u] != next) return\
    \ std::nullopt;\n                }\n            }\n            const unsigned\
    \ flip = choose(scores, total);\n            for (Index v : component)\n     \
    \           (v < h ? out.rows[v] : out.cols[v - h]) = static_cast<unsigned char>(color[v]\
    \ ^ flip);\n        }\n        finish(out, total);\n        return out;\n    }\n\
    };\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RowColumnTogglePlan.hpp
  requiredBy:
  - tests/daily_row_column_toggle_plan.cpp
  timestamp: '2026-12-24 01:26:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowColumnTogglePlan.hpp
layout: document
title: "\u884C\u5168\u4F53\u30FB\u5217\u5168\u4F53\u306E\u53CD\u8EE2\u3067\u4E8C\u5024\
  \u76E4\u9762\u3092\u5408\u308F\u305B\u308B\u6700\u5C0F\u6599\u91D1"
---

$H$ 行 $W$ 列の二値盤面 $P,Q$ と各行・列の反転料金が与えられる。1 手で **行全体または列全体を 1 本だけ** 選び、その全マスの $0,1$ を入れ替える。$P$ を $Q$ にできるかを判定し、可能なら **最小料金** と反転する行・列を求める。最小料金が同じなら手数も最小にする。

位置が指定された $K$ マスだけを合わせる版もある。指定のないマスは自由に変わってよく、盤面全体を用意する必要はない。長方形の四隅だけを反転する操作には [RectangleCornerFlips](RectangleCornerFlips.hpp.html) を使う。

## 例：1 手よりも無料の 3 手が安い

上段だけを `00` から `11` に変える。上段の反転料金が 10、他はすべて無料なら、下段と 2 列を反転すればよい。「最小手数」が欲しい場合は料金を省略する。

~~~cpp
#include "daily/algorithm/RowColumnTogglePlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using F = eez::daily::RowColumnTogglePlan;
    const F::Board p = {"00", "00"}, q = {"11", "00"};
    const std::vector<F::Price> rp = {10, 0}, cp = {0, 0};
    auto best = F::solve(p, q, rp, cp);
    assert(best && best->cost == 0 && best->moves == 3);
    assert(best->rows[1] && best->cols[0] && best->cols[1]);
    assert(best->apply_to(p) == q);
    assert(F::solve(p, q)->moves == 1);

    // 2 マスだけを指定。列 0 を反転すれば両方を満たす。
    const std::vector<F::Cell> cells = { {0, 0, false, true}, {2, 0, true, false} };
    auto partial = F::solve_observed(3, 4, cells);
    assert(partial && partial->moves == 1 && partial->cols[0]);
    assert(!partial->after(2, 0, true));
}
~~~

## API

名前空間は `eez::daily`、以下 `F = RowColumnTogglePlan`。添字は 0 始まり。

| 呼び出し | 結果 |
|---|---|
| `F::solve(p,q[,row_prices,col_prices])` | `vector<string>` の盤面全体を合わせる。各行は `'0','1'` のみ。 |
| `F::solve_observed(h,w,cells[,row_prices,col_prices])` | `Cell{row,col,before,after}` の指定箇所のみを合わせる。同じマスの記録は開始値・終了値とも一致する必要がある。 |
| `plan.cost` / `plan.moves` | 最小料金（`uint64_t`）と、その料金での最小手数。 |
| `plan.rows[i]` / `plan.cols[j]` | 選んだ行・列が 1 のフラグ配列。各 1 本を一度ずつ、任意順で反転する。 |
| `plan.after(i,j,before)` / `plan.apply_to(p)` | 指定マスの反転後の値を $O(1)$ で求める／全盤面に適用したコピーを返す。 |

両方の構成関数とも `optional<Plan>` を返す。到達不能・盤面の形の不一致・同一マスの記録の矛盾は `nullopt`。料金は `uint64_t` で $0$ も可。料金列は行・列別に省略または空なら一律 1。非空ならそれぞれ長さ $H,W$ が必要。空盤面は 0 手。疎な版では $0\times W$ も明示できる。

不揃いな行、二値でない文字、料金列の長さの誤りは `invalid_argument`、範囲外の観測座標は `out_of_range`。形を表現できない場合は `length_error`。到達可能だが **最小料金** が `uint64_t` に収まらない場合に限り、料金計算は `overflow_error` となる。

## なぜ最小になるか

行 $i$ を反転するかを $r_i$、列 $j$ を反転するかを $c_j$、マスの変更の要否を $d_{ij}=[P_{ij}\ne Q_{ij}]$ とする。操作は交換可能で、同じ線を 2 回反転しても元に戻る。非負料金なので 2 回ずつ除いてよく、必要十分条件は各指定マスで $r_i\oplus c_j=d_{ij}$ となること。

- **全マスを指定する場合：** $r_0=0$ と仮定すると、第 0 行から全 $c_j$ が、第 0 列から全 $r_i$ が決まる。残りのマスをすべて検算する。もう一つの候補は全行・全列の選択を同時に反転したものだけ。
- **一部だけの場合：** 指定マスを介してつながる行・列の集合ごとに、最初の 1 本を選ばないと仮定し、反転の要否を伝播する。途中で食い違えば、最初の選択を逆にしても食い違いは消えない。矛盾がなければ各集合で可能なのは得られた選択とその反対の 2 通り。集合間で操作する線は重ならないので、各集合で（料金、手数）の順に小さい方を採用すれば全体でも最小。指定マスに触れない線は反転しない。

全盤面版は入力検証を含め $O(HW+H+W)$ 時間、入力を除いて $O(H+W)$ 空間（非空盤面なら時間は $O(HW)$）。疎な版は $O(H+W+K)$ 時間・空間で、$HW$ 個のマスは確保しない。ただし行・列の本数自体に比例する領域は必要。
