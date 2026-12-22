---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_walk_and_ring.cpp
    title: tests/daily_exact_walk_and_ring.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/RingKaratsuba.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/RingKaratsuba.hpp
  bundledCode: "#line 2 \"daily/convolution/RingKaratsuba.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/RingKaratsuba.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    namespace ring_karatsuba_detail {\ntemplate<class R>\nstd::vector<R> square_size(std::span<const\
    \ R> a,std::span<const R> b,const R& zero) {\n    const auto n=a.size();\n   \
    \ std::vector<R> out(2*n,zero);\n    if(n<=32) {\n        for(std::size_t i=0;i<n;++i)\n\
    \            for(std::size_t j=0;j<n;++j) out[i+j]=out[i+j]+a[i]*b[j];\n     \
    \   return out;\n    }\n    const auto h=n/2;\n    auto low=square_size(a.first(h),b.first(h),zero);\n\
    \    auto high=square_size(a.last(h),b.last(h),zero);\n    std::vector<R> x(h,zero),y(h,zero);\n\
    \    for(std::size_t i=0;i<h;++i) {\n        x[i]=a[i]+a[i+h];\n        y[i]=b[i]+b[i+h];\n\
    \    }\n    const auto mid=square_size<R>(x,y,zero);\n    for(std::size_t i=0;i<n;++i)\
    \ {\n        out[i]=out[i]+low[i];\n        out[h+i]=out[h+i]+(mid[i]-low[i]-high[i]);\n\
    \        out[n+i]=out[n+i]+high[i];\n    }\n    return out;\n}\n}  // namespace\
    \ ring_karatsuba_detail\n\n// Multiplication order is always a[i]*b[j], including\
    \ for noncommutative rings.\ntemplate<class R>\nstd::vector<R> ring_karatsuba(std::span<const\
    \ R> a,std::span<const R> b,const R& zero=R{0}) {\n    if(a.empty() || b.empty())\
    \ return {};\n    const auto max=std::vector<R>().max_size();\n    if(a.size()>max\
    \ || b.size()-1>max-a.size()) throw std::length_error(\"convolution too large\"\
    );\n    const auto shorter=std::min(a.size(),b.size());\n    std::vector<R> out(a.size()+b.size()-1,zero);\n\
    \    if(shorter<=32) {\n        for(std::size_t i=0;i<a.size();++i)\n        \
    \    for(std::size_t j=0;j<b.size();++j) out[i+j]=out[i+j]+a[i]*b[j];\n      \
    \  return out;\n    }\n    if(shorter>std::bit_floor(max/2)) throw std::length_error(\"\
    Karatsuba padding too large\");\n    const auto block=std::bit_ceil(shorter);\n\
    \    const auto small=a.size()<=b.size()?a:b, large=a.size()<=b.size()?b:a;\n\
    \    const bool small_first=a.size()<=b.size();\n    std::vector<R> x(block,zero),y(block,zero);\n\
    \    std::copy(small.begin(),small.end(),x.begin());\n    for(std::size_t i=0;i<large.size();)\
    \ {\n        const auto len=std::min(block,large.size()-i);\n        std::fill(y.begin(),y.end(),zero);\n\
    \        std::copy_n(large.begin()+i,len,y.begin());\n        const auto prod=small_first?ring_karatsuba_detail::square_size<R>(x,y,zero)\n\
    \                                   :ring_karatsuba_detail::square_size<R>(y,x,zero);\n\
    \        for(std::size_t j=0;j<len+shorter-1;++j) out[i+j]=out[i+j]+prod[j];\n\
    \        i+=len;\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/RingKaratsuba.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/RingKaratsuba.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    namespace ring_karatsuba_detail {\ntemplate<class R>\nstd::vector<R> square_size(std::span<const\
    \ R> a,std::span<const R> b,const R& zero) {\n    const auto n=a.size();\n   \
    \ std::vector<R> out(2*n,zero);\n    if(n<=32) {\n        for(std::size_t i=0;i<n;++i)\n\
    \            for(std::size_t j=0;j<n;++j) out[i+j]=out[i+j]+a[i]*b[j];\n     \
    \   return out;\n    }\n    const auto h=n/2;\n    auto low=square_size(a.first(h),b.first(h),zero);\n\
    \    auto high=square_size(a.last(h),b.last(h),zero);\n    std::vector<R> x(h,zero),y(h,zero);\n\
    \    for(std::size_t i=0;i<h;++i) {\n        x[i]=a[i]+a[i+h];\n        y[i]=b[i]+b[i+h];\n\
    \    }\n    const auto mid=square_size<R>(x,y,zero);\n    for(std::size_t i=0;i<n;++i)\
    \ {\n        out[i]=out[i]+low[i];\n        out[h+i]=out[h+i]+(mid[i]-low[i]-high[i]);\n\
    \        out[n+i]=out[n+i]+high[i];\n    }\n    return out;\n}\n}  // namespace\
    \ ring_karatsuba_detail\n\n// Multiplication order is always a[i]*b[j], including\
    \ for noncommutative rings.\ntemplate<class R>\nstd::vector<R> ring_karatsuba(std::span<const\
    \ R> a,std::span<const R> b,const R& zero=R{0}) {\n    if(a.empty() || b.empty())\
    \ return {};\n    const auto max=std::vector<R>().max_size();\n    if(a.size()>max\
    \ || b.size()-1>max-a.size()) throw std::length_error(\"convolution too large\"\
    );\n    const auto shorter=std::min(a.size(),b.size());\n    std::vector<R> out(a.size()+b.size()-1,zero);\n\
    \    if(shorter<=32) {\n        for(std::size_t i=0;i<a.size();++i)\n        \
    \    for(std::size_t j=0;j<b.size();++j) out[i+j]=out[i+j]+a[i]*b[j];\n      \
    \  return out;\n    }\n    if(shorter>std::bit_floor(max/2)) throw std::length_error(\"\
    Karatsuba padding too large\");\n    const auto block=std::bit_ceil(shorter);\n\
    \    const auto small=a.size()<=b.size()?a:b, large=a.size()<=b.size()?b:a;\n\
    \    const bool small_first=a.size()<=b.size();\n    std::vector<R> x(block,zero),y(block,zero);\n\
    \    std::copy(small.begin(),small.end(),x.begin());\n    for(std::size_t i=0;i<large.size();)\
    \ {\n        const auto len=std::min(block,large.size()-i);\n        std::fill(y.begin(),y.end(),zero);\n\
    \        std::copy_n(large.begin()+i,len,y.begin());\n        const auto prod=small_first?ring_karatsuba_detail::square_size<R>(x,y,zero)\n\
    \                                   :ring_karatsuba_detail::square_size<R>(y,x,zero);\n\
    \        for(std::size_t j=0;j<len+shorter-1;++j) out[i+j]=out[i+j]+prod[j];\n\
    \        i+=len;\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/convolution/RingKaratsuba.hpp
  requiredBy:
  - tests/daily_exact_walk_and_ring.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/convolution/RingKaratsuba.hpp
layout: document
title: "\u4EFB\u610F\u74B0\u306E Karatsuba \u7573\u307F\u8FBC\u307F"
---

## 問題

係数列 $$a,b$$ が与えられる。積の順序を $$a_i b_j$$ に固定した多項式積の係数を求める。

## API

`ring_karatsuba<R>(a,b[,zero])`：長さ $$\lvert a\rvert+\lvert b\rvert-1$$ の係数列（低次から）を返す。末尾の零も残る。

`zero` は加法単位元（省略時は `R{0}`）。加算・減算・乗算が可能な環を使う。乗法の可換性・除算は不要。中間値の安全な整数幅は呼出側で選ぶ。
$$S$$ は短い側、$$M$$ は長い側の長さ。片方が空なら空列を返す。
短い側が32項以下なら二重ループを使う。長い側を分割したときも積の順は $$a_i b_j$$ のまま。NTT を使える大規模入力への置き換えではない。

## 計算量

環演算 $$O(M S^{\log_2 3-1})$$、出力を除く領域 $$O(S)$$

## 使用例

~~~cpp
#include "daily/convolution/RingKaratsuba.hpp"
#include <cassert>
int main() {
    const std::vector<long long> a{1,2,1}, b{1,1};
    const std::vector<long long> expected{1,3,3,1};
    assert(eez::daily::ring_karatsuba<long long>(a,b)==expected);
}
~~~
