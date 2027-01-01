---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/forest_isotonic_regression.cpp
    title: benchmarks/forest_isotonic_regression.cpp
  - icon: ':warning:'
    path: tests/forest_isotonic_regression.cpp
    title: tests/forest_isotonic_regression.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/ForestIsotonicRegression.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ForestIsotonicRegression.hpp
  bundledCode: "#line 2 \"fast/optimization/ForestIsotonicRegression.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ForestIsotonicRegression.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nclass ForestIsotonicRegression {\n\
    public:\n    using Coordinate=std::int64_t;\n    using Weight=std::uint64_t;\n\
    \    using Cost=__uint128_t;\n    struct Vertex {\n        int parent=-1;\n  \
    \      Coordinate gap=0;\n        Coordinate lower=std::numeric_limits<Coordinate>::min();\n\
    \        Coordinate upper=std::numeric_limits<Coordinate>::max();\n    };\n  \
    \  struct Observation {\n        int vertex;\n        Coordinate target;\n   \
    \     Weight below=1,above=1;\n    };\n    struct Result {\n        std::vector<Coordinate>\
    \ labels;\n        std::optional<Cost> cost;\n    };\n\nprivate:\n    using I=std::int64_t;\n\
    \    using W=__int128_t;\n    using U=Cost;\n    using Id=std::uint32_t;\n   \
    \ static constexpr Id none=std::numeric_limits<Id>::max();\n\n    class Heaps\
    \ {\n        struct Node { W x=0; U mass=0; Id l=0,r=0; unsigned rank=0; };\n\
    \        std::vector<Node> a_;\n    public:\n        explicit Heaps(std::size_t\
    \ n) {\n            a_.reserve(n+1);\n            a_.emplace_back();\n       \
    \ }\n        Id merge(Id a,Id b) {\n            if(!a||!b)return a?a:b;\n    \
    \        if(a_[b].x<a_[a].x)std::swap(a,b);\n            a_[a].r=merge(a_[a].r,b);\n\
    \            if(a_[a_[a].l].rank<a_[a_[a].r].rank)std::swap(a_[a].l,a_[a].r);\n\
    \            a_[a].rank=a_[a_[a].r].rank+1;\n            return a;\n        }\n\
    \        Id insert(Id root,W x,U mass) {\n            if(!mass)return root;\n\
    \            const auto i=static_cast<Id>(a_.size());\n            a_.push_back({x,mass,0,0,1});\n\
    \            return merge(root,i);\n        }\n        W trim_left(Id& root,U\
    \ mass,W lowest) {\n            W threshold=lowest;\n            while(mass){\n\
    \                auto& v=a_[root];\n                threshold=v.x;\n         \
    \       if(v.mass>mass){v.mass-=mass;break;}\n                mass-=v.mass;\n\
    \                root=merge(v.l,v.r);\n            }\n            return threshold;\n\
    \        }\n        void clip_to_lower(Id& root,W lower) {\n            Id spare=0;\n\
    \            U mass=0;\n            while(root&&a_[root].x<lower){\n         \
    \       spare=root;\n                const auto v=a_[root];\n                mass+=v.mass;\n\
    \                root=merge(v.l,v.r);\n            }\n            if(spare){\n\
    \                a_[spare]={lower,mass,0,0,1};\n                root=merge(root,spare);\n\
    \            }\n        }\n    };\n\npublic:\n    // nullopt means infeasible;\
    \ a missing Result::cost means the exact cost exceeds uint128.\n    static std::optional<Result>\
    \ solve(std::span<const Vertex> vertices,\n                                  \
    \     std::span<const Observation> observations) {\n        const std::size_t\
    \ n=vertices.size(),k=observations.size();\n        if(n>std::size_t(std::numeric_limits<int>::max())||\n\
    \           k>=std::size_t(none)||k>=std::size_t(std::numeric_limits<std::ptrdiff_t>::max()))\n\
    \            throw std::length_error(\"forest isotonic input size\");\n      \
    \  std::vector<Id> first_child(n,none),sibling(n,none),order;\n        order.reserve(n);\n\
    \        for(Id v=0;v<n;++v){\n            const auto g=vertices[v];\n       \
    \     if(g.parent< -1||(g.parent>=0&&std::size_t(g.parent)>=n)||\n           \
    \    g.parent==int(v)||g.lower>g.upper)\n                throw std::invalid_argument(\"\
    invalid forest isotonic vertex\");\n            if(g.parent<0)order.push_back(v);\n\
    \            else{\n                sibling[v]=first_child[g.parent];\n      \
    \          first_child[g.parent]=v;\n            }\n        }\n        std::vector<Id>\
    \ obs_head(n,none),obs_next(k);\n        for(Id j=0;j<k;++j){\n            const\
    \ auto u=observations[j].vertex;\n            if(u<0||std::size_t(u)>=n)throw\
    \ std::invalid_argument(\"invalid isotonic observation vertex\");\n          \
    \  obs_next[j]=obs_head[u];obs_head[u]=j;\n        }\n        std::vector<W> offset(n),upper(n),threshold(n);\n\
    \        for(std::size_t j=0;j<order.size();++j){\n            const Id v=order[j];\n\
    \            upper[v]=W(vertices[v].upper)-offset[v];\n            for(Id c=first_child[v];c!=none;c=sibling[c]){\n\
    \                offset[c]=offset[v]+vertices[c].gap;\n                order.push_back(c);\n\
    \            }\n        }\n        if(order.size()!=n)throw std::invalid_argument(\"\
    cycle in forest isotonic input\");\n        for(std::size_t j=n;j--;){\n     \
    \       const Id v=order[j];\n            if(W(vertices[v].lower)-offset[v]>upper[v])return\
    \ std::nullopt;\n            const int p=vertices[v].parent;\n            if(p>=0)upper[p]=std::min(upper[p],upper[v]);\n\
    \        }\n        // Each message is a nondecreasing step derivative after minimizing\
    \ over the child.\n        Heaps heap(k);\n        std::vector<Id> incoming(n);\n\
    \        for(std::size_t j=n;j--;){\n            const Id v=order[j];\n      \
    \      Id root=incoming[v];\n            U undershoot=0;\n            for(Id i=obs_head[v];i!=none;i=obs_next[i]){\n\
    \                const auto t=observations[i];\n                undershoot+=t.below;\n\
    \                root=heap.insert(root,W(t.target)-offset[v],U(t.below)+t.above);\n\
    \            }\n            const W lower=W(vertices[v].lower)-offset[v];\n  \
    \          const W opt=heap.trim_left(root,undershoot,lower);\n            threshold[v]=std::clamp(opt,lower,upper[v]);\n\
    \            // Above an effective upper cap the message's derivative is never\
    \ queried.\n            if(opt>upper[v])root=0;\n            else heap.clip_to_lower(root,lower);\n\
    \            if(const int p=vertices[v].parent;p>=0) incoming[p]=heap.merge(incoming[p],root);\n\
    \        }\n        Result out{std::vector<I>(n),U(0)};\n        for(const Id\
    \ v:order){\n            const int p=vertices[v].parent;\n            if(p>=0)\
    \ threshold[v]=std::max(threshold[v],W(out.labels[p])-offset[p]);\n          \
    \  out.labels[v]=static_cast<I>(threshold[v]+offset[v]);\n        }\n        constexpr\
    \ U limit=U(0)-1;\n        U cost=0;\n        for(const auto t:observations){\n\
    \            const W delta=W(out.labels[t.vertex])-t.target;\n            const\
    \ U item=delta<0?U(-delta)*t.below:U(delta)*t.above;\n            if(cost>limit-item){\n\
    \                out.cost.reset();\n                return out;\n            }\n\
    \            cost+=item;\n        }\n        out.cost=cost;\n        return out;\n\
    \    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ForestIsotonicRegression.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/ForestIsotonicRegression.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nclass ForestIsotonicRegression {\n\
    public:\n    using Coordinate=std::int64_t;\n    using Weight=std::uint64_t;\n\
    \    using Cost=__uint128_t;\n    struct Vertex {\n        int parent=-1;\n  \
    \      Coordinate gap=0;\n        Coordinate lower=std::numeric_limits<Coordinate>::min();\n\
    \        Coordinate upper=std::numeric_limits<Coordinate>::max();\n    };\n  \
    \  struct Observation {\n        int vertex;\n        Coordinate target;\n   \
    \     Weight below=1,above=1;\n    };\n    struct Result {\n        std::vector<Coordinate>\
    \ labels;\n        std::optional<Cost> cost;\n    };\n\nprivate:\n    using I=std::int64_t;\n\
    \    using W=__int128_t;\n    using U=Cost;\n    using Id=std::uint32_t;\n   \
    \ static constexpr Id none=std::numeric_limits<Id>::max();\n\n    class Heaps\
    \ {\n        struct Node { W x=0; U mass=0; Id l=0,r=0; unsigned rank=0; };\n\
    \        std::vector<Node> a_;\n    public:\n        explicit Heaps(std::size_t\
    \ n) {\n            a_.reserve(n+1);\n            a_.emplace_back();\n       \
    \ }\n        Id merge(Id a,Id b) {\n            if(!a||!b)return a?a:b;\n    \
    \        if(a_[b].x<a_[a].x)std::swap(a,b);\n            a_[a].r=merge(a_[a].r,b);\n\
    \            if(a_[a_[a].l].rank<a_[a_[a].r].rank)std::swap(a_[a].l,a_[a].r);\n\
    \            a_[a].rank=a_[a_[a].r].rank+1;\n            return a;\n        }\n\
    \        Id insert(Id root,W x,U mass) {\n            if(!mass)return root;\n\
    \            const auto i=static_cast<Id>(a_.size());\n            a_.push_back({x,mass,0,0,1});\n\
    \            return merge(root,i);\n        }\n        W trim_left(Id& root,U\
    \ mass,W lowest) {\n            W threshold=lowest;\n            while(mass){\n\
    \                auto& v=a_[root];\n                threshold=v.x;\n         \
    \       if(v.mass>mass){v.mass-=mass;break;}\n                mass-=v.mass;\n\
    \                root=merge(v.l,v.r);\n            }\n            return threshold;\n\
    \        }\n        void clip_to_lower(Id& root,W lower) {\n            Id spare=0;\n\
    \            U mass=0;\n            while(root&&a_[root].x<lower){\n         \
    \       spare=root;\n                const auto v=a_[root];\n                mass+=v.mass;\n\
    \                root=merge(v.l,v.r);\n            }\n            if(spare){\n\
    \                a_[spare]={lower,mass,0,0,1};\n                root=merge(root,spare);\n\
    \            }\n        }\n    };\n\npublic:\n    // nullopt means infeasible;\
    \ a missing Result::cost means the exact cost exceeds uint128.\n    static std::optional<Result>\
    \ solve(std::span<const Vertex> vertices,\n                                  \
    \     std::span<const Observation> observations) {\n        const std::size_t\
    \ n=vertices.size(),k=observations.size();\n        if(n>std::size_t(std::numeric_limits<int>::max())||\n\
    \           k>=std::size_t(none)||k>=std::size_t(std::numeric_limits<std::ptrdiff_t>::max()))\n\
    \            throw std::length_error(\"forest isotonic input size\");\n      \
    \  std::vector<Id> first_child(n,none),sibling(n,none),order;\n        order.reserve(n);\n\
    \        for(Id v=0;v<n;++v){\n            const auto g=vertices[v];\n       \
    \     if(g.parent< -1||(g.parent>=0&&std::size_t(g.parent)>=n)||\n           \
    \    g.parent==int(v)||g.lower>g.upper)\n                throw std::invalid_argument(\"\
    invalid forest isotonic vertex\");\n            if(g.parent<0)order.push_back(v);\n\
    \            else{\n                sibling[v]=first_child[g.parent];\n      \
    \          first_child[g.parent]=v;\n            }\n        }\n        std::vector<Id>\
    \ obs_head(n,none),obs_next(k);\n        for(Id j=0;j<k;++j){\n            const\
    \ auto u=observations[j].vertex;\n            if(u<0||std::size_t(u)>=n)throw\
    \ std::invalid_argument(\"invalid isotonic observation vertex\");\n          \
    \  obs_next[j]=obs_head[u];obs_head[u]=j;\n        }\n        std::vector<W> offset(n),upper(n),threshold(n);\n\
    \        for(std::size_t j=0;j<order.size();++j){\n            const Id v=order[j];\n\
    \            upper[v]=W(vertices[v].upper)-offset[v];\n            for(Id c=first_child[v];c!=none;c=sibling[c]){\n\
    \                offset[c]=offset[v]+vertices[c].gap;\n                order.push_back(c);\n\
    \            }\n        }\n        if(order.size()!=n)throw std::invalid_argument(\"\
    cycle in forest isotonic input\");\n        for(std::size_t j=n;j--;){\n     \
    \       const Id v=order[j];\n            if(W(vertices[v].lower)-offset[v]>upper[v])return\
    \ std::nullopt;\n            const int p=vertices[v].parent;\n            if(p>=0)upper[p]=std::min(upper[p],upper[v]);\n\
    \        }\n        // Each message is a nondecreasing step derivative after minimizing\
    \ over the child.\n        Heaps heap(k);\n        std::vector<Id> incoming(n);\n\
    \        for(std::size_t j=n;j--;){\n            const Id v=order[j];\n      \
    \      Id root=incoming[v];\n            U undershoot=0;\n            for(Id i=obs_head[v];i!=none;i=obs_next[i]){\n\
    \                const auto t=observations[i];\n                undershoot+=t.below;\n\
    \                root=heap.insert(root,W(t.target)-offset[v],U(t.below)+t.above);\n\
    \            }\n            const W lower=W(vertices[v].lower)-offset[v];\n  \
    \          const W opt=heap.trim_left(root,undershoot,lower);\n            threshold[v]=std::clamp(opt,lower,upper[v]);\n\
    \            // Above an effective upper cap the message's derivative is never\
    \ queried.\n            if(opt>upper[v])root=0;\n            else heap.clip_to_lower(root,lower);\n\
    \            if(const int p=vertices[v].parent;p>=0) incoming[p]=heap.merge(incoming[p],root);\n\
    \        }\n        Result out{std::vector<I>(n),U(0)};\n        for(const Id\
    \ v:order){\n            const int p=vertices[v].parent;\n            if(p>=0)\
    \ threshold[v]=std::max(threshold[v],W(out.labels[p])-offset[p]);\n          \
    \  out.labels[v]=static_cast<I>(threshold[v]+offset[v]);\n        }\n        constexpr\
    \ U limit=U(0)-1;\n        U cost=0;\n        for(const auto t:observations){\n\
    \            const W delta=W(out.labels[t.vertex])-t.target;\n            const\
    \ U item=delta<0?U(-delta)*t.below:U(delta)*t.above;\n            if(cost>limit-item){\n\
    \                out.cost.reset();\n                return out;\n            }\n\
    \            cost+=item;\n        }\n        out.cost=cost;\n        return out;\n\
    \    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/ForestIsotonicRegression.hpp
  requiredBy:
  - tests/forest_isotonic_regression.cpp
  - benchmarks/forest_isotonic_regression.cpp
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/optimization/ForestIsotonicRegression.hpp
layout: document
title: "\u6839\u4ED8\u304D\u68EE\u306E\u91CD\u307F\u4ED8\u304D L1 \u5358\u8ABF\u56DE\
  \u5E30"
---

## 問題

根付き森の頂点 $v$ に、整数ラベル $x_v$ を割り当てる。頂点ごとの範囲と、親から子への最小増分

$$
L_v\le x_v\le U_v,\qquad
x_v\ge x_{\mathrm{parent}(v)}+g_v
$$

を満たす中で、観測値からの誤差の合計を最小にする。頂点 $v$ の観測値 $a$ ごとに、下回った側の重み $w_-$、上回った側の重み $w_+$ を指定し、

$$
w_-\max(0,a-x_v)+w_+\max(0,x_v-a)
$$

を費用とする。

増分0と対称な重みで、通常の重み付き $L_1$ 単調回帰になる。例えば、木の階層に沿うほど値を小さくできないときの推定や、親子の必要間隔を守ったラベルの調整に使える。

## API

`eez::fast::ForestIsotonicRegression` を使う。

| 項目 | 意味 |
| --- | --- |
| `Vertex{parent,gap,lower,upper}` | 親の頂点番号、子ラベルの最小増分、下限、上限。根の親は `-1`、根の増分は無視する。 |
| `Observation{vertex,target,below,above}` | 頂点番号、観測値、下回る費用の重み、上回る費用の重み。重みの既定は両方1。 |
| `solve(vertices,observations)` | 実行可能なら `Result`、そうでなければ `std::nullopt`。 |
| `result.labels` | 費用が最小のラベル列。複数ある場合は、各頂点で同時に最小となるラベル列を返す。 |
| `result.cost` | 最小費用。符号なし128ビットを超えた場合は `std::nullopt`。その場合もラベルは返す。 |

ラベル・観測値・増分は符号付き64ビット。重みは符号なし64ビットで、0も使える。頂点に複数の観測値を付けても、付けなくてもよい。頂点番号は親が先でも後でもよく、複数の根を許す。不正な番号・閉路・下限が上限を超えた入力は `std::invalid_argument`。頂点数は `INT_MAX` 以下、観測数は `UINT32_MAX` 未満（さらに `PTRDIFF_MAX` 未満）。

## 計算量と仕組み

頂点数 $N$、観測数 $K$ に対し、$N+K\ge2$ なら時間 $O((N+K)\log(N+K))$、領域 $O(N+K)$。$N+K\le1$ なら定数時間・領域。

1. 根からの必要増分の和を各ラベルから引き、親 $\le$ 子に変換する。各頂点の上限を、その部分木に含まれる変換後の上限の最小値で抑える。
2. 頂点の値を固定したときの部分木の最小費用を、凸な区分線形関数とみなす。子が親より小さくない条件を課した費用の傾きは非負。傾きが増える点を併合できる最小ヒープで管理する。
3. 観測値が作る傾きの増分を足し、下回る側の重みの合計分だけ左から取り除く。傾きが初めて非負になる位置が、制約を課す前の最小点。下限より左の残りの増分は下限に移し、上限に達するまで最小点がない場合は上限を選ぶ。
4. 根から順に、局所の最小点と親のラベルの大きい方を選んで復元する。増分を戻す前の座標で比較する。

各観測の増分は一度追加する。下限で増分をまとめる際は各頂点で高々1要素を戻すだけなので、ヒープの操作回数は $O(N+K)$。

## 使用例

~~~cpp
#include "fast/optimization/ForestIsotonicRegression.hpp"
#include <cassert>
#include <vector>

int main() {
    using Fit = eez::fast::ForestIsotonicRegression;
    const std::vector<Fit::Vertex> tree{
        { -1, 0, 0, 10 },
        { 0, 2, 0, 10 },
        { 0, 0, 0, 10 },
    };
    const std::vector<Fit::Observation> observations{ {0,7}, {1,4}, {2,9} };
    const auto r = Fit::solve(tree, observations);
    assert(r && r->cost == 5);
    assert(r->labels[0] == 2 && r->labels[1] == 4 && r->labels[2] == 9);
}
~~~

## 計測

変換後の観測値・上下限を候補にする全ラベルDP（候補数を $D$ として $O((N+K)D)$）と比較した。全ラベルDPは費用のみ、ヒープ版はラベルも復元し、両者の費用の一致とラベルの実行可能性を確認した。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。

| 入力 | 頂点数 | 観測数 | 全ラベルDP | ヒープ |
| --- | ---: | ---: | ---: | ---: |
| 分岐のある木、観測値が広く分布 | 7,500 | 15,000 | 845.40 | 1.14 |
| 長い鎖、増分・重みあり | 4,200 | 4,200 | 69.16 | 0.35 |
| 全観測値が同じ | 40,000 | 40,000 | 4.23 | 1.95 |
| 小規模 | 24 | 24 | 0.0045 | 0.0015 |

同じ観測値ばかりだと候補数が少なくなり、差は小さい。計測用コードは `benchmarks/forest_isotonic_regression.cpp`。

## 参考

- [Pardalos・Xue, Algorithms for a class of isotonic regression problems](https://asu.elsevierpure.com/en/publications/algorithms-for-a-class-of-isotonic-regression-problems/)
- [Stout, Isotonic Median Regression, §3.1](https://web.eecs.umich.edu/~qstout/pap/L1IsoReg.pdf)

上記は根付き木の $L_1$ 単調回帰について。この実装では非対称な重み、整数の上下限、親子間の必要増分も扱う。
