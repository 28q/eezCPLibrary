---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_quadratic_rank_and_symmetric.cpp
    title: tests/daily_quadratic_rank_and_symmetric.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/BinaryQuadraticSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BinaryQuadraticSpectrum.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/BinaryQuadraticSpectrum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BinaryQuadraticSpectrum.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct BinaryQuadraticBias {\n    int sign;       // 0, +1, or -1\n    unsigned\
    \ exponent;\n};\nstruct BinaryQuadraticCount { std::uint64_t value=0;bool two_to_64=false;\
    \ };\n\n// q(x) = constant + linear*x + sum_{i<j} upper[i][j]*x_i*x_j over F2.\n\
    class BinaryQuadraticSpectrum {\n    using U=std::uint64_t;\n    struct Step {\
    \ U first,second,a,b; };\n    unsigned n_=0;\n    U all_=0,remaining_=0,linear_;\n\
    \    bool constant_;\n    std::vector<Step> steps_;\n\npublic:\n    explicit BinaryQuadraticSpectrum(std::span<const\
    \ U> upper,U linear=0,bool constant=false)\n        : linear_(linear),constant_(constant)\
    \ {\n        if(upper.size()>64) throw std::invalid_argument(\"quadratic form\
    \ dimension exceeds 64\");\n        n_=static_cast<unsigned>(upper.size());\n\
    \        all_=n_==64?~U{0}:(U{1}<<n_)-1;\n        remaining_=all_;\n        if(linear_&~all_)\
    \ throw std::invalid_argument(\"quadratic linear mask outside dimension\");\n\
    \        std::array<U,64> adj{};\n        for(unsigned i=0;i<n_;++i) {\n     \
    \       const auto bit=U{1}<<i;\n            if(upper[i]&(~all_|bit|(bit-1)))\
    \ throw std::invalid_argument(\"quadratic row not upper triangular\");\n     \
    \       adj[i]|=upper[i];\n            for(auto b=upper[i];b;b&=b-1) adj[std::countr_zero(b)]|=bit;\n\
    \        }\n        while(remaining_) {\n            auto p=remaining_;\n    \
    \        while(p && !(adj[std::countr_zero(p)]&remaining_)) p&=p-1;\n        \
    \    if(!p) break;\n            const auto i=std::countr_zero(p),j=std::countr_zero(adj[i]&remaining_);\n\
    \            const U x=U{1}<<i,y=U{1}<<j;\n            remaining_^=x|y;\n    \
    \        const auto a=adj[i]&remaining_,b=adj[j]&remaining_;\n            steps_.push_back({x,y,a,b});\n\
    \            for(auto r=remaining_;r;r&=r-1) {\n                const auto k=std::countr_zero(r);\n\
    \                const auto bit=U{1}<<k;\n                if(a&bit) adj[k]^=b&~bit;\n\
    \                if(b&bit) adj[k]^=a&~bit;\n            }\n        }\n    }\n\n\
    \    BinaryQuadraticBias walsh(std::uint64_t frequency=0) const {\n        if(frequency&~all_)\
    \ throw std::out_of_range(\"quadratic frequency mask outside dimension\");\n \
    \       auto l=linear_^frequency;\n        bool c=constant_;\n        for(const\
    \ auto& s:steps_) {\n            const bool a0=(l&s.first)!=0,b0=(l&s.second)!=0;\n\
    \            c^=a0 && b0;\n            l^=s.a&s.b;\n            if(a0) l^=s.b;\n\
    \            if(b0) l^=s.a;\n        }\n        if(l&remaining_) return {0,0};\n\
    \        return {c?-1:1,n_-static_cast<unsigned>(steps_.size())};\n    }\n\n \
    \   // Result indexes 0 and 1 for q(x)+dot(frequency,x).\n    std::array<BinaryQuadraticCount,2>\
    \ counts(std::uint64_t frequency=0) const {\n        const auto bias=walsh(frequency);\n\
    \        std::array<BinaryQuadraticCount,2> out{};\n        if(bias.sign && bias.exponent==n_)\
    \ {\n            out[bias.sign<0]=n_==64?BinaryQuadraticCount{0,true}:BinaryQuadraticCount{U{1}<<n_,false};\n\
    \        } else {\n            const auto half=U{1}<<(n_-1);\n            const\
    \ auto delta=bias.sign?U{1}<<(bias.exponent-1):0;\n            out[0].value=bias.sign<0?half-delta:half+delta;\n\
    \            out[1].value=bias.sign<0?half+delta:half-delta;\n        }\n    \
    \    return out;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BinaryQuadraticSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/BinaryQuadraticSpectrum.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct BinaryQuadraticBias {\n    int sign;       // 0, +1, or -1\n    unsigned\
    \ exponent;\n};\nstruct BinaryQuadraticCount { std::uint64_t value=0;bool two_to_64=false;\
    \ };\n\n// q(x) = constant + linear*x + sum_{i<j} upper[i][j]*x_i*x_j over F2.\n\
    class BinaryQuadraticSpectrum {\n    using U=std::uint64_t;\n    struct Step {\
    \ U first,second,a,b; };\n    unsigned n_=0;\n    U all_=0,remaining_=0,linear_;\n\
    \    bool constant_;\n    std::vector<Step> steps_;\n\npublic:\n    explicit BinaryQuadraticSpectrum(std::span<const\
    \ U> upper,U linear=0,bool constant=false)\n        : linear_(linear),constant_(constant)\
    \ {\n        if(upper.size()>64) throw std::invalid_argument(\"quadratic form\
    \ dimension exceeds 64\");\n        n_=static_cast<unsigned>(upper.size());\n\
    \        all_=n_==64?~U{0}:(U{1}<<n_)-1;\n        remaining_=all_;\n        if(linear_&~all_)\
    \ throw std::invalid_argument(\"quadratic linear mask outside dimension\");\n\
    \        std::array<U,64> adj{};\n        for(unsigned i=0;i<n_;++i) {\n     \
    \       const auto bit=U{1}<<i;\n            if(upper[i]&(~all_|bit|(bit-1)))\
    \ throw std::invalid_argument(\"quadratic row not upper triangular\");\n     \
    \       adj[i]|=upper[i];\n            for(auto b=upper[i];b;b&=b-1) adj[std::countr_zero(b)]|=bit;\n\
    \        }\n        while(remaining_) {\n            auto p=remaining_;\n    \
    \        while(p && !(adj[std::countr_zero(p)]&remaining_)) p&=p-1;\n        \
    \    if(!p) break;\n            const auto i=std::countr_zero(p),j=std::countr_zero(adj[i]&remaining_);\n\
    \            const U x=U{1}<<i,y=U{1}<<j;\n            remaining_^=x|y;\n    \
    \        const auto a=adj[i]&remaining_,b=adj[j]&remaining_;\n            steps_.push_back({x,y,a,b});\n\
    \            for(auto r=remaining_;r;r&=r-1) {\n                const auto k=std::countr_zero(r);\n\
    \                const auto bit=U{1}<<k;\n                if(a&bit) adj[k]^=b&~bit;\n\
    \                if(b&bit) adj[k]^=a&~bit;\n            }\n        }\n    }\n\n\
    \    BinaryQuadraticBias walsh(std::uint64_t frequency=0) const {\n        if(frequency&~all_)\
    \ throw std::out_of_range(\"quadratic frequency mask outside dimension\");\n \
    \       auto l=linear_^frequency;\n        bool c=constant_;\n        for(const\
    \ auto& s:steps_) {\n            const bool a0=(l&s.first)!=0,b0=(l&s.second)!=0;\n\
    \            c^=a0 && b0;\n            l^=s.a&s.b;\n            if(a0) l^=s.b;\n\
    \            if(b0) l^=s.a;\n        }\n        if(l&remaining_) return {0,0};\n\
    \        return {c?-1:1,n_-static_cast<unsigned>(steps_.size())};\n    }\n\n \
    \   // Result indexes 0 and 1 for q(x)+dot(frequency,x).\n    std::array<BinaryQuadraticCount,2>\
    \ counts(std::uint64_t frequency=0) const {\n        const auto bias=walsh(frequency);\n\
    \        std::array<BinaryQuadraticCount,2> out{};\n        if(bias.sign && bias.exponent==n_)\
    \ {\n            out[bias.sign<0]=n_==64?BinaryQuadraticCount{0,true}:BinaryQuadraticCount{U{1}<<n_,false};\n\
    \        } else {\n            const auto half=U{1}<<(n_-1);\n            const\
    \ auto delta=bias.sign?U{1}<<(bias.exponent-1):0;\n            out[0].value=bias.sign<0?half-delta:half+delta;\n\
    \            out[1].value=bias.sign<0?half+delta:half-delta;\n        }\n    \
    \    return out;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/BinaryQuadraticSpectrum.hpp
  requiredBy:
  - tests/daily_quadratic_rank_and_symmetric.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/BinaryQuadraticSpectrum.hpp
layout: document
title: "\u4E8C\u5143\u4E8C\u6B21\u5F62\u5F0F\u306E Walsh \u5024\u3068\u771F\u7406\u5024\
  \u500B\u6570"
---

## 問題

\(\mathbb F_2\) 上の二次多項式と周波数マスクが与えられる。線形項を加えた式の 0・1 の個数、または対応する Walsh 値を求める。

## API

`BinaryQuadraticSpectrum(upper,linear,constant), walsh(frequency), counts(frequency)`

\(d\) 行を渡し、各行のビット \(j>i\) を二次項 \(x_ix_j\) の係数とする。\(d\le64\)。
`linear` は一次項、`constant` は定数項。照会時のマスクで一次項に内積を加える。
`walsh` は 0 または符号と 2 の指数で表した値。`counts` は 0 と 1 の個数で、個数が \(2^{64}\) のときは `two_to_64=true`。それ以外は `value` に個数を返す。

## 計算量

構築 \(O(d^2)\)、照会と領域 \(O(d)\)

## 使用例

~~~cpp
#include "daily/linear-algebra/BinaryQuadraticSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> q{2,0};
    const eez::daily::BinaryQuadraticSpectrum form(q);
    const auto h=form.counts();
    assert(h[0].value==3 && h[1].value==1);
}
~~~
