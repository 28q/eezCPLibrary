---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ModalCourseBundles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModalCourseBundles.hpp
  bundledCode: "#line 2 \"daily/algorithm/ModalCourseBundles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ModalCourseBundles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ModalCourseBundles {\n    std::size_t frequency, people;\n    std::vector<std::vector<std::int32_t>>\
    \ bundles;\n};\ninline ModalCourseBundles modal_course_bundles(std::span<const\
    \ std::vector<std::int32_t>> rosters) {\n    std::map<std::vector<std::int32_t>,\
    \ std::size_t> counts;\n    std::size_t high = 0;\n    for (auto row : rosters)\
    \ {\n        std::sort(row.begin(), row.end());\n        row.erase(std::unique(row.begin(),\
    \ row.end()), row.end());\n        high = std::max(high, ++counts[std::move(row)]);\n\
    \    }\n    ModalCourseBundles z{high, 0, {}};\n    for (const auto &[c, n] :\
    \ counts)\n        if (n == high) {\n            z.people += n;\n            z.bundles.push_back(c);\n\
    \        }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModalCourseBundles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ModalCourseBundles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ModalCourseBundles {\n    std::size_t frequency, people;\n    std::vector<std::vector<std::int32_t>>\
    \ bundles;\n};\ninline ModalCourseBundles modal_course_bundles(std::span<const\
    \ std::vector<std::int32_t>> rosters) {\n    std::map<std::vector<std::int32_t>,\
    \ std::size_t> counts;\n    std::size_t high = 0;\n    for (auto row : rosters)\
    \ {\n        std::sort(row.begin(), row.end());\n        row.erase(std::unique(row.begin(),\
    \ row.end()), row.end());\n        high = std::max(high, ++counts[std::move(row)]);\n\
    \    }\n    ModalCourseBundles z{high, 0, {}};\n    for (const auto &[c, n] :\
    \ counts)\n        if (n == high) {\n            z.people += n;\n            z.bundles.push_back(c);\n\
    \        }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ModalCourseBundles.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ModalCourseBundles.hpp
layout: document
title: "\u5C65\u4FEE\u9806\u3092\u533A\u5225\u305B\u305A\u79D1\u76EE\u306E\u7D44\u5408\
  \u305B\u3092\u96C6\u8A08\u3057\u3001\u4E00\u756A\u4EBA\u6C17\u306E\u7D44\u5408\u305B\
  \u306B\u5C5E\u3059\u308B\u4EBA\u6570\u3092\u6C42\u3081\u308B"
---

各人の選んだ科目リストを与える。科目の順序、同じリスト内の同じ科目の重複は無視して組合せを比較する。 最多の履修人数、その人数で並んだ組合せの一覧、それらに属する人数の合計を返す。

## API

`modal_course_bundles(rosters)`。科目IDは符号付き32ビット。空の履修も一つの組合せとして数える。

~~~cpp
#include "daily/algorithm/ModalCourseBundles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {1,2},{2,1},{3} }; auto z=modal_course_bundles(a); assert(z.frequency==2 && z.people==2);
}
~~~

## 正当性と計算量

リストごとに整列・重複除去すると集合が一致するちょうどその時に正準列が一致する。正準列を鍵に人数を数え、最大人数の鍵だけを取り出す。

人数 $N$、各リストの最大長 $K$、記載総数 $T$ で時間 $O((N+T)\log(N+1)+T\log(K+1))$、空間 $O(N+T)$。
