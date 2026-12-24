---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_07.cpp
    title: tests/sequence_transforms/range_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostUphillIncrement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostUphillIncrement.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeftmostUphillIncrement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostUphillIncrement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Repeatedly add 1 at the leftmost\
    \ i with p[i]<p[i+1]. Locate one 1-based step.\ninline std::optional<std::size_t>\
    \ leftmost_uphill_increment(std::span<const int> p,std::uint64_t step){\n    if(!step)return\
    \ std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::pair<int,std::size_t>>\
    \ runs;\n    for(std::size_t j=0;j<p.size();++j){\n        auto l=j;\n       \
    \ while(!runs.empty() && runs.back().first<p[j]){\n            const auto [v,start]=runs.back();runs.pop_back();l=start;\n\
    \            const int to=runs.empty()?p[j]:std::min(p[j],runs.back().first);\n\
    \            const std::size_t width=j-l;\n            const std::uint64_t delta=std::uint64_t(std::int64_t(to)-v)*width;\n\
    \            if(step<=delta)return j-1-std::size_t((step-1)%width);\n        \
    \    step-=delta;\n        }\n        if(runs.empty() || runs.back().first>p[j])runs.emplace_back(p[j],l);\n\
    \    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostUphillIncrement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostUphillIncrement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Repeatedly add 1 at the leftmost\
    \ i with p[i]<p[i+1]. Locate one 1-based step.\ninline std::optional<std::size_t>\
    \ leftmost_uphill_increment(std::span<const int> p,std::uint64_t step){\n    if(!step)return\
    \ std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::pair<int,std::size_t>>\
    \ runs;\n    for(std::size_t j=0;j<p.size();++j){\n        auto l=j;\n       \
    \ while(!runs.empty() && runs.back().first<p[j]){\n            const auto [v,start]=runs.back();runs.pop_back();l=start;\n\
    \            const int to=runs.empty()?p[j]:std::min(p[j],runs.back().first);\n\
    \            const std::size_t width=j-l;\n            const std::uint64_t delta=std::uint64_t(std::int64_t(to)-v)*width;\n\
    \            if(step<=delta)return j-1-std::size_t((step-1)%width);\n        \
    \    step-=delta;\n        }\n        if(runs.empty() || runs.back().first>p[j])runs.emplace_back(p[j],l);\n\
    \    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeftmostUphillIncrement.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:43:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftmostUphillIncrement.hpp
layout: document
title: "\u5DE6\u7AEF\u306E\u4E0A\u308A\u5742\u3092\u6301\u3061\u4E0A\u3052\u308B\u7B2C\
  \ K \u624B\u3092\u7279\u5B9A\u3059\u308B"
---

右隣より低い最左の添字を選んで高さを一段増やす。指定された第 K 手がどの添字に当たるかを求める。 0 始まりの添字。

## API

`eez::daily::leftmost_uphill_increment(p,step)`

K は 1 始まり。第 K 手が存在しない、または K=0 の場合は std::nullopt。N≤INT_MAX。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/LeftmostUphillIncrement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,3};
    assert(leftmost_uphill_increment(p,3)==1 && !leftmost_uphill_increment(p,5));
}
~~~

## 成立する理由

左から一地点ずつ追加し、処理済み部分が非増加になるまでの操作をまとめる。末尾に高い地点が来ると、その左の最低の台地は右端から左端の順で一段ずつ持ち上がる。次の台地の高さまでの手数は幅と高さ差の積で、途中の操作は幅での剰余から直接求まる。各台地は単調スタックから一度だけ取り出される。
