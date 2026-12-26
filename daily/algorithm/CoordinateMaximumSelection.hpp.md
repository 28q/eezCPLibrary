---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateMaximumSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoordinateMaximumSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/CoordinateMaximumSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateMaximumSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::size_t>> coordinate_maximum_selection(const\
    \ std::vector<std::vector<std::int32_t>>& candidates,std::span<const std::int32_t>\
    \ target){\n    std::vector<std::size_t> out;std::vector<bool> done(target.size());std::size_t\
    \ missing=done.size();\n    for(std::size_t i=0;i<candidates.size();++i){\n  \
    \      const auto& v=candidates[i];if(v.size()!=target.size())throw std::invalid_argument(\"\
    coordinate dimension\");\n        bool ok=true;for(std::size_t j=0;j<v.size();++j)if(v[j]>target[j])ok=false;\n\
    \        if(!ok)continue;\n        bool used=false;for(std::size_t j=0;j<v.size();++j)if(!done[j]\
    \ && v[j]==target[j]){done[j]=true;--missing;used=true;}\n        if(used || (target.empty()\
    \ && out.empty()))out.push_back(i);\n    }\n    if(missing||out.empty())return\
    \ std::nullopt;\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoordinateMaximumSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateMaximumSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::size_t>> coordinate_maximum_selection(const\
    \ std::vector<std::vector<std::int32_t>>& candidates,std::span<const std::int32_t>\
    \ target){\n    std::vector<std::size_t> out;std::vector<bool> done(target.size());std::size_t\
    \ missing=done.size();\n    for(std::size_t i=0;i<candidates.size();++i){\n  \
    \      const auto& v=candidates[i];if(v.size()!=target.size())throw std::invalid_argument(\"\
    coordinate dimension\");\n        bool ok=true;for(std::size_t j=0;j<v.size();++j)if(v[j]>target[j])ok=false;\n\
    \        if(!ok)continue;\n        bool used=false;for(std::size_t j=0;j<v.size();++j)if(!done[j]\
    \ && v[j]==target[j]){done[j]=true;--missing;used=true;}\n        if(used || (target.empty()\
    \ && out.empty()))out.push_back(i);\n    }\n    if(missing||out.empty())return\
    \ std::nullopt;\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CoordinateMaximumSelection.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CoordinateMaximumSelection.hpp
layout: document
title: "\u5EA7\u6A19\u6700\u5927\u3060\u3051\u3067\u76EE\u6A19\u30D9\u30AF\u30C8\u30EB\
  \u3092\u7D44\u307F\u7ACB\u3066\u308B"
---

同じ次元の整数ベクトルの袋が与えられる。空でない部分集合を選び、各座標で選んだ値の最大値を取る。 結果が指定ベクトルと一致する選択を返すか、不可能と判定する。

## API

`coordinate_maximum_selection(candidates,target)` は元添字列か `nullopt`。最小個数は保証しない。次元 0 では候補が 1 本あれば成功。異なる次元は不正。

~~~cpp
#include "daily/algorithm/CoordinateMaximumSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {2,5,3},{1,8,4},{1,7,5} };
    std::vector<std::int32_t> t{2,7,5}; auto p=coordinate_maximum_selection(a,t); assert(p && p->size()==2);
}
~~~

## 正当性と計算量

目標を一座標でも超す候補は選べない。残りが各座標で少なくとも一度目標値を達成することが必要十分。未達の座標を達成したベクトルだけを残せば、明示的な証人も得る。

候補数 $N$・次元 $D$ に対し時間 $O(ND+N+D)$、出力込み空間 $O(D+1)$。
