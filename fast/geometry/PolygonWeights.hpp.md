---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/polygon_weights.cpp
    title: tests/polygon_weights.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/PolygonWeights.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/PolygonWeights.hpp
  bundledCode: "#line 2 \"fast/geometry/PolygonWeights.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/PolygonWeights.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <climits>\n#include <cstddef>\n\
    #include <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Queries use registered vertex IDs. Samples and vertices\
    \ are independent\n// multisets; equal sample coordinates do not merge their input\
    \ weights.\nclass PolygonWeights {\npublic:\n    using Wide = __int128_t;\n  \
    \  struct Point { std::int64_t x, y; };\n    struct Sample { Point p; std::int64_t\
    \ weight; };\n    struct Result { Wide inside, boundary, outside; };\n\nprivate:\n\
    \    struct Arc { Wide left = 0, open = 0; };\n    std::vector<Point> v_;\n  \
    \  std::vector<Wide> at_;\n    std::vector<Arc> edge_;\n    Wide total_ = 0;\n\
    \n    static bool less(Point a, Point b) {\n        return a.y != b.y ? a.y <\
    \ b.y : a.x < b.x;\n    }\n    static bool same(Point a, Point b) { return a.x\
    \ == b.x && a.y == b.y; }\n    static __uint128_t mag(Wide x) { return x < 0 ?\
    \ -x : x; }\n    static int turn(Point a, Point b, Point c) {\n        Wide x\
    \ = Wide(b.x)-a.x, y = Wide(b.y)-a.y;\n        Wide u = Wide(c.x)-a.x, v = Wide(c.y)-a.y;\n\
    \        auto p = mag(x)*mag(v), q = mag(y)*mag(u);\n        bool negp = p &&\
    \ ((x < 0) != (v < 0));\n        bool negq = q && ((y < 0) != (u < 0));\n    \
    \    if (negp != negq) return negp ? -1 : 1;\n        int d = int(p > q)-int(p\
    \ < q);\n        return negp ? -d : d;\n    }\n    static std::size_t index(int\
    \ i, int j) {\n        if (i < j) std::swap(i,j);\n        return std::size_t(std::uint64_t(i)*(i-1)/2+j);\n\
    \    }\n    void check(int i) const {\n        if (i < 0 || i >= int(v_.size()))\
    \ throw std::out_of_range(\"polygon vertex\");\n    }\n\n    // Height is y +\
    \ infinitesimal*x, preserving orientation. Sweep taller\n    // endpoints in height\
    \ order; all rays lie in the same open half-plane.\n    void build(const std::vector<Sample>&\
    \ samples) {\n        const int n = int(v_.size()), m = int(samples.size());\n\
    \        auto pt = [&](int i) { return i < n ? v_[i] : samples[i-n].p; };\n  \
    \      std::vector<int> order(n+m), rank(n+m), rays;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j) {\n            if\
    \ (same(pt(i),pt(j))) return i < j; // queries before insertions\n           \
    \ return less(pt(i),pt(j));\n        });\n        std::vector<Wide> tree;\n  \
    \      for (int a = 0; a < n; ++a) {\n            rays.clear();\n            for\
    \ (int i : order) {\n                if (less(v_[a],pt(i))) rays.push_back(i);\n\
    \                if (i >= n && same(v_[a],pt(i))) at_[a] += samples[i-n].weight;\n\
    \            }\n            auto before = [&](int i,int j) { return turn(v_[a],pt(i),pt(j))\
    \ > 0; };\n            std::sort(rays.begin(),rays.end(),before);\n          \
    \  int classes = 0, prev = -1;\n            for (int i : rays) {\n           \
    \     if (prev == -1 || before(prev,i)) ++classes;\n                rank[i] =\
    \ classes;\n                prev = i;\n            }\n            tree.assign(classes+1,0);\n\
    \            auto prefix = [&](int k) {\n                Wide s = 0;\n       \
    \         for (; k; k &= k-1) s += tree[k];\n                return s;\n     \
    \       };\n            Wide sum = 0;\n            for (int i : order) if (less(v_[a],pt(i)))\
    \ {\n                int k = rank[i];\n                if (i < n) {\n        \
    \            Wide through = prefix(k);\n                    edge_[index(a,i)]\
    \ = {sum-through,through-prefix(k-1)};\n                } else {\n           \
    \         Wide w = samples[i-n].weight;\n                    for (; k <= classes;\
    \ k += k & -k) tree[k] += w;\n                    sum += w;\n                }\n\
    \            }\n        }\n    }\n\n    template<class IDs>\n    Result simple(const\
    \ IDs& id, int orientation) const {\n        const int n = int(id.size());\n \
    \       Wide winding = 0, boundary = 0, perturb = 0;\n        for (int i = 0;\
    \ i < n; ++i) {\n            const int u = id[i ? i-1 : n-1], a = id[i], b = id[i+1\
    \ == n ? 0 : i+1];\n            const auto& arc = edge_[index(a,b)];\n       \
    \     const bool up = less(v_[a],v_[b]), incoming = less(v_[u],v_[a]);\n     \
    \       winding += up ? arc.left : -arc.left;\n            boundary += at_[a]+arc.open;\n\
    \            // Our half-open ray test equals winding after shifting the\n   \
    \         // sample infinitesimally to the right at fixed sheared height.\n  \
    \          bool into = up != (orientation > 0);\n            if (into) perturb\
    \ += arc.open;\n            if (incoming == up ? into : turn(v_[u],v_[a],v_[b])\
    \ == -orientation)\n                perturb += at_[a];\n        }\n        Wide\
    \ inside = orientation*winding-perturb;\n        return {inside,boundary,total_-inside-boundary};\n\
    \    }\n\npublic:\n    PolygonWeights(const std::vector<Point>& vertices, const\
    \ std::vector<Sample>& samples,\n                   std::size_t pair_budget =\
    \ 8'000'000) {\n        if (vertices.size() > INT_MAX/4 || samples.size() > INT_MAX/4)\n\
    \            throw std::length_error(\"polygon size\");\n        std::uint64_t\
    \ n = vertices.size(), pairs = n ? n*(n-1)/2 : 0;\n        if (pairs > pair_budget)\
    \ throw std::length_error(\"polygon pair budget\");\n        v_ = vertices;\n\
    \        at_.resize(n);\n        edge_.resize(pairs);\n        for (const auto&\
    \ s : samples) total_ += s.weight;\n        if (n) build(samples);\n    }\n\n\
    \    Result triangle(int a,int b,int c) const {\n        check(a); check(b); check(c);\n\
    \        std::array<int,3> id{a,b,c};\n        int t = turn(v_[a],v_[b],v_[c]);\n\
    \        if (t) return simple(id,t);\n        auto lt = [&](int i,int j) { return\
    \ less(v_[i],v_[j]); };\n        int i = *std::min_element(id.begin(),id.end(),lt);\n\
    \        int j = *std::max_element(id.begin(),id.end(),lt);\n        Wide s =\
    \ at_[i];\n        if (!same(v_[i],v_[j])) s += at_[j]+edge_[index(i,j)].open;\n\
    \        return {0,s,total_-s};\n    }\n\n    // Precondition: simple, nondegenerate\
    \ polygon. The first vertex is\n    // not repeated at the end. We do not test\
    \ simplicity.\n    Result polygon(const std::vector<int>& id) const {\n      \
    \  if (id.size() < 3) throw std::invalid_argument(\"short polygon\");\n      \
    \  if (id.size() > INT_MAX/4) throw std::length_error(\"polygon length\");\n \
    \       int n = int(id.size()), p = 0;\n        for (int i : id) check(i);\n \
    \       for (int i = 0; i < n; ++i) {\n            if (same(v_[id[i]],v_[id[(i+1)%n]]))\n\
    \                throw std::invalid_argument(\"zero edge\");\n            if (less(v_[id[i]],v_[id[p]]))\
    \ p = i;\n        }\n        int t = turn(v_[id[(p+n-1)%n]],v_[id[p]],v_[id[(p+1)%n]]);\n\
    \        if (!t) throw std::invalid_argument(\"degenerate polygon\");\n      \
    \  return simple(id,t);\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/PolygonWeights.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/PolygonWeights.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <climits>\n#include <cstddef>\n\
    #include <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Queries use registered vertex IDs. Samples and vertices\
    \ are independent\n// multisets; equal sample coordinates do not merge their input\
    \ weights.\nclass PolygonWeights {\npublic:\n    using Wide = __int128_t;\n  \
    \  struct Point { std::int64_t x, y; };\n    struct Sample { Point p; std::int64_t\
    \ weight; };\n    struct Result { Wide inside, boundary, outside; };\n\nprivate:\n\
    \    struct Arc { Wide left = 0, open = 0; };\n    std::vector<Point> v_;\n  \
    \  std::vector<Wide> at_;\n    std::vector<Arc> edge_;\n    Wide total_ = 0;\n\
    \n    static bool less(Point a, Point b) {\n        return a.y != b.y ? a.y <\
    \ b.y : a.x < b.x;\n    }\n    static bool same(Point a, Point b) { return a.x\
    \ == b.x && a.y == b.y; }\n    static __uint128_t mag(Wide x) { return x < 0 ?\
    \ -x : x; }\n    static int turn(Point a, Point b, Point c) {\n        Wide x\
    \ = Wide(b.x)-a.x, y = Wide(b.y)-a.y;\n        Wide u = Wide(c.x)-a.x, v = Wide(c.y)-a.y;\n\
    \        auto p = mag(x)*mag(v), q = mag(y)*mag(u);\n        bool negp = p &&\
    \ ((x < 0) != (v < 0));\n        bool negq = q && ((y < 0) != (u < 0));\n    \
    \    if (negp != negq) return negp ? -1 : 1;\n        int d = int(p > q)-int(p\
    \ < q);\n        return negp ? -d : d;\n    }\n    static std::size_t index(int\
    \ i, int j) {\n        if (i < j) std::swap(i,j);\n        return std::size_t(std::uint64_t(i)*(i-1)/2+j);\n\
    \    }\n    void check(int i) const {\n        if (i < 0 || i >= int(v_.size()))\
    \ throw std::out_of_range(\"polygon vertex\");\n    }\n\n    // Height is y +\
    \ infinitesimal*x, preserving orientation. Sweep taller\n    // endpoints in height\
    \ order; all rays lie in the same open half-plane.\n    void build(const std::vector<Sample>&\
    \ samples) {\n        const int n = int(v_.size()), m = int(samples.size());\n\
    \        auto pt = [&](int i) { return i < n ? v_[i] : samples[i-n].p; };\n  \
    \      std::vector<int> order(n+m), rank(n+m), rays;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j) {\n            if\
    \ (same(pt(i),pt(j))) return i < j; // queries before insertions\n           \
    \ return less(pt(i),pt(j));\n        });\n        std::vector<Wide> tree;\n  \
    \      for (int a = 0; a < n; ++a) {\n            rays.clear();\n            for\
    \ (int i : order) {\n                if (less(v_[a],pt(i))) rays.push_back(i);\n\
    \                if (i >= n && same(v_[a],pt(i))) at_[a] += samples[i-n].weight;\n\
    \            }\n            auto before = [&](int i,int j) { return turn(v_[a],pt(i),pt(j))\
    \ > 0; };\n            std::sort(rays.begin(),rays.end(),before);\n          \
    \  int classes = 0, prev = -1;\n            for (int i : rays) {\n           \
    \     if (prev == -1 || before(prev,i)) ++classes;\n                rank[i] =\
    \ classes;\n                prev = i;\n            }\n            tree.assign(classes+1,0);\n\
    \            auto prefix = [&](int k) {\n                Wide s = 0;\n       \
    \         for (; k; k &= k-1) s += tree[k];\n                return s;\n     \
    \       };\n            Wide sum = 0;\n            for (int i : order) if (less(v_[a],pt(i)))\
    \ {\n                int k = rank[i];\n                if (i < n) {\n        \
    \            Wide through = prefix(k);\n                    edge_[index(a,i)]\
    \ = {sum-through,through-prefix(k-1)};\n                } else {\n           \
    \         Wide w = samples[i-n].weight;\n                    for (; k <= classes;\
    \ k += k & -k) tree[k] += w;\n                    sum += w;\n                }\n\
    \            }\n        }\n    }\n\n    template<class IDs>\n    Result simple(const\
    \ IDs& id, int orientation) const {\n        const int n = int(id.size());\n \
    \       Wide winding = 0, boundary = 0, perturb = 0;\n        for (int i = 0;\
    \ i < n; ++i) {\n            const int u = id[i ? i-1 : n-1], a = id[i], b = id[i+1\
    \ == n ? 0 : i+1];\n            const auto& arc = edge_[index(a,b)];\n       \
    \     const bool up = less(v_[a],v_[b]), incoming = less(v_[u],v_[a]);\n     \
    \       winding += up ? arc.left : -arc.left;\n            boundary += at_[a]+arc.open;\n\
    \            // Our half-open ray test equals winding after shifting the\n   \
    \         // sample infinitesimally to the right at fixed sheared height.\n  \
    \          bool into = up != (orientation > 0);\n            if (into) perturb\
    \ += arc.open;\n            if (incoming == up ? into : turn(v_[u],v_[a],v_[b])\
    \ == -orientation)\n                perturb += at_[a];\n        }\n        Wide\
    \ inside = orientation*winding-perturb;\n        return {inside,boundary,total_-inside-boundary};\n\
    \    }\n\npublic:\n    PolygonWeights(const std::vector<Point>& vertices, const\
    \ std::vector<Sample>& samples,\n                   std::size_t pair_budget =\
    \ 8'000'000) {\n        if (vertices.size() > INT_MAX/4 || samples.size() > INT_MAX/4)\n\
    \            throw std::length_error(\"polygon size\");\n        std::uint64_t\
    \ n = vertices.size(), pairs = n ? n*(n-1)/2 : 0;\n        if (pairs > pair_budget)\
    \ throw std::length_error(\"polygon pair budget\");\n        v_ = vertices;\n\
    \        at_.resize(n);\n        edge_.resize(pairs);\n        for (const auto&\
    \ s : samples) total_ += s.weight;\n        if (n) build(samples);\n    }\n\n\
    \    Result triangle(int a,int b,int c) const {\n        check(a); check(b); check(c);\n\
    \        std::array<int,3> id{a,b,c};\n        int t = turn(v_[a],v_[b],v_[c]);\n\
    \        if (t) return simple(id,t);\n        auto lt = [&](int i,int j) { return\
    \ less(v_[i],v_[j]); };\n        int i = *std::min_element(id.begin(),id.end(),lt);\n\
    \        int j = *std::max_element(id.begin(),id.end(),lt);\n        Wide s =\
    \ at_[i];\n        if (!same(v_[i],v_[j])) s += at_[j]+edge_[index(i,j)].open;\n\
    \        return {0,s,total_-s};\n    }\n\n    // Precondition: simple, nondegenerate\
    \ polygon. The first vertex is\n    // not repeated at the end. We do not test\
    \ simplicity.\n    Result polygon(const std::vector<int>& id) const {\n      \
    \  if (id.size() < 3) throw std::invalid_argument(\"short polygon\");\n      \
    \  if (id.size() > INT_MAX/4) throw std::length_error(\"polygon length\");\n \
    \       int n = int(id.size()), p = 0;\n        for (int i : id) check(i);\n \
    \       for (int i = 0; i < n; ++i) {\n            if (same(v_[id[i]],v_[id[(i+1)%n]]))\n\
    \                throw std::invalid_argument(\"zero edge\");\n            if (less(v_[id[i]],v_[id[p]]))\
    \ p = i;\n        }\n        int t = turn(v_[id[(p+n-1)%n]],v_[id[p]],v_[id[(p+1)%n]]);\n\
    \        if (!t) throw std::invalid_argument(\"degenerate polygon\");\n      \
    \  return simple(id,t);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/PolygonWeights.hpp
  requiredBy:
  - tests/polygon_weights.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp
documentation_of: fast/geometry/PolygonWeights.hpp
layout: document
title: "\u591A\u89D2\u5F62\u5185\u30FB\u5883\u754C\u30FB\u5916\u306E\u70B9\u306E\u91CD\
  \u307F\u548C\uFF08\u767B\u9332\u9802\u70B9\uFF09"
---

点と重みを固定し、事前登録した頂点で作る多角形に対し、厳密な内部・境界・外部の重み和を求める。外部も含めて三つの範疇は排他的。負の重みもそのまま加算する。

## API

`eez::fast::PolygonWeights(vertices,samples,pair_budget=8'000'000)`。`Point{x,y}` と `Sample{point,weight}` は座標・重みが符号付き 64 bit。サンプルは多重集合で同じ座標でも一つずつ数える。頂点 ID も同じ座標に複数登録できるが、問い合わせ内で連続する同座標には制約がある。

- `triangle(a,b,c)`: 入力順が時計回り・反時計回りどちらでもよい。退化していれば内側はなく、三点を含む最小の閉線分（全て一致すれば一点）が境界。重複 ID 可。
- `polygon(ids)`: 始点を末尾に繰り返さない、単純で非退化な多角形（穴なし）。凸・凹、時計回り・反時計回り、辺途中の共線頂点に対応する。自己交差等の単純性は検査しない。未登録点を頂点にしたり、点を更新したりする操作は不可。
- 結果は `inside,boundary,outside` の符号付き 128 bit。座標差は最大 $$2^{64}-1$$。外積の符号は差を直接作らず、二つの積の符号と符号なし 128 bit の絶対値を比較して得る。内部の重み和も 128 bit。
- 頂点数・サンプル数・多角形長は各 `INT_MAX/4` 以下。頂点数が $$n$$ のとき登録ペア数 $$n(n-1)/2$$ が `pair_budget` を超えたら `std::length_error`（バイト数上限ではない）。不正な ID は `std::out_of_range`、多角形の頂点数不足や長さ 0 の辺などは `std::invalid_argument`。

```cpp
#include "fast/geometry/PolygonWeights.hpp"
#include <cassert>
int main(){
    using P=eez::fast::PolygonWeights;
    P p({ {0,0},{4,0},{0,4} }, { { {1,1},5 }, { {2,2},-3 }, { {5,0},7 } });
    auto q=p.triangle(2,1,0);
    assert(q.inside==5 && q.boundary==-3 && q.outside==7);
}
```

## 仕組みと計算量

高さを $$y+\varepsilon x$$（$$\varepsilon$$ は正の無限小）の辞書順で扱う。これは元の向きを変えず、異なる点の高さを狭義に区別する。低い頂点を固定し、高い側のサンプルと頂点を傾き順で圧縮する。高さ順にサンプルを挿入し、Fenwick 木で各頂点対の左側の帯内、同じ傾きの開線分上を集計する。同座標で頂点を処理してからサンプルを挿入するので端点は開線分に含まれない。端点の重みは別に保存する。

各辺の符号付き左側和を足すと、サンプルを同じ剪断高さのまま右へ無限小だけ動かしたときの巻き数が得られる。境界上のサンプルのうち、移動して内側に入るものを巻き数から除く。開辺上は辺の上下方向と周回方向で判定し、頂点では前後の辺が同方向なら通過辺と同様、上下方向が反転するなら局所的な凹角側で判定する。境界の重みは開辺和と頂点和を一度ずつ足し、外側は全重みからほか二つを引く。高さ最小の頂点での外積符号から周回方向が分かる。

頂点 $$n$$、サンプル $$m$$ に対し、$$n>0$$ の前処理 $$O(n(n+m)\log(n+m))$$、保持 $$O(n^2)$$、構築時追加 $$O(n+m)$$。頂点がなければ、重みの合計だけを $$O(m)$$ 時間・$$O(1)$$ 追加領域で計算する（両方空なら定数時間）。三角形は $$O(1)$$、頂点 $$k$$ 個の多角形は $$O(k)$$。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行中央値。500 頂点・500 サンプル・2 万問では、乱数三角形が構築 0.0518 秒＋照会 0.00614 秒、直接走査 0.261 秒。共線・重複のある例は 0.0219 秒＋0.00487 秒対 0.274 秒、両周回の凹六角形は 0.0459 秒＋0.00423 秒対 0.435 秒（約 5.4 MiB）。全て三分類の重み和を直接照合した。8 頂点・8 サンプルで一問なら構築 12.5 µs 対直接 0.411 µs。1,500 頂点・1,500 サンプル・1 万問も構築 0.621 秒＋照会 0.0293 秒対直接 0.458 秒（約 36 MiB）で、照会数が少なければ直接法が有利。

[Library Checker: Count Points in Triangle](https://judge.yosupo.jp/problem/count_points_in_triangle) の 10 公式ケースをローカル照合。公式は重み 1 の厳密な三角形内部のみ。境界・外部・符号付き重み・凹多角形は独立走査で検証する。
