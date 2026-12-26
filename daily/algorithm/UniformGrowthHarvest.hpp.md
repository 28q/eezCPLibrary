---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_06_samples.cpp
    title: tests/multiset_expansion_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformGrowthHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformGrowthHarvest.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformGrowthHarvest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformGrowthHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <deque>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\nclass UniformGrowthHarvest{\n\
    \    using U=std::uint64_t;U growth_=0,count_=0;std::deque<std::pair<U,U>> batches_;\n\
    public:\n    U size()const{return count_;}\n    void grow(U delta){if(delta>std::numeric_limits<U>::max()-growth_)throw\
    \ std::overflow_error(\"accumulated growth\");growth_+=delta;}\n    void plant(U\
    \ count=1){\n        if(!count)return;\n        if(count>std::numeric_limits<U>::max()-count_)throw\
    \ std::overflow_error(\"plant count\");\n        if(!batches_.empty() && batches_.back().first==growth_)batches_.back().second+=count;\n\
    \        else batches_.emplace_back(growth_,count);\n        count_+=count;\n\
    \    }\n    U harvest(U minimum_height){\n        U removed=0;\n        while(!batches_.empty()\
    \ && growth_-batches_.front().first>=minimum_height){removed+=batches_.front().second;batches_.pop_front();}\n\
    \        count_-=removed;return removed;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformGrowthHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformGrowthHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <deque>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\nclass UniformGrowthHarvest{\n\
    \    using U=std::uint64_t;U growth_=0,count_=0;std::deque<std::pair<U,U>> batches_;\n\
    public:\n    U size()const{return count_;}\n    void grow(U delta){if(delta>std::numeric_limits<U>::max()-growth_)throw\
    \ std::overflow_error(\"accumulated growth\");growth_+=delta;}\n    void plant(U\
    \ count=1){\n        if(!count)return;\n        if(count>std::numeric_limits<U>::max()-count_)throw\
    \ std::overflow_error(\"plant count\");\n        if(!batches_.empty() && batches_.back().first==growth_)batches_.back().second+=count;\n\
    \        else batches_.emplace_back(growth_,count);\n        count_+=count;\n\
    \    }\n    U harvest(U minimum_height){\n        U removed=0;\n        while(!batches_.empty()\
    \ && growth_-batches_.front().first>=minimum_height){removed+=batches_.front().second;batches_.pop_front();}\n\
    \        count_-=removed;return removed;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformGrowthHarvest.hpp
  requiredBy:
  - tests/multiset_expansion_06_samples.cpp
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformGrowthHarvest.hpp
layout: document
title: "\u690D\u3048\u305F\u682A\u3092\u4E00\u5F8B\u306B\u80B2\u3066\u3001\u6307\u5B9A\
  \u306E\u9AD8\u3055\u4EE5\u4E0A\u3092\u4E00\u62EC\u53CE\u7A6B\u3059\u308B"
---

高さ 0 の株をまとめて植える・全株を同じ非負量だけ育てる・指定高さ以上をすべて収穫する、という三操作を行う。 各収穫で取り除いた株数と残る株数を求める。

## API

`UniformGrowthHarvest g;`。`plant(count=1)`、`grow(delta)`、`harvest(min_height)`、`size()`。累積成長量または現在の株数が64ビットを超える更新は `overflow_error`。高さ 0 を収穫すると全株を回収する。

~~~cpp
#include "daily/algorithm/UniformGrowthHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    UniformGrowthHarvest g; g.plant(3); g.grow(4); g.plant(); g.grow(2); assert(g.harvest(5)==3 && g.size()==1);
}
~~~

## 正当性と計算量

累積成長量 $G$ を持ち、植えた時点 $g_i$ を記録すれば現在高は $G-g_i$。植え付け時点は単調なので、しきい値に達した株は常に先頭に並ぶ。同じ時点の株を一ロットにし、一度除いたロットは再訪しない。

全 $Q$ 操作で時間 $O(Q)$、空間は未収穫の植付ロット数に比例。
