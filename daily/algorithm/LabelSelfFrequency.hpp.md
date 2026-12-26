---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_02_samples.cpp
    title: tests/multiset_expansion_02_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LabelSelfFrequency.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LabelSelfFrequency.hpp
  bundledCode: "#line 2 \"daily/algorithm/LabelSelfFrequency.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LabelSelfFrequency.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <span>\n\nnamespace\
    \ eez::daily {\ninline std::size_t minimum_self_frequency_deletions(std::span<const\
    \ std::uint32_t> values){\n    std::map<std::uint32_t,std::size_t> f;for(auto\
    \ x:values)++f[x];\n    auto removed=values.size();for(auto [x,c]:f)if(c>=x)removed-=x;\n\
    \    return removed;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LabelSelfFrequency.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LabelSelfFrequency.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <span>\n\nnamespace\
    \ eez::daily {\ninline std::size_t minimum_self_frequency_deletions(std::span<const\
    \ std::uint32_t> values){\n    std::map<std::uint32_t,std::size_t> f;for(auto\
    \ x:values)++f[x];\n    auto removed=values.size();for(auto [x,c]:f)if(c>=x)removed-=x;\n\
    \    return removed;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LabelSelfFrequency.hpp
  requiredBy:
  - tests/multiset_expansion_02_samples.cpp
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LabelSelfFrequency.hpp
layout: document
title: "\u5404\u7A2E\u985E\u306E\u983B\u5EA6\u3092\u30E9\u30D9\u30EB\u5024\u305D\u306E\
  \u3082\u306E\u306B\u305D\u308D\u3048\u308B"
---

非負整数の袋から一個ずつ削除できる。残った各値 $x$ はちょうど $x$ 個含まれる必要がある。 条件を満たす最少削除個数を求める。

## API

`minimum_self_frequency_deletions(values)` は `size_t` の削除数。0 は全消去、空袋は 0。全種類に共通の頻度を選ぶ問題ではなく、種類ごとに目標が固定される。

~~~cpp
#include "daily/algorithm/LabelSelfFrequency.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,2,2,4,1,0};
    assert(minimum_self_frequency_deletions(a)==3);
}
~~~

## 正当性と計算量

ある種類が $f$ 個なら、$f<x$ では残せず、$f\ge x$ では $x$ 個残すのが最も多い。種類間に制約がないので個別の最少削除数を足せる。

個数 $N$、異なる値の種類数 $D$ に対して時間 $O(N\log(D+2))$、追加空間 $O(D)$。
