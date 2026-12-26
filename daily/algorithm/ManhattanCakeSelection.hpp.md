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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanCakeSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanCakeSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/ManhattanCakeSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanCakeSelection.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ maximum_three_attribute_norm(std::span<const std::array<std::int64_t,3>> values,std::size_t\
    \ k){\n    if(k>values.size())return std::nullopt;\n    if(!k)return 0;\n    std::uint64_t\
    \ magnitude=0;\n    for(const auto& row:values)for(auto v:row){\n        auto\
    \ m=v<0?std::uint64_t(-(v+1))+1:std::uint64_t(v);\n        if(m>std::uint64_t(std::numeric_limits<std::int64_t>::max())-magnitude)throw\
    \ std::overflow_error(\"attribute magnitudes\");\n        magnitude+=m;\n    }\n\
    \    std::int64_t ans=0;std::vector<std::int64_t> s(values.size());\n    for(unsigned\
    \ bits=0;bits<8;++bits){\n        for(std::size_t i=0;i<values.size();++i){\n\
    \            s[i]=0;for(unsigned j=0;j<3;++j){const std::int64_t v=values[i][j];s[i]+=(bits>>j&1U)?v:-v;}\n\
    \        }\n        std::sort(s.begin(),s.end(),std::greater<>{});\n        auto\
    \ sum=std::accumulate(s.begin(),s.begin()+k,std::int64_t{0});ans=std::max(ans,sum);\n\
    \    }\n    return static_cast<std::uint64_t>(ans);\n}\ninline std::optional<std::uint64_t>\
    \ maximum_three_attribute_norm(std::span<const std::array<std::int32_t,3>> values,std::size_t\
    \ k){\n    std::vector<std::array<std::int64_t,3>> wide;wide.reserve(values.size());\n\
    \    for(auto v:values)wide.push_back({v[0],v[1],v[2]});\n    return maximum_three_attribute_norm(wide,k);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanCakeSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanCakeSelection.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ maximum_three_attribute_norm(std::span<const std::array<std::int64_t,3>> values,std::size_t\
    \ k){\n    if(k>values.size())return std::nullopt;\n    if(!k)return 0;\n    std::uint64_t\
    \ magnitude=0;\n    for(const auto& row:values)for(auto v:row){\n        auto\
    \ m=v<0?std::uint64_t(-(v+1))+1:std::uint64_t(v);\n        if(m>std::uint64_t(std::numeric_limits<std::int64_t>::max())-magnitude)throw\
    \ std::overflow_error(\"attribute magnitudes\");\n        magnitude+=m;\n    }\n\
    \    std::int64_t ans=0;std::vector<std::int64_t> s(values.size());\n    for(unsigned\
    \ bits=0;bits<8;++bits){\n        for(std::size_t i=0;i<values.size();++i){\n\
    \            s[i]=0;for(unsigned j=0;j<3;++j){const std::int64_t v=values[i][j];s[i]+=(bits>>j&1U)?v:-v;}\n\
    \        }\n        std::sort(s.begin(),s.end(),std::greater<>{});\n        auto\
    \ sum=std::accumulate(s.begin(),s.begin()+k,std::int64_t{0});ans=std::max(ans,sum);\n\
    \    }\n    return static_cast<std::uint64_t>(ans);\n}\ninline std::optional<std::uint64_t>\
    \ maximum_three_attribute_norm(std::span<const std::array<std::int32_t,3>> values,std::size_t\
    \ k){\n    std::vector<std::array<std::int64_t,3>> wide;wide.reserve(values.size());\n\
    \    for(auto v:values)wide.push_back({v[0],v[1],v[2]});\n    return maximum_three_attribute_norm(wide,k);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ManhattanCakeSelection.hpp
  requiredBy:
  - tests/multiset_expansion_02_samples.cpp
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ManhattanCakeSelection.hpp
layout: document
title: "\u4E09\u3064\u306E\u5C5E\u6027\u306E\u5408\u8A08\u30D9\u30AF\u30C8\u30EB\u306E\
  \u7D76\u5BFE\u5024\u548C\u3092\u6700\u5927\u306B\u3059\u308B"
---

符号つきの属性を三つ持つ品から、ちょうど $K$ 個を選ぶ。属性ごとに選択品の値を足してから各合計の絶対値を取る。 三属性の絶対値和の最大値を求める。

## API

`maximum_three_attribute_norm(values,k)`。各品は `array<int64_t,3>` または `array<int32_t,3>`。$K>N$ は `nullopt`、$K=0$ は 0。全入力座標の絶対値合計は符号付き64ビット以内とする（超過は `overflow_error`）。

~~~cpp
#include "daily/algorithm/ManhattanCakeSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::int32_t,3>> v{ {1,-4,2}, {-2,0,3} };
    assert(maximum_three_attribute_norm(v,1)==7);
}
~~~

## 正当性と計算量

絶対値和は三成分の符号を独立に選んだ 8 本の線形形式の最大。符号を固定すれば線形評価が大きい $K$ 品の選択が最適で、符号についての最大と選択についての最大を交換できる。

品数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
