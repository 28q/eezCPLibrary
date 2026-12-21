---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_weighted_reservoir.cpp
    title: tests/daily_weighted_reservoir.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/WeightedReservoir.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/WeightedReservoir.hpp
  bundledCode: "#line 2 \"daily/math/WeightedReservoir.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/WeightedReservoir.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Mergeable exponential-race sample without replacement. IDs must be globally\
    \ unique.\nclass WeightedReservoir {\n    using R=long double;\n    using Id=std::uint64_t;\n\
    \    struct Entry {\n        R key;\n        Id id;\n        bool operator<(const\
    \ Entry& other) const noexcept {\n            return key<other.key||(key==other.key&&id<other.id);\n\
    \        }\n    };\n\n    std::size_t capacity_;\n    std::vector<Entry> heap_;\n\
    \n    static void check_weight(R weight) {\n        if (!std::isfinite(weight)||!(weight>=0))\n\
    \            throw std::invalid_argument(\"invalid reservoir weight\");\n    }\n\
    \n    bool keep(Entry e) {\n        if (!capacity_) return false;\n        if\
    \ (heap_.size()==capacity_) {\n            if (!(e<heap_.front())) return false;\n\
    \            std::pop_heap(heap_.begin(),heap_.end());\n            heap_.back()=e;\n\
    \        } else heap_.push_back(e);\n        std::push_heap(heap_.begin(),heap_.end());\n\
    \        return true;\n    }\n\n    bool positive_item(Id id,R weight,R unit)\
    \ {\n        return keep({std::log(-std::log(unit))-std::log(weight),id});\n \
    \   }\n\npublic:\n    explicit WeightedReservoir(std::size_t k):capacity_(k) {}\n\
    \    std::size_t capacity() const noexcept { return capacity_; }\n    std::size_t\
    \ size() const noexcept { return heap_.size(); }\n\n    // Each item uses one\
    \ independent open-unit uniform variate.\n    bool consider(Id id,R weight,R unit)\
    \ {\n        check_weight(weight);\n        if (!(unit>0&&unit<1)) throw std::invalid_argument(\"\
    reservoir unit must lie in (0,1)\");\n        return weight&&capacity_?positive_item(id,weight,unit):false;\n\
    \    }\n\n    template<class URBG>\n    bool sample(Id id,R weight,URBG& engine)\
    \ {\n        check_weight(weight);\n        if (!weight||!capacity_) return false;\n\
    \        // 52-bit uniform ticket converted to the midpoint of a cell, not an\
    \ endpoint.\n        const auto ticket=std::uniform_int_distribution<Id>(0,(Id{1}<<52)-1)(engine);\n\
    \        const R unit=std::ldexp(static_cast<R>(ticket)+0.5L,-52);\n        return\
    \ positive_item(id,weight,unit);\n    }\n\n    void merge(const WeightedReservoir&\
    \ other) {\n        if (this==&other||capacity_!=other.capacity_)\n          \
    \  throw std::invalid_argument(\"reservoir merge needs disjoint equal-capacity\
    \ populations\");\n        for (const auto e:other.heap_) keep(e);\n    }\n\n\
    \    std::vector<Id> ordered_ids() const {\n        auto entries=heap_;\n    \
    \    std::sort(entries.begin(),entries.end());\n        std::vector<Id> ids;\n\
    \        ids.reserve(entries.size());\n        for (const auto e:entries) ids.push_back(e.id);\n\
    \        return ids;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/WeightedReservoir.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/WeightedReservoir.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Mergeable exponential-race sample without replacement. IDs must be globally\
    \ unique.\nclass WeightedReservoir {\n    using R=long double;\n    using Id=std::uint64_t;\n\
    \    struct Entry {\n        R key;\n        Id id;\n        bool operator<(const\
    \ Entry& other) const noexcept {\n            return key<other.key||(key==other.key&&id<other.id);\n\
    \        }\n    };\n\n    std::size_t capacity_;\n    std::vector<Entry> heap_;\n\
    \n    static void check_weight(R weight) {\n        if (!std::isfinite(weight)||!(weight>=0))\n\
    \            throw std::invalid_argument(\"invalid reservoir weight\");\n    }\n\
    \n    bool keep(Entry e) {\n        if (!capacity_) return false;\n        if\
    \ (heap_.size()==capacity_) {\n            if (!(e<heap_.front())) return false;\n\
    \            std::pop_heap(heap_.begin(),heap_.end());\n            heap_.back()=e;\n\
    \        } else heap_.push_back(e);\n        std::push_heap(heap_.begin(),heap_.end());\n\
    \        return true;\n    }\n\n    bool positive_item(Id id,R weight,R unit)\
    \ {\n        return keep({std::log(-std::log(unit))-std::log(weight),id});\n \
    \   }\n\npublic:\n    explicit WeightedReservoir(std::size_t k):capacity_(k) {}\n\
    \    std::size_t capacity() const noexcept { return capacity_; }\n    std::size_t\
    \ size() const noexcept { return heap_.size(); }\n\n    // Each item uses one\
    \ independent open-unit uniform variate.\n    bool consider(Id id,R weight,R unit)\
    \ {\n        check_weight(weight);\n        if (!(unit>0&&unit<1)) throw std::invalid_argument(\"\
    reservoir unit must lie in (0,1)\");\n        return weight&&capacity_?positive_item(id,weight,unit):false;\n\
    \    }\n\n    template<class URBG>\n    bool sample(Id id,R weight,URBG& engine)\
    \ {\n        check_weight(weight);\n        if (!weight||!capacity_) return false;\n\
    \        // 52-bit uniform ticket converted to the midpoint of a cell, not an\
    \ endpoint.\n        const auto ticket=std::uniform_int_distribution<Id>(0,(Id{1}<<52)-1)(engine);\n\
    \        const R unit=std::ldexp(static_cast<R>(ticket)+0.5L,-52);\n        return\
    \ positive_item(id,weight,unit);\n    }\n\n    void merge(const WeightedReservoir&\
    \ other) {\n        if (this==&other||capacity_!=other.capacity_)\n          \
    \  throw std::invalid_argument(\"reservoir merge needs disjoint equal-capacity\
    \ populations\");\n        for (const auto e:other.heap_) keep(e);\n    }\n\n\
    \    std::vector<Id> ordered_ids() const {\n        auto entries=heap_;\n    \
    \    std::sort(entries.begin(),entries.end());\n        std::vector<Id> ids;\n\
    \        ids.reserve(entries.size());\n        for (const auto e:entries) ids.push_back(e.id);\n\
    \        return ids;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/WeightedReservoir.hpp
  requiredBy:
  - tests/daily_weighted_reservoir.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/WeightedReservoir.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u975E\u5FA9\u5143\u30EA\u30B6\u30FC\u30D0\u30B5\u30F3\
  \u30D7\u30EA\u30F3\u30B0"
---

## 問題

相異なる ID と非負の重みを持つ要素が一つずつ与えられる。
残っている要素の重みに比例して一つずつ選ぶ非復元抽選を、
全要素を保存せずに行う。抽選は高々 \\(K\\) 個とする。

## API

- `WeightedReservoir(K)`：最大 \\(K\\) 個を保持する。
- `sample(id,weight,engine)`: 乱数生成器から標本用の一様乱数を取り、候補を追加する。
- `consider(id,weight,u)`: \\(0<u<1\\) の乱数を呼び出し側で与える版。
  ID は `uint64_t`。どちらも候補がその時点で採用された場合だけ `true`（あとで追い出されることはある）。
  ゼロ重みや容量0では不採用。`consider` はその場合も `u` を検査し、`sample` は乱数を消費しない。不正な値は `std::invalid_argument`。
- `capacity()` / `size()`：指定容量と現在保持する件数。
- `merge(other)`: 同じ容量で、ID の重ならない集合を一つにする。
  相手の集計を変更しない。同一オブジェクトや異なる容量なら `std::invalid_argument`。ID の重複は検査しない。
- `ordered_ids()`: 抽選順の ID 列を返す。同じ優先度の比較は ID の昇順。
  全体の正重み要素数が容量未満なら、それらすべてを返す。

重みは有限の非負 long double とする。各要素の乱数は異なるグループ間も含めて独立であること。
sample は 52 ビットの整数一様乱数を使い、実装は浮動小数点なので連続分布の近似。
復元抽選を何度も行う場合や 64 ビット整数比率が厳密に必要な場合は IntegerAliasSampler と用途が異なる。

## 計算量

容量 $K\ge2$ で、追加は償却 $O(\log K)$、結合と順序付き取得は $O(K\log K)$、保存領域は $O(K)$。$K\le1$ ではいずれも定数。

重み \\(w_i>0\\) の要素に \\(-\log(u_i)/w_i\\) を割り当て、最小の \\(K\\) 個を残す。
独立な指数分布の競争により、次の要素は残りの重みに比例して選ばれる。
比較は \\(\log(-\log(u_i))-\log(w_i)\\) で行い、極端な重みでの商の桁あふれを防ぐ。
各群で落ちた候補の前にはすでに同じ群の \\(K\\) 個があるため、結合時に再考する必要はない。

## 使用例

~~~cpp
#include "daily/math/WeightedReservoir.hpp"
#include <cassert>
int main() {
    eez::daily::WeightedReservoir a(1),b(1);
    a.consider(10,1,0.5L);
    b.consider(20,2,0.5L);
    a.merge(b);
    assert((a.ordered_ids()==std::vector<std::uint64_t>{20}));
}
~~~
