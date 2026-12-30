---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/rectangle_coverage.cpp
    title: tests/rectangle_coverage.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/RectangleCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/RectangleCoverage.hpp
  bundledCode: "#line 2 \"fast/geometry/RectangleCoverage.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/RectangleCoverage.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::coverage {\n\nstruct Rectangle { std::int64_t xl, yl, xr,\
    \ yr; };\nstruct Measure { __uint128_t area = 0, perimeter = 0; };\nstruct Profile\
    \ {\n    std::vector<Measure> at_least; // entry i means depth >= i+1\n    int\
    \ peak = 0;\n    std::optional<std::pair<std::int64_t, std::int64_t>> witness;\n\
    };\n\nnamespace detail {\ninline std::uint64_t gap(std::int64_t a, std::int64_t\
    \ b) {\n    return std::uint64_t(b) - std::uint64_t(a); // a <= b\n}\nstruct Cell\
    \ {\n    std::uint64_t length = 0;\n    int runs = 0;\n    bool left = false,\
    \ right = false;\n};\nstruct Node { int low = 0, high = 0, add = 0; };\n\n// Compact\
    \ preorder tree of elementary y-intervals. At each node store\n// superlevel sets\
    \ for low+1,...,low+k, never absolute levels.\n// A uniform shift then needs no\
    \ change to those k cells.\nclass Sweep {\n    const std::vector<std::int64_t>&\
    \ y_;\n    int k_, count_;\n    std::vector<Node> node_;\n    std::vector<Cell>\
    \ cell_;\n\n    Cell read(int i, int l, int r, int t) const {\n        const int\
    \ j = t - node_[i].low;\n        if (j <= 0) return {gap(y_[l], y_[r]), 1, true,\
    \ true};\n        return cell_[std::size_t(i)*k_+j-1];\n    }\n    void shift(int\
    \ i, int d) {\n        node_[i].low += d;\n        node_[i].high += d;\n     \
    \   node_[i].add += d;\n    }\n    void change(int i, int l, int r, int a, int\
    \ b, int d) {\n        if (a <= l && r <= b) { shift(i, d); return; }\n      \
    \  int m = (l+r)/2, x = i+1, z = i+2*(m-l);\n        auto& n = node_[i];\n   \
    \     if (n.add) {\n            shift(x, n.add); shift(z, n.add); n.add = 0;\n\
    \        }\n        if (a < m) change(x, l, m, a, b, d);\n        if (m < b) change(z,\
    \ m, r, a, b, d);\n        n.low = std::min(node_[x].low, node_[z].low);\n   \
    \     n.high = std::max(node_[x].high, node_[z].high);\n        for (int j = 0;\
    \ j < k_; ++j) {\n            int t = n.low+1+j;\n            Cell p = read(x,\
    \ l, m, t), q = read(z, m, r, t);\n            cell_[std::size_t(i)*k_+j] = {\n\
    \                p.length+q.length, p.runs+q.runs-int(p.right && q.left), p.left,\
    \ q.right\n            };\n        }\n    }\n\npublic:\n    Sweep(const std::vector<std::int64_t>&\
    \ y, int k)\n        : y_(y), k_(k), count_(int(y.size())-1), node_(2*count_-1),\n\
    \          cell_(node_.size()*k) {}\n\n    Cell get(int j) const { return read(0,\
    \ 0, count_, j+1); }\n    void change(int a, int b, int d) { change(0, 0, count_,\
    \ a, b, d); }\n    int peak() const { return node_[0].high; }\n    std::int64_t\
    \ first_peak() const {\n        int i = 0, l = 0, r = count_;\n        while (r-l\
    \ > 1) {\n            int m = (l+r)/2, x = i+1, z = i+2*(m-l);\n            //\
    \ Ancestor and current shifts are common to both children.\n            if (node_[x].high\
    \ >= node_[z].high) { i = x; r = m; }\n            else { i = z; l = m; }\n  \
    \      }\n        return y_[l];\n    }\n};\n} // namespace detail\n\n// Half-open\
    \ rectangles. The budget counts result entries and stored\n// superlevel cells;\
    \ it is not a byte limit for the whole sweep.\ninline Profile analyze(const std::vector<Rectangle>&\
    \ rect, int levels = 1,\n                       std::size_t budget = 8'000'000)\
    \ {\n    if (levels < 0) throw std::invalid_argument(\"negative threshold count\"\
    );\n    if (rect.size() > INT_MAX/4 || std::size_t(levels) > budget)\n       \
    \ throw std::length_error(\"rectangle coverage limit\");\n    std::vector<std::int64_t>\
    \ y;\n    y.reserve(2*rect.size());\n    for (auto [a,b,c,d] : rect) {\n     \
    \   if (a > c || b > d) throw std::invalid_argument(\"inverted rectangle\");\n\
    \        if (a < c && b < d) { y.push_back(b); y.push_back(d); }\n    }\n    const\
    \ int k = std::min(levels, int(y.size()/2));\n    std::sort(y.begin(), y.end());\n\
    \    y.erase(std::unique(y.begin(), y.end()), y.end());\n    if (k && (2*y.size()-3)\
    \ > (budget-std::size_t(levels))/k)\n        throw std::length_error(\"rectangle\
    \ coverage budget\");\n    Profile ans;\n    ans.at_least.resize(levels);\n  \
    \  if (y.empty()) return ans;\n\n    struct Corner { std::int64_t x; int j, delta;\
    \ };\n    std::vector<Corner> event;\n    event.reserve(4*rect.size());\n    for\
    \ (auto [a,b,c,d] : rect) if (a < c && b < d) {\n        int l = int(std::lower_bound(y.begin(),\
    \ y.end(), b)-y.begin());\n        int r = int(std::lower_bound(y.begin(), y.end(),\
    \ d)-y.begin());\n        event.push_back({a,l,1}); event.push_back({a,r,-1});\n\
    \        event.push_back({c,l,-1}); event.push_back({c,r,1});\n    }\n    std::sort(event.begin(),\
    \ event.end(), [](Corner a, Corner b) {\n        return a.x < b.x || (a.x == b.x\
    \ && a.j < b.j);\n    });\n\n    detail::Sweep s(y,k);\n    std::vector<std::uint64_t>\
    \ before(k);\n    for (std::size_t i = 0; i < event.size();) {\n        const\
    \ auto x = event[i].x;\n        int delta = 0;\n        // Apply each nonempty\
    \ y-span's NET change once. At t>1, adding\n        // starts before removing\
    \ ends would introduce phantom boundaries.\n        do {\n            const int\
    \ l = event[i].j;\n            do { delta += event[i++].delta; }\n           \
    \ while (i < event.size() && event[i].x == x && event[i].j == l);\n          \
    \  if (!delta) continue;\n            for (int j = 0; j < k; ++j) before[j] =\
    \ s.get(j).length;\n            s.change(l, event[i].j, delta);\n            for\
    \ (int j = 0; j < k; ++j) {\n                const auto now = s.get(j).length;\n\
    \                ans.at_least[j].perimeter += now > before[j] ? now-before[j]\
    \ : before[j]-now;\n            }\n        } while (i < event.size() && event[i].x\
    \ == x);\n        if (i == event.size()) break;\n        if (s.peak() > ans.peak)\
    \ {\n            ans.peak = s.peak();\n            ans.witness = {x, s.first_peak()};\n\
    \        }\n        const __uint128_t w = detail::gap(x, event[i].x);\n      \
    \  for (int j = 0; j < k; ++j) {\n            const auto f = s.get(j);\n     \
    \       ans.at_least[j].area += w * f.length;\n            ans.at_least[j].perimeter\
    \ += w * 2 * f.runs;\n        }\n    }\n    return ans;\n}\n} // namespace eez::fast::coverage\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/RectangleCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/RectangleCoverage.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::coverage {\n\nstruct Rectangle { std::int64_t xl, yl, xr,\
    \ yr; };\nstruct Measure { __uint128_t area = 0, perimeter = 0; };\nstruct Profile\
    \ {\n    std::vector<Measure> at_least; // entry i means depth >= i+1\n    int\
    \ peak = 0;\n    std::optional<std::pair<std::int64_t, std::int64_t>> witness;\n\
    };\n\nnamespace detail {\ninline std::uint64_t gap(std::int64_t a, std::int64_t\
    \ b) {\n    return std::uint64_t(b) - std::uint64_t(a); // a <= b\n}\nstruct Cell\
    \ {\n    std::uint64_t length = 0;\n    int runs = 0;\n    bool left = false,\
    \ right = false;\n};\nstruct Node { int low = 0, high = 0, add = 0; };\n\n// Compact\
    \ preorder tree of elementary y-intervals. At each node store\n// superlevel sets\
    \ for low+1,...,low+k, never absolute levels.\n// A uniform shift then needs no\
    \ change to those k cells.\nclass Sweep {\n    const std::vector<std::int64_t>&\
    \ y_;\n    int k_, count_;\n    std::vector<Node> node_;\n    std::vector<Cell>\
    \ cell_;\n\n    Cell read(int i, int l, int r, int t) const {\n        const int\
    \ j = t - node_[i].low;\n        if (j <= 0) return {gap(y_[l], y_[r]), 1, true,\
    \ true};\n        return cell_[std::size_t(i)*k_+j-1];\n    }\n    void shift(int\
    \ i, int d) {\n        node_[i].low += d;\n        node_[i].high += d;\n     \
    \   node_[i].add += d;\n    }\n    void change(int i, int l, int r, int a, int\
    \ b, int d) {\n        if (a <= l && r <= b) { shift(i, d); return; }\n      \
    \  int m = (l+r)/2, x = i+1, z = i+2*(m-l);\n        auto& n = node_[i];\n   \
    \     if (n.add) {\n            shift(x, n.add); shift(z, n.add); n.add = 0;\n\
    \        }\n        if (a < m) change(x, l, m, a, b, d);\n        if (m < b) change(z,\
    \ m, r, a, b, d);\n        n.low = std::min(node_[x].low, node_[z].low);\n   \
    \     n.high = std::max(node_[x].high, node_[z].high);\n        for (int j = 0;\
    \ j < k_; ++j) {\n            int t = n.low+1+j;\n            Cell p = read(x,\
    \ l, m, t), q = read(z, m, r, t);\n            cell_[std::size_t(i)*k_+j] = {\n\
    \                p.length+q.length, p.runs+q.runs-int(p.right && q.left), p.left,\
    \ q.right\n            };\n        }\n    }\n\npublic:\n    Sweep(const std::vector<std::int64_t>&\
    \ y, int k)\n        : y_(y), k_(k), count_(int(y.size())-1), node_(2*count_-1),\n\
    \          cell_(node_.size()*k) {}\n\n    Cell get(int j) const { return read(0,\
    \ 0, count_, j+1); }\n    void change(int a, int b, int d) { change(0, 0, count_,\
    \ a, b, d); }\n    int peak() const { return node_[0].high; }\n    std::int64_t\
    \ first_peak() const {\n        int i = 0, l = 0, r = count_;\n        while (r-l\
    \ > 1) {\n            int m = (l+r)/2, x = i+1, z = i+2*(m-l);\n            //\
    \ Ancestor and current shifts are common to both children.\n            if (node_[x].high\
    \ >= node_[z].high) { i = x; r = m; }\n            else { i = z; l = m; }\n  \
    \      }\n        return y_[l];\n    }\n};\n} // namespace detail\n\n// Half-open\
    \ rectangles. The budget counts result entries and stored\n// superlevel cells;\
    \ it is not a byte limit for the whole sweep.\ninline Profile analyze(const std::vector<Rectangle>&\
    \ rect, int levels = 1,\n                       std::size_t budget = 8'000'000)\
    \ {\n    if (levels < 0) throw std::invalid_argument(\"negative threshold count\"\
    );\n    if (rect.size() > INT_MAX/4 || std::size_t(levels) > budget)\n       \
    \ throw std::length_error(\"rectangle coverage limit\");\n    std::vector<std::int64_t>\
    \ y;\n    y.reserve(2*rect.size());\n    for (auto [a,b,c,d] : rect) {\n     \
    \   if (a > c || b > d) throw std::invalid_argument(\"inverted rectangle\");\n\
    \        if (a < c && b < d) { y.push_back(b); y.push_back(d); }\n    }\n    const\
    \ int k = std::min(levels, int(y.size()/2));\n    std::sort(y.begin(), y.end());\n\
    \    y.erase(std::unique(y.begin(), y.end()), y.end());\n    if (k && (2*y.size()-3)\
    \ > (budget-std::size_t(levels))/k)\n        throw std::length_error(\"rectangle\
    \ coverage budget\");\n    Profile ans;\n    ans.at_least.resize(levels);\n  \
    \  if (y.empty()) return ans;\n\n    struct Corner { std::int64_t x; int j, delta;\
    \ };\n    std::vector<Corner> event;\n    event.reserve(4*rect.size());\n    for\
    \ (auto [a,b,c,d] : rect) if (a < c && b < d) {\n        int l = int(std::lower_bound(y.begin(),\
    \ y.end(), b)-y.begin());\n        int r = int(std::lower_bound(y.begin(), y.end(),\
    \ d)-y.begin());\n        event.push_back({a,l,1}); event.push_back({a,r,-1});\n\
    \        event.push_back({c,l,-1}); event.push_back({c,r,1});\n    }\n    std::sort(event.begin(),\
    \ event.end(), [](Corner a, Corner b) {\n        return a.x < b.x || (a.x == b.x\
    \ && a.j < b.j);\n    });\n\n    detail::Sweep s(y,k);\n    std::vector<std::uint64_t>\
    \ before(k);\n    for (std::size_t i = 0; i < event.size();) {\n        const\
    \ auto x = event[i].x;\n        int delta = 0;\n        // Apply each nonempty\
    \ y-span's NET change once. At t>1, adding\n        // starts before removing\
    \ ends would introduce phantom boundaries.\n        do {\n            const int\
    \ l = event[i].j;\n            do { delta += event[i++].delta; }\n           \
    \ while (i < event.size() && event[i].x == x && event[i].j == l);\n          \
    \  if (!delta) continue;\n            for (int j = 0; j < k; ++j) before[j] =\
    \ s.get(j).length;\n            s.change(l, event[i].j, delta);\n            for\
    \ (int j = 0; j < k; ++j) {\n                const auto now = s.get(j).length;\n\
    \                ans.at_least[j].perimeter += now > before[j] ? now-before[j]\
    \ : before[j]-now;\n            }\n        } while (i < event.size() && event[i].x\
    \ == x);\n        if (i == event.size()) break;\n        if (s.peak() > ans.peak)\
    \ {\n            ans.peak = s.peak();\n            ans.witness = {x, s.first_peak()};\n\
    \        }\n        const __uint128_t w = detail::gap(x, event[i].x);\n      \
    \  for (int j = 0; j < k; ++j) {\n            const auto f = s.get(j);\n     \
    \       ans.at_least[j].area += w * f.length;\n            ans.at_least[j].perimeter\
    \ += w * 2 * f.runs;\n        }\n    }\n    return ans;\n}\n} // namespace eez::fast::coverage\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/RectangleCoverage.hpp
  requiredBy:
  - tests/rectangle_coverage.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-area-of-union-of-rectangles.test.cpp
documentation_of: fast/geometry/RectangleCoverage.hpp
layout: document
title: "\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u306E\u88AB\u8986\u500B\u6570\u5225\u306E\
  \u9762\u7A4D\u30FB\u5468\u9577"
---

軸平行長方形について、被覆数がしきい値以上の領域の面積と周長をまとめて求める。最大被覆数と、それを達成する座標も返す。

## API

名前空間は `eez::fast::coverage`。`Rectangle{xl,yl,xr,yr}` は符号付き 64 bit 座標、範囲は $$[xl,xr)\times[yl,yr)$$。同じ長方形も入力ごとに一枚として数える。幅・高さが 0 のものは無視し、逆転した区間は `std::invalid_argument`。

- `analyze(rect,levels=1,budget=8'000'000)`: `at_least[i]` が被覆数 $$i+1$$ 以上の `area` と `perimeter`（ともに符号なし 128 bit）。存在しない高いしきい値は 0。穴の境界も周長に含める。角で触れるだけの場合に長さは発生しない。
- `peak` は指定したしきい値数とは独立な最大被覆数、`witness` は最大を達成する $$(x,y)$$ の辞書順最小点。正面積の長方形がなければ 0 と `nullopt`。`levels=0` なら面積・周長を省略して最大値だけを求める。
- 負の `levels` は `std::invalid_argument`。長方形数が `INT_MAX/4` より大きい場合、または下記のセル予算を超える場合は `std::length_error`。正面積の長方形数 $$m$$、異なる $$y$$ 座標数 $$U$$、$$k=\min(m,\texttt{levels})$$ について、結果の $$\texttt{levels}$$ 個と区間木の $$k(2U-3)$$ セルを数える（木が空なら後者は 0）。これはバイト数上限ではない。

```cpp
#include "fast/geometry/RectangleCoverage.hpp"
#include <cassert>
int main(){
    using namespace eez::fast::coverage;
    auto p=analyze({ {0,0,2,2},{1,0,3,2} },2);
    assert(p.peak==2 && p.witness && p.witness->first==1 && p.witness->second==0);
    assert(p.at_least[0].area==6 && p.at_least[0].perimeter==10);
    assert(p.at_least[1].area==2 && p.at_least[1].perimeter==6);
}
```

## 仕組みと範囲

$$x$$ 方向に掃引。正幅のスラブ内では断面の長さ×幅が面積、断面の連結区間数×2×幅が水平境界の長さ。$$x$$ が変わる面の縦境界は、しきい値を満たす直前・直後の断面の対称差の長さになる。

同じ $$x$$ の始点・終点をまとめ、$$y$$ の差分イベントを累積して**正味の変化量**が一定の互いに素な区間へ分割する。一つの区間内ではしきい値集合が増えるか減るかの一方だけなので、更新前後の断面長の差の絶対値がその区間の対称差。区間ごとの寄与は重ならない。始点を先に足して終点を後で引く方法だと、隣接する同形長方形の交代時などに一時的な深さ 2 が生じるが、本実装では全イベントを反映後の正幅スラブだけから最大値を採用する。

区間木は最小被覆 $$c$$ に相対的な $$c+1,\ldots,c+k$$ の長さ・連結区間数・端の状態を持つ。区間一様加算では相対表は変わらず、親を作るときは子の最小値との差で添字をずらし、接する連結区間を統合する。最大被覆も保存しているので、スラブの最初の最大点は左端から探せる。

符号付き両極端の差は最大 $$2^{64}-1$$ で、差分を符号なし 64 bit に保持する。面積は外接箱の面積以下で $$2^{128}$$ 未満。各しきい値の境界は入力長方形の境界の部分集合なので周長は入力全周長の和以下、個数制限の下で $$2^{96}$$ 未満。積と総和は符号なし 128 bit。入力数 $$n$$ で時間 $$O(n(k+1)\log n+\texttt{levels})$$、空間 $$O(n+kU+\texttt{levels})$$。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行中央値。乱数 160 枚×4 回、しきい値 3 では 0.447 ms 対、圧縮格子 70.8 ms（全出力一致）。面積だけの専用法は 0.235 ms。乱数 20 万枚ではしきい値 1 が 0.471 秒／47.2 MiB、3 が 0.765 秒／68.7 MiB。面積のみの専用法は 0.333 秒。20 万枚の交代する二重ストライプで深さ 2 までの面積・周長と最大点を閉形式で確認した。しきい値 3 の中央値は 0.0273 秒／約 37 MiB（面積のみ 0.0229 秒）。メモリは比較用バッファ込み。

[Library Checker: Area of Union of Rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) の 21 公式ケースをローカル照合。公式はしきい値 1 の面積だけ。周長、複数しきい値、最大値と座標は独立格子テストで確認する。
