---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_stocked_range_chmin_plan.cpp
    title: tests/daily_stocked_range_chmin_plan.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StockedRangeChminPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedRangeChminPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/StockedRangeChminPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedRangeChminPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <numeric>\n\
    #include <optional>\n#include <vector>\n\nnamespace eez::daily {\n\n// An interval\
    \ [l,r) needs one tool of value Q[l]. These intervals commute.\nstruct RangeClampRequirement\
    \ { std::size_t l, r; };\nstruct StockedRangeClampStep { std::size_t l, r, tool_id;\
    \ };\nstruct RangeClampStockLevel {\n    std::size_t target_index; // Q[target_index]\
    \ is this required value\n    std::size_t required, available;\n};\nenum class\
    \ RangeClampStatus { reachable, length_mismatch, wrong_direction, insufficient_stock\
    \ };\nstruct StockedRangeClampPlan {\n    RangeClampStatus status = RangeClampStatus::reachable;\n\
    \    std::optional<std::size_t> wrong_index;\n    std::vector<RangeClampStockLevel>\
    \ levels; // required thresholds only\n    std::vector<StockedRangeClampStep>\
    \ steps; // complete optimum or empty\n    bool reachable() const { return status\
    \ == RangeClampStatus::reachable; }\n    std::optional<std::size_t> minimum_operations()\
    \ const {\n        if (!reachable()) return std::nullopt;\n        return steps.size();\n\
    \    }\n};\n\nnamespace stocked_range_clamp_detail {\ntemplate<class P, class\
    \ Q, class Less>\nRangeClampStatus demand(const P& p, const Q& q, Less less,\n\
    \                        std::vector<RangeClampRequirement>& out, std::optional<std::size_t>&\
    \ bad) {\n    if (p.size() != q.size()) return RangeClampStatus::length_mismatch;\n\
    \    std::vector<std::size_t> open;\n    for (std::size_t i=0; i<p.size(); ++i)\
    \ {\n        if (less(p[i],q[i])) { bad=i; out.clear(); return RangeClampStatus::wrong_direction;\
    \ }\n        // If Q[i] is above a tool's threshold, that tool cannot cross position\
    \ i.\n        while (!open.empty() && less(q[out[open.back()].l],q[i])) open.pop_back();\n\
    \        if (!less(q[i],p[i])) continue;\n        if (!open.empty() && !less(q[i],q[out[open.back()].l]))\
    \ out[open.back()].r=i+1;\n        else {\n            open.push_back(out.size());\n\
    \            out.push_back({i,i+1});\n        }\n    }\n    return RangeClampStatus::reachable;\n\
    }\ntemplate<class P, class Q, class Less>\nstd::optional<std::vector<RangeClampRequirement>>\
    \ requirements(const P& p,const Q& q,Less less) {\n    std::vector<RangeClampRequirement>\
    \ r; std::optional<std::size_t> bad;\n    if (demand(p,q,less,r,bad) != RangeClampStatus::reachable)\
    \ return std::nullopt;\n    return r;\n}\ntemplate<class P, class Q, class Stock,\
    \ class Less>\nStockedRangeClampPlan solve(const P& p, const Q& q, const Stock&\
    \ stock, Less less) {\n    StockedRangeClampPlan h;\n    std::vector<RangeClampRequirement>\
    \ req;\n    h.status=demand(p,q,less,req,h.wrong_index);\n    if (!h.reachable()\
    \ || req.empty()) return h;\n\n    std::vector<std::size_t> rid(req.size()), sid(stock.size()),\
    \ chosen(req.size());\n    std::iota(rid.begin(),rid.end(),std::size_t(0));\n\
    \    std::iota(sid.begin(),sid.end(),std::size_t(0));\n    auto order = [&](const\
    \ auto& a,const auto& b,std::size_t i,std::size_t j) {\n        return less(a,b)\
    \ || (!less(b,a) && i<j);\n    };\n    std::sort(rid.begin(),rid.end(),[&](auto\
    \ i,auto j) {\n        return order(q[req[i].l],q[req[j].l],i,j);\n    });\n \
    \   std::sort(sid.begin(),sid.end(),[&](auto i,auto j) {\n        return order(stock[i],stock[j],i,j);\n\
    \    });\n\n    std::size_t s=0;\n    for (std::size_t i=0; i<rid.size();) {\n\
    \        const auto target=req[rid[i]].l;\n        std::size_t j=i+1;\n      \
    \  while (j<rid.size() && !less(q[target],q[req[rid[j]].l])) ++j;\n        while\
    \ (s<sid.size() && less(stock[sid[s]],q[target])) ++s;\n        const auto start=s;\n\
    \        while (s<sid.size() && !less(q[target],stock[sid[s]])) ++s;\n       \
    \ h.levels.push_back({target,j-i,s-start});\n        if (s-start<j-i) h.status=RangeClampStatus::insufficient_stock;\n\
    \        else for (std::size_t k=0; k<j-i; ++k) chosen[rid[i+k]]=sid[start+k];\n\
    \        i=j;\n    }\n    if (h.reachable()) {\n        h.steps.reserve(req.size());\n\
    \        for (std::size_t i=0; i<req.size(); ++i) h.steps.push_back({req[i].l,req[i].r,chosen[i]});\n\
    \    }\n    return h;\n}\n} // namespace stocked_range_clamp_detail\n\n// Requirements\
    \ without a supplied stock; nullopt for a length or direction mismatch.\ntemplate<class\
    \ P, class Q>\nauto range_chmin_requirements(const P& p,const Q& q) {\n    return\
    \ stocked_range_clamp_detail::requirements(p,q,std::less<>{});\n}\ntemplate<class\
    \ P, class Q>\nauto range_chmax_requirements(const P& p,const Q& q) {\n    return\
    \ stocked_range_clamp_detail::requirements(p,q,std::greater<>{});\n}\ntemplate<class\
    \ P, class Q, class Stock>\nauto stocked_range_chmin_plan(const P& p,const Q&\
    \ q,const Stock& stock) {\n    return stocked_range_clamp_detail::solve(p,q,stock,std::less<>{});\n\
    }\ntemplate<class P, class Q, class Stock>\nauto stocked_range_chmax_plan(const\
    \ P& p,const Q& q,const Stock& stock) {\n    return stocked_range_clamp_detail::solve(p,q,stock,std::greater<>{});\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedRangeChminPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StockedRangeChminPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <numeric>\n\
    #include <optional>\n#include <vector>\n\nnamespace eez::daily {\n\n// An interval\
    \ [l,r) needs one tool of value Q[l]. These intervals commute.\nstruct RangeClampRequirement\
    \ { std::size_t l, r; };\nstruct StockedRangeClampStep { std::size_t l, r, tool_id;\
    \ };\nstruct RangeClampStockLevel {\n    std::size_t target_index; // Q[target_index]\
    \ is this required value\n    std::size_t required, available;\n};\nenum class\
    \ RangeClampStatus { reachable, length_mismatch, wrong_direction, insufficient_stock\
    \ };\nstruct StockedRangeClampPlan {\n    RangeClampStatus status = RangeClampStatus::reachable;\n\
    \    std::optional<std::size_t> wrong_index;\n    std::vector<RangeClampStockLevel>\
    \ levels; // required thresholds only\n    std::vector<StockedRangeClampStep>\
    \ steps; // complete optimum or empty\n    bool reachable() const { return status\
    \ == RangeClampStatus::reachable; }\n    std::optional<std::size_t> minimum_operations()\
    \ const {\n        if (!reachable()) return std::nullopt;\n        return steps.size();\n\
    \    }\n};\n\nnamespace stocked_range_clamp_detail {\ntemplate<class P, class\
    \ Q, class Less>\nRangeClampStatus demand(const P& p, const Q& q, Less less,\n\
    \                        std::vector<RangeClampRequirement>& out, std::optional<std::size_t>&\
    \ bad) {\n    if (p.size() != q.size()) return RangeClampStatus::length_mismatch;\n\
    \    std::vector<std::size_t> open;\n    for (std::size_t i=0; i<p.size(); ++i)\
    \ {\n        if (less(p[i],q[i])) { bad=i; out.clear(); return RangeClampStatus::wrong_direction;\
    \ }\n        // If Q[i] is above a tool's threshold, that tool cannot cross position\
    \ i.\n        while (!open.empty() && less(q[out[open.back()].l],q[i])) open.pop_back();\n\
    \        if (!less(q[i],p[i])) continue;\n        if (!open.empty() && !less(q[i],q[out[open.back()].l]))\
    \ out[open.back()].r=i+1;\n        else {\n            open.push_back(out.size());\n\
    \            out.push_back({i,i+1});\n        }\n    }\n    return RangeClampStatus::reachable;\n\
    }\ntemplate<class P, class Q, class Less>\nstd::optional<std::vector<RangeClampRequirement>>\
    \ requirements(const P& p,const Q& q,Less less) {\n    std::vector<RangeClampRequirement>\
    \ r; std::optional<std::size_t> bad;\n    if (demand(p,q,less,r,bad) != RangeClampStatus::reachable)\
    \ return std::nullopt;\n    return r;\n}\ntemplate<class P, class Q, class Stock,\
    \ class Less>\nStockedRangeClampPlan solve(const P& p, const Q& q, const Stock&\
    \ stock, Less less) {\n    StockedRangeClampPlan h;\n    std::vector<RangeClampRequirement>\
    \ req;\n    h.status=demand(p,q,less,req,h.wrong_index);\n    if (!h.reachable()\
    \ || req.empty()) return h;\n\n    std::vector<std::size_t> rid(req.size()), sid(stock.size()),\
    \ chosen(req.size());\n    std::iota(rid.begin(),rid.end(),std::size_t(0));\n\
    \    std::iota(sid.begin(),sid.end(),std::size_t(0));\n    auto order = [&](const\
    \ auto& a,const auto& b,std::size_t i,std::size_t j) {\n        return less(a,b)\
    \ || (!less(b,a) && i<j);\n    };\n    std::sort(rid.begin(),rid.end(),[&](auto\
    \ i,auto j) {\n        return order(q[req[i].l],q[req[j].l],i,j);\n    });\n \
    \   std::sort(sid.begin(),sid.end(),[&](auto i,auto j) {\n        return order(stock[i],stock[j],i,j);\n\
    \    });\n\n    std::size_t s=0;\n    for (std::size_t i=0; i<rid.size();) {\n\
    \        const auto target=req[rid[i]].l;\n        std::size_t j=i+1;\n      \
    \  while (j<rid.size() && !less(q[target],q[req[rid[j]].l])) ++j;\n        while\
    \ (s<sid.size() && less(stock[sid[s]],q[target])) ++s;\n        const auto start=s;\n\
    \        while (s<sid.size() && !less(q[target],stock[sid[s]])) ++s;\n       \
    \ h.levels.push_back({target,j-i,s-start});\n        if (s-start<j-i) h.status=RangeClampStatus::insufficient_stock;\n\
    \        else for (std::size_t k=0; k<j-i; ++k) chosen[rid[i+k]]=sid[start+k];\n\
    \        i=j;\n    }\n    if (h.reachable()) {\n        h.steps.reserve(req.size());\n\
    \        for (std::size_t i=0; i<req.size(); ++i) h.steps.push_back({req[i].l,req[i].r,chosen[i]});\n\
    \    }\n    return h;\n}\n} // namespace stocked_range_clamp_detail\n\n// Requirements\
    \ without a supplied stock; nullopt for a length or direction mismatch.\ntemplate<class\
    \ P, class Q>\nauto range_chmin_requirements(const P& p,const Q& q) {\n    return\
    \ stocked_range_clamp_detail::requirements(p,q,std::less<>{});\n}\ntemplate<class\
    \ P, class Q>\nauto range_chmax_requirements(const P& p,const Q& q) {\n    return\
    \ stocked_range_clamp_detail::requirements(p,q,std::greater<>{});\n}\ntemplate<class\
    \ P, class Q, class Stock>\nauto stocked_range_chmin_plan(const P& p,const Q&\
    \ q,const Stock& stock) {\n    return stocked_range_clamp_detail::solve(p,q,stock,std::less<>{});\n\
    }\ntemplate<class P, class Q, class Stock>\nauto stocked_range_chmax_plan(const\
    \ P& p,const Q& q,const Stock& stock) {\n    return stocked_range_clamp_detail::solve(p,q,stock,std::greater<>{});\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StockedRangeChminPlan.hpp
  requiredBy:
  - tests/daily_stocked_range_chmin_plan.cpp
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StockedRangeChminPlan.hpp
layout: document
title: "\u5728\u5EAB\u4ED8\u304D\u533A\u9593 chmin\u30FBchmax \u3067\u5217\u3092\u4E00\
  \u81F4\u3055\u305B\u308B\u6700\u5C0F\u56DE\u6570"
---

## 問題

列 $P,Q$ と、各 1 回だけ使える道具の値 $H_0,\ldots,H_{M-1}$ が与えられる。1 手で未使用の道具 $j$ と区間 $[l,r)$ を選び、その区間の全要素を $P_i\gets\min(P_i,H_j)$ とする。$P$ を $Q$ にできるか、可能なら最小回数と手順を求める。同じ値の道具が複数あってよい。全ての手が chmax の場合も扱えるが、chmin と chmax は混在させない。

**区間の端だけでなく、間の目標値が重要。** $[4,4,4]\to[2,1,2]$ では、値 2 の道具を $[0,3)$ に、値 1 の道具を $[1,2)$ に使えば 2 手。ところが $[4,5,4]\to[2,5,2]$ では、中央を 2 まで下げられないので、値 2 の道具が **2 本** 必要になる。

## 使用例

~~~cpp
#include "daily/algorithm/StockedRangeChminPlan.hpp"
#include <algorithm>
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{4,4,4}, q{2,1,2}, tools{1,2,2};
    auto h=stocked_range_chmin_plan(p,q,tools);
    assert(h.minimum_operations()==2);
    for (auto [l,r,id]:h.steps)
        for (auto i=l;i<r;++i) p[i]=std::min(p[i],tools[id]);
    assert(p==q);

    p={4,5,4}; q={2,5,2}; tools={2,3};
    auto fail=stocked_range_chmin_plan(p,q,tools);
    assert(fail.status==RangeClampStatus::insufficient_stock);
    auto level=fail.levels.front();
    assert(q[level.target_index]==2 && level.required==2 && level.available==1);
}
~~~

## API

`eez::daily` 内。各列は `size()` と 0 始まりの添字アクセスを持ち、各要素は共通の全順序で比較できること。全ての区間は 0 始まりの半開区間。

- `range_chmin_requirements(p,q)` / `range_chmax_requirements(p,q)`：在庫未指定で最小手順を返す。各 `{l,r}` は **値 `q[l]`** の道具を区間 $[l,r)$ に 1 回使うことを表す。長さが違うか、変更方向に反する位置があれば `nullopt`。
- `stocked_range_chmin_plan(p,q,tools)` / `stocked_range_chmax_plan(p,q,tools)`：在庫を考慮した結果を返す。`status` は `reachable` / `length_mismatch` / `wrong_direction` / `insufficient_stock` のいずれか。方向に反する場合は最初の位置を `wrong_index` に返す。
- `result.levels`：各**必要な**道具の値につき 1 項。`q[target_index]` が道具の値、`required` は最低必要本数、`available` は与えた在庫の本数。在庫不足でも全ての必要な値について返す。長さや変更方向が不正なら空。
- `result.reachable()` は可否、`result.minimum_operations()` は最小回数（不可能なら `nullopt`）。`result.steps` は成功時に最短手順 `{l,r,tool_id}` を返す。`tool_id` は**入力の道具列の添字**で、各 ID は高々 1 回。不可能なら中途半端な手順を返さず空。初めから一致なら 0 手である。

道具数の制限付き区間 chmin は [Codeforces 1779D: Boris and His Amazing Haircut](https://codeforces.com/problemset/problem/1779/D) に対応する。区間を**現在の最大値・最小値**に揃える操作とは異なる。

## 必要十分条件と最小性

chmin ではまず全ての位置で $P_i\ge Q_i$ が必要。ある値 $h$ について、$P_i>Q_i=h$ となる位置を考える。そこを $h$ にするには、どこかで**ちょうど $h$** の道具を使わなければならない。一方、$Q_j>h$ の位置を区間に含めると取り返せない。従って、$Q_j\le h$ が連続する各ブロックのうち、このような変更必須位置を含むものの数だけ $h$ の道具が要る。

各ブロックの最初と最後の変更必須位置を 1 本の区間で覆えば、この下界に等しい。どの区間も途中の目標値を割らず、必要な全位置にちょうどその目標値の道具が届く。chmin は可換なので区間の実行順は任意。こうして得る値別の必要本数は**同時に達成**され、その和が総手数の最小値。在庫との比較がそのまま必要十分条件になる。chmax では大小を全て逆にするだけでよく、符号反転は不要。

## 計算量と検証

左から目標列を走査し、使用中の区間の値を単調スタックに保持する。今の $Q_i$ によって続けられなくなった区間を pop し、変更が必要なら同じ値の区間を延ばすか 1 つ開く。各区間は高々 1 回ずつ push・pop される。

- 在庫なしの要求計算：$O(N)$ 時間、$O(K)$ 領域（$K\le N$ は必要な道具数）。
- 在庫付き：要求と道具を値別に整列して割り当てる。$O(N+K\log K+M\log M)$ 時間、$O(K+M)$ 領域。各要素の比較・添字アクセスは定数時間とする。
- 小さい列では実際の「列と残り在庫」を状態に全探索し、最短回数と使用 ID を照合。特定の高さだけを 1 手、他を 0 手とする別の 0-1 BFS で、値別の必要本数も検証した。両方向に対して実施している。
