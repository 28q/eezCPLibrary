---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_temporal_rank_ranges.cpp
    title: tests/daily_temporal_rank_ranges.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/ProgressionFenwick.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ProgressionFenwick.hpp
  bundledCode: "#line 2 \"daily/data-structure/ProgressionFenwick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/ProgressionFenwick.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 6 \"daily/data-structure/ProgressionFenwick.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// T is a commutative ring; T(i) represents i times the multiplicative\
    \ identity.\ntemplate<class T>\nclass ProgressionFenwick {\n    using S=std::size_t;\n\
    \    FenwickTree<T> quadratic_,linear_,constant_;\n    static T choose2(S x){\n\
    \        if(!x)return T{};\n        return x%2 ? T(x)*T((x-1)/2) : T(x/2)*T(x-1);\n\
    \    }\n    void endpoint(S i,const T& a,const T& b,const T& c){\n        if(i==size())return;\n\
    \        quadratic_.add(i,a);linear_.add(i,b);constant_.add(i,c);\n    }\n\npublic:\n\
    \    explicit ProgressionFenwick(S n):quadratic_(n),linear_(n),constant_(n){}\n\
    \    S size() const{return quadratic_.size();}\n    void add(S l,S r,const T&\
    \ first,const T& step){\n        if(l>r||r>size())throw std::out_of_range(\"ProgressionFenwick\
    \ range\");\n        if(l==r)return;\n        const T b=first-step*T(l);\n   \
    \     endpoint(l,step,b,T{}-(step*choose2(l)+b*T(l)));\n        if(r<size())endpoint(r,T{}-step,T{}-b,step*choose2(r)+b*T(r));\n\
    \    }\n    T prefix_sum(S r) const{\n        return quadratic_.prefix_sum(r)*choose2(r)+linear_.prefix_sum(r)*T(r)+constant_.prefix_sum(r);\n\
    \    }\n    T sum(S l,S r) const{\n        if(l>r||r>size())throw std::out_of_range(\"\
    ProgressionFenwick range\");\n        return prefix_sum(r)-prefix_sum(l);\n  \
    \  }\n    T get(S i) const{\n        if(i>=size())throw std::out_of_range(\"ProgressionFenwick\
    \ point\");\n        return sum(i,i+1);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ProgressionFenwick.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/ProgressionFenwick.hpp.html\n\
    #include \"FenwickTree.hpp\"\n#include <cstddef>\n#include <stdexcept>\n\nnamespace\
    \ eez::daily {\n\n// T is a commutative ring; T(i) represents i times the multiplicative\
    \ identity.\ntemplate<class T>\nclass ProgressionFenwick {\n    using S=std::size_t;\n\
    \    FenwickTree<T> quadratic_,linear_,constant_;\n    static T choose2(S x){\n\
    \        if(!x)return T{};\n        return x%2 ? T(x)*T((x-1)/2) : T(x/2)*T(x-1);\n\
    \    }\n    void endpoint(S i,const T& a,const T& b,const T& c){\n        if(i==size())return;\n\
    \        quadratic_.add(i,a);linear_.add(i,b);constant_.add(i,c);\n    }\n\npublic:\n\
    \    explicit ProgressionFenwick(S n):quadratic_(n),linear_(n),constant_(n){}\n\
    \    S size() const{return quadratic_.size();}\n    void add(S l,S r,const T&\
    \ first,const T& step){\n        if(l>r||r>size())throw std::out_of_range(\"ProgressionFenwick\
    \ range\");\n        if(l==r)return;\n        const T b=first-step*T(l);\n   \
    \     endpoint(l,step,b,T{}-(step*choose2(l)+b*T(l)));\n        if(r<size())endpoint(r,T{}-step,T{}-b,step*choose2(r)+b*T(r));\n\
    \    }\n    T prefix_sum(S r) const{\n        return quadratic_.prefix_sum(r)*choose2(r)+linear_.prefix_sum(r)*T(r)+constant_.prefix_sum(r);\n\
    \    }\n    T sum(S l,S r) const{\n        if(l>r||r>size())throw std::out_of_range(\"\
    ProgressionFenwick range\");\n        return prefix_sum(r)-prefix_sum(l);\n  \
    \  }\n    T get(S i) const{\n        if(i>=size())throw std::out_of_range(\"ProgressionFenwick\
    \ point\");\n        return sum(i,i+1);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/data-structure/ProgressionFenwick.hpp
  requiredBy:
  - tests/daily_temporal_rank_ranges.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/ProgressionFenwick.hpp
layout: document
title: "\u7B49\u5DEE\u6570\u5217\u306E\u533A\u9593\u52A0\u7B97\u3068\u533A\u9593\u548C"
---

ゼロで初期化した数列への操作として、指定区間に等差数列を加える。各時点での半開区間の和を求める。

## API

たとえば、区間の最初の位置に 3、次に 5、その次に 7 を足し、その後に部分和を求める。

- `ProgressionFenwick<T>(n)`：全て 0 の長さ $N$ の列。長さ $0$ も可。
- `add(l,r,first,step)`：$l\le i<r$ の $a_i$ に $\mathrm{first}+(i-l)\,\mathrm{step}$ を加える。初項は列の先頭でなく位置 $l$ への加算値。
- `prefix_sum(r)` / `sum(l,r)` / `get(i)`：$[0,r)$ の和・$[l,r)$ の和・第 $i$ 要素。`size()` は要素数。

添字は 0 始まり。空区間（$l=r$）の加算は何もしない、和は 0。
$0\le l\le r\le N$ に反する区間、または $i\ge N$ の点は `std::out_of_range`。
$T$ は整数から変換できる可換環。Fenwick 木で使う加算代入も必要で、係数の積・符号反転・累積が $T$ の範囲に収まること。
二項係数 $\binom{x}{2}$ の計算では、偶数の因子を整数として先に 2 で割る。
環で 2 の逆元を求めないので、法が偶数の剰余型も使える。

## 計算量

構築と領域は $O(N)$。各更新・照会は $O(\log N)$（$N\ge 2$）。空区間の更新は定数時間。空区間の和も結果は 0 だが、内部では二つの前半和を計算する。
