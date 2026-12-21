---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_alias_bernstein.cpp
    title: tests/daily_alias_bernstein.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/IntegerAliasSampler.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerAliasSampler.hpp
  bundledCode: "#line 2 \"daily/math/IntegerAliasSampler.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerAliasSampler.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass IntegerAliasSampler {\n    using U=std::uint64_t;\n\
    \    struct Mass { std::size_t units; U rest; }; // units * total_ + rest\n  \
    \  struct Bucket { U cut; std::size_t fallback; };\n    U total_=0;\n    std::vector<Bucket>\
    \ buckets_;\n\n    Mass add(Mass a,Mass b) const noexcept {\n        a.units+=b.units;\n\
    \        if (a.rest>=total_-b.rest) {\n            a.rest-=total_-b.rest;\n  \
    \          ++a.units;\n        } else a.rest+=b.rest;\n        return a;\n   \
    \ }\n\n    Mass scale(U weight,std::size_t n) const noexcept {\n        // Use\
    \ ordinary division whenever the scaled numerator fits.\n        if (std::in_range<U>(n)\
    \ &&\n            (weight==0 || static_cast<U>(n)<=std::numeric_limits<U>::max()/weight))\
    \ {\n            const U p=weight*static_cast<U>(n);\n            return {static_cast<std::size_t>(p/total_),p%total_};\n\
    \        }\n        Mass ans{0,0},x{weight==total_?1U:0U,weight==total_?U{0}:weight};\n\
    \        for (;n;n>>=1) {\n            if (n&1) ans=add(ans,x);\n            if\
    \ (n>1) x=add(x,x);\n        }\n        return ans;\n    }\n\npublic:\n    explicit\
    \ IntegerAliasSampler(std::span<const U> weights) {\n        for (const U w:weights)\
    \ {\n            if (w>std::numeric_limits<U>::max()-total_)\n               \
    \ throw std::overflow_error(\"alias total weight\");\n            total_+=w;\n\
    \        }\n        if (!total_) throw std::invalid_argument(\"alias total weight\
    \ is zero\");\n        const auto n=weights.size();\n        buckets_.resize(n);\n\
    \        std::vector<Mass> masses;\n        masses.reserve(n);\n        std::vector<std::size_t>\
    \ small,large;\n        small.reserve(n);\n        large.reserve(n);\n       \
    \ for (std::size_t i=0;i<n;++i) {\n            auto m=scale(weights[i],n);\n \
    \           masses.push_back(m);\n            (m.units?large:small).push_back(i);\n\
    \        }\n        while (!small.empty()&&!large.empty()) {\n            const\
    \ auto s=small.back(),l=large.back();\n            small.pop_back();\n       \
    \     large.pop_back();\n            buckets_[s]={masses[s].rest,l};\n       \
    \     const auto need=total_-masses[s].rest;\n            auto& m=masses[l];\n\
    \            if (m.rest>=need) m.rest-=need;\n            else { --m.units;m.rest=total_-(need-m.rest);\
    \ }\n            (m.units?large:small).push_back(l);\n        }\n        // Conservation\
    \ of integer mass implies every remaining bucket is exactly full.\n        for\
    \ (const auto l:large) buckets_[l]={total_,l};\n    }\n\n    std::size_t size()\
    \ const noexcept { return buckets_.size(); }\n    U total_weight() const noexcept\
    \ { return total_; }\n\n    // A uniform independent column and ticket yield the\
    \ exact integer-weight distribution.\n    std::size_t pick(std::size_t column,U\
    \ ticket) const {\n        if (column>=size()||ticket>=total_) throw std::out_of_range(\"\
    alias column or ticket\");\n        const auto& b=buckets_[column];\n        return\
    \ ticket<b.cut?column:b.fallback;\n    }\n\n    template<class URBG>\n    std::size_t\
    \ sample(URBG& engine) const {\n        const auto column=std::uniform_int_distribution<std::size_t>(0,size()-1)(engine);\n\
    \        const auto ticket=std::uniform_int_distribution<U>(0,total_-1)(engine);\n\
    \        return pick(column,ticket);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerAliasSampler.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/IntegerAliasSampler.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass IntegerAliasSampler {\n    using U=std::uint64_t;\n\
    \    struct Mass { std::size_t units; U rest; }; // units * total_ + rest\n  \
    \  struct Bucket { U cut; std::size_t fallback; };\n    U total_=0;\n    std::vector<Bucket>\
    \ buckets_;\n\n    Mass add(Mass a,Mass b) const noexcept {\n        a.units+=b.units;\n\
    \        if (a.rest>=total_-b.rest) {\n            a.rest-=total_-b.rest;\n  \
    \          ++a.units;\n        } else a.rest+=b.rest;\n        return a;\n   \
    \ }\n\n    Mass scale(U weight,std::size_t n) const noexcept {\n        // Use\
    \ ordinary division whenever the scaled numerator fits.\n        if (std::in_range<U>(n)\
    \ &&\n            (weight==0 || static_cast<U>(n)<=std::numeric_limits<U>::max()/weight))\
    \ {\n            const U p=weight*static_cast<U>(n);\n            return {static_cast<std::size_t>(p/total_),p%total_};\n\
    \        }\n        Mass ans{0,0},x{weight==total_?1U:0U,weight==total_?U{0}:weight};\n\
    \        for (;n;n>>=1) {\n            if (n&1) ans=add(ans,x);\n            if\
    \ (n>1) x=add(x,x);\n        }\n        return ans;\n    }\n\npublic:\n    explicit\
    \ IntegerAliasSampler(std::span<const U> weights) {\n        for (const U w:weights)\
    \ {\n            if (w>std::numeric_limits<U>::max()-total_)\n               \
    \ throw std::overflow_error(\"alias total weight\");\n            total_+=w;\n\
    \        }\n        if (!total_) throw std::invalid_argument(\"alias total weight\
    \ is zero\");\n        const auto n=weights.size();\n        buckets_.resize(n);\n\
    \        std::vector<Mass> masses;\n        masses.reserve(n);\n        std::vector<std::size_t>\
    \ small,large;\n        small.reserve(n);\n        large.reserve(n);\n       \
    \ for (std::size_t i=0;i<n;++i) {\n            auto m=scale(weights[i],n);\n \
    \           masses.push_back(m);\n            (m.units?large:small).push_back(i);\n\
    \        }\n        while (!small.empty()&&!large.empty()) {\n            const\
    \ auto s=small.back(),l=large.back();\n            small.pop_back();\n       \
    \     large.pop_back();\n            buckets_[s]={masses[s].rest,l};\n       \
    \     const auto need=total_-masses[s].rest;\n            auto& m=masses[l];\n\
    \            if (m.rest>=need) m.rest-=need;\n            else { --m.units;m.rest=total_-(need-m.rest);\
    \ }\n            (m.units?large:small).push_back(l);\n        }\n        // Conservation\
    \ of integer mass implies every remaining bucket is exactly full.\n        for\
    \ (const auto l:large) buckets_[l]={total_,l};\n    }\n\n    std::size_t size()\
    \ const noexcept { return buckets_.size(); }\n    U total_weight() const noexcept\
    \ { return total_; }\n\n    // A uniform independent column and ticket yield the\
    \ exact integer-weight distribution.\n    std::size_t pick(std::size_t column,U\
    \ ticket) const {\n        if (column>=size()||ticket>=total_) throw std::out_of_range(\"\
    alias column or ticket\");\n        const auto& b=buckets_[column];\n        return\
    \ ticket<b.cut?column:b.fallback;\n    }\n\n    template<class URBG>\n    std::size_t\
    \ sample(URBG& engine) const {\n        const auto column=std::uniform_int_distribution<std::size_t>(0,size()-1)(engine);\n\
    \        const auto ticket=std::uniform_int_distribution<U>(0,total_-1)(engine);\n\
    \        return pick(column,ticket);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/IntegerAliasSampler.hpp
  requiredBy:
  - tests/daily_alias_bernstein.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/IntegerAliasSampler.hpp
layout: document
title: "\u6574\u6570\u91CD\u307F\u306B\u6BD4\u4F8B\u3057\u305F\u96E2\u6563\u30B5\u30F3\
  \u30D7\u30EA\u30F3\u30B0"
---

## 問題

非負整数の重み列に対して、添字をそれぞれの重みに厳密に比例する確率で繰り返し抽選する。

## API

- `IntegerAliasSampler(weights)`: `std::span<const std::uint64_t>` を受け取る。合計 $S$ は正で同じ型に収まること。空の入力は合計0として扱い、元の重み列は保持しない。
  合計がゼロなら std::invalid_argument、範囲外なら std::overflow_error。個々の重みはゼロでよい。
- `size()` / `total_weight()`: 添字の数と合計重み。
- `pick(column,ticket)`: 列 $[0,N)$ と券 $[0,S)$ の整数を受け取り、元の重み列の0始まり添字を返す。0重みの添字は選ばれず、同じ列・券は常に同じ添字を返す。
  二つが独立かつ一様なら、添字 $i$ の確率は厳密に $w_i/S$。範囲外は std::out_of_range。
- `sample(engine)`: C++ の一様乱数ビット生成器を二つの整数一様分布に渡す。
  エンジンは参照で受け取り、その状態を進める。標準ライブラリ実装をまたいで同じシードの出力列が一致するとは限らない。固定の列・券の対応が必要なら `pick` を使う。

## 計算量

保存領域 $O(N)$、前計算は最悪 $O(N\log N)$。
すべての $Nw_i$ が uint64_t に収まる場合は $O(N)$。
pick は $O(1)$、sample は整数一様乱数をそれぞれ一回要求する（再試行は分布実装に依存）。

概念上の $NS$ 枚の券のうち $Nw_i$ 枚を添字 $i$ に割り当てる。
容量未満の列に容量以上の列から不足分を回し、各列を高々二つの添字で満たす。
大きい積は実際に構築せず、$S$ で割った商と剰余で管理する。

## 使用例

~~~cpp
#include "daily/math/IntegerAliasSampler.hpp"
#include <cassert>
#include <random>
int main() {
    const std::uint64_t w[]={0,4,0};
    const eez::daily::IntegerAliasSampler sampler(w);
    std::mt19937 rng(2026);
    assert(sampler.sample(rng)==1);
}
~~~
