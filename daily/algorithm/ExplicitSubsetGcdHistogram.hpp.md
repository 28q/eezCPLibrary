---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExplicitSubsetGcdHistogram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExplicitSubsetGcdHistogram.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExplicitSubsetGcdHistogram.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExplicitSubsetGcdHistogram.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> explicit_subset_gcd_histogram(std::span<const\
    \ std::uint32_t> a,std::uint32_t mod=1000000007,std::uint32_t dense_limit=2000000){\n\
    \    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"positive modulus\"\
    );if(a.empty())return {0};\n    auto mx=*std::max_element(a.begin(),a.end());if(mx>dense_limit||U(mx)+1>std::numeric_limits<std::size_t>::max()||a.size()==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"dense table\");\n    std::vector<std::size_t> f(std::size_t(mx)+1);for(auto\
    \ x:a){if(!x)throw std::invalid_argument(\"positive values\");++f[x];}\n    std::vector<std::uint32_t>\
    \ pow2(a.size()+1),out(f.size());pow2[0]=1%mod;for(std::size_t i=1;i<pow2.size();++i)pow2[i]=std::uint32_t(U(pow2[i-1])*2%mod);\n\
    \    for(U d=mx;d;--d){std::size_t count=0;U higher=0;for(U x=d;x<=mx;x+=d){count+=f[x];higher=(higher+out[x])%mod;}out[d]=std::uint32_t((U(pow2[count])+2*U(mod)-1-higher)%mod);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExplicitSubsetGcdHistogram.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExplicitSubsetGcdHistogram.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> explicit_subset_gcd_histogram(std::span<const\
    \ std::uint32_t> a,std::uint32_t mod=1000000007,std::uint32_t dense_limit=2000000){\n\
    \    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"positive modulus\"\
    );if(a.empty())return {0};\n    auto mx=*std::max_element(a.begin(),a.end());if(mx>dense_limit||U(mx)+1>std::numeric_limits<std::size_t>::max()||a.size()==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"dense table\");\n    std::vector<std::size_t> f(std::size_t(mx)+1);for(auto\
    \ x:a){if(!x)throw std::invalid_argument(\"positive values\");++f[x];}\n    std::vector<std::uint32_t>\
    \ pow2(a.size()+1),out(f.size());pow2[0]=1%mod;for(std::size_t i=1;i<pow2.size();++i)pow2[i]=std::uint32_t(U(pow2[i-1])*2%mod);\n\
    \    for(U d=mx;d;--d){std::size_t count=0;U higher=0;for(U x=d;x<=mx;x+=d){count+=f[x];higher=(higher+out[x])%mod;}out[d]=std::uint32_t((U(pow2[count])+2*U(mod)-1-higher)%mod);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExplicitSubsetGcdHistogram.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExplicitSubsetGcdHistogram.hpp
layout: document
title: "\u9078\u3093\u3060\u54C1\u306E\u6700\u5927\u516C\u7D04\u6570\u3054\u3068\u306B\
  \u90E8\u5206\u96C6\u5408\u306E\u6570\u3092\u96C6\u8A08\u3059\u308B"
---

明示された小さな正整数の袋から空でない添字集合を選ぶ。 各正整数 $d$ について、選んだ値の最大公約数が $d$ に等しい場合の数を指定法で求める。

## API

`explicit_subset_gcd_histogram(a,mod=1000000007,dense_limit=2000000)`。法は正、出力の長さは最大値+1（空なら1）、添字0は常に0。最大値が上限を超すと例外。

~~~cpp
#include "daily/algorithm/ExplicitSubsetGcdHistogram.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,4,6}; auto v=explicit_subset_gcd_histogram(a); assert(v[2]==5 && v[4]==1 && v[6]==1);
}
~~~

## 正当性と計算量

値域を走査し、$d$ の倍数の個数を $c_d$ とする。これらから選ぶ空でない集合は $2^{c_d}-1$ 通りで、真の最大公約数の倍数関係に従って分類される。大きい $d$ から、真の最大公約数が $2d,3d,\ldots$ となった個数を差し引く。

最大値 $V$ に対して時間 $O(N+V\log(V+2))$、空間 $O(N+V)$。
