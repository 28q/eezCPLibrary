---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_palindrome_range_counts.cpp
    title: tests/daily_palindrome_range_counts.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRangeCounts.hpp
  bundledCode: "#line 2 \"daily/string/PalindromeRangeCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeCounts.hpp.html\n\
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
    \ eez::daily\n#line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#line 8 \"daily/string/Manacher.hpp\"\
    \n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t> odd_,\
    \ even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/string/PalindromeRangeCounts.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <span>\n#line 12 \"daily/string/PalindromeRangeCounts.hpp\"\
    \n\nnamespace eez::daily {\n\ninline std::vector<std::uint64_t> palindrome_range_counts(\n\
    \    const Manacher& m,std::span<const std::pair<std::size_t,std::size_t>> queries)\
    \ {\n    using Z=std::size_t;\n    using U=std::uint64_t;\n    const auto n=m.odd().size();\n\
    \    if (n>std::uint64_t{2147483647}) throw std::length_error(\"palindrome range\
    \ count length\");\n    constexpr auto none=std::numeric_limits<Z>::max();\n \
    \   std::vector<U> pref(n+1,0),out(queries.size());\n    for (Z c=0;c<n;++c) pref[c+1]=pref[c]+m.odd()[c]+m.even()[c];\n\
    \    for (Z i=0;i<queries.size();++i) {\n        const auto [l,r]=queries[i];\n\
    \        if (l>r || r>n) throw std::out_of_range(\"invalid palindrome range\"\
    );\n        out[i]=pref[r]-pref[l];\n    }\n    struct Event { Z center,next;\
    \ };\n    struct Moment {\n        U count=0,sum=0;\n        Moment& operator+=(Moment\
    \ x) { count+=x.count; sum+=x.sum; return *this; }\n        Moment operator-(Moment\
    \ x) const { return {count-x.count,sum-x.sum}; }\n    };\n    auto sweep=[&](bool\
    \ right) {\n        std::vector<Z> head(n+1,none),asks(n+1,none),link(queries.size());\n\
    \        std::vector<Event> events;\n        events.reserve(2*n);\n        auto\
    \ event=[&](Z key,Z c) {\n            events.push_back({c,head[key]});\n     \
    \       head[key]=events.size()-1;\n        };\n        for (Z c=0;c<n;++c) {\n\
    \            if (!right) {\n                event(c+1-m.odd()[c],c);\n       \
    \         event(c-m.even()[c],c);\n            } else {\n                event(n-(c+m.odd()[c]),c);\n\
    \                event(n-(c+m.even()[c]),c);\n            }\n        }\n     \
    \   for (Z i=0;i<queries.size();++i) {\n            const auto [l,r]=queries[i];\n\
    \            const auto bucket=right?n-r:l;\n            link[i]=asks[bucket];\n\
    \            asks[bucket]=i;\n        }\n        FenwickTree<Moment> active(n);\n\
    \        for (Z key=0;key<=n;++key) {\n            // Strict inequality: equal\
    \ reaches have zero clipping loss.\n            for (Z i=asks[key];i!=none;i=link[i])\
    \ {\n                const auto [l,r]=queries[i];\n                const auto\
    \ mid=l+(r-l)/2+(r-l)%2;\n                const auto v=right?active.sum(mid,r):active.sum(l,mid);\n\
    \                out[i]-=U(key)*v.count-v.sum;\n            }\n            for\
    \ (Z e=head[key];e!=none;e=events[e].next) active.add(events[e].center,{1,U(key)});\n\
    \        }\n    };\n    sweep(false); sweep(true);\n    return out;\n}\n\ntemplate<class\
    \ Seq>\nstd::vector<std::uint64_t> palindrome_range_counts(\n    const Seq& s,std::span<const\
    \ std::pair<std::size_t,std::size_t>> queries) {\n    if (s.size()>std::uint64_t{2147483647})\
    \ throw std::length_error(\"palindrome range count length\");\n    return palindrome_range_counts(Manacher(s),queries);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRangeCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeCounts.hpp.html\n\
    #include \"../data-structure/FenwickTree.hpp\"\n#include \"Manacher.hpp\"\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ninline std::vector<std::uint64_t> palindrome_range_counts(\n    const Manacher&\
    \ m,std::span<const std::pair<std::size_t,std::size_t>> queries) {\n    using\
    \ Z=std::size_t;\n    using U=std::uint64_t;\n    const auto n=m.odd().size();\n\
    \    if (n>std::uint64_t{2147483647}) throw std::length_error(\"palindrome range\
    \ count length\");\n    constexpr auto none=std::numeric_limits<Z>::max();\n \
    \   std::vector<U> pref(n+1,0),out(queries.size());\n    for (Z c=0;c<n;++c) pref[c+1]=pref[c]+m.odd()[c]+m.even()[c];\n\
    \    for (Z i=0;i<queries.size();++i) {\n        const auto [l,r]=queries[i];\n\
    \        if (l>r || r>n) throw std::out_of_range(\"invalid palindrome range\"\
    );\n        out[i]=pref[r]-pref[l];\n    }\n    struct Event { Z center,next;\
    \ };\n    struct Moment {\n        U count=0,sum=0;\n        Moment& operator+=(Moment\
    \ x) { count+=x.count; sum+=x.sum; return *this; }\n        Moment operator-(Moment\
    \ x) const { return {count-x.count,sum-x.sum}; }\n    };\n    auto sweep=[&](bool\
    \ right) {\n        std::vector<Z> head(n+1,none),asks(n+1,none),link(queries.size());\n\
    \        std::vector<Event> events;\n        events.reserve(2*n);\n        auto\
    \ event=[&](Z key,Z c) {\n            events.push_back({c,head[key]});\n     \
    \       head[key]=events.size()-1;\n        };\n        for (Z c=0;c<n;++c) {\n\
    \            if (!right) {\n                event(c+1-m.odd()[c],c);\n       \
    \         event(c-m.even()[c],c);\n            } else {\n                event(n-(c+m.odd()[c]),c);\n\
    \                event(n-(c+m.even()[c]),c);\n            }\n        }\n     \
    \   for (Z i=0;i<queries.size();++i) {\n            const auto [l,r]=queries[i];\n\
    \            const auto bucket=right?n-r:l;\n            link[i]=asks[bucket];\n\
    \            asks[bucket]=i;\n        }\n        FenwickTree<Moment> active(n);\n\
    \        for (Z key=0;key<=n;++key) {\n            // Strict inequality: equal\
    \ reaches have zero clipping loss.\n            for (Z i=asks[key];i!=none;i=link[i])\
    \ {\n                const auto [l,r]=queries[i];\n                const auto\
    \ mid=l+(r-l)/2+(r-l)%2;\n                const auto v=right?active.sum(mid,r):active.sum(l,mid);\n\
    \                out[i]-=U(key)*v.count-v.sum;\n            }\n            for\
    \ (Z e=head[key];e!=none;e=events[e].next) active.add(events[e].center,{1,U(key)});\n\
    \        }\n    };\n    sweep(false); sweep(true);\n    return out;\n}\n\ntemplate<class\
    \ Seq>\nstd::vector<std::uint64_t> palindrome_range_counts(\n    const Seq& s,std::span<const\
    \ std::pair<std::size_t,std::size_t>> queries) {\n    if (s.size()>std::uint64_t{2147483647})\
    \ throw std::length_error(\"palindrome range count length\");\n    return palindrome_range_counts(Manacher(s),queries);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: daily/string/PalindromeRangeCounts.hpp
  requiredBy:
  - tests/daily_palindrome_range_counts.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PalindromeRangeCounts.hpp
layout: document
title: "\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u56DE\u6587\u9023\u7D9A\u90E8\u5206\
  \u5217\u306E\u500B\u6570"
---

## 問題

固定列と複数の区間が与えられる。各区間に完全に収まる非空の連続部分列のうち、回文であるものの個数を求める。同じ内容でも位置が違えば別々に数える。

## API

- `palindrome_range_counts(s,queries)`：列と0始まり半開区間の列を渡す。各区間の答えを入力順の `uint64_t` 列で返す。全クエリをまとめて処理する静的な API。
- 列は `size()` と添字アクセスを持ち、要素は `==` で比較する。既に構築した `Manacher` を列の代わりに渡してもよい。
- 空区間の答えは0。空区間も含めて $0\le l\le r\le N$ が必要で、違反は `std::out_of_range`。列長が $2^{31}-1$ を超えると `std::length_error`。

~~~cpp
#include "daily/string/PalindromeRangeCounts.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::pair<std::size_t,std::size_t> queries[] = { {0,3}, {0,2} };
    const auto r=eez::daily::palindrome_range_counts(std::string_view("aba"),queries);
    assert(r[0]==4 && r[1]==2);
}
~~~

## 計算量

列長を $N$、照会数を $Q$ として、$N\ge2$ で時間 $O((N+Q)\log N)$、追加領域 $O(N+Q)$。等値比較は定数時間とする。$N\le1$ なら照会あたり定数時間（$Q=0$ でも定数時間・領域）。照会が空でも長さ $N$ の列に対する走査は行う。

Manacher の各半径を左半分では左端、右半分では右端で切る。完全な半径の和からの減少分を、事前にまとめた境界ごとに Fenwick 木で集計する。
