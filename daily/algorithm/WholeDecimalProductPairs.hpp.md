---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_14.cpp
    title: tests/multiset_expansion_14.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_14_samples.cpp
    title: tests/multiset_expansion_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WholeDecimalProductPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholeDecimalProductPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/WholeDecimalProductPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WholeDecimalProductPairs.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ whole_decimal_product_pairs(std::span<const std::string> decimal){\n    using\
    \ U=std::uint64_t;if(decimal.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"bag size\");\n    std::array<std::array<U,19>,19> freq{};U\
    \ out=0;\n    for(auto const&s:decimal){bool dot=false;unsigned frac=0;U x=0;auto\
    \ push=[&](unsigned v){if(x>(std::numeric_limits<U>::max()-v)/10)throw std::overflow_error(\"\
    scaled decimal\");x=10*x+v;};\n        if(s.empty()||s.front()=='.')throw std::invalid_argument(\"\
    decimal string\");\n        for(char c:s){if(c=='.'&&!dot){dot=true;continue;}if(c<'0'||c>'9'||(dot&&++frac>9))throw\
    \ std::invalid_argument(\"decimal digits\");push(unsigned(c-'0'));}\n        while(frac++<9)push(0);\n\
    \        unsigned p=0,q=0;if(!x){p=q=18;}else{while(p<18&&x%2==0){x/=2;++p;}while(q<18&&x%5==0){x/=5;++q;}}\n\
    \        for(unsigned i=18-p;i<=18;++i)for(unsigned j=18-q;j<=18;++j)out+=freq[i][j];\n\
    \        ++freq[p][q];}\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholeDecimalProductPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WholeDecimalProductPairs.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ whole_decimal_product_pairs(std::span<const std::string> decimal){\n    using\
    \ U=std::uint64_t;if(decimal.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"bag size\");\n    std::array<std::array<U,19>,19> freq{};U\
    \ out=0;\n    for(auto const&s:decimal){bool dot=false;unsigned frac=0;U x=0;auto\
    \ push=[&](unsigned v){if(x>(std::numeric_limits<U>::max()-v)/10)throw std::overflow_error(\"\
    scaled decimal\");x=10*x+v;};\n        if(s.empty()||s.front()=='.')throw std::invalid_argument(\"\
    decimal string\");\n        for(char c:s){if(c=='.'&&!dot){dot=true;continue;}if(c<'0'||c>'9'||(dot&&++frac>9))throw\
    \ std::invalid_argument(\"decimal digits\");push(unsigned(c-'0'));}\n        while(frac++<9)push(0);\n\
    \        unsigned p=0,q=0;if(!x){p=q=18;}else{while(p<18&&x%2==0){x/=2;++p;}while(q<18&&x%5==0){x/=5;++q;}}\n\
    \        for(unsigned i=18-p;i<=18;++i)for(unsigned j=18-q;j<=18;++j)out+=freq[i][j];\n\
    \        ++freq[p][q];}\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WholeDecimalProductPairs.hpp
  requiredBy:
  - tests/multiset_expansion_14_samples.cpp
  - tests/multiset_expansion_14.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WholeDecimalProductPairs.hpp
layout: document
title: "\u6709\u9650\u5C0F\u6570\u306E\u7A4D\u304C\u6574\u6570\u3068\u306A\u308B\u7570\
  \u306A\u308B\u6DFB\u5B57\u306E\u5BFE\u3092\u6570\u3048\u308B"
---

高々9桁の小数部分を持つ非負有限小数の列を文字列で受け取る。 積が整数である相異なる添字の無順序対数を正確に返す。

## API

`whole_decimal_product_pairs(decimal)`。小数点前の数字は必須、指数表記は不可。$10^9$ 倍が64ビットに収まる値、要素数32ビット以下。0との積も含む。

~~~cpp
#include "daily/algorithm/WholeDecimalProductPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> a{"0.5","2","0.25","4"}; assert(whole_decimal_product_pairs(a)==4);
}
~~~

## 正当性と計算量

各値を $10^9$ 倍した整数にそろえる。二数の積が整数になる条件は、2と5の指数和がどちらも18以上になること。指数を18で打ち切った19×19の表で先行要素を数える。0は両指数とも18としてよい。

総文字数 $L$・要素数 $N$ に対し時間 $O(L+19^2N)$、空間 $O(19^2)$。
