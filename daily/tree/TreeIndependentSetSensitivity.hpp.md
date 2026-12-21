---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_pareto_and_moments.cpp
    title: tests/daily_graph_pareto_and_moments.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeIndependentSetSensitivity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeIndependentSetSensitivity.hpp
  bundledCode: "#line 2 \"daily/tree/TreeIndependentSetSensitivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeIndependentSetSensitivity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TreeIndependentSet { std::int64_t\
    \ weight; std::vector<int> vertices; };\n\nclass TreeIndependentSetSensitivity\
    \ {\n    using Val=std::int64_t;\n    std::vector<int> root_,parent_,order_;\n\
    \    std::vector<Val> down0_,down1_,all0_,all1_;\n    Val total_=0;\n    static\
    \ Val add(Val a,Val b) {\n        if ((b>0 && a>std::numeric_limits<Val>::max()-b)\
    \ ||\n            (b<0 && a<std::numeric_limits<Val>::min()-b)) throw std::overflow_error(\"\
    independent set weight\");\n        return a+b;\n    }\n    void check(int v)\
    \ const {\n        if (v<0 || static_cast<std::size_t>(v)>=root_.size()) throw\
    \ std::out_of_range(\"independent set vertex\");\n    }\n    Val fresh_best(int\
    \ v) const { return std::max(down0_[v],down1_[v]); }\n    std::pair<Val,Val> without_child(int\
    \ p,int v) const {\n        return {all0_[p]-fresh_best(v),all1_[p]-down0_[v]};\n\
    \    }\npublic:\n    TreeIndependentSetSensitivity(std::span<const Val> weight,std::span<const\
    \ std::pair<int,int>> edges) {\n        if (weight.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"independent set vertices\");\n        const\
    \ int n=static_cast<int>(weight.size());\n        root_.assign(n,-1); parent_.assign(n,-1);\n\
    \        std::vector<std::vector<int>> g(n);\n        for (auto [u,v]:edges) {\
    \ check(u); check(v); g[u].push_back(v); g[v].push_back(u); }\n        for (int\
    \ r=0;r<n;++r) if (root_[r]==-1) {\n            std::size_t start=order_.size();\n\
    \            root_[r]=r; order_.push_back(r);\n            for (auto i=start;i<order_.size();++i)\
    \ {\n                const int v=order_[i];\n                for (int w:g[v])\
    \ if (w!=parent_[v]) {\n                    if (root_[w]!=-1) throw std::invalid_argument(\"\
    expected an independent-set forest\");\n                    root_[w]=r; parent_[w]=v;\
    \ order_.push_back(w);\n                }\n            }\n        }\n        down0_.assign(n,0);\
    \ down1_.assign(weight.begin(),weight.end());\n        for (std::size_t i=order_.size();i-->0;)\
    \ {\n            const int v=order_[i],p=parent_[v];\n            if (p==-1) total_=add(total_,fresh_best(v));\n\
    \            else { down0_[p]=add(down0_[p],fresh_best(v)); down1_[p]=add(down1_[p],down0_[v]);\
    \ }\n        }\n        all0_=down0_; all1_=down1_;\n        for (int v:order_)\
    \ if (parent_[v]!=-1) {\n            const auto [a,b]=without_child(parent_[v],v);\n\
    \            all0_[v]=add(down0_[v],std::max(a,b)); all1_[v]=add(down1_[v],a);\n\
    \        }\n    }\n    Val optimum() const { return total_; }\n    Val pinned_value(int\
    \ v,bool included) const {\n        check(v);\n        return add(total_-fresh_best(root_[v]),included\
    \ ? all1_[v] : all0_[v]);\n    }\n    TreeIndependentSet witness(std::optional<std::pair<int,bool>>\
    \ pin=std::nullopt) const {\n        std::vector<int> placed(root_.size(),-1);\n\
    \        TreeIndependentSet out{total_,{}};\n        if (pin) {\n            auto\
    \ [v,choose]=*pin;\n            out.weight=pinned_value(v,choose);\n         \
    \   while (true) {\n                placed[v]=int(choose);\n                const\
    \ int p=parent_[v];\n                if (p==-1) break;\n                const\
    \ auto [a,b]=without_child(p,v);\n                choose=!choose && b>a;\n   \
    \             v=p;\n            }\n        }\n        for (int v:order_) {\n \
    \           const int p=parent_[v];\n            if (placed[v]<0) placed[v]=int((p==-1\
    \ || !placed[p]) && down1_[v]>down0_[v]);\n            if (placed[v]) out.vertices.push_back(v);\n\
    \        }\n        return out;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeIndependentSetSensitivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeIndependentSetSensitivity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TreeIndependentSet { std::int64_t\
    \ weight; std::vector<int> vertices; };\n\nclass TreeIndependentSetSensitivity\
    \ {\n    using Val=std::int64_t;\n    std::vector<int> root_,parent_,order_;\n\
    \    std::vector<Val> down0_,down1_,all0_,all1_;\n    Val total_=0;\n    static\
    \ Val add(Val a,Val b) {\n        if ((b>0 && a>std::numeric_limits<Val>::max()-b)\
    \ ||\n            (b<0 && a<std::numeric_limits<Val>::min()-b)) throw std::overflow_error(\"\
    independent set weight\");\n        return a+b;\n    }\n    void check(int v)\
    \ const {\n        if (v<0 || static_cast<std::size_t>(v)>=root_.size()) throw\
    \ std::out_of_range(\"independent set vertex\");\n    }\n    Val fresh_best(int\
    \ v) const { return std::max(down0_[v],down1_[v]); }\n    std::pair<Val,Val> without_child(int\
    \ p,int v) const {\n        return {all0_[p]-fresh_best(v),all1_[p]-down0_[v]};\n\
    \    }\npublic:\n    TreeIndependentSetSensitivity(std::span<const Val> weight,std::span<const\
    \ std::pair<int,int>> edges) {\n        if (weight.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"independent set vertices\");\n        const\
    \ int n=static_cast<int>(weight.size());\n        root_.assign(n,-1); parent_.assign(n,-1);\n\
    \        std::vector<std::vector<int>> g(n);\n        for (auto [u,v]:edges) {\
    \ check(u); check(v); g[u].push_back(v); g[v].push_back(u); }\n        for (int\
    \ r=0;r<n;++r) if (root_[r]==-1) {\n            std::size_t start=order_.size();\n\
    \            root_[r]=r; order_.push_back(r);\n            for (auto i=start;i<order_.size();++i)\
    \ {\n                const int v=order_[i];\n                for (int w:g[v])\
    \ if (w!=parent_[v]) {\n                    if (root_[w]!=-1) throw std::invalid_argument(\"\
    expected an independent-set forest\");\n                    root_[w]=r; parent_[w]=v;\
    \ order_.push_back(w);\n                }\n            }\n        }\n        down0_.assign(n,0);\
    \ down1_.assign(weight.begin(),weight.end());\n        for (std::size_t i=order_.size();i-->0;)\
    \ {\n            const int v=order_[i],p=parent_[v];\n            if (p==-1) total_=add(total_,fresh_best(v));\n\
    \            else { down0_[p]=add(down0_[p],fresh_best(v)); down1_[p]=add(down1_[p],down0_[v]);\
    \ }\n        }\n        all0_=down0_; all1_=down1_;\n        for (int v:order_)\
    \ if (parent_[v]!=-1) {\n            const auto [a,b]=without_child(parent_[v],v);\n\
    \            all0_[v]=add(down0_[v],std::max(a,b)); all1_[v]=add(down1_[v],a);\n\
    \        }\n    }\n    Val optimum() const { return total_; }\n    Val pinned_value(int\
    \ v,bool included) const {\n        check(v);\n        return add(total_-fresh_best(root_[v]),included\
    \ ? all1_[v] : all0_[v]);\n    }\n    TreeIndependentSet witness(std::optional<std::pair<int,bool>>\
    \ pin=std::nullopt) const {\n        std::vector<int> placed(root_.size(),-1);\n\
    \        TreeIndependentSet out{total_,{}};\n        if (pin) {\n            auto\
    \ [v,choose]=*pin;\n            out.weight=pinned_value(v,choose);\n         \
    \   while (true) {\n                placed[v]=int(choose);\n                const\
    \ int p=parent_[v];\n                if (p==-1) break;\n                const\
    \ auto [a,b]=without_child(p,v);\n                choose=!choose && b>a;\n   \
    \             v=p;\n            }\n        }\n        for (int v:order_) {\n \
    \           const int p=parent_[v];\n            if (placed[v]<0) placed[v]=int((p==-1\
    \ || !placed[p]) && down1_[v]>down0_[v]);\n            if (placed[v]) out.vertices.push_back(v);\n\
    \        }\n        return out;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeIndependentSetSensitivity.hpp
  requiredBy:
  - tests/daily_graph_pareto_and_moments.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeIndependentSetSensitivity.hpp
layout: document
title: "\u9802\u70B9\u3092\u56FA\u5B9A\u3057\u305F\u68EE\u306E\u6700\u5927\u91CD\u307F\
  \u72EC\u7ACB\u96C6\u5408"
---

頂点重み付きの森に対して、固定なし、または指定した一頂点を選ぶ・選ばない条件の下で、最大重み独立集合を求める。

隣接する二頂点は同時に選ばない。頂点重みは負でもよい。固定しないときは空集合を許す。固定は照会ごとに独立で、前の固定は引き継ぎません。
重みの中間和が符号付き 64 ビットに収まらなければ、最終的な答えが表せる場合でも `std::overflow_error`。絶対値の総和に上限を課す方式ではありません。

## 問題例

隣り合う部署を同時に選べない組織図に対し、指定部署を必ず採用または除外したときの最大評価と採用部署を求める。

## API

`TreeIndependentSetSensitivity(weight, edges)` を構築する。自己ループ・多重辺を含む閉路は `std::invalid_argument`。範囲外の辺端点・固定頂点は `std::out_of_range`。
- `optimum()`: 固定なしの最適値。
- `pinned_value(v,included)`: 頂点の選択状態を一つ固定した最適値。
- `witness(pin)`：`{weight, vertices}` で対応する最適値と頂点集合を返します。固定を渡す場合は `pair<int,bool>{v,included}`。
  最適解を一つ返し、頂点列の番号順は保証しません。固定を省略すれば空の森からも費用 $0$ の空集合が得られます。

## 計算量

構築時間・領域 $O(N)$、最適値の照会は $O(1)$、集合の復元は $O(N)$。選ぶ・選ばないの二状態の全根 DP を作り、必要な固定を根に向かって伝播してから残りの選択を復元する。

```cpp
#include "daily/tree/TreeIndependentSetSensitivity.hpp"
int main() {
    std::vector<std::int64_t> w={5,2,6};
    std::vector<std::pair<int,int>> e={ {0,1},{1,2} };
    eez::daily::TreeIndependentSetSensitivity a(w,e);
    return !(a.optimum()==11 && a.pinned_value(1,true)==2 && a.witness(std::pair{1,true}).weight==2);
}
```
