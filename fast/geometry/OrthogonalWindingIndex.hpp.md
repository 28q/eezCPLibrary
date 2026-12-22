---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/orthogonal_winding_index.cpp
    title: benchmarks/orthogonal_winding_index.cpp
  - icon: ':warning:'
    path: tests/orthogonal_winding_index.cpp
    title: tests/orthogonal_winding_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalWindingIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalWindingIndex.hpp
  bundledCode: "#line 2 \"fast/geometry/OrthogonalWindingIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalWindingIndex.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Static index\
    \ of directed, possibly nonsimple, orthogonal closed walks.\n// No coordinate\
    \ differences, products or sentinels: full signed 64-bit range.\nclass OrthogonalWindingIndex\
    \ {\npublic:\n    using Coord = std::int64_t;\n    struct Point { Coord x, y;\
    \ };\n    enum class Fill { nonzero, even_odd };\n    enum class Location { outside,\
    \ boundary, inside };\n\nprivate:\n    using Id = std::uint32_t;\n    struct Interval\
    \ { Coord key, lo, hi; auto operator<=>(const Interval&) const = default; };\n\
    \    struct Event { Coord x, y; int delta; auto operator<=>(const Event&) const\
    \ = default; };\n    struct Node { Id left = 0, right = 0; std::int64_t sum =\
    \ 0; };\n    std::vector<Interval> vertical_, horizontal_;\n    std::vector<Coord>\
    \ ys_;\n    std::vector<Node> tree_{Node{}};\n    std::vector<std::pair<Coord,\
    \ Id>> version_;\n\n    static void merge_intervals(std::vector<Interval>& a)\
    \ {\n        std::sort(a.begin(), a.end());\n        std::size_t out = 0;\n  \
    \      for (const auto& e : a) {\n            if (out && a[out-1].key == e.key\
    \ && e.lo <= a[out-1].hi)\n                a[out-1].hi = std::max(a[out-1].hi,\
    \ e.hi);\n            else a[out++] = e;\n        }\n        a.resize(out);\n\
    \    }\n    static bool covers(const std::vector<Interval>& a, Coord key, Coord\
    \ value) {\n        const auto it = std::upper_bound(a.begin(), a.end(), std::pair{key,\
    \ value},\n            [](const auto& p, const Interval& e) { return p < std::pair{e.key,e.lo};\
    \ });\n        return it != a.begin() && (it-1)->key == key && value <= (it-1)->hi;\n\
    \    }\n    // Each x has its own version. Nodes already copied for this x can\
    \ be edited in place.\n    Id add(Id root, std::size_t lo, std::size_t hi, std::size_t\
    \ pos,\n           std::int64_t delta, std::size_t fresh) {\n        if (root\
    \ < fresh) {\n            if (tree_.size() > std::numeric_limits<Id>::max())\n\
    \                throw std::length_error(\"too many orthogonal winding index nodes\"\
    );\n            const Node old = tree_[root];\n            root = static_cast<Id>(tree_.size());\n\
    \            tree_.push_back(old);\n        }\n        tree_[root].sum += delta;\n\
    \        if (hi-lo > 1) {\n            const auto mid = lo+(hi-lo)/2;\n      \
    \      if (pos < mid) tree_[root].left = add(tree_[root].left,lo,mid,pos,delta,fresh);\n\
    \            else tree_[root].right = add(tree_[root].right,mid,hi,pos,delta,fresh);\n\
    \        }\n        return root;\n    }\n\npublic:\n    explicit OrthogonalWindingIndex(std::span<const\
    \ std::vector<Point>> walks) {\n        std::vector<Event> events;\n        for\
    \ (const auto& walk : walks) {\n            if (walk.empty()) continue;\n    \
    \        auto prev = walk.back();\n            for (const auto& p : walk) {\n\
    \                if (prev.x == p.x) {\n                    auto [a,b] = std::minmax(prev.y,p.y);\n\
    \                    vertical_.push_back({p.x,a,b});\n                    if (a\
    \ != b) {\n                        const int sign = prev.y < p.y ? -1 : 1;\n \
    \                       events.push_back({p.x,a,sign});\n                    \
    \    events.push_back({p.x,b,-sign});\n                        ys_.push_back(a);\
    \ ys_.push_back(b);\n                    }\n                } else if (prev.y\
    \ == p.y) {\n                    horizontal_.push_back({p.y,std::min(prev.x,p.x),std::max(prev.x,p.x)});\n\
    \                } else throw std::invalid_argument(\"non-axis-aligned edge\"\
    );\n                prev = p;\n            }\n        }\n        merge_intervals(vertical_);\
    \ merge_intervals(horizontal_);\n        std::sort(ys_.begin(),ys_.end());\n \
    \       ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n        std::sort(events.begin(),events.end());\n\
    \        Id root = 0;\n        for (std::size_t i = 0; i < events.size();) {\n\
    \            const Coord x = events[i].x;\n            const auto fresh = tree_.size();\n\
    \            do {\n                const Coord y = events[i].y;\n            \
    \    std::int64_t delta = 0;\n                do { delta += events[i++].delta;\
    \ }\n                while (i < events.size() && events[i].x == x && events[i].y\
    \ == y);\n                if (delta) {\n                    auto p = std::lower_bound(ys_.begin(),ys_.end(),y)\
    \ - ys_.begin();\n                    root = add(root,0,ys_.size(),static_cast<std::size_t>(p),delta,fresh);\n\
    \                }\n            } while (i < events.size() && events[i].x == x);\n\
    \            if (tree_.size() != fresh) version_.push_back({x,root});\n      \
    \  }\n    }\n\n    // nullopt iff on an edge (including retraced and zero-length\
    \ edges).\n    std::optional<std::int64_t> query(Point p) const {\n        if\
    \ (covers(vertical_,p.x,p.y) || covers(horizontal_,p.y,p.x)) return std::nullopt;\n\
    \        auto it = std::lower_bound(version_.begin(),version_.end(),p.x,\n   \
    \                                [](const auto& v, Coord x) { return v.first <\
    \ x; });\n        if (it == version_.begin() || ys_.empty() || p.y < ys_.front()\
    \ || p.y >= ys_.back()) return 0;\n        const std::size_t bound = std::upper_bound(ys_.begin(),ys_.end(),p.y)\
    \ - ys_.begin();\n        Id root = (it-1)->second;\n        std::int64_t sum\
    \ = 0;\n        std::size_t lo = 0, hi = ys_.size();\n        while (root && bound\
    \ < hi) {\n            const auto mid = lo+(hi-lo)/2;\n            if (bound <=\
    \ mid) { hi = mid; root = tree_[root].left; }\n            else { sum += tree_[tree_[root].left].sum;\
    \ lo = mid; root = tree_[root].right; }\n        }\n        return sum + tree_[root].sum;\n\
    \    }\n    Location locate(Point p, Fill rule = Fill::nonzero) const {\n    \
    \    const auto w = query(p);\n        if (!w) return Location::boundary;\n  \
    \      const bool inside = rule == Fill::nonzero ? *w != 0 : *w % 2 != 0;\n  \
    \      return inside ? Location::inside : Location::outside;\n    }\n};\n\n} //\
    \ namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalWindingIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalWindingIndex.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Static index\
    \ of directed, possibly nonsimple, orthogonal closed walks.\n// No coordinate\
    \ differences, products or sentinels: full signed 64-bit range.\nclass OrthogonalWindingIndex\
    \ {\npublic:\n    using Coord = std::int64_t;\n    struct Point { Coord x, y;\
    \ };\n    enum class Fill { nonzero, even_odd };\n    enum class Location { outside,\
    \ boundary, inside };\n\nprivate:\n    using Id = std::uint32_t;\n    struct Interval\
    \ { Coord key, lo, hi; auto operator<=>(const Interval&) const = default; };\n\
    \    struct Event { Coord x, y; int delta; auto operator<=>(const Event&) const\
    \ = default; };\n    struct Node { Id left = 0, right = 0; std::int64_t sum =\
    \ 0; };\n    std::vector<Interval> vertical_, horizontal_;\n    std::vector<Coord>\
    \ ys_;\n    std::vector<Node> tree_{Node{}};\n    std::vector<std::pair<Coord,\
    \ Id>> version_;\n\n    static void merge_intervals(std::vector<Interval>& a)\
    \ {\n        std::sort(a.begin(), a.end());\n        std::size_t out = 0;\n  \
    \      for (const auto& e : a) {\n            if (out && a[out-1].key == e.key\
    \ && e.lo <= a[out-1].hi)\n                a[out-1].hi = std::max(a[out-1].hi,\
    \ e.hi);\n            else a[out++] = e;\n        }\n        a.resize(out);\n\
    \    }\n    static bool covers(const std::vector<Interval>& a, Coord key, Coord\
    \ value) {\n        const auto it = std::upper_bound(a.begin(), a.end(), std::pair{key,\
    \ value},\n            [](const auto& p, const Interval& e) { return p < std::pair{e.key,e.lo};\
    \ });\n        return it != a.begin() && (it-1)->key == key && value <= (it-1)->hi;\n\
    \    }\n    // Each x has its own version. Nodes already copied for this x can\
    \ be edited in place.\n    Id add(Id root, std::size_t lo, std::size_t hi, std::size_t\
    \ pos,\n           std::int64_t delta, std::size_t fresh) {\n        if (root\
    \ < fresh) {\n            if (tree_.size() > std::numeric_limits<Id>::max())\n\
    \                throw std::length_error(\"too many orthogonal winding index nodes\"\
    );\n            const Node old = tree_[root];\n            root = static_cast<Id>(tree_.size());\n\
    \            tree_.push_back(old);\n        }\n        tree_[root].sum += delta;\n\
    \        if (hi-lo > 1) {\n            const auto mid = lo+(hi-lo)/2;\n      \
    \      if (pos < mid) tree_[root].left = add(tree_[root].left,lo,mid,pos,delta,fresh);\n\
    \            else tree_[root].right = add(tree_[root].right,mid,hi,pos,delta,fresh);\n\
    \        }\n        return root;\n    }\n\npublic:\n    explicit OrthogonalWindingIndex(std::span<const\
    \ std::vector<Point>> walks) {\n        std::vector<Event> events;\n        for\
    \ (const auto& walk : walks) {\n            if (walk.empty()) continue;\n    \
    \        auto prev = walk.back();\n            for (const auto& p : walk) {\n\
    \                if (prev.x == p.x) {\n                    auto [a,b] = std::minmax(prev.y,p.y);\n\
    \                    vertical_.push_back({p.x,a,b});\n                    if (a\
    \ != b) {\n                        const int sign = prev.y < p.y ? -1 : 1;\n \
    \                       events.push_back({p.x,a,sign});\n                    \
    \    events.push_back({p.x,b,-sign});\n                        ys_.push_back(a);\
    \ ys_.push_back(b);\n                    }\n                } else if (prev.y\
    \ == p.y) {\n                    horizontal_.push_back({p.y,std::min(prev.x,p.x),std::max(prev.x,p.x)});\n\
    \                } else throw std::invalid_argument(\"non-axis-aligned edge\"\
    );\n                prev = p;\n            }\n        }\n        merge_intervals(vertical_);\
    \ merge_intervals(horizontal_);\n        std::sort(ys_.begin(),ys_.end());\n \
    \       ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n        std::sort(events.begin(),events.end());\n\
    \        Id root = 0;\n        for (std::size_t i = 0; i < events.size();) {\n\
    \            const Coord x = events[i].x;\n            const auto fresh = tree_.size();\n\
    \            do {\n                const Coord y = events[i].y;\n            \
    \    std::int64_t delta = 0;\n                do { delta += events[i++].delta;\
    \ }\n                while (i < events.size() && events[i].x == x && events[i].y\
    \ == y);\n                if (delta) {\n                    auto p = std::lower_bound(ys_.begin(),ys_.end(),y)\
    \ - ys_.begin();\n                    root = add(root,0,ys_.size(),static_cast<std::size_t>(p),delta,fresh);\n\
    \                }\n            } while (i < events.size() && events[i].x == x);\n\
    \            if (tree_.size() != fresh) version_.push_back({x,root});\n      \
    \  }\n    }\n\n    // nullopt iff on an edge (including retraced and zero-length\
    \ edges).\n    std::optional<std::int64_t> query(Point p) const {\n        if\
    \ (covers(vertical_,p.x,p.y) || covers(horizontal_,p.y,p.x)) return std::nullopt;\n\
    \        auto it = std::lower_bound(version_.begin(),version_.end(),p.x,\n   \
    \                                [](const auto& v, Coord x) { return v.first <\
    \ x; });\n        if (it == version_.begin() || ys_.empty() || p.y < ys_.front()\
    \ || p.y >= ys_.back()) return 0;\n        const std::size_t bound = std::upper_bound(ys_.begin(),ys_.end(),p.y)\
    \ - ys_.begin();\n        Id root = (it-1)->second;\n        std::int64_t sum\
    \ = 0;\n        std::size_t lo = 0, hi = ys_.size();\n        while (root && bound\
    \ < hi) {\n            const auto mid = lo+(hi-lo)/2;\n            if (bound <=\
    \ mid) { hi = mid; root = tree_[root].left; }\n            else { sum += tree_[tree_[root].left].sum;\
    \ lo = mid; root = tree_[root].right; }\n        }\n        return sum + tree_[root].sum;\n\
    \    }\n    Location locate(Point p, Fill rule = Fill::nonzero) const {\n    \
    \    const auto w = query(p);\n        if (!w) return Location::boundary;\n  \
    \      const bool inside = rule == Fill::nonzero ? *w != 0 : *w % 2 != 0;\n  \
    \      return inside ? Location::inside : Location::outside;\n    }\n};\n\n} //\
    \ namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/OrthogonalWindingIndex.hpp
  requiredBy:
  - benchmarks/orthogonal_winding_index.cpp
  - tests/orthogonal_winding_index.cpp
  timestamp: '2026-12-22 12:05:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/OrthogonalWindingIndex.hpp
layout: document
title: "\u76F4\u4EA4\u9589\u8DEF\u306E\u70B9\u5305\u542B\u30FB\u7B26\u53F7\u4ED8\u304D\
  \u5DFB\u304D\u6570"
---

## 問題

頂点の順に向きが付いた、軸平行な閉路が複数与えられる。その後に 1 点ずつ与えられる問い合わせに対して、境界上かどうかと、境界外なら全閉路の符号付き巻き数を求める。

反時計回りに 1 周する単純な閉路の内部は \(+1\)、逆向きなら \(-1\)。穴・重なり・自己交差も扱う。
巻き数が非零の領域と奇数の領域は区別できる。同じ向きの輪郭が 2 枚重なった部分では前者だけが内部になる。

## API

- `eez::fast::OrthogonalWindingIndex I(walks)`：`span<const vector<Point>>` を一度前処理する。`Point{x,y}` の各座標は符号付き 64 ビット整数。各閉路の末尾から先頭にも 1 辺を張る。
- `I.query(p)`：いずれかの辺上なら `nullopt`、そうでなければ巻き数を `int64_t` で返す。向きが逆の辺が同じ場所を通っても境界は消えない。
- `I.locate(p, rule)`：`Location::boundary`、`inside`、`outside` のいずれかを返す。既定の `Fill::nonzero` は巻き数が非零なら内部。`Fill::even_odd` は巻き数が奇数なら内部。
- 空の閉路は無視する。重複頂点・長さゼロの辺を許すため、1 頂点だけの閉路でもその点は境界。閉じる辺も含め、斜めの辺があれば `invalid_argument`。

~~~cpp
#include "fast/geometry/OrthogonalWindingIndex.hpp"
#include <cassert>
int main() {
    using Index = eez::fast::OrthogonalWindingIndex;
    using Ring = std::vector<Index::Point>;
    const Ring rings[]{
        { {0,0},{8,0},{8,8},{0,8}}, // 外周：反時計回り
        { {2,2},{2,6},{6,6},{6,2}}  // 穴　：時計回り
    };
    const Index index(rings);
    assert(index.query({1,1}) == 1);
    assert(index.query({3,3}) == 0);
    assert(index.locate({2,3}) == Index::Location::boundary);
}
~~~

## 計算量・仕組み

全閉路の合計の辺数を \(E\)、閉路の個数を \(R\) とする。構築は \(O(R+E\log E)\) 時間・\(O(E\log E)\) 空間、各問い合わせは \(O(\log E)\) 時間・追加 \(O(1)\) 空間（\(E<2\) の対数項は定数）。木のノード番号は 32 ビットで、収まらない場合は `length_error`。点座標間の積・差は計算しない。

境界判定は、同じ直線上の閉区間の和集合に対する二分探索で行う。境界以外の点に対しては、左方へ伸ばした水平半直線と縦辺の交差を数える。上向きは \(-1\)、下向きは \(+1\)、高さは下端を含み上端を含まない。縦辺の両端に逆符号の差分を置けば、問い合わせの高さ以下の差分和が各辺の寄与になる。

縦辺を左から追加し、異なる \(x\) ごとに差分木の版を保存する。問い合わせ点より左にある最後の版を二分探索し、圧縮した高さ順の累積和を求める。全辺を毎回走査する方法より前処理と記憶領域が大きいため、問い合わせが数件だけなら単純走査も選択肢になる。

参考：[Sarnak–Tarjan：永続探索木による平面点位置決定](https://research.ibm.com/publications/planar-point-location-using-persistent-search-trees)、[Hormann–Agathos：巻き数と偶奇規則](https://www.inf.usi.ch/hormann/papers/Hormann.2001.TPI.pdf)。ここでは直交辺の差分を経路コピーする。一般の平面分割の線形空間アルゴリズムを実装したものではない。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定の 5 回中央値。縦辺と横辺を分けた配列の直接走査と比較し、両方とも構築時間を含む。全問い合わせの答えが一致することを別に確認した。

| 入力 | 辺数 | 照会数 | 直接走査 | この索引 |
|---|---:|---:|---:|---:|
| 離れた長方形 | 1,024 | 4 | 7.5 µs | 127 µs |
| 離れた長方形 | 1,024 | 2,000 | 1.75 ms | 0.71 ms |
| 離れた長方形 | 16,384 | 10,000 | 133 ms | 10.6 ms |
| 入れ子の長方形 | 16,384 | 10,000 | 165 ms | 15.8 ms |
| 交差する長方形 | 16,384 | 10,000 | 255 ms | 15.9 ms |

[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/orthogonal_winding_index.cpp)。前処理が得になる境目は頂点の配置や問い合わせ数に依存する。
