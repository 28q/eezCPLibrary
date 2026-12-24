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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BankComplementSorting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BankComplementSorting.hpp
  bundledCode: "#line 2 \"daily/algorithm/BankComplementSorting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BankComplementSorting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct BankComplementSort{std::vector<std::int64_t> values;};\n// Either\
    \ keep p[i], or replace it ONCE with b-p[i] using a reusable bank value b.\ninline\
    \ std::optional<BankComplementSort> bank_complement_sorting(\n        std::span<const\
    \ int> p,std::span<const int> bank){\n    std::vector<int> b(bank.begin(),bank.end());std::sort(b.begin(),b.end());\n\
    \    BankComplementSort out;out.values.reserve(p.size());\n    std::int64_t previous=std::numeric_limits<std::int64_t>::lowest();\n\
    \    for(int x:p){\n        auto v=std::numeric_limits<std::int64_t>::max();\n\
    \        if(x>=previous)v=x;\n        // The first lower bound is unbounded and\
    \ must not add to INT64_MIN.\n        const auto it=out.values.empty()?b.begin():std::lower_bound(b.begin(),b.end(),previous+x);\n\
    \        if(it!=b.end())v=std::min(v,std::int64_t(*it)-x);\n        if(v==std::numeric_limits<std::int64_t>::max())return\
    \ std::nullopt;\n        out.values.push_back(v);previous=v;\n    }\n    return\
    \ out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BankComplementSorting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BankComplementSorting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct BankComplementSort{std::vector<std::int64_t> values;};\n// Either\
    \ keep p[i], or replace it ONCE with b-p[i] using a reusable bank value b.\ninline\
    \ std::optional<BankComplementSort> bank_complement_sorting(\n        std::span<const\
    \ int> p,std::span<const int> bank){\n    std::vector<int> b(bank.begin(),bank.end());std::sort(b.begin(),b.end());\n\
    \    BankComplementSort out;out.values.reserve(p.size());\n    std::int64_t previous=std::numeric_limits<std::int64_t>::lowest();\n\
    \    for(int x:p){\n        auto v=std::numeric_limits<std::int64_t>::max();\n\
    \        if(x>=previous)v=x;\n        // The first lower bound is unbounded and\
    \ must not add to INT64_MIN.\n        const auto it=out.values.empty()?b.begin():std::lower_bound(b.begin(),b.end(),previous+x);\n\
    \        if(it!=b.end())v=std::min(v,std::int64_t(*it)-x);\n        if(v==std::numeric_limits<std::int64_t>::max())return\
    \ std::nullopt;\n        out.values.push_back(v);previous=v;\n    }\n    return\
    \ out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BankComplementSorting.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BankComplementSorting.hpp
layout: document
title: "\u5404\u70B9\u3092\u5019\u88DC\u3068\u306E\u5DEE\u306B\u4E00\u5EA6\u3060\u3051\
  \u7F6E\u304D\u63DB\u3048\u3066\u6574\u5217\u3059\u308B"
---

各要素 x をそのままにするか、候補 b を選んで一度だけ b−x に置き換え、列を非減少にする。 可能な辞書順最小の完成列。

## API

`eez::daily::bank_complement_sorting(p,bank)`

候補 b は位置間で再利用可能。値は int64_t に拡張して返す。不能は std::nullopt。

**計算量：** 候補数 $M$ として $O((N+M)\log(M+2))$ 時間、出力込み $O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BankComplementSorting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2},b{4};
    auto a=bank_complement_sorting(p,b);
    assert(a && (a->values==std::vector<std::int64_t>{1,1,2}));
}
~~~

## 成立する理由

前の確定値を v とすると、現位置では v 以上になる選択肢の最小を選んでよい。小さい値を選んでも残りが選べる値は減らないためである。反射後の候補は b の順に並び、$b\ge v+x$ の最小候補を二分探索すればよい。
