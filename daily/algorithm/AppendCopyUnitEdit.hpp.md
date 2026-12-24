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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AppendCopyUnitEdit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppendCopyUnitEdit.hpp
  bundledCode: "#line 2 \"daily/algorithm/AppendCopyUnitEdit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AppendCopyUnitEdit.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct AppendCopyEditAnswer{std::int64_t moves;std::size_t source;int value_when_copied;};\n\
    // One appended copy is compulsory; all other moves +/-1 at one position.\ninline\
    \ std::optional<AppendCopyEditAnswer> append_copy_unit_edit(\n        std::span<const\
    \ int> p,std::span<const int> q){\n    const auto n=p.size();if(!n || q.empty()\
    \ || q.size()-1!=n)return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    auto dist=[](int a,int b){return\
    \ a>b?std::int64_t(a)-b:std::int64_t(b)-a;};\n    std::int64_t sum=1,extra=std::numeric_limits<std::int64_t>::max();std::size_t\
    \ id=0;int value=0;\n    for(std::size_t i=0;i<n;++i){\n        sum+=dist(p[i],q[i]);\n\
    \        const auto x=std::clamp(q.back(),std::min(p[i],q[i]),std::max(p[i],q[i]));\n\
    \        if(auto c=dist(x,q.back());c<extra){extra=c;id=i;value=x;}\n    }\n \
    \   // n<=INT_MAX; even 1+(n+1)*UINT32_MAX fits int64_t for 32-bit int.\n    return\
    \ AppendCopyEditAnswer{sum+extra,id,value};\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppendCopyUnitEdit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AppendCopyUnitEdit.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct AppendCopyEditAnswer{std::int64_t moves;std::size_t source;int value_when_copied;};\n\
    // One appended copy is compulsory; all other moves +/-1 at one position.\ninline\
    \ std::optional<AppendCopyEditAnswer> append_copy_unit_edit(\n        std::span<const\
    \ int> p,std::span<const int> q){\n    const auto n=p.size();if(!n || q.empty()\
    \ || q.size()-1!=n)return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    auto dist=[](int a,int b){return\
    \ a>b?std::int64_t(a)-b:std::int64_t(b)-a;};\n    std::int64_t sum=1,extra=std::numeric_limits<std::int64_t>::max();std::size_t\
    \ id=0;int value=0;\n    for(std::size_t i=0;i<n;++i){\n        sum+=dist(p[i],q[i]);\n\
    \        const auto x=std::clamp(q.back(),std::min(p[i],q[i]),std::max(p[i],q[i]));\n\
    \        if(auto c=dist(x,q.back());c<extra){extra=c;id=i;value=x;}\n    }\n \
    \   // n<=INT_MAX; even 1+(n+1)*UINT32_MAX fits int64_t for 32-bit int.\n    return\
    \ AppendCopyEditAnswer{sum+extra,id,value};\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AppendCopyUnitEdit.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AppendCopyUnitEdit.hpp
layout: document
title: "\u9014\u4E2D\u306E\u5024\u3092\u4E00\u5EA6\u30B3\u30D4\u30FC\u3057\u3066\u672B\
  \u5C3E\u306B\u8FFD\u52A0\u3059\u308B"
---

一点を 1 増減し、途中で一度だけ既存の値を末尾に足して、長さが 1 大きい列に変える。 最小回数・コピー元・その時点の値。

## API

`eez::daily::append_copy_unit_edit(p,q)`

空の列にはコピー元がない。Q の長さが N+1 でない場合も `std::nullopt`。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AppendCopyUnitEdit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,9}, q{6,7,5};
    auto a=append_copy_unit_edit(p,q);
    assert(a && a->moves==7 && a->value_when_copied==5);
}
~~~

## 成立する理由

元の各点を目標に動かす距離の総和とコピー一手が下界になる。位置 $i$ が元の値から目標にまっすぐ進む途中の値なら、どれでも余分な移動なしで複製できる。最後の追加要素の目標値をこの区間に射影した値が最良。区間の外まで寄り道してコピーする方法は、寄り道をせず追加要素だけを動かすより安くならない。全位置を比較する。
