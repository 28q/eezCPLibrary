---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_06_samples.cpp
    title: tests/multiset_expansion_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntegralAverageSubsetCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntegralAverageSubsetCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntegralAverageSubsetCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntegralAverageSubsetCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t integer_average_subset_count(std::span<const std::int64_t>\
    \ values,std::uint64_t mod){\n    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    if(mod==1 || values.empty())return 0;\n    const auto\
    \ n=values.size();\n    if(n>=std::vector<U>().max_size() || n+1>std::vector<U>().max_size()/n)throw\
    \ std::length_error(\"average DP size\");\n    auto plus=[&](U a,U b){return a>=mod-b?a-(mod-b):a+b;};U\
    \ answer=0;\n    for(std::size_t s=1;s<=n;++s){std::vector<U> dp((s+1)*s);dp[0]=1;std::size_t\
    \ seen=0;\n        for(auto value:values){auto rem=value%std::int64_t(s);if(rem<0)rem+=std::int64_t(s);\n\
    \            for(auto used=std::min(s,++seen);used>0;--used)for(std::size_t r=0;r<s;++r){\n\
    \                auto j=used*s+(r+std::size_t(rem))%s;dp[j]=plus(dp[j],dp[(used-1)*s+r]);}}\n\
    \        answer=plus(answer,dp[s*s]);}\n    return answer;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntegralAverageSubsetCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntegralAverageSubsetCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t integer_average_subset_count(std::span<const std::int64_t>\
    \ values,std::uint64_t mod){\n    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    if(mod==1 || values.empty())return 0;\n    const auto\
    \ n=values.size();\n    if(n>=std::vector<U>().max_size() || n+1>std::vector<U>().max_size()/n)throw\
    \ std::length_error(\"average DP size\");\n    auto plus=[&](U a,U b){return a>=mod-b?a-(mod-b):a+b;};U\
    \ answer=0;\n    for(std::size_t s=1;s<=n;++s){std::vector<U> dp((s+1)*s);dp[0]=1;std::size_t\
    \ seen=0;\n        for(auto value:values){auto rem=value%std::int64_t(s);if(rem<0)rem+=std::int64_t(s);\n\
    \            for(auto used=std::min(s,++seen);used>0;--used)for(std::size_t r=0;r<s;++r){\n\
    \                auto j=used*s+(r+std::size_t(rem))%s;dp[j]=plus(dp[j],dp[(used-1)*s+r]);}}\n\
    \        answer=plus(answer,dp[s*s]);}\n    return answer;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntegralAverageSubsetCount.hpp
  requiredBy:
  - tests/multiset_expansion_06.cpp
  - tests/multiset_expansion_06_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntegralAverageSubsetCount.hpp
layout: document
title: "\u5E73\u5747\u304C\u6574\u6570\u306B\u306A\u308B\u7A7A\u3067\u306A\u3044\u9078\
  \u629E\u306E\u500B\u6570\u3092\u6C42\u3081\u308B"
---

整数の袋から空でない添字集合を選ぶ。選択した値の平均が整数となることを要求する。 条件を満たす選び方の個数を指定の正の法で求める。

## API

`integer_average_subset_count(values,mod)`。入力は符号付き64ビット。等しい値の異なる添字は別。公式同様に小さい $N$（100 程度）が対象。法 1 なら 0。

~~~cpp
#include "daily/algorithm/IntegralAverageSubsetCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> a{2,6,2}; assert(integer_average_subset_count(a,998244353)==6);
}
~~~

## 正当性と計算量

選択個数 $s$ を先に固定すると平均が整数であることは合計が $s$ の倍数であることと同値。選択数と合計の $s$ による剰余だけを持つDPで、各品を一度だけ追加するか飛ばす。$s$ 個選び余り 0 の値を、全ての $s$ について足す。負数も最初に非負剰余に直す。

時間 $O(N^4)$、空間 $O(N^2)$。
