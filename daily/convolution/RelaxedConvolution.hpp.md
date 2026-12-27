---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/ImplicitSystem.hpp
    title: "\u9023\u7ACB\u975E\u7DDA\u5F62\u65B9\u7A0B\u5F0F\u3068\u9023\u7ACB\u5FAE\
      \u5206\u65B9\u7A0B\u5F0F\u3092\u81EA\u52D5\u5FAE\u5206\u3067\u89E3\u304F"
  - icon: ':warning:'
    path: daily/fps/OnlineFunctions.hpp
    title: "\u9010\u6B21\u5165\u529B\u306E FPS \u9664\u7B97\u30FB\u5BFE\u6570\u30FB\
      \u4E00\u822C\u5316\u51AA\u30FB\u5E73\u65B9\u6839\u30FB\u6B63\u5F26\u3068\u4F59\
      \u5F26"
  - icon: ':warning:'
    path: daily/fps/OnlineSeries.hpp
    title: "\u7247\u5074\u56FA\u5B9A\u306E\u9010\u6B21\u7573\u307F\u8FBC\u307F\u30FB\
      \u30AA\u30F3\u30E9\u30A4\u30F3\u9006\u5143\u3068\u6307\u6570\u30FB\u30B0\u30E9\
      \u30D5\u4E0A\u306E\u7573\u307F\u8FBC\u307F DP"
  - icon: ':warning:'
    path: tests/daily_fps_system.cpp
    title: tests/daily_fps_system.cpp
  - icon: ':warning:'
    path: tests/daily_fps_toolkit.cpp
    title: tests/daily_fps_toolkit.cpp
  - icon: ':warning:'
    path: tests/daily_online_functions.cpp
    title: tests/daily_online_functions.cpp
  - icon: ':warning:'
    path: tests/relaxed_convolution.cpp
    title: tests/relaxed_convolution.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-exp-of-formal-power-series.test.cpp
    title: verify/verify-yosupo-fps/yosupo-exp-of-formal-power-series.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/RelaxedConvolution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/RelaxedConvolution.hpp
  bundledCode: "#line 2 \"daily/convolution/RelaxedConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/RelaxedConvolution.hpp.html\n\
    \n#include <cstddef>\n#include <functional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Both input\
    \ streams are extended together. Returns c_t = sum_i a_i*b_(t-i)\n// on the push\
    \ at timestamp t. The block backend must preserve operand order.\ntemplate<class\
    \ T,class Convolution,class Add=std::plus<T>,class Multiply=std::multiplies<T>>\n\
    class RelaxedConvolution {\n    T zero;\n    [[no_unique_address]] Convolution\
    \ convolution;\n    [[no_unique_address]] Add add;\n    [[no_unique_address]]\
    \ Multiply mul;\n    std::vector<T> a,b,out;\n\n    void accumulate(std::size_t\
    \ i,const T& x) { out[i]=add(out[i],x); }\n\n    void schedule(std::size_t p,std::size_t\
    \ w,std::size_t x,std::size_t y) {\n        if(w<=32) {\n            for(std::size_t\
    \ i=0;i<w;++i)\n                for(std::size_t j=0;j<w;++j)\n               \
    \     accumulate(p+i+j,mul(a[x+i],b[y+j]));\n        } else {\n            auto\
    \ block=convolution(std::span<const T>(a).subspan(x,w),\n                    \
    \               std::span<const T>(b).subspan(y,w));\n            if(block.size()!=2*w-1)\n\
    \                throw std::length_error(\"invalid relaxed convolution block size\"\
    );\n            for(std::size_t j=0;j<block.size();++j) accumulate(p+j,block[j]);\n\
    \        }\n    }\n\npublic:\n    RelaxedConvolution(T identity,Convolution backend,Add\
    \ addition={},Multiply multiplication={})\n        : zero(std::move(identity)),convolution(std::move(backend)),\n\
    \          add(std::move(addition)),mul(std::move(multiplication)) {}\n\n    std::size_t\
    \ size() const { return a.size(); }\n\n    T push(const T& x,const T& y) {\n \
    \       a.push_back(x);\n        b.push_back(y);\n        const std::size_t p=a.size(),t=p-1;\n\
    \        if(out.size()<p) out.resize(p,zero);\n        accumulate(t,mul(a[0],b[t]));\n\
    \        if(t) accumulate(t,mul(a[t],b[0]));\n\n        // Assign positive index\
    \ pairs to the scale w <= min(i,j) < 2*w.\n        // Each later w-block completed\
    \ at p contributes starting at sum p.\n        for(std::size_t w=1;w<=p/2 && p%w==0;w*=2)\
    \ {\n            if(2*w-1>out.max_size()-p)\n                throw std::length_error(\"\
    relaxed convolution too large\");\n            const std::size_t end=p+(2*w-1);\n\
    \            if(out.size()<end) out.resize(end,zero);\n            schedule(p,w,w,p-w);\n\
    \            if(w!=p-w) schedule(p,w,p-w,w);\n        }\n        return out[t];\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/RelaxedConvolution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/RelaxedConvolution.hpp.html\n\
    \n#include <cstddef>\n#include <functional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Both input\
    \ streams are extended together. Returns c_t = sum_i a_i*b_(t-i)\n// on the push\
    \ at timestamp t. The block backend must preserve operand order.\ntemplate<class\
    \ T,class Convolution,class Add=std::plus<T>,class Multiply=std::multiplies<T>>\n\
    class RelaxedConvolution {\n    T zero;\n    [[no_unique_address]] Convolution\
    \ convolution;\n    [[no_unique_address]] Add add;\n    [[no_unique_address]]\
    \ Multiply mul;\n    std::vector<T> a,b,out;\n\n    void accumulate(std::size_t\
    \ i,const T& x) { out[i]=add(out[i],x); }\n\n    void schedule(std::size_t p,std::size_t\
    \ w,std::size_t x,std::size_t y) {\n        if(w<=32) {\n            for(std::size_t\
    \ i=0;i<w;++i)\n                for(std::size_t j=0;j<w;++j)\n               \
    \     accumulate(p+i+j,mul(a[x+i],b[y+j]));\n        } else {\n            auto\
    \ block=convolution(std::span<const T>(a).subspan(x,w),\n                    \
    \               std::span<const T>(b).subspan(y,w));\n            if(block.size()!=2*w-1)\n\
    \                throw std::length_error(\"invalid relaxed convolution block size\"\
    );\n            for(std::size_t j=0;j<block.size();++j) accumulate(p+j,block[j]);\n\
    \        }\n    }\n\npublic:\n    RelaxedConvolution(T identity,Convolution backend,Add\
    \ addition={},Multiply multiplication={})\n        : zero(std::move(identity)),convolution(std::move(backend)),\n\
    \          add(std::move(addition)),mul(std::move(multiplication)) {}\n\n    std::size_t\
    \ size() const { return a.size(); }\n\n    T push(const T& x,const T& y) {\n \
    \       a.push_back(x);\n        b.push_back(y);\n        const std::size_t p=a.size(),t=p-1;\n\
    \        if(out.size()<p) out.resize(p,zero);\n        accumulate(t,mul(a[0],b[t]));\n\
    \        if(t) accumulate(t,mul(a[t],b[0]));\n\n        // Assign positive index\
    \ pairs to the scale w <= min(i,j) < 2*w.\n        // Each later w-block completed\
    \ at p contributes starting at sum p.\n        for(std::size_t w=1;w<=p/2 && p%w==0;w*=2)\
    \ {\n            if(2*w-1>out.max_size()-p)\n                throw std::length_error(\"\
    relaxed convolution too large\");\n            const std::size_t end=p+(2*w-1);\n\
    \            if(out.size()<end) out.resize(end,zero);\n            schedule(p,w,w,p-w);\n\
    \            if(w!=p-w) schedule(p,w,p-w,w);\n        }\n        return out[t];\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/convolution/RelaxedConvolution.hpp
  requiredBy:
  - daily/fps/OnlineFunctions.hpp
  - daily/fps/ImplicitSystem.hpp
  - daily/fps/OnlineSeries.hpp
  - tests/relaxed_convolution.cpp
  - tests/daily_fps_system.cpp
  - tests/daily_fps_toolkit.cpp
  - tests/daily_online_functions.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-exp-of-formal-power-series.test.cpp
documentation_of: daily/convolution/RelaxedConvolution.hpp
layout: document
title: "\u9010\u6B21\u5165\u529B\u304B\u3089\u7573\u307F\u8FBC\u307F\u3092\u4E00\u4FC2\
  \u6570\u305A\u3064\u6C42\u3081\u308B (RelaxedConvolution)"
---

二つの係数列を先頭から一項ずつ入力し、新しく確定した畳み込み係数を
その場で取り出します。後続の入力が先に計算した係数に依存する
漸化式や形式的冪級数の演算にも使えます。

```cpp
#include "daily/convolution/RelaxedConvolution.hpp"

int main() {
    auto direct = [](std::span<const int> a, std::span<const int> b) {
        std::vector<int> c(a.size() + b.size() - 1);
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j) c[i + j] += a[i] * b[j];
        return c;
    };
    eez::daily::RelaxedConvolution r(0, direct);
    int catalan = 1;
    for (int expected : {1, 2, 5, 14, 42}) {
        catalan = r.push(catalan, catalan); // C[t+1] = sum C[i] * C[t-i]
        if (catalan != expected) return 1;
    }
}
```

## API

型名は `eez::daily::RelaxedConvolution<T, Convolution, Add, Multiply>`。
`RelaxedConvolution(zero, convolution, add, multiply)` の zero は
加法単位元で、加法と乗法は末尾二引数の省略時には `+` と `*` を使います。
加法は結合的かつ可換である必要がありますが、乗法は非可換でも使えます。
`convolution` には、直接計算と同じ単位元・加法・乗法を使う実装を渡してください。
`push` が例外を送出すると内部状態が途中まで更新されていることがあるため、
以後はそのインスタンスを使わず、必要なら最初から作り直してください。

- `T push(const T& a, const T& b)`: 時点 t の入力を一組追加し、
  `c[t] = Σ a[i] * b[t-i]` を値として返します。
  添字はいずれも 0 始まりです。
- `std::size_t size() const`: 追加した組数です。
- `convolution` は同じ長さ W の二つの `std::span<const T>` を受け取り、
  左入力 × 右入力の畳み込みを、長さ 2W−1 の添字付き列として返します。
  戻り値の長さが違う場合は `std::length_error` を送出します。
  W ≤ 32 のブロックは直接計算します。
  例として mod 998244353 では同ライブラリの daily NTT を渡せます。

[Relaxed multiplication](https://www.texmacs.org/joris/relax4.dvi) の考え方で、
両方の添字が正の各積を、小さい方の添字を含む長さ W の二進ブロックに割り振ります。
対応する大きい方のブロックが入力されたら、最初の寄与が必要になる前に
まとめて計算します。添字 0 が関わる積だけは `push` 内で直接加えます。

N 項に対し、長さ W の畳み込みの計算量を M(W) とすると、
総計 O(N Σ_{W=2^j≤N} M(W)/W) 時間、ライブラリ自身の領域は O(N) です。
二進境界をまたぐ一回の `push` では、複数スケールの計算が集中します。
C++20 で動作し、SIMD は不要です。
