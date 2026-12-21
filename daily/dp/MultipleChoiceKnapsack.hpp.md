---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cluster_and_ranked_assignment.cpp
    title: tests/daily_cluster_and_ranked_assignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/MultipleChoiceKnapsack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MultipleChoiceKnapsack.hpp
  bundledCode: "#line 2 \"daily/dp/MultipleChoiceKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MultipleChoiceKnapsack.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct GroupedKnapsackItem\
    \ { std::size_t weight;std::int64_t value; };\nstruct MultipleChoiceKnapsackResult\
    \ {\n    std::int64_t value;\n    std::size_t weight;\n    std::vector<std::size_t>\
    \ item;\n};\n\ninline std::optional<MultipleChoiceKnapsackResult> multiple_choice_knapsack(\n\
    \    const std::vector<std::vector<GroupedKnapsackItem>>& groups,std::size_t capacity,bool\
    \ exact=false) {\n    using I=std::int64_t;\n    if (capacity==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"grouped knapsack capacity\");\n    for(const auto& g:groups)if(g.empty())return\
    \ std::nullopt;\n    std::vector<std::optional<I>> old(capacity+1),next(capacity+1);\n\
    \    std::vector<std::vector<std::size_t>> prev(groups.size(),std::vector<std::size_t>(capacity+1));\n\
    \    old[0]=0;\n    const auto add=[](I x,I y){\n        if((y>0&&x>std::numeric_limits<I>::max()-y)||(y<0&&x<std::numeric_limits<I>::min()-y))\n\
    \            throw std::overflow_error(\"grouped knapsack value\");\n        return\
    \ x+y;\n    };\n    for(std::size_t i=0;i<groups.size();++i){\n        for(auto&\
    \ x:next)x=std::nullopt;\n        for(std::size_t j=0;j<groups[i].size();++j){\n\
    \            const auto item=groups[i][j];\n            if(item.weight>capacity)continue;\n\
    \            for(std::size_t w=item.weight;w<=capacity;++w)if(old[w-item.weight]){\n\
    \                const auto x=add(*old[w-item.weight],item.value);\n         \
    \       if(!next[w]||x>*next[w]){next[w]=x;prev[i][w]=j;}\n            }\n   \
    \     }\n        old.swap(next);\n    }\n    std::size_t w=capacity;\n    if(!exact){\n\
    \        w=0;\n        for(std::size_t i=1;i<=capacity;++i)\n            if(old[i]&&(!old[w]||*old[i]>*old[w]))w=i;\n\
    \    }\n    if(!old[w])return std::nullopt;\n    MultipleChoiceKnapsackResult\
    \ result{*old[w],w,std::vector<std::size_t>(groups.size())};\n    for(auto i=groups.size();i--;){\n\
    \        const auto j=prev[i][w];\n        result.item[i]=j;w-=groups[i][j].weight;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MultipleChoiceKnapsack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/MultipleChoiceKnapsack.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct GroupedKnapsackItem\
    \ { std::size_t weight;std::int64_t value; };\nstruct MultipleChoiceKnapsackResult\
    \ {\n    std::int64_t value;\n    std::size_t weight;\n    std::vector<std::size_t>\
    \ item;\n};\n\ninline std::optional<MultipleChoiceKnapsackResult> multiple_choice_knapsack(\n\
    \    const std::vector<std::vector<GroupedKnapsackItem>>& groups,std::size_t capacity,bool\
    \ exact=false) {\n    using I=std::int64_t;\n    if (capacity==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"grouped knapsack capacity\");\n    for(const auto& g:groups)if(g.empty())return\
    \ std::nullopt;\n    std::vector<std::optional<I>> old(capacity+1),next(capacity+1);\n\
    \    std::vector<std::vector<std::size_t>> prev(groups.size(),std::vector<std::size_t>(capacity+1));\n\
    \    old[0]=0;\n    const auto add=[](I x,I y){\n        if((y>0&&x>std::numeric_limits<I>::max()-y)||(y<0&&x<std::numeric_limits<I>::min()-y))\n\
    \            throw std::overflow_error(\"grouped knapsack value\");\n        return\
    \ x+y;\n    };\n    for(std::size_t i=0;i<groups.size();++i){\n        for(auto&\
    \ x:next)x=std::nullopt;\n        for(std::size_t j=0;j<groups[i].size();++j){\n\
    \            const auto item=groups[i][j];\n            if(item.weight>capacity)continue;\n\
    \            for(std::size_t w=item.weight;w<=capacity;++w)if(old[w-item.weight]){\n\
    \                const auto x=add(*old[w-item.weight],item.value);\n         \
    \       if(!next[w]||x>*next[w]){next[w]=x;prev[i][w]=j;}\n            }\n   \
    \     }\n        old.swap(next);\n    }\n    std::size_t w=capacity;\n    if(!exact){\n\
    \        w=0;\n        for(std::size_t i=1;i<=capacity;++i)\n            if(old[i]&&(!old[w]||*old[i]>*old[w]))w=i;\n\
    \    }\n    if(!old[w])return std::nullopt;\n    MultipleChoiceKnapsackResult\
    \ result{*old[w],w,std::vector<std::size_t>(groups.size())};\n    for(auto i=groups.size();i--;){\n\
    \        const auto j=prev[i][w];\n        result.item[i]=j;w-=groups[i][j].weight;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/MultipleChoiceKnapsack.hpp
  requiredBy:
  - tests/daily_cluster_and_ranked_assignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/MultipleChoiceKnapsack.hpp
layout: document
title: "\u5404\u30B0\u30EB\u30FC\u30D7\u304B\u3089\u3061\u3087\u3046\u30691\u500B\u9078\
  \u3076\u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
---

品物のグループ列と容量に対して、各グループからちょうど1個選び、容量条件を満たす最大価値と選んだ品物を求める。

## API

- `eez::daily::multiple_choice_knapsack(groups,capacity,exact=false)`：品物は `GroupedKnapsackItem{weight,value}`。
- `value` が最大価値、`weight` が選んだ総重量、`item[i]` がグループ $i$ 内の0始まりの選択番号。容量以下のモードでは、同価値なら総重量が最小の選び方を返す。
- 通常は容量以下、`exact=true` で総重量を容量と一致させる。選べない場合は `nullopt`。空グループを含む入力は選べない。グループが0個なら空の選び方のみを候補とする。

## 制約（適用条件）

- 重さは非負、価値は負も可。DP で評価する途中の価値の和が `int64_t` を超えれば `overflow_error`。最大の `size_t` を容量に渡すと `length_error`。

## 計算量

グループ数 $G$、全候補数 $N$、容量 $W$ とする。$G>0$ なら時間 $O((N+G)(W+1))$、空間 $O(G(W+1))$。$G=0$ では容量表の確保と初期化に時間・空間 $O(W+1)$。

検索例：カテゴリごとに一つ選ぶ予算配分、ちょうど1品のグループDP、multiple choice knapsack exact capacity.

## 使用例

~~~cpp
#include "daily/dp/MultipleChoiceKnapsack.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<GroupedKnapsackItem>> groups{
        { {0, -1}, {2, 3}}, { {1, 4}}
    };
    const auto small = multiple_choice_knapsack(groups, 2);
    assert(small && small->value == 3 && small->weight == 1 && small->item[0] == 0);
    assert(!multiple_choice_knapsack(groups, 2, true));
}
~~~
