---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDominantRunner.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorityDominantRunner.hpp
  bundledCode: "#line 2 \"daily/algorithm/MajorityDominantRunner.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDominantRunner.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\
    \ majority_dominant_runner(const std::vector<std::vector<std::int32_t>>& rows){\n\
    \    if(rows.empty())return std::nullopt;\n    const auto d=rows.front().size();if(!d)throw\
    \ std::invalid_argument(\"no events\");\n    for(const auto& row:rows)if(row.size()!=d)throw\
    \ std::invalid_argument(\"ranking dimensions\");\n    auto beats=[&](auto i,auto\
    \ j){std::size_t votes=0;for(std::size_t t=0;t<d;++t)votes+=rows[i][t]<rows[j][t];return\
    \ votes>d/2;};\n    std::size_t candidate=0;for(std::size_t i=1;i<rows.size();++i)if(beats(i,candidate))candidate=i;\n\
    \    for(std::size_t i=0;i<rows.size();++i)if(i!=candidate && !beats(candidate,i))return\
    \ std::nullopt;\n    return candidate;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorityDominantRunner.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDominantRunner.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\
    \ majority_dominant_runner(const std::vector<std::vector<std::int32_t>>& rows){\n\
    \    if(rows.empty())return std::nullopt;\n    const auto d=rows.front().size();if(!d)throw\
    \ std::invalid_argument(\"no events\");\n    for(const auto& row:rows)if(row.size()!=d)throw\
    \ std::invalid_argument(\"ranking dimensions\");\n    auto beats=[&](auto i,auto\
    \ j){std::size_t votes=0;for(std::size_t t=0;t<d;++t)votes+=rows[i][t]<rows[j][t];return\
    \ votes>d/2;};\n    std::size_t candidate=0;for(std::size_t i=1;i<rows.size();++i)if(beats(i,candidate))candidate=i;\n\
    \    for(std::size_t i=0;i<rows.size();++i)if(i!=candidate && !beats(candidate,i))return\
    \ std::nullopt;\n    return candidate;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MajorityDominantRunner.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MajorityDominantRunner.hpp
layout: document
title: "\u5168\u30D9\u30AF\u30C8\u30EB\u306B\u6210\u5206\u306E\u904E\u534A\u6570\u3067\
  \u53B3\u5BC6\u306B\u5C0F\u3055\u3044\u30D9\u30AF\u30C8\u30EB\u3092\u63A2\u3059"
---

各選手の種目別記録が与えられ、小さい記録が勝ち、同記録は勝ちに含めない。相手ごとに全種目の厳密な過半数で勝つことを要求する。 全ての他選手に勝つ候補がいればその添字を返す。

## API

`majority_dominant_runner(rows)`。各行は同じ正の種目数でなければならない。選手 0 人または該当者なしは `nullopt`。多数勝ちは推移的とは限らず、比較関数としてソートしてはいけない。

~~~cpp
#include "daily/algorithm/MajorityDominantRunner.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {1,3,1},{2,1,2},{3,2,3} }; assert(majority_dominant_runner(a)==0);
}
~~~

## 正当性と計算量

候補を一人保ち、新たな選手が候補に勝つ場合だけ交代する。真の全勝者が存在するなら、登場時に現候補を必ず破り、その後は誰にも破られない。最後に残った候補を全員と直接照合すれば、循環や引き分けがあっても誤認しない。

選手数 $N$・種目数 $D$ として時間 $O(ND)$、追加空間 $O(1)$。
