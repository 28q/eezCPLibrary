---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_spectrum.cpp
    title: tests/daily_sparse_and_spectrum.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/FourierTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/FourierTransform.hpp
  bundledCode: "#line 2 \"daily/convolution/FourierTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/FourierTransform.hpp.html\n\
    #include <bit>\n#include <cmath>\n#include <complex>\n#include <cstddef>\n#include\
    \ <limits>\n#include <numbers>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nusing FourierComplex=std::complex<long\
    \ double>;\n\nnamespace fourier_detail {\ninline std::size_t padded_size(std::size_t\
    \ n) {\n    if(n>std::bit_floor(std::vector<FourierComplex>().max_size()))\n \
    \       throw std::length_error(\"Fourier transform padding exceeds vector capacity\"\
    );\n    return std::bit_ceil(n);\n}\n}  // namespace fourier_detail\n\ninline\
    \ void fft_power_of_two(std::span<FourierComplex> a,bool inverse=false) {\n  \
    \  const auto n=a.size();\n    if(!n) return;\n    if(!std::has_single_bit(n))\
    \ throw std::invalid_argument(\"FFT size must be a power of two\");\n    for(std::size_t\
    \ i=1,j=0;i<n;++i) {\n        auto bit=n/2;\n        for(;j&bit;bit>>=1) j^=bit;\n\
    \        j^=bit;\n        if(i<j) std::swap(a[i],a[j]);\n    }\n    constexpr\
    \ auto pi=std::numbers::pi_v<long double>;\n    for(std::size_t half=1;half<n;half*=2)\
    \ {\n        const auto angle=(inverse?pi:-pi)/static_cast<long double>(half);\n\
    \        const auto step=std::polar(1.0L,angle);\n        for(std::size_t i=0;i<n;i+=2*half)\
    \ {\n            FourierComplex w{1};\n            for(std::size_t j=0;j<half;++j)\
    \ {\n                if(j && j%256==0) w=std::polar(1.0L,angle*static_cast<long\
    \ double>(j));\n                const auto x=a[i+j],y=a[i+j+half]*w;\n       \
    \         a[i+j]=x+y;a[i+j+half]=x-y;\n                w*=step;\n            }\n\
    \        }\n    }\n    if(inverse) for(auto& x:a) x/=static_cast<long double>(n);\n\
    }\n\n// Uses Bluestein's identity when the input length is not a power of two.\n\
    inline std::vector<FourierComplex> discrete_fourier_transform(\n    std::span<const\
    \ FourierComplex> input,bool inverse=false) {\n    const auto n=input.size();\n\
    \    if(!n) return {};\n    if(std::has_single_bit(n)) {\n        std::vector<FourierComplex>\
    \ out(input.begin(),input.end());\n        fft_power_of_two(out,inverse);\n  \
    \      return out;\n    }\n    if(n>std::numeric_limits<std::size_t>::max()/2)\
    \ throw std::length_error(\"Bluestein length overflows\");\n    const auto m=fourier_detail::padded_size(2*n-1);\n\
    \    std::vector<FourierComplex> a(m),b(m),chirp(n);\n    constexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n    const auto factor=(inverse?pi:-pi)/static_cast<long double>(n);\n\
    \    const auto period=2*n;\n    for(std::size_t i=0,q=0;i<n;++i) {\n        chirp[i]=std::polar(1.0L,factor*static_cast<long\
    \ double>(q));\n        a[i]=input[i]*chirp[i];\n        b[i]=std::conj(chirp[i]);\n\
    \        if(i) b[m-i]=b[i];\n        const auto step=2*i+1;\n        q=q>=period-step?q-(period-step):q+step;\n\
    \    }\n    fft_power_of_two(a);fft_power_of_two(b);\n    for(std::size_t i=0;i<m;++i)\
    \ a[i]*=b[i];\n    fft_power_of_two(a,true);\n    a.resize(n);\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        a[i]*=chirp[i];\n        if(inverse) a[i]/=static_cast<long\
    \ double>(n);\n    }\n    return a;\n}\n\ninline std::vector<long double> real_convolution(\n\
    \    std::span<const long double> a,std::span<const long double> b) {\n    if(a.empty()\
    \ || b.empty()) return {};\n    if(a.size()>std::numeric_limits<std::size_t>::max()-(b.size()-1))\n\
    \        throw std::length_error(\"real convolution length overflows\");\n   \
    \ const auto n=a.size()+b.size()-1,m=fourier_detail::padded_size(n);\n    std::vector<FourierComplex>\
    \ x(m),y(m);\n    for(std::size_t i=0;i<a.size();++i) x[i]=a[i];\n    for(std::size_t\
    \ i=0;i<b.size();++i) y[i]=b[i];\n    fft_power_of_two(x);fft_power_of_two(y);\n\
    \    for(std::size_t i=0;i<m;++i) x[i]*=y[i];\n    fft_power_of_two(x,true);\n\
    \    std::vector<long double> out(n);\n    for(std::size_t i=0;i<n;++i) out[i]=x[i].real();\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/FourierTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/FourierTransform.hpp.html\n\
    #include <bit>\n#include <cmath>\n#include <complex>\n#include <cstddef>\n#include\
    \ <limits>\n#include <numbers>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nusing FourierComplex=std::complex<long\
    \ double>;\n\nnamespace fourier_detail {\ninline std::size_t padded_size(std::size_t\
    \ n) {\n    if(n>std::bit_floor(std::vector<FourierComplex>().max_size()))\n \
    \       throw std::length_error(\"Fourier transform padding exceeds vector capacity\"\
    );\n    return std::bit_ceil(n);\n}\n}  // namespace fourier_detail\n\ninline\
    \ void fft_power_of_two(std::span<FourierComplex> a,bool inverse=false) {\n  \
    \  const auto n=a.size();\n    if(!n) return;\n    if(!std::has_single_bit(n))\
    \ throw std::invalid_argument(\"FFT size must be a power of two\");\n    for(std::size_t\
    \ i=1,j=0;i<n;++i) {\n        auto bit=n/2;\n        for(;j&bit;bit>>=1) j^=bit;\n\
    \        j^=bit;\n        if(i<j) std::swap(a[i],a[j]);\n    }\n    constexpr\
    \ auto pi=std::numbers::pi_v<long double>;\n    for(std::size_t half=1;half<n;half*=2)\
    \ {\n        const auto angle=(inverse?pi:-pi)/static_cast<long double>(half);\n\
    \        const auto step=std::polar(1.0L,angle);\n        for(std::size_t i=0;i<n;i+=2*half)\
    \ {\n            FourierComplex w{1};\n            for(std::size_t j=0;j<half;++j)\
    \ {\n                if(j && j%256==0) w=std::polar(1.0L,angle*static_cast<long\
    \ double>(j));\n                const auto x=a[i+j],y=a[i+j+half]*w;\n       \
    \         a[i+j]=x+y;a[i+j+half]=x-y;\n                w*=step;\n            }\n\
    \        }\n    }\n    if(inverse) for(auto& x:a) x/=static_cast<long double>(n);\n\
    }\n\n// Uses Bluestein's identity when the input length is not a power of two.\n\
    inline std::vector<FourierComplex> discrete_fourier_transform(\n    std::span<const\
    \ FourierComplex> input,bool inverse=false) {\n    const auto n=input.size();\n\
    \    if(!n) return {};\n    if(std::has_single_bit(n)) {\n        std::vector<FourierComplex>\
    \ out(input.begin(),input.end());\n        fft_power_of_two(out,inverse);\n  \
    \      return out;\n    }\n    if(n>std::numeric_limits<std::size_t>::max()/2)\
    \ throw std::length_error(\"Bluestein length overflows\");\n    const auto m=fourier_detail::padded_size(2*n-1);\n\
    \    std::vector<FourierComplex> a(m),b(m),chirp(n);\n    constexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n    const auto factor=(inverse?pi:-pi)/static_cast<long double>(n);\n\
    \    const auto period=2*n;\n    for(std::size_t i=0,q=0;i<n;++i) {\n        chirp[i]=std::polar(1.0L,factor*static_cast<long\
    \ double>(q));\n        a[i]=input[i]*chirp[i];\n        b[i]=std::conj(chirp[i]);\n\
    \        if(i) b[m-i]=b[i];\n        const auto step=2*i+1;\n        q=q>=period-step?q-(period-step):q+step;\n\
    \    }\n    fft_power_of_two(a);fft_power_of_two(b);\n    for(std::size_t i=0;i<m;++i)\
    \ a[i]*=b[i];\n    fft_power_of_two(a,true);\n    a.resize(n);\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        a[i]*=chirp[i];\n        if(inverse) a[i]/=static_cast<long\
    \ double>(n);\n    }\n    return a;\n}\n\ninline std::vector<long double> real_convolution(\n\
    \    std::span<const long double> a,std::span<const long double> b) {\n    if(a.empty()\
    \ || b.empty()) return {};\n    if(a.size()>std::numeric_limits<std::size_t>::max()-(b.size()-1))\n\
    \        throw std::length_error(\"real convolution length overflows\");\n   \
    \ const auto n=a.size()+b.size()-1,m=fourier_detail::padded_size(n);\n    std::vector<FourierComplex>\
    \ x(m),y(m);\n    for(std::size_t i=0;i<a.size();++i) x[i]=a[i];\n    for(std::size_t\
    \ i=0;i<b.size();++i) y[i]=b[i];\n    fft_power_of_two(x);fft_power_of_two(y);\n\
    \    for(std::size_t i=0;i<m;++i) x[i]*=y[i];\n    fft_power_of_two(x,true);\n\
    \    std::vector<long double> out(n);\n    for(std::size_t i=0;i<n;++i) out[i]=x[i].real();\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/convolution/FourierTransform.hpp
  requiredBy:
  - tests/daily_sparse_and_spectrum.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/convolution/FourierTransform.hpp
layout: document
title: "\u4EFB\u610F\u9577\u306E\u8907\u7D20\u96E2\u6563 Fourier \u5909\u63DB"
---

## 問題

複素係数列、または二つの実係数列が与えられる。離散 Fourier 変換・逆変換、または実係数の畳み込みを求める。

## API

`fft_power_of_two(span,inverse=false), discrete_fourier_transform(a,inverse=false), real_convolution(a,b)`

`std::complex<long double>` の近似計算。順変換は負の指数、逆変換は正の指数で長さで割る。
`fft_power_of_two` は 2 の冪長に限定。`discrete_fourier_transform` は任意長を受け付ける。空入力は空。
実畳み込みの $$N$$ は出力長。それ以外は入力長。整数結果への丸めや厳密性は保証しない。

## 計算量

時間 $$O(N\log N)$$、領域 $$O(N)$$。基数 2 のインプレース変換は追加領域 $$O(1)$$。

## 使用例

~~~cpp
#include "daily/convolution/FourierTransform.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<eez::daily::FourierComplex> a{1,2,3};
    const auto f=eez::daily::discrete_fourier_transform(a);
    assert(std::abs(f[0]-eez::daily::FourierComplex(6))<1e-12L);
}
~~~
