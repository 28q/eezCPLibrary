---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/sparse_affine_chain.cpp
    title: benchmarks/sparse_affine_chain.cpp
  - icon: ':warning:'
    path: tests/sparse_affine_chain.cpp
    title: tests/sparse_affine_chain.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/SparseAffineChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/SparseAffineChain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/dp/SparseAffineChain.hpp: line 3: #pragma once found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/dp/SparseAffineChain.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/dp/SparseAffineChain.hpp\n\
    #pragma once\n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\n// A strict two-coordinate chain on explicit\
    \ anchors. An axis gap of g skipped\n// positions costs zero for g=0, otherwise\
    \ open+(g-1)*extend. End gaps are free.\nstruct SparseAffineChain {\n    using\
    \ Wide = __int128_t;\n    using I64 = std::int64_t;\n    struct Anchor { I64 row,\
    \ col, score; };\n    struct Gap { I64 open, extend; };\n    struct Result { Wide\
    \ score; std::vector<int> anchor_ids; };\n\n    static Result solve(std::span<const\
    \ Anchor> a, Gap row, Gap col, bool restore = true) {\n        if (row.open <\
    \ 0 || row.extend < 0 || col.open < 0 || col.extend < 0)\n            throw std::invalid_argument(\"\
    negative gap parameter\");\n        if (a.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many anchors\");\n        const int\
    \ n = static_cast<int>(a.size());\n        int singleton = -1;\n        bool single_row\
    \ = true, single_col = true;\n        for (int i = 0; i < n; ++i) {\n        \
    \    const auto& p = a[i];\n            if (p.row < 0 || p.col < 0) throw std::invalid_argument(\"\
    negative coordinate\");\n            single_row &= p.row == a[0].row;\n      \
    \      single_col &= p.col == a[0].col;\n            if (p.score > (singleton\
    \ < 0 ? 0 : a[singleton].score)) singleton = i;\n        }\n        if (singleton\
    \ < 0) return {0, {}};\n        if (single_row || single_col)\n            return\
    \ {a[singleton].score, restore ? std::vector<int>{singleton} : std::vector<int>{}};\n\
    \n        std::vector<int> order(n), parent(restore ? n : 0, -1);\n        std::iota(order.begin(),\
    \ order.end(), 0);\n        std::sort(order.begin(), order.end(), [&](int i, int\
    \ j) {\n            if (a[i].row != a[j].row) return a[i].row < a[j].row;\n  \
    \          if (a[i].col != a[j].col) return a[i].col < a[j].col;\n           \
    \ return i < j;\n        });\n        std::vector<Wide> dp(n);\n        auto cost\
    \ = [](I64 d, Gap g) -> Wide {\n            return d == 1 ? 0 : Wide(g.open) +\
    \ Wide(d - 2) * g.extend;\n        };\n        auto better_tie = [](Wide s, int\
    \ i, Wide t, int j) {\n            return s != t ? s > t : (s > 0 && i < j);\n\
    \        };\n        int end = -1;\n        auto save = [&](int id, Wide best,\
    \ int pred) {\n            dp[id] = a[id].score + best;\n            if (restore)\
    \ parent[id] = pred;\n            if (better_tie(dp[id], id, end == -1 ? 0 : dp[end],\
    \ end)) end = id;\n        };\n        auto relax = [&](int id, int pred, Wide&\
    \ best, int& arg) {\n            if (pred < 0) return;\n            const Wide\
    \ s = dp[pred] - cost(a[id].row - a[pred].row, row)\n                        \
    \            - cost(a[id].col - a[pred].col, col);\n            if (better_tie(s,\
    \ pred, best, arg)) { best = s; arg = pred; }\n        };\n\n        if (n <=\
    \ 40) {\n            for (int pos = 0; pos < n; ++pos) {\n                const\
    \ int i = order[pos]; Wide best = 0; int pred = -1;\n                for (int\
    \ k = 0; k < pos; ++k) {\n                    const int j = order[k];\n      \
    \              if (dp[j] > 0 && a[j].row < a[i].row && a[j].col < a[i].col)\n\
    \                        relax(i, j, best, pred);\n                }\n       \
    \         save(i, best, pred);\n            }\n        } else {\n            std::vector<I64>\
    \ columns; columns.reserve(n);\n            for (const auto& p : a) columns.push_back(p.col);\n\
    \            std::sort(columns.begin(), columns.end());\n            columns.erase(std::unique(columns.begin(),\
    \ columns.end()), columns.end());\n            std::vector<int> rank(n);\n   \
    \         for (int i=0; i<n; ++i)\n                rank[i] = static_cast<int>(std::lower_bound(columns.begin(),\
    \ columns.end(), a[i].col) - columns.begin());\n\n            // Only positive\
    \ DP values are useful as predecessors. The sum of the two\n            // nonnegative\
    \ coordinate products plus dp fits unsigned (not signed!) 128.\n            using\
    \ UWide = __uint128_t;\n            std::vector<UWide> key(n);\n            auto\
    \ better = [&](int i, int j) {\n                if (i < 0) return j;\n       \
    \         if (j < 0) return i;\n                return key[i] != key[j] ? (key[i]\
    \ > key[j] ? i : j) : std::min(i,j);\n            };\n            const bool linear\
    \ = row.open == row.extend && col.open == col.extend;\n            const std::size_t\
    \ m = columns.size();\n            std::vector<int> fw(m + 1, -1), old_exact(linear\
    \ ? 0 : m, -1),\n                prev_exact(linear ? 0 : m, -1), stamp(linear\
    \ ? 0 : m, -1);\n            auto insert = [&](int id) {\n                if (dp[id]\
    \ <= 0) return;\n                if (!linear) old_exact[rank[id]] = better(old_exact[rank[id]],\
    \ id);\n                for (std::size_t z = static_cast<std::size_t>(rank[id])+1;\
    \ z <= m; z += z & -z)\n                    fw[z] = better(fw[z], id);\n     \
    \       };\n            auto prefix = [&](int count) {\n                int j\
    \ = -1;\n                while (count) { j = better(j,fw[count]); count &= count-1;\
    \ }\n                return j;\n            };\n            for (int lo=0, old=0,\
    \ last=0; lo<n; ) {\n                const I64 x = a[order[lo]].row;\n       \
    \         int hi = lo+1;\n                while (hi<n && a[order[hi]].row==x)\
    \ ++hi;\n                while (old<lo && (linear || x-a[order[old]].row>=2))\
    \ insert(order[old++]);\n                const bool adjacent = !linear && lo>0\
    \ && x-a[order[lo-1]].row==1;\n                if (adjacent) for (int k=last;\
    \ k<lo; ++k) {\n                    int j=order[k], t=rank[j];\n             \
    \       if (dp[j]<=0) continue;\n                    if (stamp[t]!=lo) { stamp[t]=lo;\
    \ prev_exact[t]=j; }\n                    else prev_exact[t]=better(prev_exact[t],j);\n\
    \                }\n                int ptr=last, prev_prefix=-1;\n          \
    \      for (int k=lo; k<hi; ++k) {\n                    int i=order[k], t=rank[i],\
    \ pred=-1;\n                    Wide best=0;\n                    if (linear)\
    \ relax(i,prefix(t),best,pred);\n                    else {\n                \
    \        const bool next_col = t>0 && a[i].col-columns[t-1]==1;\n            \
    \            relax(i,prefix(t-static_cast<int>(next_col)),best,pred);\n      \
    \                  if (next_col) relax(i,old_exact[t-1],best,pred);\n        \
    \                if (adjacent) {\n                            while (ptr<lo &&\
    \ a[i].col-a[order[ptr]].col>=2) {\n                                int j=order[ptr++];\n\
    \                                if (dp[j]>0) prev_prefix=better(prev_prefix,j);\n\
    \                            }\n                            relax(i,prev_prefix,best,pred);\n\
    \                            if (next_col && stamp[t-1]==lo) relax(i,prev_exact[t-1],best,pred);\n\
    \                        }\n                    }\n                    save(i,best,pred);\n\
    \                    if (dp[i]>0) key[i] = UWide(dp[i])+UWide(x)*UWide(row.extend)\n\
    \                                                     +UWide(a[i].col)*UWide(col.extend);\n\
    \                }\n                last=lo; lo=hi;\n            }\n        }\n\
    \        Result result{end<0 ? 0 : dp[end], {}};\n        if (restore) {\n   \
    \         for (; end>=0; end=parent[end]) result.anchor_ids.push_back(end);\n\
    \            std::reverse(result.anchor_ids.begin(),result.anchor_ids.end());\n\
    \        }\n        return result;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/SparseAffineChain.hpp
  requiredBy:
  - tests/sparse_affine_chain.cpp
  - benchmarks/sparse_affine_chain.cpp
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/SparseAffineChain.hpp
layout: document
title: "2\u5217\u306E\u5019\u88DC\u4F4D\u7F6E\u304B\u3089\u30AE\u30E3\u30C3\u30D7\u7F70\
  \u5247\u4ED8\u304D\u6700\u5927\u5F97\u70B9\u306E\u5897\u52A0\u5217\u3092\u9078\u3076"
---

## 問題

2列の対応候補として、座標と得点を持つ点 $ (x_i,y_i,w_i) $ が $R$ 個与えられる。両座標が狭義増加する順に点を選び、**得点の和から飛ばした位置の罰則を引いた値**を最大化する。

- 連続して選んだ点の間で、一方の列の位置を $g$ 個飛ばしたとする。その列の罰則は $g=0$ なら $0$、それ以外は $o+(g-1)e$。行と列で別々の $o,e$ を使い、両方の罰則を足す。
- 最初の点より前と最後の点より後に罰則はない。何も選ばないと得点は $0$。負の得点の点も、2つの長いギャップを防ぐ「つなぎ」として有用な場合がある。
- 候補にない組をマッチ・置換することはできない。全位置での置換を許す通常の文字列アラインメントなら [大域版](https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html)・[局所版](https://28q.github.io/eezCPLibrary/daily/string/LocalAffineAlignment.hpp.html) を使う。

## API

`eez::fast::SparseAffineChain` の `solve(anchors, row_gap, col_gap, restore=true)` が最大得点と選択した点の列を返す。

| 型・フィールド | 意味 |
| --- | --- |
| `Anchor{row,col,score}` | 座標は非負の `int64_t`、得点は符号付き `int64_t`。入力順は任意。重複座標も可。 |
| `Gap{open,extend}` | それぞれ一方の列の $o,e$。ともに非負の `int64_t`。 |
| `Result::score` | 最大得点（符号付き128ビット整数）。 |
| `Result::anchor_ids` | 最適な点列を入力時の0始まり番号で、選ぶ順に返す。`restore=false` なら空。 |

C++20、128ビット整数に対応するGCC/Clang向け。座標・罰則が負なら `std::invalid_argument`、点数が `INT_MAX` 以上なら `std::length_error`。全候補に正の得点がなければ空列を返す。

## 計算量と仕組み

時間 $O(R\log R)$、領域 $O(R)$（座標上限には依存しない）。各点で全先行点の寄与を試すと $O(R^2)$。

点 $p=(u,v)$ で終わる最適得点を $D(p)$ とする。現在の点 $(x,y)$ に移るとき、行・列ごとに「隣接」か「1個以上飛ばす」かの4通りに分ける。各場合の中で先行点の寄与順は $D(p)+e_xu+e_yv$ の大小順と一致する。2行以上前は列ごとの最大値と Fenwick 木の区間最大、直前の行は列ごとの最大値と走査中の累積最大から調べる。同じ行の点を先行点に入れない。各候補の実際の罰則と0（新しく開始）とを比較すればよい。

両軸とも $o=e$ なら隣接の場合も同じ一次式となり、Fenwick 木1本に簡約する。全点が同じ行または列なら最大得点の1点を選ぶ。ごく小さい入力は二重ループを使う。

## 使用例

~~~cpp
#include "fast/dp/SparseAffineChain.hpp"
#include <cassert>
int main() {
    using S = eez::fast::SparseAffineChain;
    std::vector<S::Anchor> a{ {0,0,10}, {2,2,10}, {1,1,-1}, {4,0,5} };
    auto r = S::solve(a, {10,1}, {10,1});
    // 0→2→1 は両軸とも連続。途中の -1 を払っても 10-1+10=19。
    assert(r.score == 19 && r.anchor_ids == std::vector<int>({0,2,1}));
}
~~~

## 速度の目安

`benchmarks/sparse_affine_chain.cpp` で、同一得点を返す符号付き64ビットの二重ループと比較（復元なし、ソート込み）。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、交互5回の中央値。入力と環境で比は変わる。

| 候補点数・分布 | 二重ループ | 本実装 |
| --- | ---: | ---: |
| 4,096・広く散った座標 | 39.98 ms | 1.39 ms |
| 4,096・座標が密集 | 27.61 ms | 1.37 ms |
| 4,096・両軸の罰則が線形 | 39.54 ms | 1.54 ms |
| 16・小さい入力 | 0.27 µs | 0.67 µs |

候補点を列の全位置対から生成する時間は含まない。候補が密なら、疎な入力についての利点は期待できない。
