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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalThreeWindowTurns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecimalThreeWindowTurns.hpp
  bundledCode: "#line 2 \"daily/algorithm/DecimalThreeWindowTurns.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalThreeWindowTurns.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n// Independently select any interval of length 1, 2,\
    \ or 3; advance or retreat\n// every palette index on that interval by one modulo\
    \ ten.\ninline std::optional<std::int64_t> decimal_three_window_turns(\n     \
    \   std::span<const int> p,std::span<const int> q){\n    const auto n=p.size();if(n!=q.size())return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    constexpr auto inf=std::numeric_limits<std::int64_t>::max()/4;\n\
    \    using Table=std::array<std::array<std::int64_t,10>,10>;\n    auto blank=[&](){Table\
    \ x;for(auto& row:x)row.fill(inf);return x;};\n    auto price=[](int r){return\
    \ std::min(r,10-r);};\n    auto dp=blank();dp[0][0]=0;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(p[i]<0 || p[i]>=10 || q[i]<0 || q[i]>=10)return std::nullopt;\n  \
    \      auto after=blank();\n        // Free the point-turn variable via a distance\
    \ transform on the 10-cycle.\n        auto one=dp;\n        for(int b=0;b<10;++b){\n\
    \            for(int a=0;a<20;++a)one[(a+1)%10][b]=std::min(one[(a+1)%10][b],one[a%10][b]+1);\n\
    \            for(int a=20;a>0;--a)one[(a-1)%10][b]=std::min(one[(a-1)%10][b],one[a%10][b]+1);\n\
    \        }\n        const int d=(q[i]-p[i]+10)%10;\n        for(int b=0;b<10;++b)for(int\
    \ y=0;y<(i+1<n?10:1);++y)for(int z=0;z<(i+2<n?10:1);++z){\n            auto& cell=after[(b+y+z)%10][z];\n\
    \            cell=std::min(cell,one[(d-y-z+20)%10][b]+price(y)+price(z));\n  \
    \      }\n        dp=after;\n    }\n    return dp[0][0];\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecimalThreeWindowTurns.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalThreeWindowTurns.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n// Independently select any interval of length 1, 2,\
    \ or 3; advance or retreat\n// every palette index on that interval by one modulo\
    \ ten.\ninline std::optional<std::int64_t> decimal_three_window_turns(\n     \
    \   std::span<const int> p,std::span<const int> q){\n    const auto n=p.size();if(n!=q.size())return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    constexpr auto inf=std::numeric_limits<std::int64_t>::max()/4;\n\
    \    using Table=std::array<std::array<std::int64_t,10>,10>;\n    auto blank=[&](){Table\
    \ x;for(auto& row:x)row.fill(inf);return x;};\n    auto price=[](int r){return\
    \ std::min(r,10-r);};\n    auto dp=blank();dp[0][0]=0;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(p[i]<0 || p[i]>=10 || q[i]<0 || q[i]>=10)return std::nullopt;\n  \
    \      auto after=blank();\n        // Free the point-turn variable via a distance\
    \ transform on the 10-cycle.\n        auto one=dp;\n        for(int b=0;b<10;++b){\n\
    \            for(int a=0;a<20;++a)one[(a+1)%10][b]=std::min(one[(a+1)%10][b],one[a%10][b]+1);\n\
    \            for(int a=20;a>0;--a)one[(a-1)%10][b]=std::min(one[(a-1)%10][b],one[a%10][b]+1);\n\
    \        }\n        const int d=(q[i]-p[i]+10)%10;\n        for(int b=0;b<10;++b)for(int\
    \ y=0;y<(i+1<n?10:1);++y)for(int z=0;z<(i+2<n?10:1);++z){\n            auto& cell=after[(b+y+z)%10][z];\n\
    \            cell=std::min(cell,one[(d-y-z+20)%10][b]+price(y)+price(z));\n  \
    \      }\n        dp=after;\n    }\n    return dp[0][0];\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DecimalThreeWindowTurns.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DecimalThreeWindowTurns.hpp
layout: document
title: "\u9577\u30551\u301C3\u306E\u533A\u9593\u3078\u306E mod 10 \u306E\u540C\u6642\
  \xB11\u306B\u3088\u308B\u5217\u5909\u63DB"
---

0～9 の色列で、連続する 1～3 点を一緒に一段進めるか戻して目標配色にする。 最小回転回数。

## API

`eez::daily::decimal_three_window_turns(p,q)`

個々の色は 9 の次が 0、0 の前が 9。列の端はつながない。範囲外・長さ違いは `std::nullopt`。 N が INT_MAX を超えると `std::length_error`。

**計算量：** 十色固定で $O(10^3N)$ 時間、$O(10^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DecimalThreeWindowTurns.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{9,9,9,1},q{0,0,0,2};
    assert(decimal_three_window_turns(p,q)==2);
}
~~~

## 成立する理由

どの区間の回転も可換なので、始点順にまとめる。同じ区間の正味回転が $x$ なら費用は $\min(x,10-x)$。左から、以前の手の効果を現在と次の二点について記録する。ここから始まる長さ 2,3 の回転量を試すと、長さ 1 の回転量はこの点を合わせるため一意に決まる。長さ 1 の選択は十色環上の距離変換で前計算し、次の二点の状態だけを渡す。
