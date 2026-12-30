---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_03.cpp
    title: tests/sequence_transforms/range_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EnclosedRunInversion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnclosedRunInversion.hpp
  bundledCode: "#line 2 \"daily/algorithm/EnclosedRunInversion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EnclosedRunInversion.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Complement an entire maximal binary\
    \ run only if it has neighbors on both sides.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ enclosed_run_inversion(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    const auto n=p.size();if(q.size()!=n)return std::nullopt;\n    for(std::size_t\
    \ i=0;i<n;++i)if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;\n\
    \    if(n && (p.front()!=q.front() || p.back()!=q.back()))return std::nullopt;\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t open=n;\n\
    \    for(std::size_t i=1;i<n;++i){\n        const bool a=p[i]!=p[i-1], b=q[i]!=q[i-1];\n\
    \        if(b){if(!a || open!=n)return std::nullopt;}\n        else if(a){\n \
    \           if(open==n)open=i;\n            else{out.emplace_back(open,i);open=n;}\n\
    \        }\n    }\n    return open==n?std::optional{out}:std::nullopt;\n}\n} \
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnclosedRunInversion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EnclosedRunInversion.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Complement an entire maximal binary\
    \ run only if it has neighbors on both sides.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ enclosed_run_inversion(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    const auto n=p.size();if(q.size()!=n)return std::nullopt;\n    for(std::size_t\
    \ i=0;i<n;++i)if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;\n\
    \    if(n && (p.front()!=q.front() || p.back()!=q.back()))return std::nullopt;\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t open=n;\n\
    \    for(std::size_t i=1;i<n;++i){\n        const bool a=p[i]!=p[i-1], b=q[i]!=q[i-1];\n\
    \        if(b){if(!a || open!=n)return std::nullopt;}\n        else if(a){\n \
    \           if(open==n)open=i;\n            else{out.emplace_back(open,i);open=n;}\n\
    \        }\n    }\n    return open==n?std::optional{out}:std::nullopt;\n}\n} \
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EnclosedRunInversion.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EnclosedRunInversion.hpp
layout: document
title: "\u4E21\u7AEF\u306B\u89E6\u308C\u306A\u3044\u6975\u5927\u540C\u5024\u533A\u9593\
  \u306E\u30D3\u30C3\u30C8\u53CD\u8EE2\u306B\u3088\u308B\u5217\u5909\u63DB"
---

二値列で、先頭・末尾に触れない極大な同色区間だけを全反転して目標列にする。 合法な最短区間列。

## API

`eez::daily::enclosed_run_inversion(p,q)`

各手の結果の区間は半開。非二値・長さ違い・不能は `std::nullopt`。

**計算量：** $O(N)$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EnclosedRunInversion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,1,0},q(4);
    auto a=enclosed_run_inversion(p,q);
    assert(a && a->front().first==1 && a->front().second==3);
}
~~~

## 成立する理由

一手は元の色の境界を二つ消し、新しい境界は作らない。目標境界は元から存在し続ける必要があり、それらの間ごとに消える境界数が偶数でなければならない。先頭の色を維持し、各領域の消す境界を左から二つずつ結べば、その区間は実行時にも極大な内部連である。手数は消える境界数の半分で強制される。
