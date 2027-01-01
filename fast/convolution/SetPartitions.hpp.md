---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: fast/graph/HypergraphPotts.hpp
    title: "\u30CF\u30A4\u30D1\u30FC\u30B0\u30E9\u30D5\u306E\u91CD\u307F\u4ED8\u304D\
      \u5F69\u8272\u591A\u9805\u5F0F\uFF08Potts \u5206\u914D\u95A2\u6570\uFF09"
  - icon: ':warning:'
    path: tests/hypergraph_potts.cpp
    title: tests/hypergraph_potts.cpp
  - icon: ':warning:'
    path: tests/set_partitions.cpp
    title: tests/set_partitions.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-exp-of-set-power-series.test.cpp
    title: verify/verify-yosupo-fps/yosupo-exp-of-set-power-series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-log-of-set-power-series.test.cpp
    title: verify/verify-yosupo-fps/yosupo-log-of-set-power-series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-polynomial-composite-set-power-series.test.cpp
    title: verify/verify-yosupo-fps/yosupo-polynomial-composite-set-power-series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-power-projection-of-set-power-series.test.cpp
    title: verify/verify-yosupo-fps/yosupo-power-projection-of-set-power-series.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-chromatic-polynomial.test.cpp
    title: verify/verify-yosupo-graph/yosupo-chromatic-polynomial.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/SetPartitions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/SetPartitions.hpp
  bundledCode: "#line 2 \"fast/convolution/SetPartitions.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/SetPartitions.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::set_partitions\
    \ {\nnamespace detail {\nusing Size = std::size_t;\n\ntemplate<class T>\nint dimension(const\
    \ std::vector<T>& f) {\n    static_assert(!std::is_same_v<T,bool>);\n    if (!std::has_single_bit(f.size()))\n\
    \        throw std::invalid_argument(\"expected power-of-two table\");\n    return\
    \ int(std::bit_width(f.size()))-1;\n}\n\n// Subset convolution by one fixed highest-bit\
    \ slice, shared by the\n// different coefficient shifts at this level. Reversing\
    \ both input and\n// output (complementing masks) gives the transpose of the same\
    \ map.\ntemplate<class T>\nclass Layer {\n    int n_, stride_;\n    Size h_;\n\
    \    const T* slice_;\n    std::vector<unsigned char> rank_;\n    std::vector<T>\
    \ fixed_, work_;\n    static constexpr int direct = 6;\n\n    void lift(std::vector<T>&\
    \ a,const T* f,Size flip) {\n        std::fill(a.begin(),a.end(),T(0));\n    \
    \    for (Size s = 0; s < h_; ++s)\n            a[s*stride_+rank_[s]] = f[s^flip];\n\
    \        for (Size bit = 1; bit < h_; bit *= 2)\n            for (Size lo = 0;\
    \ lo < h_; lo += 2*bit)\n                for (Size s = lo; s < lo+bit; ++s) {\n\
    \                    auto* v = a.data()+s*stride_;\n                    auto*\
    \ u = v+bit*stride_;\n                    for (int i = 0; i <= rank_[s]; ++i)\
    \ u[i] += v[i];\n                }\n    }\n\npublic:\n    Layer(int n,const T*\
    \ slice): n_(n),stride_(n+1),h_(Size(1)<<n),slice_(slice) {\n        if (n_ <=\
    \ direct) return;\n        if (h_ > work_.max_size()/stride_) throw std::length_error(\"\
    rank table\");\n        rank_.resize(h_);\n        for (Size s = 0; s < h_; ++s)\
    \ rank_[s] = std::popcount(s);\n        fixed_.assign(h_*stride_,T(0));\n    \
    \    work_.assign(h_*stride_,T(0));\n        lift(fixed_,slice_,0);\n    }\n\n\
    \    // Add the product into out. src and out are disjoint h_-element ranges.\n\
    \    void accumulate(const T* src,T* out,bool transpose = false) {\n        Size\
    \ flip = transpose ? h_-1 : 0;\n        if (n_ <= direct) {\n            for (Size\
    \ s = 0; s < h_; ++s) {\n                Size t = s;\n                for (;;)\
    \ {\n                    out[s^flip] += slice_[s^t]*src[t^flip];\n           \
    \         if (!t) break;\n                    t = (t-1)&s;\n                }\n\
    \            }\n            return;\n        }\n        lift(work_,src,flip);\n\
    \        // At mask s only ranks >= |s| can contribute to the final\n        //\
    \ diagonal at a superset. Multiply high to low to reuse work_.\n        for (Size\
    \ s = 0; s < h_; ++s) {\n            int k = rank_[s];\n            const T* x\
    \ = fixed_.data()+s*stride_;\n            T* y = work_.data()+s*stride_;\n   \
    \         for (int r = std::min(2*k,n_); r >= k; --r) {\n                T sum(0);\n\
    \                for (int j = r-k; j <= k; ++j) sum += x[j]*y[r-j];\n        \
    \        y[r] = sum;\n            }\n        }\n        for (Size bit = 1; bit\
    \ < h_; bit *= 2)\n            for (Size lo = 0; lo < h_; lo += 2*bit)\n     \
    \           for (Size s = lo; s < lo+bit; ++s) {\n                    int k =\
    \ rank_[s];\n                    auto* v = work_.data()+s*stride_;\n         \
    \           auto* u = v+bit*stride_;\n                    for (int i = k+1; i\
    \ <= std::min(n_,2*k); ++i) u[i] -= v[i];\n                }\n        for (Size\
    \ s = 0; s < h_; ++s)\n            out[s^flip] += work_[s*stride_+rank_[s]];\n\
    \    }\n};\n\ntemplate<class T>\nstd::vector<T> forward(const std::vector<T>&\
    \ f,const std::vector<T>& c,int n) {\n    std::vector<std::vector<T>> rows;\n\
    \    for (const auto& x : c) rows.push_back({x});\n    for (int i = 0; i < n;\
    \ ++i) {\n        Size h = Size(1)<<i;\n        Layer<T> layer(i,f.data()+h);\n\
    \        // A new mask partitions uniquely by the block containing bit i.\n  \
    \      // Its remaining blocks use the next coefficient shift.\n        for (int\
    \ j = 0; j < n-i; ++j) {\n            rows[j].resize(2*h,T(0));\n            layer.accumulate(rows[j+1].data(),rows[j].data()+h);\n\
    \        }\n        rows.pop_back();\n    }\n    return std::move(rows[0]);\n\
    }\n\ntemplate<class T>\nstd::vector<T> backward(const std::vector<T>& f,const\
    \ std::vector<T>& w,int n) {\n    if (w.size() != f.size()) throw std::invalid_argument(\"\
    weight length\");\n    std::vector<std::vector<T>> rows{w};\n    for (int i =\
    \ n-1; i >= 0; --i) {\n        Size h = Size(1)<<i;\n        Layer<T> layer(i,f.data()+h);\n\
    \        std::vector<std::vector<T>> next(n-i+1,std::vector<T>(h,T(0)));\n   \
    \     for (int j = 0; j < n-i; ++j) {\n            for (Size s = 0; s < h; ++s)\
    \ next[j][s] += rows[j][s];\n            layer.accumulate(rows[j].data()+h,next[j+1].data(),true);\n\
    \        }\n        rows.swap(next);\n    }\n    std::vector<T> ans;\n    for\
    \ (const auto& a : rows) ans.push_back(a[0]);\n    return ans;\n}\n} // namespace\
    \ detail\n\n// For each mask S sum c[|partition|] * product f[block] over all\n\
    // unordered partitions of S. No factorial inverses, even in small characteristic.\n\
    template<class T>\nstd::vector<T> transform(const std::vector<T>& f,const std::vector<T>&\
    \ c) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(0)) || detail::Size(n+1)\
    \ != c.size())\n        throw std::invalid_argument(\"block table or coefficients\"\
    );\n    return detail::forward(f,c,n);\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ project(const std::vector<T>& f,const std::vector<T>& w) {\n    int n = detail::dimension(f);\n\
    \    if (!(f[0] == T(0))) throw std::invalid_argument(\"empty block\");\n    return\
    \ detail::backward(f,w,n);\n}\n\ntemplate<class T>\nstd::vector<T> exp(const std::vector<T>&\
    \ f) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(0))) throw std::invalid_argument(\"\
    exp constant\");\n    std::vector<T> a(f.size(),T(0));\n    a[0] = T(1);\n   \
    \ for (int i = 0; i < n; ++i) {\n        auto h = detail::Size(1)<<i;\n      \
    \  detail::Layer<T>(i,f.data()+h).accumulate(a.data(),a.data()+h);\n    }\n  \
    \  return a;\n}\n\ntemplate<class T>\nstd::vector<T> log(const std::vector<T>&\
    \ f) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(1))) throw std::invalid_argument(\"\
    log constant\");\n    std::vector<T> c(n+1,T(0));\n    if (n) c[1] = T(1);\n \
    \   for (int k = 1; k < n; ++k) c[k+1] = T(-k)*c[k];\n    return detail::forward(f,c,n);\n\
    }\n\n// Ordinary polynomial coefficients in ascending order. The empty-set\n//\
    \ coefficient of the series f is unrestricted.\ntemplate<class T>\nstd::vector<T>\
    \ compose(const std::vector<T>& f,const std::vector<T>& coeff) {\n    int n =\
    \ detail::dimension(f);\n    std::vector<T> c(n+1,T(0));\n    for (auto p = coeff.rbegin();\
    \ p != coeff.rend(); ++p) {\n        for (int k = n; k > 0; --k) {\n         \
    \   c[k] = f[0]*c[k];\n            c[k] += T(k)*c[k-1];\n        }\n        c[0]\
    \ = f[0]*c[0];\n        c[0] += *p;\n    }\n    return detail::forward(f,c,n);\n\
    }\n\ntemplate<class T>\nstd::vector<T> power_projection(const std::vector<T>&\
    \ f,const std::vector<T>& w,int count) {\n    int n = detail::dimension(f);\n\
    \    if (count < 0 || f.size() != w.size()) throw std::invalid_argument(\"weight\
    \ length or count\");\n    if (!count) return {};\n    auto z = detail::backward(f,w,n);\n\
    \    std::vector<T> result;\n    result.reserve(count);\n    for (int i = 0; i\
    \ < count; ++i) {\n        result.push_back(z[0]);\n        // Transpose the derivative\
    \ recurrence of one Horner step.\n        for (int k = 0; k < n; ++k) {\n    \
    \        z[k] = f[0]*z[k];\n            z[k] += T(k+1)*z[k+1];\n        }\n  \
    \      z[n] = f[0]*z[n];\n    }\n    return result;\n}\n} // namespace eez::fast::set_partitions\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/SetPartitions.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/SetPartitions.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::set_partitions\
    \ {\nnamespace detail {\nusing Size = std::size_t;\n\ntemplate<class T>\nint dimension(const\
    \ std::vector<T>& f) {\n    static_assert(!std::is_same_v<T,bool>);\n    if (!std::has_single_bit(f.size()))\n\
    \        throw std::invalid_argument(\"expected power-of-two table\");\n    return\
    \ int(std::bit_width(f.size()))-1;\n}\n\n// Subset convolution by one fixed highest-bit\
    \ slice, shared by the\n// different coefficient shifts at this level. Reversing\
    \ both input and\n// output (complementing masks) gives the transpose of the same\
    \ map.\ntemplate<class T>\nclass Layer {\n    int n_, stride_;\n    Size h_;\n\
    \    const T* slice_;\n    std::vector<unsigned char> rank_;\n    std::vector<T>\
    \ fixed_, work_;\n    static constexpr int direct = 6;\n\n    void lift(std::vector<T>&\
    \ a,const T* f,Size flip) {\n        std::fill(a.begin(),a.end(),T(0));\n    \
    \    for (Size s = 0; s < h_; ++s)\n            a[s*stride_+rank_[s]] = f[s^flip];\n\
    \        for (Size bit = 1; bit < h_; bit *= 2)\n            for (Size lo = 0;\
    \ lo < h_; lo += 2*bit)\n                for (Size s = lo; s < lo+bit; ++s) {\n\
    \                    auto* v = a.data()+s*stride_;\n                    auto*\
    \ u = v+bit*stride_;\n                    for (int i = 0; i <= rank_[s]; ++i)\
    \ u[i] += v[i];\n                }\n    }\n\npublic:\n    Layer(int n,const T*\
    \ slice): n_(n),stride_(n+1),h_(Size(1)<<n),slice_(slice) {\n        if (n_ <=\
    \ direct) return;\n        if (h_ > work_.max_size()/stride_) throw std::length_error(\"\
    rank table\");\n        rank_.resize(h_);\n        for (Size s = 0; s < h_; ++s)\
    \ rank_[s] = std::popcount(s);\n        fixed_.assign(h_*stride_,T(0));\n    \
    \    work_.assign(h_*stride_,T(0));\n        lift(fixed_,slice_,0);\n    }\n\n\
    \    // Add the product into out. src and out are disjoint h_-element ranges.\n\
    \    void accumulate(const T* src,T* out,bool transpose = false) {\n        Size\
    \ flip = transpose ? h_-1 : 0;\n        if (n_ <= direct) {\n            for (Size\
    \ s = 0; s < h_; ++s) {\n                Size t = s;\n                for (;;)\
    \ {\n                    out[s^flip] += slice_[s^t]*src[t^flip];\n           \
    \         if (!t) break;\n                    t = (t-1)&s;\n                }\n\
    \            }\n            return;\n        }\n        lift(work_,src,flip);\n\
    \        // At mask s only ranks >= |s| can contribute to the final\n        //\
    \ diagonal at a superset. Multiply high to low to reuse work_.\n        for (Size\
    \ s = 0; s < h_; ++s) {\n            int k = rank_[s];\n            const T* x\
    \ = fixed_.data()+s*stride_;\n            T* y = work_.data()+s*stride_;\n   \
    \         for (int r = std::min(2*k,n_); r >= k; --r) {\n                T sum(0);\n\
    \                for (int j = r-k; j <= k; ++j) sum += x[j]*y[r-j];\n        \
    \        y[r] = sum;\n            }\n        }\n        for (Size bit = 1; bit\
    \ < h_; bit *= 2)\n            for (Size lo = 0; lo < h_; lo += 2*bit)\n     \
    \           for (Size s = lo; s < lo+bit; ++s) {\n                    int k =\
    \ rank_[s];\n                    auto* v = work_.data()+s*stride_;\n         \
    \           auto* u = v+bit*stride_;\n                    for (int i = k+1; i\
    \ <= std::min(n_,2*k); ++i) u[i] -= v[i];\n                }\n        for (Size\
    \ s = 0; s < h_; ++s)\n            out[s^flip] += work_[s*stride_+rank_[s]];\n\
    \    }\n};\n\ntemplate<class T>\nstd::vector<T> forward(const std::vector<T>&\
    \ f,const std::vector<T>& c,int n) {\n    std::vector<std::vector<T>> rows;\n\
    \    for (const auto& x : c) rows.push_back({x});\n    for (int i = 0; i < n;\
    \ ++i) {\n        Size h = Size(1)<<i;\n        Layer<T> layer(i,f.data()+h);\n\
    \        // A new mask partitions uniquely by the block containing bit i.\n  \
    \      // Its remaining blocks use the next coefficient shift.\n        for (int\
    \ j = 0; j < n-i; ++j) {\n            rows[j].resize(2*h,T(0));\n            layer.accumulate(rows[j+1].data(),rows[j].data()+h);\n\
    \        }\n        rows.pop_back();\n    }\n    return std::move(rows[0]);\n\
    }\n\ntemplate<class T>\nstd::vector<T> backward(const std::vector<T>& f,const\
    \ std::vector<T>& w,int n) {\n    if (w.size() != f.size()) throw std::invalid_argument(\"\
    weight length\");\n    std::vector<std::vector<T>> rows{w};\n    for (int i =\
    \ n-1; i >= 0; --i) {\n        Size h = Size(1)<<i;\n        Layer<T> layer(i,f.data()+h);\n\
    \        std::vector<std::vector<T>> next(n-i+1,std::vector<T>(h,T(0)));\n   \
    \     for (int j = 0; j < n-i; ++j) {\n            for (Size s = 0; s < h; ++s)\
    \ next[j][s] += rows[j][s];\n            layer.accumulate(rows[j].data()+h,next[j+1].data(),true);\n\
    \        }\n        rows.swap(next);\n    }\n    std::vector<T> ans;\n    for\
    \ (const auto& a : rows) ans.push_back(a[0]);\n    return ans;\n}\n} // namespace\
    \ detail\n\n// For each mask S sum c[|partition|] * product f[block] over all\n\
    // unordered partitions of S. No factorial inverses, even in small characteristic.\n\
    template<class T>\nstd::vector<T> transform(const std::vector<T>& f,const std::vector<T>&\
    \ c) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(0)) || detail::Size(n+1)\
    \ != c.size())\n        throw std::invalid_argument(\"block table or coefficients\"\
    );\n    return detail::forward(f,c,n);\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ project(const std::vector<T>& f,const std::vector<T>& w) {\n    int n = detail::dimension(f);\n\
    \    if (!(f[0] == T(0))) throw std::invalid_argument(\"empty block\");\n    return\
    \ detail::backward(f,w,n);\n}\n\ntemplate<class T>\nstd::vector<T> exp(const std::vector<T>&\
    \ f) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(0))) throw std::invalid_argument(\"\
    exp constant\");\n    std::vector<T> a(f.size(),T(0));\n    a[0] = T(1);\n   \
    \ for (int i = 0; i < n; ++i) {\n        auto h = detail::Size(1)<<i;\n      \
    \  detail::Layer<T>(i,f.data()+h).accumulate(a.data(),a.data()+h);\n    }\n  \
    \  return a;\n}\n\ntemplate<class T>\nstd::vector<T> log(const std::vector<T>&\
    \ f) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(1))) throw std::invalid_argument(\"\
    log constant\");\n    std::vector<T> c(n+1,T(0));\n    if (n) c[1] = T(1);\n \
    \   for (int k = 1; k < n; ++k) c[k+1] = T(-k)*c[k];\n    return detail::forward(f,c,n);\n\
    }\n\n// Ordinary polynomial coefficients in ascending order. The empty-set\n//\
    \ coefficient of the series f is unrestricted.\ntemplate<class T>\nstd::vector<T>\
    \ compose(const std::vector<T>& f,const std::vector<T>& coeff) {\n    int n =\
    \ detail::dimension(f);\n    std::vector<T> c(n+1,T(0));\n    for (auto p = coeff.rbegin();\
    \ p != coeff.rend(); ++p) {\n        for (int k = n; k > 0; --k) {\n         \
    \   c[k] = f[0]*c[k];\n            c[k] += T(k)*c[k-1];\n        }\n        c[0]\
    \ = f[0]*c[0];\n        c[0] += *p;\n    }\n    return detail::forward(f,c,n);\n\
    }\n\ntemplate<class T>\nstd::vector<T> power_projection(const std::vector<T>&\
    \ f,const std::vector<T>& w,int count) {\n    int n = detail::dimension(f);\n\
    \    if (count < 0 || f.size() != w.size()) throw std::invalid_argument(\"weight\
    \ length or count\");\n    if (!count) return {};\n    auto z = detail::backward(f,w,n);\n\
    \    std::vector<T> result;\n    result.reserve(count);\n    for (int i = 0; i\
    \ < count; ++i) {\n        result.push_back(z[0]);\n        // Transpose the derivative\
    \ recurrence of one Horner step.\n        for (int k = 0; k < n; ++k) {\n    \
    \        z[k] = f[0]*z[k];\n            z[k] += T(k+1)*z[k+1];\n        }\n  \
    \      z[n] = f[0]*z[n];\n    }\n    return result;\n}\n} // namespace eez::fast::set_partitions\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/SetPartitions.hpp
  requiredBy:
  - tests/set_partitions.cpp
  - tests/hypergraph_potts.cpp
  - fast/graph/HypergraphPotts.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-chromatic-polynomial.test.cpp
  - verify/verify-yosupo-fps/yosupo-power-projection-of-set-power-series.test.cpp
  - verify/verify-yosupo-fps/yosupo-log-of-set-power-series.test.cpp
  - verify/verify-yosupo-fps/yosupo-exp-of-set-power-series.test.cpp
  - verify/verify-yosupo-fps/yosupo-polynomial-composite-set-power-series.test.cpp
documentation_of: fast/convolution/SetPartitions.hpp
layout: document
title: "\u96C6\u5408\u51AA\u7D1A\u6570\u306E\u6307\u6570\u30FB\u5BFE\u6570\u30FB\u5408\
  \u6210\u3068\u96C6\u5408\u5206\u5272"
---

部分集合をビットマスクにした集合べき級数で、指数・対数、
通常の多項式との合成、べき射影を計算する。
全ブロックの重みを掛け合わせる集合分割の集計も直接指定できる。
除算を使わないので、標数が小さい環や合成数法でも動作する。
`daily` の畳み込みヘッダには依存しない。

## API

`#include "fast/convolution/SetPartitions.hpp"`、
名前空間は `eez::fast::set_partitions`。集合の要素数を `n` として、
テーブル長は `2^n`。空集合は添字0で、長さ1は有効、長さ0は無効。

- `transform(f,c)`: `f[0]=0`、`c.size()=n+1`。
  各集合の順序なし分割について、全ブロックの `f` の積に
  ブロック数 `k` の係数 `c[k]` を掛けて足す。空集合の結果は `c[0]`。
- `project(f,w)`: 上の写像を `c` に関して転置した長さ `n+1` の表。
  `f[0]=0`、`w.size()=f.size()`。戻り値の `k` 番目は、
  `k` ブロック分割の重みを各集合で `w[S]` 倍して足したもの。
- `exp(f)`: `f[0]=0`。分割の全ブロック数に係数1を使う。
- `log(g)`: `g[0]=1`。非空ブロックの重みを `g[S]` とし、
  ブロック数 `k>=1` の係数を `(-1)^(k-1)(k-1)!` とする。
  空集合の結果は0。 `exp` と逆変換。
- `compose(f,coeff)`: 通常の多項式 `P` を集合べき級数へ合成し `P(f)` を返す。
  `coeff` は次数昇順、空なら零多項式、`f[0]` は任意。
- `power_projection(f,w,count)`: `i=0,...,count-1` について
  集合べき級数の `f^i` と `w` の内積。サイズは `count`、
  `count=0` は空、`f[0]` は任意。 `f^0` は空集合だけ1。

集合べき級数の積は部分集合畳み込み。
値型はコピー可能な可換環で、`T(0)`、`T(1)`、
負の値も含む整数からの構築、`+=, -=, *, ==` が必要。`bool` は不可。
固定幅の値型では中間値もオーバーフローさせないこと。
入力形状・指定定数項・負の射影数の違反は `std::invalid_argument`。
ランク表が `vector::max_size()` を超えると `std::length_error`。
サイズの算術上限より先に時間・メモリ制約に達する。

```cpp
#include "fast/convolution/SetPartitions.hpp"
#include <cassert>
#include <vector>

int main() {
    namespace sp = eez::fast::set_partitions;
    // 2要素: 単独ブロックの重み2,3、全体を1ブロックにする重み7。
    std::vector<long long> f{0,2,3,7};
    auto g = sp::exp(f);
    assert(g[3] == 13);
    assert(sp::log(g) == f);
    assert(sp::transform(f,{0,1,0})[3] == 7);
    assert(sp::project(f,{0,0,0,1})[2] == 6);
}
```

## 仕組み

集合を分割したときの最大ビットを含むブロックは一意。
最大ビットの有無でマスクを半分に分け、残りのブロックの集計に
その最大ビットを含むブロックを部分集合畳み込みで付け足す。
係数列を1段ずらせばブロックを追加できる。
同じ深さの係数シフトは追加ブロックのランク付きゼータ変換を共有する。
小さな層は部分マスクの直接列挙を使う。

ランク付きゼータ変換・積・Möbius 反転では、最終的にマスクの
要素数と同じランクのみ取り出す。
マスクからその上位集合へ情報が移ると要素数は減らないので、
既にマスクの要素数より低いランクは上位集合の答えには届かない。
また積のランク上限は要素数の2倍で、必要範囲だけ畳み込む。

固定ブロックとの部分集合畳み込みの転置は、入出力のマスクを両方補集合に
そろえると同じカーネルで計算できる。層を逆順に回し、
空集合まで係数を伝播して `project` を得る。
合成では、多項式の `f[0]` における通常の導関数を
Horner 法（`c[k] ← f[0]*c[k]+k*c[k-1]`）でまとめて作る。
`k!` で割らない。この `k!` は、べきで `k` 個の非空ブロックの
順番を選べることに対応するため、順序なし分割の係数には導関数そのものを使う。
べき射影は、この Horner ステップの転置を順に適用する。

`exp` のブロック係数は全て1。
`log` の係数は分割束の Möbius 係数
（`k` ブロックを一つにまとめるときの `(-1)^(k-1)(k-1)!`）。
いずれも整数係数の恒等式に基づき、階乗逆元や環の除算は不要。

## 計算量と実測

`exp,log,transform,project` は `O(n² 2^n)` 環演算、
作業領域 `O(n 2^n)`。深さ `i` の畳み込みを最大 `n-i` 回実行するが、
`2^i` による等比級数で上界が成り立つ。
`compose` と `power_projection` は、多項式の係数数または出力数を
`K` としてさらに `O(nK)` 時間、出力の確保を含めて `O(K)` 領域。
空集合だけ（`n=0`）なら基本演算は定数で、合成・べき射影は `O(K)` 時間。

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、3シード中央値。

| 条件 | exp | 直接分割DP | log / compose / power_projection |
| --- | ---: | ---: | ---: |
| 素数法、n=8、exp 1,500回 | 15.8 ms | 9.88 ms | — |
| 素数法、n=16 | 0.0122 s | 0.115 s | — |
| 素数法、n=20 | 0.411 s | 10.12 s | 0.619 / 0.552 / 0.749 s |
| 65536を法、n=20 | 0.375 s | 8.00 s | 0.543 / 0.451 / 0.548 s |

`exp` は全係数が直接DPに一致。他は逆変換と転置の恒等式でも確認した。
上の n=20 測定のプロセスピークは複数の入出力表を含め約151 MiB。
小さい入力なら直接法が速いことがあり、n=20より大きい場合も
速度・メモリを保証するものではない。

Library Checker の指数・対数・多項式合成・べき射影の4問題、
公式生成73ケースをローカルの公式チェッカーに照合した。
`transform` と `project` は独立DPでも確認した。
オンライン提出は行っていない。
