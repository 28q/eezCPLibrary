---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_certificates_and_digits.cpp
    title: tests/daily_certificates_and_digits.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/NonAdjacentForm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/NonAdjacentForm.hpp
  bundledCode: "#line 2 \"daily/math/NonAdjacentForm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/NonAdjacentForm.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct SignedBinaryDigit {\n    unsigned bit;\n    std::int64_t digit;\n\
    };\n\n// n=sum(digit*2^bit), nonzero digits separated by at least width positions.\n\
    inline std::vector<SignedBinaryDigit> non_adjacent_form(std::uint64_t n,unsigned\
    \ width=2) {\n    using U=std::uint64_t;\n    using I=std::int64_t;\n    if(width<2\
    \ || width>64) throw std::invalid_argument(\"invalid signed binary window width\"\
    );\n    const auto mask=width==64?~U{0}:(U{1}<<width)-1,half=U{1}<<(width-1);\n\
    \    std::vector<SignedBinaryDigit> out;\n    for(unsigned bit=0;n;++bit) {\n\
    \        if(!(n&1)) { n>>=1;continue; }\n        const auto r=n&mask;\n      \
    \  if(r<half) {\n            out.push_back({bit,static_cast<I>(r)});\n       \
    \     n=(n-r)>>1;\n        } else {\n            const auto magnitude=(U{0}-r)&mask;\n\
    \            out.push_back({bit,-static_cast<I>(magnitude)});\n            //\
    \ n and magnitude are odd; their sum may require a 65th bit.\n            n=(n>>1)+(magnitude>>1)+1;\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/NonAdjacentForm.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/NonAdjacentForm.hpp.html\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct SignedBinaryDigit {\n    unsigned bit;\n    std::int64_t digit;\n};\n\n\
    // n=sum(digit*2^bit), nonzero digits separated by at least width positions.\n\
    inline std::vector<SignedBinaryDigit> non_adjacent_form(std::uint64_t n,unsigned\
    \ width=2) {\n    using U=std::uint64_t;\n    using I=std::int64_t;\n    if(width<2\
    \ || width>64) throw std::invalid_argument(\"invalid signed binary window width\"\
    );\n    const auto mask=width==64?~U{0}:(U{1}<<width)-1,half=U{1}<<(width-1);\n\
    \    std::vector<SignedBinaryDigit> out;\n    for(unsigned bit=0;n;++bit) {\n\
    \        if(!(n&1)) { n>>=1;continue; }\n        const auto r=n&mask;\n      \
    \  if(r<half) {\n            out.push_back({bit,static_cast<I>(r)});\n       \
    \     n=(n-r)>>1;\n        } else {\n            const auto magnitude=(U{0}-r)&mask;\n\
    \            out.push_back({bit,-static_cast<I>(magnitude)});\n            //\
    \ n and magnitude are odd; their sum may require a 65th bit.\n            n=(n>>1)+(magnitude>>1)+1;\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/NonAdjacentForm.hpp
  requiredBy:
  - tests/daily_certificates_and_digits.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/NonAdjacentForm.hpp
layout: document
title: "\u975E\u96A3\u63A5\u306A\u7B26\u53F7\u4ED8\u304D\u4E8C\u9032\u5C55\u958B"
---

## 問題

符号なし整数 $$n$$ と窓幅 $$w$$ が与えられる。非零の符号付き奇数桁が少なくとも $$w$$ 位置離れた二進展開を求める。

## API

`non_adjacent_form(n[,width])`

`n` は `uint64_t`、`width` の既定値は2。$2\le w\le64$ の範囲外は、$n=0$ でも `std::invalid_argument`。
ビット位置 `bit` の昇順で非零の項 `SignedBinaryDigit{bit,digit}` を返し、和 $\sum \mathrm{digit}\cdot 2^{\mathrm{bit}}$ が $n$ になる。
`digit` の型は `int64_t`。$n=0$ の展開は空列。
各成分の絶対値は $$2^{w-1}$$ 未満の奇数。窓幅 2 では通常の NAF。
最上位にビット64が現れる場合がある（例：$2^{64}-1=-1+2^{64}$）。
再合成にはビット64と負の項を表せる型を使う。符号なし64ビットを64以上シフトする式や、負の項を直接左シフトする式にはしない。

## 計算量

時間 $$O(\log(n+2))$$、出力を除く領域 $$O(1)$$。

## 使用例

~~~cpp
#include "daily/math/NonAdjacentForm.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto s=eez::daily::non_adjacent_form(15);
    assert(s.size()==2 && s[0].bit==0 && s[0].digit==-1 && s[1].bit==4 && s[1].digit==1);
}
~~~
