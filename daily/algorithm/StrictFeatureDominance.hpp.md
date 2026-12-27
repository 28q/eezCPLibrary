---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictFeatureDominance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictFeatureDominance.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrictFeatureDominance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictFeatureDominance.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct FeaturePricedProduct\
    \ {\n    std::uint64_t price;\n    std::vector<std::uint32_t> features;\n};\n\
    inline std::optional<std::pair<std::size_t, std::size_t>>\nstrict_feature_dominance(std::vector<FeaturePricedProduct>\
    \ p) {\n    for (auto &x : p) {\n        auto &f = x.features;\n        std::sort(f.begin(),\
    \ f.end());\n        f.erase(std::unique(f.begin(), f.end()), f.end());\n    }\n\
    \    for (std::size_t i = 0; i < p.size(); ++i) {\n        for (std::size_t j\
    \ = 0; j < p.size(); ++j) {\n            auto const &a = p[i];\n            auto\
    \ const &b = p[j];\n            if (b.price > a.price || a.features.size() > b.features.size()\
    \ ||\n                (a.price == b.price && a.features.size() == b.features.size()))\n\
    \                continue;\n            if (std::includes(b.features.begin(),\
    \ b.features.end(), a.features.begin(), a.features.end()))\n                return\
    \ std::pair{i, j};\n        }\n    }\n    return std::nullopt;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictFeatureDominance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictFeatureDominance.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct FeaturePricedProduct\
    \ {\n    std::uint64_t price;\n    std::vector<std::uint32_t> features;\n};\n\
    inline std::optional<std::pair<std::size_t, std::size_t>>\nstrict_feature_dominance(std::vector<FeaturePricedProduct>\
    \ p) {\n    for (auto &x : p) {\n        auto &f = x.features;\n        std::sort(f.begin(),\
    \ f.end());\n        f.erase(std::unique(f.begin(), f.end()), f.end());\n    }\n\
    \    for (std::size_t i = 0; i < p.size(); ++i) {\n        for (std::size_t j\
    \ = 0; j < p.size(); ++j) {\n            auto const &a = p[i];\n            auto\
    \ const &b = p[j];\n            if (b.price > a.price || a.features.size() > b.features.size()\
    \ ||\n                (a.price == b.price && a.features.size() == b.features.size()))\n\
    \                continue;\n            if (std::includes(b.features.begin(),\
    \ b.features.end(), a.features.begin(), a.features.end()))\n                return\
    \ std::pair{i, j};\n        }\n    }\n    return std::nullopt;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictFeatureDominance.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictFeatureDominance.hpp
layout: document
title: "\u4ED6\u88FD\u54C1\u304C\u5B89\u3055\u3068\u6A5F\u80FD\u5305\u542B\u306E\u4E21\
  \u65B9\u3067\u52DD\u308B\u4F8B\u3092\u691C\u51FA\u3059\u308B"
---

各製品は価格と機能集合を持つ。代替品が同額以下で元の全機能を持ち、さらに安いか機能が真に多いときに厳密優越とする。 厳密優越される製品と、それを優越する代替品の添字を一例返す。

## API

`strict_feature_dominance(products)`。機能番号は32ビット、同一製品内の重複機能は一つにまとめる。全条件同じ二製品は厳密優越にならない。

~~~cpp
#include "daily/algorithm/StrictFeatureDominance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<FeaturePricedProduct>p{ {10,{1,1}},{10,{2,1}} }; auto z=strict_feature_dominance(p); assert(z && z->first==0 && z->second==1);
}
~~~

## 正当性と計算量

価格・機能数で候補を絞り、ソートした機能リストを二本のポインタで包含判定する。集合の真包含は、包含して項数が異なることと同値。

製品数 $N$、一製品の最大記載数 $F$ として時間 $O(NF\log F+N^2(F+1))$、空間 $O(N(F+1))$。
