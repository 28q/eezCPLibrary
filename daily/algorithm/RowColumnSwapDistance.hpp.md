---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_row_column_swap_distance.cpp
    title: tests/daily_row_column_swap_distance.cpp
  - icon: ':warning:'
    path: verification/abc332d_row_column_swaps.cpp
    title: verification/abc332d_row_column_swaps.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnSwapDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnSwapDistance.hpp
  bundledCode: "#line 2 \"daily/algorithm/RowColumnSwapDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnSwapDistance.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <numeric>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct InversionProfile {\n   \
    \ std::uint64_t total = 0;\n    std::vector<std::size_t> greater_before, smaller_after;\n\
    };\nnamespace inversion_detail {\ntemplate<bool profile, class Seq, class Less>\n\
    InversionProfile solve(const Seq& a, Less less) {\n    const std::size_t n = a.size();\n\
    \    std::vector<std::size_t> id(n), tmp(n);\n    std::iota(id.begin(), id.end(),\
    \ std::size_t{0});\n    InversionProfile out;\n    if constexpr (profile) { out.greater_before.resize(n);\
    \ out.smaller_after.resize(n); }\n    auto sort = [&](auto&& self, std::size_t\
    \ l, std::size_t r) -> void {\n        if (r-l < 2) return;\n        auto m =\
    \ l+(r-l)/2;\n        self(self,l,m); self(self,m,r);\n        auto i=l, j=m;\n\
    \        for (auto k=l; k<r; ++k) {\n            if (j<r && (i==m || less(a[id[j]],a[id[i]])))\
    \ {\n                out.total += m-i;\n                if constexpr (profile)\
    \ out.greater_before[id[j]] += m-i;\n                tmp[k] = id[j++];\n     \
    \       } else {\n                if constexpr (profile) out.smaller_after[id[i]]\
    \ += j-m;\n                tmp[k] = id[i++];\n            }\n        }\n     \
    \   for (auto k=l; k<r; ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return\
    \ out;\n}\n} // namespace inversion_detail\n\ntemplate<class Seq, class Less =\
    \ std::less<>>\nstd::uint64_t inversion_count(const Seq& a, Less less = {}) {\n\
    \    return inversion_detail::solve<false>(a,less).total;\n}\ntemplate<class Seq,\
    \ class Less = std::less<>>\nInversionProfile inversion_profile(const Seq& a,\
    \ Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n}\n\n\
    } // namespace eez::daily\n#line 4 \"daily/algorithm/RowColumnSwapDistance.hpp\"\
    \n#include <algorithm>\n#include <chrono>\n#include <concepts>\n#line 9 \"daily/algorithm/RowColumnSwapDistance.hpp\"\
    \n#include <limits>\n#line 11 \"daily/algorithm/RowColumnSwapDistance.hpp\"\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#line 15 \"daily/algorithm/RowColumnSwapDistance.hpp\"\
    \n\nnamespace eez::daily {\n\nclass RowColumnSwapDistance {\n    static std::vector<int>\
    \ identity(int n) {\n        std::vector<int> p(n);\n        std::iota(p.begin(),p.end(),0);\n\
    \        return p;\n    }\npublic:\n    static constexpr int max_small_axis =\
    \ 8;\n    static constexpr std::size_t default_order_limit = 40320;\n    enum\
    \ class State { optimal, impossible, unknown };\n    enum class Axis { row, column\
    \ };\n    struct Plan {\n        std::uint64_t count = 0;\n        // Element\
    \ at destination i comes from original row_order[i] / column_order[i].\n     \
    \   std::vector<int> row_order, column_order;\n        template<class Emit> void\
    \ for_each_swap(Emit emit) const {\n            auto axis = [&](Axis kind,const\
    \ std::vector<int>& target) {\n                auto cur=identity(static_cast<int>(target.size())),\
    \ pos=cur;\n                for (int i=0; i<static_cast<int>(target.size()); ++i)\
    \ {\n                    for (int j=pos[target[i]]; j>i; --j) {\n            \
    \            emit(kind,j-1); // swap current positions j-1 and j of this axis\n\
    \                        const int u=cur[j-1],v=cur[j];\n                    \
    \    std::swap(cur[j-1],cur[j]); pos[u]=j; pos[v]=j-1;\n                    }\n\
    \                }\n            };\n            axis(Axis::row,row_order); axis(Axis::column,column_order);\n\
    \        }\n    };\n    struct Result {\n        State state;\n        std::size_t\
    \ examined; // complete small-axis orders, not arbitrary search nodes\n      \
    \  std::optional<Plan> best; // valid whenever present; minimal iff state==optimal\n\
    \    };\n\n    // Rectangular integral/character grids. All cell values of equal\
    \ value are interchangeable.\n    template<class Grid>\n    static Result solve(const\
    \ Grid& p,const Grid& q,std::size_t order_limit=default_order_limit) {\n     \
    \   return solve_impl(p,q,order_limit,nullptr);\n    }\n\n    // A soft deadline:\
    \ preprocessing and a candidate already in progress are not interrupted.\n   \
    \ template<class Grid>\n    static Result solve_until(const Grid& p,const Grid&\
    \ q,std::chrono::steady_clock::time_point deadline,\n                        \
    \      std::size_t order_limit=default_order_limit) {\n        return solve_impl(p,q,order_limit,&deadline);\n\
    \    }\n\nprivate:\n    template<class Grid>\n    static Result solve_impl(const\
    \ Grid& p,const Grid& q,std::size_t order_limit,\n                           \
    \  const std::chrono::steady_clock::time_point* deadline) {\n        using Value=typename\
    \ Grid::value_type::value_type;\n        static_assert(std::integral<Value> &&\
    \ sizeof(Value)<=8);\n        auto width = [](const Grid& grid) {\n          \
    \  const std::size_t w=grid.empty()?0:grid.front().size();\n            for (const\
    \ auto& row:grid)\n                if (row.size()!=w) throw std::invalid_argument(\"\
    ragged grid\");\n            return w;\n        };\n        const auto wp=width(p),wq=width(q);\n\
    \        if (p.size()!=q.size() || wp!=wq) return {State::impossible,0,{}};\n\
    \        const std::size_t maxint = static_cast<std::size_t>(std::numeric_limits<int>::max());\n\
    \        if (wp>maxint || p.size()>maxint) throw std::length_error(\"row/column\
    \ index limit\");\n        const int h=static_cast<int>(p.size()),w=static_cast<int>(wp);\n\
    \        bool same=true;\n        for (int i=0;i<h && same;++i) for (int j=0;j<w;++j)\n\
    \            if (p[i][j]!=q[i][j]) { same=false; break; }\n        if (same) return\
    \ {State::optimal,0,Plan{0,identity(h),identity(w)}};\n        const bool transposed=h>w;\n\
    \        const int k=std::min(h,w), n=std::max(h,w);\n        const auto expired=[&]{\
    \ return deadline && std::chrono::steady_clock::now()>=*deadline; };\n       \
    \ if (k>max_small_axis || !order_limit || expired()) return {State::unknown,0,{}};\n\
    \        auto at = [&](const Grid& g,int i,int j)->Value {\n            return\
    \ transposed ? g[j][i] : g[i][j];\n        };\n        std::vector<std::vector<int>>\
    \ groups;\n        std::vector<int> labels;\n        for (int i=0;i<k;++i) {\n\
    \            int group=0;\n            for (;group<static_cast<int>(groups.size());++group)\
    \ {\n                int j=0, rep=groups[group][0];\n                while(j<n\
    \ && at(p,i,j)==at(p,rep,j)) ++j;\n                if(j==n) break;\n         \
    \   }\n            if(group==static_cast<int>(groups.size())) groups.emplace_back();\n\
    \            groups[group].push_back(i); labels.push_back(group);\n        }\n\
    \        const auto start=labels, id=identity(k);\n        auto profile_order\
    \ = [&](const Grid& g,const std::vector<int>& perm) {\n            auto sorted=identity(n);\n\
    \            std::sort(sorted.begin(),sorted.end(),[&](int x,int y) {\n      \
    \          for(int i:perm) {\n                    const Value a=at(g,i,x), b=at(g,i,y);\n\
    \                    if(a!=b) return a<b;\n                }\n               \
    \ return x<y; // stable matching of equal profiles\n            });\n        \
    \    return sorted;\n        };\n        const auto targets=profile_order(q,id);\n\
    \        Result result{State::unknown,0,{}};\n        do {\n            if(result.examined==order_limit\
    \ || expired()) return result;\n            ++result.examined;\n            std::vector<int>\
    \ used(groups.size()), a(k), b(n);\n            for(int i=0;i<k;++i) a[i]=groups[labels[i]][used[labels[i]]++];\n\
    \            const auto sources=profile_order(p,a);\n            bool ok=true;\n\
    \            for(int j=0;j<n && ok;++j) {\n                const int s=sources[j],t=targets[j];\n\
    \                for(int i=0;i<k;++i) if(at(p,a[i],s)!=at(q,i,t)) { ok=false;\
    \ break; }\n                b[t]=s;\n            }\n            if(ok) {\n   \
    \             const auto count=inversion_count(a)+inversion_count(b);\n      \
    \          if(!result.best || count<result.best->count) {\n                  \
    \  if(transposed) a.swap(b);\n                    result.best=Plan{count,std::move(a),std::move(b)};\n\
    \                }\n            }\n            std::next_permutation(labels.begin(),labels.end());\
    \ // wraps to sorted labels\n        } while(labels!=start);\n        result.state=result.best?State::optimal:State::impossible;\n\
    \        return result;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnSwapDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnSwapDistance.hpp.html\n\
    #include \"InversionCount.hpp\"\n#include <algorithm>\n#include <chrono>\n#include\
    \ <concepts>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nclass RowColumnSwapDistance {\n    static\
    \ std::vector<int> identity(int n) {\n        std::vector<int> p(n);\n       \
    \ std::iota(p.begin(),p.end(),0);\n        return p;\n    }\npublic:\n    static\
    \ constexpr int max_small_axis = 8;\n    static constexpr std::size_t default_order_limit\
    \ = 40320;\n    enum class State { optimal, impossible, unknown };\n    enum class\
    \ Axis { row, column };\n    struct Plan {\n        std::uint64_t count = 0;\n\
    \        // Element at destination i comes from original row_order[i] / column_order[i].\n\
    \        std::vector<int> row_order, column_order;\n        template<class Emit>\
    \ void for_each_swap(Emit emit) const {\n            auto axis = [&](Axis kind,const\
    \ std::vector<int>& target) {\n                auto cur=identity(static_cast<int>(target.size())),\
    \ pos=cur;\n                for (int i=0; i<static_cast<int>(target.size()); ++i)\
    \ {\n                    for (int j=pos[target[i]]; j>i; --j) {\n            \
    \            emit(kind,j-1); // swap current positions j-1 and j of this axis\n\
    \                        const int u=cur[j-1],v=cur[j];\n                    \
    \    std::swap(cur[j-1],cur[j]); pos[u]=j; pos[v]=j-1;\n                    }\n\
    \                }\n            };\n            axis(Axis::row,row_order); axis(Axis::column,column_order);\n\
    \        }\n    };\n    struct Result {\n        State state;\n        std::size_t\
    \ examined; // complete small-axis orders, not arbitrary search nodes\n      \
    \  std::optional<Plan> best; // valid whenever present; minimal iff state==optimal\n\
    \    };\n\n    // Rectangular integral/character grids. All cell values of equal\
    \ value are interchangeable.\n    template<class Grid>\n    static Result solve(const\
    \ Grid& p,const Grid& q,std::size_t order_limit=default_order_limit) {\n     \
    \   return solve_impl(p,q,order_limit,nullptr);\n    }\n\n    // A soft deadline:\
    \ preprocessing and a candidate already in progress are not interrupted.\n   \
    \ template<class Grid>\n    static Result solve_until(const Grid& p,const Grid&\
    \ q,std::chrono::steady_clock::time_point deadline,\n                        \
    \      std::size_t order_limit=default_order_limit) {\n        return solve_impl(p,q,order_limit,&deadline);\n\
    \    }\n\nprivate:\n    template<class Grid>\n    static Result solve_impl(const\
    \ Grid& p,const Grid& q,std::size_t order_limit,\n                           \
    \  const std::chrono::steady_clock::time_point* deadline) {\n        using Value=typename\
    \ Grid::value_type::value_type;\n        static_assert(std::integral<Value> &&\
    \ sizeof(Value)<=8);\n        auto width = [](const Grid& grid) {\n          \
    \  const std::size_t w=grid.empty()?0:grid.front().size();\n            for (const\
    \ auto& row:grid)\n                if (row.size()!=w) throw std::invalid_argument(\"\
    ragged grid\");\n            return w;\n        };\n        const auto wp=width(p),wq=width(q);\n\
    \        if (p.size()!=q.size() || wp!=wq) return {State::impossible,0,{}};\n\
    \        const std::size_t maxint = static_cast<std::size_t>(std::numeric_limits<int>::max());\n\
    \        if (wp>maxint || p.size()>maxint) throw std::length_error(\"row/column\
    \ index limit\");\n        const int h=static_cast<int>(p.size()),w=static_cast<int>(wp);\n\
    \        bool same=true;\n        for (int i=0;i<h && same;++i) for (int j=0;j<w;++j)\n\
    \            if (p[i][j]!=q[i][j]) { same=false; break; }\n        if (same) return\
    \ {State::optimal,0,Plan{0,identity(h),identity(w)}};\n        const bool transposed=h>w;\n\
    \        const int k=std::min(h,w), n=std::max(h,w);\n        const auto expired=[&]{\
    \ return deadline && std::chrono::steady_clock::now()>=*deadline; };\n       \
    \ if (k>max_small_axis || !order_limit || expired()) return {State::unknown,0,{}};\n\
    \        auto at = [&](const Grid& g,int i,int j)->Value {\n            return\
    \ transposed ? g[j][i] : g[i][j];\n        };\n        std::vector<std::vector<int>>\
    \ groups;\n        std::vector<int> labels;\n        for (int i=0;i<k;++i) {\n\
    \            int group=0;\n            for (;group<static_cast<int>(groups.size());++group)\
    \ {\n                int j=0, rep=groups[group][0];\n                while(j<n\
    \ && at(p,i,j)==at(p,rep,j)) ++j;\n                if(j==n) break;\n         \
    \   }\n            if(group==static_cast<int>(groups.size())) groups.emplace_back();\n\
    \            groups[group].push_back(i); labels.push_back(group);\n        }\n\
    \        const auto start=labels, id=identity(k);\n        auto profile_order\
    \ = [&](const Grid& g,const std::vector<int>& perm) {\n            auto sorted=identity(n);\n\
    \            std::sort(sorted.begin(),sorted.end(),[&](int x,int y) {\n      \
    \          for(int i:perm) {\n                    const Value a=at(g,i,x), b=at(g,i,y);\n\
    \                    if(a!=b) return a<b;\n                }\n               \
    \ return x<y; // stable matching of equal profiles\n            });\n        \
    \    return sorted;\n        };\n        const auto targets=profile_order(q,id);\n\
    \        Result result{State::unknown,0,{}};\n        do {\n            if(result.examined==order_limit\
    \ || expired()) return result;\n            ++result.examined;\n            std::vector<int>\
    \ used(groups.size()), a(k), b(n);\n            for(int i=0;i<k;++i) a[i]=groups[labels[i]][used[labels[i]]++];\n\
    \            const auto sources=profile_order(p,a);\n            bool ok=true;\n\
    \            for(int j=0;j<n && ok;++j) {\n                const int s=sources[j],t=targets[j];\n\
    \                for(int i=0;i<k;++i) if(at(p,a[i],s)!=at(q,i,t)) { ok=false;\
    \ break; }\n                b[t]=s;\n            }\n            if(ok) {\n   \
    \             const auto count=inversion_count(a)+inversion_count(b);\n      \
    \          if(!result.best || count<result.best->count) {\n                  \
    \  if(transposed) a.swap(b);\n                    result.best=Plan{count,std::move(a),std::move(b)};\n\
    \                }\n            }\n            std::next_permutation(labels.begin(),labels.end());\
    \ // wraps to sorted labels\n        } while(labels!=start);\n        result.state=result.best?State::optimal:State::impossible;\n\
    \        return result;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: daily/algorithm/RowColumnSwapDistance.hpp
  requiredBy:
  - tests/daily_row_column_swap_distance.cpp
  - verification/abc332d_row_column_swaps.cpp
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowColumnSwapDistance.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u884C\u30FB\u5217\u3092\u4EA4\u63DB\u3057\u3066\u30B0\
  \u30EA\u30C3\u30C9\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u624B\u6570"
---

同じ形の長方形グリッド $P,Q$ が与えられる。1 手で隣の **2 行を丸ごと交換**するか、隣の **2 列を丸ごと交換**する。
$P$ から $Q$ にできるかを判定し、できるなら最小手数と手順を求める。セルの値は重複してよい。

[AtCoder ABC332 D: Swapping Puzzle](https://atcoder.jp/contests/abc332/tasks/abc332_d) が該当する。縦横の短い方だけを列挙するので、例えば $2\times 20000$ のグリッドでも調べる行順は高々 2 通り。

## API

`RowColumnSwapDistance::solve(p,q,order_limit=40320)`。名前空間は `eez::daily`。
グリッドには `vector<vector<int>>`、`vector<string>` など、64 ビット以下の整数・文字を並べた長方形を渡す。比較は値の完全一致。行の長さがそろっていない場合は `invalid_argument`、等形で寸法が `int` の範囲を超えれば `length_error`。

| `result.state` | 確定したこと |
|---|---|
| `State::optimal` | `result.best` が最短手順。すでに一致なら 0 手。 |
| `State::impossible` | 形が違うか、全候補を調べて変換できなかった。 |
| `State::unknown` | 短い方の長さが 8 を超えるか、順番の検査数または時間の上限に達した。**No ではない**。`best` があればその手順で到達できるが、手数が最小とは限らない。 |

- `result.examined` は検査した短い軸の順番の個数。上限を 0 にしても、形の不一致と初めから同じグリッドは判定する。上限がちょうど全候補数なら打ち切りにはならない。
- `plan.count` は手順の手数（`uint64_t`）。`row_order[i]`、`column_order[j]` は、移動後の行 $i$・列 $j$ に来る元の行・列の番号。ともに 0 始まり。
- `plan.for_each_swap(emit)` は各手を実行順に `emit(axis,i)` へ渡す。`Axis::row` なら現在の行 $i,i+1$、`Axis::column` なら現在の列 $i,i+1$ を交換する。手数・最終順だけが必要なら展開しなくてよい。

経過時間にも上限をつける場合は `solve_until(p, q, std::chrono::steady_clock::now() + std::chrono::milliseconds(50))` を使う。最後に `order_limit` も渡せる。時刻を調べるのは形・初期一致の検査後と各候補を始める前で、処理中の候補を強制中断しない。打ち切り時の `examined` は最後まで検査した候補数で、`best` はその中の実行可能な手順に限る。時刻に依存しない結果が必要なら `solve` を使う。

## 使用例

```cpp
#include "daily/algorithm/RowColumnSwapDistance.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    using D = eez::daily::RowColumnSwapDistance;
    std::vector<std::string> p{"abc", "cba"}, q{"cba", "abc"};
    auto partial = D::solve(p, q, 1); // 行順を固定した 1 候補だけ
    assert(partial.state == D::State::unknown && partial.best->count == 3);
    auto all = D::solve(p, q);        // 行を 1 回交換する方が安い
    assert(all.state == D::State::optimal && all.best->count == 1);
    all.best->for_each_swap([&](D::Axis axis, int i) {
        if (axis == D::Axis::row) std::swap(p[i], p[i+1]);
        else for (auto& row : p) std::swap(row[i], row[i+1]);
    });
    assert(p == q);
}
```

## なぜ正しいか

短い方を行と呼ぶ（必要なら転置して見る）。行交換と列交換は順序を入れ替えても結果が同じ。元の行・列の並び順がそれぞれ $u,v$ に決まれば、必要な操作回数は **$u$ の転倒数と $v$ の転倒数の和**。各軸に隣接交換がその転倒数だけ必要で、両方の下界をそのまま達成できるからである。

1. 行の並び順 $u$ を一つ仮定する。内容が完全に同じ行同士の交換は、どの列の見た目も変えない。同内容の行は元の順序で割り当てると、その並びを表す行順のうち転倒数が最小になる。よって同内容の行を区別して列挙する必要はない。
2. 各列を、上から読んだセル値の列（列の署名）で分類する。並べ替えた $P$ の列署名と $Q$ の列署名の**多重集合が一致する**ことが、この $u$ で解けるための必要十分条件。
3. 同じ署名の出現は、元の添字が小さい順に目標側の小さい添字へ割り当てる。逆に交差させた 2 出現を入れ替えても結果のグリッドは変わらず、転倒数が減るからである。これで列側も最小になり、全行順の最小値が答えになる。

## 計算量・検証

短い寸法を $K$、長い寸法を $L$、検査した行順数を $T$ とする。全候補数は $K!$ を同内容の各行の出現回数の階乗で割った値。
既定上限は $8!$。$K\le8$ ならすべての候補を尽くせる。$K>8$ は、形の不一致や初めから一致する場合を除いて対象外。

固定上限を考慮しない処理の内訳は、検査前が $O(K^2L+KL\log L)$、候補ごとに $O(KL\log L+K\log K)$。対数は 1 以上とする。作業領域は $O(K+L)$。手順の展開は手数を $S$ として $O(K+L+S)$ 時間で、全手を保存しない。

小さな二値・三値盤面は、行・列を実際に隣接交換する幅優先探索で 277,409 組を照合した。ABC332 D の公式サンプル 4 件はローカル実行で一致（オンライン提出ではない）。
