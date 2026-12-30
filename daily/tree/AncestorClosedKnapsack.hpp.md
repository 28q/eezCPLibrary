---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_games_and_forests.cpp
    title: tests/daily_graph_games_and_forests.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/AncestorClosedKnapsack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/AncestorClosedKnapsack.hpp
  bundledCode: "#line 2 \"daily/tree/AncestorClosedKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/AncestorClosedKnapsack.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PrerequisiteItem { int parent; std::size_t weight;\
    \ std::int64_t value; };\nstruct PrerequisiteSelection {\n    std::size_t weight;\n\
    \    std::int64_t value;\n    std::vector<int> vertices;\n};\n\nclass AncestorClosedKnapsack\
    \ {\n    using Size=std::size_t;\n    using Val=std::int64_t;\n    Size width_;\n\
    \    std::vector<PrerequisiteItem> item_;\n    std::vector<int> order_;\n    std::vector<Size>\
    \ after_;\n    std::vector<std::optional<Val>> dp_;\n\n    static Val add(Val\
    \ a,Val b) {\n        if ((b>0 && a>std::numeric_limits<Val>::max()-b) ||\n  \
    \          (b<0 && a<std::numeric_limits<Val>::min()-b))\n            throw std::overflow_error(\"\
    prerequisite value sum\");\n        return a+b;\n    }\n    auto& at(Size row,Size\
    \ w) { return dp_[row*width_+w]; }\n    const auto& at(Size row,Size w) const\
    \ { return dp_[row*width_+w]; }\n    void check(Size w) const { if (w>=width_)\
    \ throw std::out_of_range(\"prerequisite capacity\"); }\n\npublic:\n    AncestorClosedKnapsack(std::span<const\
    \ PrerequisiteItem> items,Size capacity)\n        :width_(capacity+1),item_(items.begin(),items.end())\
    \ {\n        if (!width_ || items.size()>static_cast<Size>(std::numeric_limits<int>::max())\
    \ ||\n            items.size()+1>dp_.max_size()/width_) throw std::length_error(\"\
    prerequisite table size\");\n        const int n=static_cast<int>(items.size());\n\
    \        std::vector<std::vector<int>> child(n);\n        std::vector<int> roots;\n\
    \        for (int v=0;v<n;++v) {\n            const int p=items[v].parent;\n \
    \           if (p< -1 || p>=n) throw std::out_of_range(\"prerequisite parent\"\
    );\n            if (p==-1) roots.push_back(v); else child[p].push_back(v);\n \
    \       }\n        struct Frame { int v; Size i,row; };\n        std::vector<Frame>\
    \ stack;\n        auto push=[&](int v) {\n            stack.push_back({v,0,order_.size()});\n\
    \            order_.push_back(v); after_.push_back(0);\n        };\n        for\
    \ (int r:roots) {\n            push(r);\n            while (!stack.empty()) {\n\
    \                auto& x=stack.back();\n                if (x.i==child[x.v].size())\
    \ { after_[x.row]=order_.size(); stack.pop_back(); }\n                else push(child[x.v][x.i++]);\n\
    \            }\n        }\n        if (order_.size()!=items.size()) throw std::invalid_argument(\"\
    cyclic prerequisites\");\n        dp_.resize((order_.size()+1)*width_);\n    \
    \    at(order_.size(),0)=0;\n        for (Size i=order_.size();i-->0;) {\n   \
    \         const auto [p,w,v]=item_[order_[i]]; (void)p;\n            for (Size\
    \ j=0;j<width_;++j) {\n                auto& dst=at(i,j);\n                dst=at(after_[i],j);\n\
    \                if (j>=w && at(i+1,j-w)) {\n                    const Val take=add(v,*at(i+1,j-w));\n\
    \                    if (!dst || take>*dst) dst=take;\n                }\n   \
    \         }\n        }\n    }\n    std::optional<Val> exact_value(Size weight)\
    \ const { check(weight); return at(0,weight); }\n    std::optional<PrerequisiteSelection>\
    \ exact(Size weight) const {\n        const auto opt=exact_value(weight);\n  \
    \      if (!opt) return std::nullopt;\n        PrerequisiteSelection out{weight,*opt,{}};\n\
    \        for (Size i=0;i<order_.size();) {\n            if (at(after_[i],weight)==at(i,weight))\
    \ i=after_[i];\n            else { out.vertices.push_back(order_[i]); weight-=item_[order_[i]].weight;\
    \ ++i; }\n        }\n        return out;\n    }\n    PrerequisiteSelection best_at_most(Size\
    \ capacity) const {\n        check(capacity);\n        Size best=0;\n        for\
    \ (Size w=1;w<=capacity;++w)\n            if (at(0,w) && *at(0,w)>*at(0,best))\
    \ best=w;\n        return *exact(best);\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/AncestorClosedKnapsack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/AncestorClosedKnapsack.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PrerequisiteItem { int parent; std::size_t weight;\
    \ std::int64_t value; };\nstruct PrerequisiteSelection {\n    std::size_t weight;\n\
    \    std::int64_t value;\n    std::vector<int> vertices;\n};\n\nclass AncestorClosedKnapsack\
    \ {\n    using Size=std::size_t;\n    using Val=std::int64_t;\n    Size width_;\n\
    \    std::vector<PrerequisiteItem> item_;\n    std::vector<int> order_;\n    std::vector<Size>\
    \ after_;\n    std::vector<std::optional<Val>> dp_;\n\n    static Val add(Val\
    \ a,Val b) {\n        if ((b>0 && a>std::numeric_limits<Val>::max()-b) ||\n  \
    \          (b<0 && a<std::numeric_limits<Val>::min()-b))\n            throw std::overflow_error(\"\
    prerequisite value sum\");\n        return a+b;\n    }\n    auto& at(Size row,Size\
    \ w) { return dp_[row*width_+w]; }\n    const auto& at(Size row,Size w) const\
    \ { return dp_[row*width_+w]; }\n    void check(Size w) const { if (w>=width_)\
    \ throw std::out_of_range(\"prerequisite capacity\"); }\n\npublic:\n    AncestorClosedKnapsack(std::span<const\
    \ PrerequisiteItem> items,Size capacity)\n        :width_(capacity+1),item_(items.begin(),items.end())\
    \ {\n        if (!width_ || items.size()>static_cast<Size>(std::numeric_limits<int>::max())\
    \ ||\n            items.size()+1>dp_.max_size()/width_) throw std::length_error(\"\
    prerequisite table size\");\n        const int n=static_cast<int>(items.size());\n\
    \        std::vector<std::vector<int>> child(n);\n        std::vector<int> roots;\n\
    \        for (int v=0;v<n;++v) {\n            const int p=items[v].parent;\n \
    \           if (p< -1 || p>=n) throw std::out_of_range(\"prerequisite parent\"\
    );\n            if (p==-1) roots.push_back(v); else child[p].push_back(v);\n \
    \       }\n        struct Frame { int v; Size i,row; };\n        std::vector<Frame>\
    \ stack;\n        auto push=[&](int v) {\n            stack.push_back({v,0,order_.size()});\n\
    \            order_.push_back(v); after_.push_back(0);\n        };\n        for\
    \ (int r:roots) {\n            push(r);\n            while (!stack.empty()) {\n\
    \                auto& x=stack.back();\n                if (x.i==child[x.v].size())\
    \ { after_[x.row]=order_.size(); stack.pop_back(); }\n                else push(child[x.v][x.i++]);\n\
    \            }\n        }\n        if (order_.size()!=items.size()) throw std::invalid_argument(\"\
    cyclic prerequisites\");\n        dp_.resize((order_.size()+1)*width_);\n    \
    \    at(order_.size(),0)=0;\n        for (Size i=order_.size();i-->0;) {\n   \
    \         const auto [p,w,v]=item_[order_[i]]; (void)p;\n            for (Size\
    \ j=0;j<width_;++j) {\n                auto& dst=at(i,j);\n                dst=at(after_[i],j);\n\
    \                if (j>=w && at(i+1,j-w)) {\n                    const Val take=add(v,*at(i+1,j-w));\n\
    \                    if (!dst || take>*dst) dst=take;\n                }\n   \
    \         }\n        }\n    }\n    std::optional<Val> exact_value(Size weight)\
    \ const { check(weight); return at(0,weight); }\n    std::optional<PrerequisiteSelection>\
    \ exact(Size weight) const {\n        const auto opt=exact_value(weight);\n  \
    \      if (!opt) return std::nullopt;\n        PrerequisiteSelection out{weight,*opt,{}};\n\
    \        for (Size i=0;i<order_.size();) {\n            if (at(after_[i],weight)==at(i,weight))\
    \ i=after_[i];\n            else { out.vertices.push_back(order_[i]); weight-=item_[order_[i]].weight;\
    \ ++i; }\n        }\n        return out;\n    }\n    PrerequisiteSelection best_at_most(Size\
    \ capacity) const {\n        check(capacity);\n        Size best=0;\n        for\
    \ (Size w=1;w<=capacity;++w)\n            if (at(0,w) && *at(0,w)>*at(0,best))\
    \ best=w;\n        return *exact(best);\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/AncestorClosedKnapsack.hpp
  requiredBy:
  - tests/daily_graph_games_and_forests.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/AncestorClosedKnapsack.hpp
layout: document
title: "\u7956\u5148\u9078\u629E\u5236\u7D04\u4ED8\u304D\u30CA\u30C3\u30D7\u30B5\u30C3\
  \u30AF"
---

品物の重さ・価値と、選ぶときに必要な親の品物が与えられる。指定の総重さちょうど、または指定の上限以下で、最大価値と選んだ品物を求める。

前提のグラフは根付き森。重さは非負整数、価値は負でもよい。全ての品物は高々一度選択する。構築中に評価した候補の価値和が符号付き64ビットに収まらなければ `std::overflow_error`。その候補が照会の最適解になる必要はない。

## 問題例

根付き木上の重み・価値付き頂点に対し、選んだ頂点の全祖先を含む部分集合で、容量以下の最大価値を求める。

## API

`AncestorClosedKnapsack(items, capacity)` に `PrerequisiteItem{parent,weight,value}` の列を渡す。根の親は `-1`。
- `exact_value(weight)`：ちょうど指定の重さでの最大価値を `optional<int64_t>` で返します。実現できなければ `nullopt`。
- `exact(weight)`：総重さ・最適値と、選んだ $0$ 始まりの品物番号を返します。実現できなければ `nullopt`。品物番号の列は選択した品物の前順で、昇順とは限らない。
- `best_at_most(capacity)`：予算以下の最適解。空集合を許し、同じ価値なら総重さが最小の解を返します。

照会で指定する重さ・容量は構築時の上限以下であること。超えれば `std::out_of_range`。構築時に親番号の範囲外は `std::out_of_range`、親の閉路は `std::invalid_argument`、表の大きさの上限超過は `std::length_error`。

## 計算量

品物数 $N$、構築時の容量上限 $W$ として、構築時間・領域は $O(NW)$。品物なしなら容量軸だけで $O(W)$、容量 $0$ なら容量軸が1要素となり $O(N)$。両方 $0$ なら定数。
`exact_value` は $O(1)$、`exact` は $O(N)$、照会時の容量を $C$ とした `best_at_most(C)` は $O(N+C)$。品物も照会容量も $0$ なら復元・照会は定数時間。前順走査で、選ばない頂点の子孫を一度に飛ばす。

```cpp
#include "daily/tree/AncestorClosedKnapsack.hpp"
int main() {
    std::vector<eez::daily::PrerequisiteItem> items={ {-1,2,1},{0,1,8},{-1,2,5} };
    eez::daily::AncestorClosedKnapsack dp(items,3);
    return !(dp.exact_value(3)==9 && dp.best_at_most(2).value==5);
}
```
