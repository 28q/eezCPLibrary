---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/gallai_edmonds.cpp
    title: tests/gallai_edmonds.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp
    title: verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/GallaiEdmonds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/GallaiEdmonds.hpp
  bundledCode: "#line 2 \"fast/graph/GallaiEdmonds.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/GallaiEdmonds.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Maximum-cardinality\
    \ matching, tight Tutte barrier and sensitivity to a\n// single missing or additional\
    \ vertex. Edges retain their input IDs.\nclass GallaiEdmonds {\npublic:\n    enum\
    \ class Region { D, A, C };\nprivate:\n    using List = std::vector<int>;\n  \
    \  using Edge = std::pair<int,int>;\n    struct Matching {\n        List mate,\
    \ id;\n        explicit Matching(int n) : mate(n, -1), id(n, -1) {}\n        void\
    \ pair(int a, int b, int e) {\n            mate[a] = b;\n            mate[b] =\
    \ a;\n            id[a] = id[b] = e;\n        }\n        List edges(int omit =\
    \ -1) const {\n            List ans;\n            for (int i = 0; i < int(mate.size());\
    \ ++i)\n                if (i < mate[i] && i != omit && mate[i] != omit)\n   \
    \                 ans.push_back(id[i]);\n            return ans;\n        }\n\
    \    };\n\n    int n_, size_ = 0, odd_ = 0;\n    Matching m_;\n    List pred_,\
    \ via_, part_;\n    std::vector<Region> kind_;\n\n    void check(int x) const\
    \ {\n        if (x < 0 || x >= n_) throw std::out_of_range(\"GallaiEdmonds: vertex\"\
    );\n    }\n\n    // Flip an even alternating path. Blossom contractions redirect\
    \ predecessor\n    // pointers so that starting at any outer vertex works without\
    \ expansion.\n    void uncover(Matching& m, int x) const {\n        int y = m.mate[x];\n\
    \        while (y >= 0) {\n            int v = pred_[y], next = m.mate[v];\n \
    \           m.pair(y, v, via_[y]);\n            y = next;\n        }\n       \
    \ m.mate[x] = m.id[x] = -1;\n    }\n\n    bool search(const std::vector<std::vector<Edge>>&\
    \ adj) {\n        List base(n_), root(n_, -1), queue;\n        std::iota(base.begin(),\
    \ base.end(), 0);\n        pred_.assign(n_, -1);\n        via_.assign(n_, -1);\n\
    \        auto outer = [&](int x, int r) {\n            root[x] = r;\n        \
    \    queue.push_back(x);\n        };\n        for (int i = 0; i < n_; ++i) if\
    \ (m_.mate[i] < 0) outer(i, i);\n\n        List marked(n_, -1);\n        int epoch\
    \ = 0;\n        auto meet = [&](int x, int y) {\n            ++epoch;\n      \
    \      for (int a = base[x];; a = base[pred_[m_.mate[a]]]) {\n               \
    \ marked[a] = epoch;\n                if (m_.mate[a] < 0) break;\n           \
    \ }\n            int b = base[y];\n            while (marked[b] != epoch) b =\
    \ base[pred_[m_.mate[b]]];\n            return b;\n        };\n        // Move\
    \ toward common base b. For a former inner vertex its even\n        // route uses\
    \ the edge x-child in the opposite arm of the cycle.\n        auto arm = [&](int\
    \ x, int child, int edge, int b) {\n            while (base[x] != b) {\n     \
    \           int y = m_.mate[x];\n                marked[base[x]] = marked[base[y]]\
    \ = epoch;\n                pred_[x] = child;\n                via_[x] = edge;\n\
    \                child = y;\n                edge = via_[y];\n               \
    \ x = pred_[y];\n            }\n        };\n\n        for (int h = 0; h < int(queue.size());\
    \ ++h) {\n            int x = queue[h];\n            for (auto [y,e] : adj[x])\
    \ {\n                if (base[x] == base[y] || m_.mate[x] == y) continue;\n  \
    \              if (root[y] < 0) {\n                    if (pred_[y] >= 0) continue;\
    \ // already inner\n                    pred_[y] = x;\n                    via_[y]\
    \ = e;\n                    outer(m_.mate[y], root[x]);\n                } else\
    \ if (root[x] != root[y]) {\n                    uncover(m_, x);\n           \
    \         uncover(m_, y);\n                    m_.pair(x, y, e);\n           \
    \         return true;\n                } else {\n                    int b =\
    \ meet(x,y);\n                    ++epoch;\n                    arm(x, y, e, b);\n\
    \                    arm(y, x, e, b);\n                    for (int i = 0; i <\
    \ n_; ++i) if (marked[base[i]] == epoch) {\n                        base[i] =\
    \ b;\n                        if (root[i] < 0) outer(i, root[x]);\n          \
    \          }\n                }\n            }\n        }\n\n        // Every\
    \ outer block is odd, and none touch an outer block or an\n        // unreached\
    \ vertex. The inner vertices form a tight barrier.\n        List index(n_, -1);\n\
    \        part_.assign(n_, -1);\n        kind_.assign(n_, Region::C);\n       \
    \ for (int x = 0; x < n_; ++x) {\n            if (root[x] >= 0) {\n          \
    \      kind_[x] = Region::D;\n                int& a = index[base[x]];\n     \
    \           if (a < 0) a = odd_++;\n                part_[x] = a;\n          \
    \  } else if (pred_[x] >= 0) kind_[x] = Region::A;\n        }\n        return\
    \ false;\n    }\n\npublic:\n    GallaiEdmonds(int n, const std::vector<Edge>&\
    \ edges) : n_(n), m_(std::max(0,n)) {\n        if (n < 0) throw std::invalid_argument(\"\
    GallaiEdmonds: vertex count\");\n        if (edges.size() > INT_MAX) throw std::length_error(\"\
    GallaiEdmonds: edges\");\n        std::vector<std::vector<Edge>> adj(n);\n   \
    \     for (int e = 0; e < int(edges.size()); ++e) {\n            auto [u,v] =\
    \ edges[e];\n            check(u);\n            check(v);\n            if (u ==\
    \ v) continue;\n            adj[u].emplace_back(v,e);\n            adj[v].emplace_back(u,e);\n\
    \            if (m_.mate[u] < 0 && m_.mate[v] < 0) {\n                m_.pair(u,v,e);\n\
    \                ++size_;\n            }\n        }\n        while (search(adj))\
    \ ++size_;\n    }\n\n    int size() const { return size_; }\n    List matching()\
    \ const { return m_.edges(); }\n    Region region(int v) const { check(v); return\
    \ kind_[v]; }\n    int odd_parts() const { return odd_; }\n    int odd_part(int\
    \ v) const { check(v); return part_[v]; }\n    List barrier() const {\n      \
    \  List out;\n        for (int v = 0; v < n_; ++v) if (kind_[v] == Region::A)\
    \ out.push_back(v);\n        return out;\n    }\n    int without(int v) const\
    \ { return size_ - (region(v) != Region::D); }\n    List matching_without(int\
    \ v) const {\n        if (region(v) != Region::D) return m_.edges(v);\n      \
    \  Matching copy = m_;\n        uncover(copy, v);\n        return copy.edges();\n\
    \    }\n    // Add one new vertex, with the given neighbors among original vertices.\n\
    \    int with_new_vertex(const List& neighbors) const {\n        bool can = false;\n\
    \        for (int v : neighbors) if (region(v) == Region::D) can = true;\n   \
    \     return size_ + can;\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/GallaiEdmonds.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/GallaiEdmonds.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Maximum-cardinality\
    \ matching, tight Tutte barrier and sensitivity to a\n// single missing or additional\
    \ vertex. Edges retain their input IDs.\nclass GallaiEdmonds {\npublic:\n    enum\
    \ class Region { D, A, C };\nprivate:\n    using List = std::vector<int>;\n  \
    \  using Edge = std::pair<int,int>;\n    struct Matching {\n        List mate,\
    \ id;\n        explicit Matching(int n) : mate(n, -1), id(n, -1) {}\n        void\
    \ pair(int a, int b, int e) {\n            mate[a] = b;\n            mate[b] =\
    \ a;\n            id[a] = id[b] = e;\n        }\n        List edges(int omit =\
    \ -1) const {\n            List ans;\n            for (int i = 0; i < int(mate.size());\
    \ ++i)\n                if (i < mate[i] && i != omit && mate[i] != omit)\n   \
    \                 ans.push_back(id[i]);\n            return ans;\n        }\n\
    \    };\n\n    int n_, size_ = 0, odd_ = 0;\n    Matching m_;\n    List pred_,\
    \ via_, part_;\n    std::vector<Region> kind_;\n\n    void check(int x) const\
    \ {\n        if (x < 0 || x >= n_) throw std::out_of_range(\"GallaiEdmonds: vertex\"\
    );\n    }\n\n    // Flip an even alternating path. Blossom contractions redirect\
    \ predecessor\n    // pointers so that starting at any outer vertex works without\
    \ expansion.\n    void uncover(Matching& m, int x) const {\n        int y = m.mate[x];\n\
    \        while (y >= 0) {\n            int v = pred_[y], next = m.mate[v];\n \
    \           m.pair(y, v, via_[y]);\n            y = next;\n        }\n       \
    \ m.mate[x] = m.id[x] = -1;\n    }\n\n    bool search(const std::vector<std::vector<Edge>>&\
    \ adj) {\n        List base(n_), root(n_, -1), queue;\n        std::iota(base.begin(),\
    \ base.end(), 0);\n        pred_.assign(n_, -1);\n        via_.assign(n_, -1);\n\
    \        auto outer = [&](int x, int r) {\n            root[x] = r;\n        \
    \    queue.push_back(x);\n        };\n        for (int i = 0; i < n_; ++i) if\
    \ (m_.mate[i] < 0) outer(i, i);\n\n        List marked(n_, -1);\n        int epoch\
    \ = 0;\n        auto meet = [&](int x, int y) {\n            ++epoch;\n      \
    \      for (int a = base[x];; a = base[pred_[m_.mate[a]]]) {\n               \
    \ marked[a] = epoch;\n                if (m_.mate[a] < 0) break;\n           \
    \ }\n            int b = base[y];\n            while (marked[b] != epoch) b =\
    \ base[pred_[m_.mate[b]]];\n            return b;\n        };\n        // Move\
    \ toward common base b. For a former inner vertex its even\n        // route uses\
    \ the edge x-child in the opposite arm of the cycle.\n        auto arm = [&](int\
    \ x, int child, int edge, int b) {\n            while (base[x] != b) {\n     \
    \           int y = m_.mate[x];\n                marked[base[x]] = marked[base[y]]\
    \ = epoch;\n                pred_[x] = child;\n                via_[x] = edge;\n\
    \                child = y;\n                edge = via_[y];\n               \
    \ x = pred_[y];\n            }\n        };\n\n        for (int h = 0; h < int(queue.size());\
    \ ++h) {\n            int x = queue[h];\n            for (auto [y,e] : adj[x])\
    \ {\n                if (base[x] == base[y] || m_.mate[x] == y) continue;\n  \
    \              if (root[y] < 0) {\n                    if (pred_[y] >= 0) continue;\
    \ // already inner\n                    pred_[y] = x;\n                    via_[y]\
    \ = e;\n                    outer(m_.mate[y], root[x]);\n                } else\
    \ if (root[x] != root[y]) {\n                    uncover(m_, x);\n           \
    \         uncover(m_, y);\n                    m_.pair(x, y, e);\n           \
    \         return true;\n                } else {\n                    int b =\
    \ meet(x,y);\n                    ++epoch;\n                    arm(x, y, e, b);\n\
    \                    arm(y, x, e, b);\n                    for (int i = 0; i <\
    \ n_; ++i) if (marked[base[i]] == epoch) {\n                        base[i] =\
    \ b;\n                        if (root[i] < 0) outer(i, root[x]);\n          \
    \          }\n                }\n            }\n        }\n\n        // Every\
    \ outer block is odd, and none touch an outer block or an\n        // unreached\
    \ vertex. The inner vertices form a tight barrier.\n        List index(n_, -1);\n\
    \        part_.assign(n_, -1);\n        kind_.assign(n_, Region::C);\n       \
    \ for (int x = 0; x < n_; ++x) {\n            if (root[x] >= 0) {\n          \
    \      kind_[x] = Region::D;\n                int& a = index[base[x]];\n     \
    \           if (a < 0) a = odd_++;\n                part_[x] = a;\n          \
    \  } else if (pred_[x] >= 0) kind_[x] = Region::A;\n        }\n        return\
    \ false;\n    }\n\npublic:\n    GallaiEdmonds(int n, const std::vector<Edge>&\
    \ edges) : n_(n), m_(std::max(0,n)) {\n        if (n < 0) throw std::invalid_argument(\"\
    GallaiEdmonds: vertex count\");\n        if (edges.size() > INT_MAX) throw std::length_error(\"\
    GallaiEdmonds: edges\");\n        std::vector<std::vector<Edge>> adj(n);\n   \
    \     for (int e = 0; e < int(edges.size()); ++e) {\n            auto [u,v] =\
    \ edges[e];\n            check(u);\n            check(v);\n            if (u ==\
    \ v) continue;\n            adj[u].emplace_back(v,e);\n            adj[v].emplace_back(u,e);\n\
    \            if (m_.mate[u] < 0 && m_.mate[v] < 0) {\n                m_.pair(u,v,e);\n\
    \                ++size_;\n            }\n        }\n        while (search(adj))\
    \ ++size_;\n    }\n\n    int size() const { return size_; }\n    List matching()\
    \ const { return m_.edges(); }\n    Region region(int v) const { check(v); return\
    \ kind_[v]; }\n    int odd_parts() const { return odd_; }\n    int odd_part(int\
    \ v) const { check(v); return part_[v]; }\n    List barrier() const {\n      \
    \  List out;\n        for (int v = 0; v < n_; ++v) if (kind_[v] == Region::A)\
    \ out.push_back(v);\n        return out;\n    }\n    int without(int v) const\
    \ { return size_ - (region(v) != Region::D); }\n    List matching_without(int\
    \ v) const {\n        if (region(v) != Region::D) return m_.edges(v);\n      \
    \  Matching copy = m_;\n        uncover(copy, v);\n        return copy.edges();\n\
    \    }\n    // Add one new vertex, with the given neighbors among original vertices.\n\
    \    int with_new_vertex(const List& neighbors) const {\n        bool can = false;\n\
    \        for (int v : neighbors) if (region(v) == Region::D) can = true;\n   \
    \     return size_ + can;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/GallaiEdmonds.hpp
  requiredBy:
  - tests/gallai_edmonds.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-general-matching-gallai-edmonds.test.cpp
documentation_of: fast/graph/GallaiEdmonds.hpp
layout: document
title: "\u4E00\u822C\u30B0\u30E9\u30D5\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\
  \u30FB1\u9802\u70B9\u8FFD\u52A0/\u524A\u9664\u30FBGallai\u2013Edmonds \u5206\u89E3"
---

無向グラフの**無重み**最大マッチングと、元のグラフに対する独立な 1 頂点の削除・追加を扱う。最大重み、複数頂点の同時変更、逐次グラフ更新には対応しない。

## API

`eez::fast::GallaiEdmonds(int n, const std::vector<std::pair<int,int>>& edges)`。頂点は $[0,n)$、辺 ID は入力順の 0 始まり。自己ループは無視し、平行辺は別 ID として保持。元の入力を保持する必要はない。 $n<0$ は `std::invalid_argument`、辺数が `INT_MAX` を超えると `std::length_error`、頂点範囲外は `std::out_of_range`。

| メソッド | 結果 |
| --- | --- |
| `size()`, `matching()` | 元の最大サイズと、ある最大マッチングの辺 ID 列 |
| `region(v)` | `Region::D` は最大マッチングのどれかで露出できる頂点、`Region::A` は $D$ の隣接点から $D$ 自身を除いた集合、`Region::C` は残り |
| `odd_parts()`, `odd_part(v)` | $D$ の誘導部分グラフの成分数と成分 ID（0 始まり、$D$ 以外は −1） |
| `barrier()` | サイズの上界を証明する集合 $A$ の昇順 ID 列 |
| `without(v)`, `matching_without(v)` | 頂点 $v$ を削除したときの最大サイズと、そのマッチングの元の辺 ID 列 |
| `with_new_vertex(neighbors)` | 指定した元頂点にだけ隣接する新頂点を 1 個加えたときの最大サイズ。重複可。近傍の各頂点 ID を検査する |

構築時間は保守的に $O(n(n^2+m))$、構築領域 $O(n+m)$、構築後の領域 $O(n)$。サイズ・型・成分 ID の取得は $O(1)$、辺 ID 列と障壁の取得は $O(n)$、追加頂点の近傍サイズを $k$ とすると $O(k)$。辺の採り方の辞書順最小性は保証しない。

```cpp
#include "fast/graph/GallaiEdmonds.hpp"
#include <cassert>

int main() {
    eez::fast::GallaiEdmonds d(4, { {0,1}, {1,2}, {2,0}, {2,3} });
    assert(d.size() == 2);
    assert(d.without(0) == 1 && d.matching_without(0).size() == 1);
    assert(d.with_new_vertex({1,3}) == 2);
    eez::fast::GallaiEdmonds triangle(3, { {0,1}, {1,2}, {2,0} });
    assert(triangle.odd_parts() == 1 && triangle.barrier().empty());
    assert(triangle.without(2) == 1 && triangle.with_new_vertex({2}) == 2);
}
```

## 原理

露出頂点を全て根にした交互森を作る。偶深さ側同士に辺があり、根が違えば両側の根への経路を反転して増加路とする。同じ根なら共通の台への 2 本の腕が奇閉路を作るので、ひとつの外側ブロッサムに縮約する。各腕をたどって predecessor とその辺 ID を反対側の腕への入口へ付け替える。縮約後に外側となる元の内点も、マッチ辺から始まる元のグラフ上の偶数長交互路をこれで復元できる。奇閉路で台までの 2 方向のうち偶奇が合う方を使うためで、内側にすでに縮約した閉路があっても同じ predecessor の規則で展開される。露出させる操作はその経路のマッチ辺と非マッチ辺を交換する。1 探索で各頂点の隣接辺は高々 1 回走査、縮約の全頂点走査は $O(n)$ 回以下、増加は $O(n)$ 回。

増加できなかった最終探索の外側ブロックに属する頂点は、この偶数長経路で露出可能。外側ブロック同士や未到達側との辺が残っていれば探索が続くので、残りの内側頂点 $$A$$ を取り除くと、外側ブロックは互いに独立した奇成分、未到達側は完全マッチングを持つ偶成分である。外の奇成分数を $b$ とすると、$$A$$ を通して救える成分は高々 $$\lvert A\rvert$$、従って未マッチ数は $$b-\lvert A\rvert$$ 以上。探索の各未対応根がちょうど 1 つの未マッチを持ち、各内側頂点は別の外側ブロックの台とマッチしているのでこの下界に一致する。等号のためどの最大解でも $$A$$ 全体と未到達側の全頂点はマッチし、残りがちょうど $D$ になる。

$$D$$ の頂点を消すときは露出経路を反転してから除けばサイズ不変。それ以外はその頂点のマッチ辺 1 本を捨てるのが最適。新頂点で増える高々 1 本が実現するのは、近傍の少なくとも 1 頂点が元の最大解で露出できる場合に限る。

## 検証・計測

Library Checker の General Matching 公式 12 ケースをローカルで検証（元グラフのサイズとマッチングのみ）。全削除、追加近傍、領域、障壁、元辺 ID の対応は独立な部分集合 DP・再探索・経路の閉形式で確認。オンライン提出はしていない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。230 頂点・900 辺のランダムグラフで全削除サイズを用意するのに約 0.064 ms、各回独立に最大マッチングを再計算すると約 24 ms。7 頂点の小さいグラフ 1,500 個では約 1.92 ms 対、部分集合 DP 約 1.2 ms で小規模専用法が速い。約 20 万頂点のパス・奇閉路・星は構築 17–20 ms、最大約 24 MiB（検証込み）。この構造別の値は一般グラフの最悪時間を保証しない。
