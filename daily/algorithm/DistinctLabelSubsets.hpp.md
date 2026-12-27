---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctLabelSubsets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctLabelSubsets.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctLabelSubsets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctLabelSubsets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint32_t distinct_label_subsets(std::span<const std::int32_t> labels,std::size_t\
    \ k,std::uint32_t mod){\n    if(!mod)throw std::invalid_argument(\"positive modulus\"\
    );\n    if(k==0)return 1%mod;\n    if(k>labels.size())return 0;\n    std::map<std::int32_t,std::uint32_t>\
    \ freq;for(auto x:labels){auto& f=freq[x];f=std::uint32_t((std::uint64_t(f)+1)%mod);}\n\
    \    if(k>freq.size())return 0;\n    std::vector<std::uint32_t> dp(k+1);dp[0]=1%mod;std::size_t\
    \ seen=0;for(auto [x,f]:freq){(void)x;++seen;for(auto j=std::min(k,seen);j>0;--j)\n\
    \        dp[j]=std::uint32_t((dp[j]+std::uint64_t(f)*dp[j-1])%mod);}\n    return\
    \ dp[k];\n}\n// An overflow in a lower degree does not by itself imply overflow\
    \ in degree k.\ninline std::optional<std::uint64_t> distinct_label_subsets_exact(std::span<const\
    \ std::int32_t> labels,std::size_t k){\n    using U=std::uint64_t;if(k==0)return\
    \ 1;if(k>labels.size())return 0;\n    std::map<std::int32_t,U> freq;for(auto x:labels)++freq[x];\n\
    \    if(k>freq.size())return 0;\n    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>\
    \ dp(k+1);std::vector<bool> over(k+1);dp[0]=1;std::size_t seen=0;\n    for(auto\
    \ [x,f]:freq){(void)x;++seen;for(auto j=std::min(k,seen);j>0;--j){\n        if(over[j]||over[j-1]||dp[j-1]>(hi-dp[j])/f)over[j]=true;else\
    \ dp[j]+=dp[j-1]*f;}}\n    if(over[k])return std::nullopt;\n    return dp[k];\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctLabelSubsets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctLabelSubsets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint32_t distinct_label_subsets(std::span<const std::int32_t> labels,std::size_t\
    \ k,std::uint32_t mod){\n    if(!mod)throw std::invalid_argument(\"positive modulus\"\
    );\n    if(k==0)return 1%mod;\n    if(k>labels.size())return 0;\n    std::map<std::int32_t,std::uint32_t>\
    \ freq;for(auto x:labels){auto& f=freq[x];f=std::uint32_t((std::uint64_t(f)+1)%mod);}\n\
    \    if(k>freq.size())return 0;\n    std::vector<std::uint32_t> dp(k+1);dp[0]=1%mod;std::size_t\
    \ seen=0;for(auto [x,f]:freq){(void)x;++seen;for(auto j=std::min(k,seen);j>0;--j)\n\
    \        dp[j]=std::uint32_t((dp[j]+std::uint64_t(f)*dp[j-1])%mod);}\n    return\
    \ dp[k];\n}\n// An overflow in a lower degree does not by itself imply overflow\
    \ in degree k.\ninline std::optional<std::uint64_t> distinct_label_subsets_exact(std::span<const\
    \ std::int32_t> labels,std::size_t k){\n    using U=std::uint64_t;if(k==0)return\
    \ 1;if(k>labels.size())return 0;\n    std::map<std::int32_t,U> freq;for(auto x:labels)++freq[x];\n\
    \    if(k>freq.size())return 0;\n    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>\
    \ dp(k+1);std::vector<bool> over(k+1);dp[0]=1;std::size_t seen=0;\n    for(auto\
    \ [x,f]:freq){(void)x;++seen;for(auto j=std::min(k,seen);j>0;--j){\n        if(over[j]||over[j-1]||dp[j-1]>(hi-dp[j])/f)over[j]=true;else\
    \ dp[j]+=dp[j-1]*f;}}\n    if(over[k])return std::nullopt;\n    return dp[k];\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctLabelSubsets.hpp
  requiredBy:
  - tests/multiset_expansion_08_samples.cpp
  - tests/multiset_expansion_08.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctLabelSubsets.hpp
layout: document
title: "\u5168\u3066\u7570\u306A\u308B\u30E9\u30D9\u30EB\u304B\u3089\u306A\u308B\u54C1\
  \u306E\u9078\u3073\u65B9\u3092\u6570\u3048\u308B"
---

ラベル付きの品から $K$ 個を選び、同じラベルを二つ以上使わない。等しいラベルでも個々の品は区別する。 条件を満たす添字部分集合の個数を指定した法で求める。

## API

`distinct_label_subsets(labels,k,mod)`。法は正の32ビット。空選択は1の剰余。ラベルは符号付き32ビット。 `distinct_label_subsets_exact(labels,k)` は64ビットの厳密値、答えが表現不能のときだけ `nullopt`。

~~~cpp
#include "daily/algorithm/DistinctLabelSubsets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{2,2,3,4}; assert(distinct_label_subsets(a,2,100)==5 && distinct_label_subsets_exact(a,2)==5);
}
~~~

## 正当性と計算量

ラベルごとに個数 $f$ をまとめると、そのラベルには「使わない」一通りと「一つ使う」$f$ 通りがある。各ラベルで $dp_j\mathrel{+}=f dp_{j-1}$ を降順に行うと同じラベルを二度選ばない。

種類数 $D$ に対し時間 $O(N\log(D+2)+DK)$、空間 $O(D+K)$。
