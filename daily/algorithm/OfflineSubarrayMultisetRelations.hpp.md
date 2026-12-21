---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_subarray_multiset_relations.cpp
    title: tests/daily_offline_subarray_multiset_relations.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayMultisetRelations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineSubarrayMultisetRelations.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineSubarrayMultisetRelations.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayMultisetRelations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    struct SubarrayMultisetQuery { std::size_t a_left,a_right,b_left,b_right; };\n\
    struct SubarrayMultisetMismatch {\n    std::int64_t key;\n    std::size_t a_count,b_count;\n\
    \    friend bool operator==(const SubarrayMultisetMismatch&,const SubarrayMultisetMismatch&)\
    \ = default;\n};\nstruct SubarrayMultisetRelation {\n    std::size_t a_size,b_size,a_distinct,b_distinct,multiset_intersection,set_intersection;\n\
    \    std::optional<SubarrayMultisetMismatch> first_multiplicity_difference,first_presence_difference;\n\
    \    std::size_t multiset_union() const { return a_size+b_size-multiset_intersection;\
    \ }\n    std::size_t set_union() const { return a_distinct+b_distinct-set_intersection;\
    \ }\n    bool a_submultiset() const { return a_size == multiset_intersection;\
    \ }\n    bool b_submultiset() const { return b_size == multiset_intersection;\
    \ }\n    bool a_subset() const { return a_distinct == set_intersection; }\n  \
    \  bool b_subset() const { return b_distinct == set_intersection; }\n    bool\
    \ same_multiset() const { return !first_multiplicity_difference; }\n    bool same_set()\
    \ const { return !first_presence_difference; }\n    friend bool operator==(const\
    \ SubarrayMultisetRelation&,const SubarrayMultisetRelation&) = default;\n};\n\n\
    namespace subarray_multiset_detail {\nclass MinBitset {\n    std::vector<std::vector<std::uint64_t>>\
    \ layers_;\npublic:\n    explicit MinBitset(std::size_t n) {\n        if (n ==\
    \ 0) return;\n        do {\n            n = n/64 + (n%64 != 0);\n            layers_.emplace_back(n);\n\
    \        } while (n > 1);\n    }\n    void set(std::size_t i,bool flag) {\n  \
    \      for (auto& a : layers_) {\n            const auto bit = std::uint64_t{1}<<(i%64);\n\
    \            i /= 64;\n            auto& word = a[i];\n            const bool\
    \ old = word != 0;\n            if (flag) word |= bit;\n            else word\
    \ &= ~bit;\n            flag = word != 0;\n            if (flag == old) return;\n\
    \        }\n    }\n    std::optional<std::size_t> first() const {\n        if\
    \ (layers_.empty() || layers_.back()[0] == 0) return std::nullopt;\n        std::size_t\
    \ i = 0;\n        for (auto t = layers_.size(); t--;) i = 64*i+std::countr_zero(layers_[t][i]);\n\
    \        return i;\n    }\n};\n}  // namespace subarray_multiset_detail\n\ninline\
    \ std::vector<SubarrayMultisetRelation> offline_subarray_multiset_relations(\n\
    \    std::span<const std::int64_t> a,std::span<const std::int64_t> b,\n    std::span<const\
    \ SubarrayMultisetQuery> queries,std::size_t block_width = 0) {\n    if (a.size()\
    \ > std::numeric_limits<std::uint32_t>::max() ||\n        b.size() > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n        a.size() > std::numeric_limits<std::size_t>::max()-b.size())\n \
    \       throw std::length_error(\"subarray multiset size\");\n    for (auto [l,r,x,y]\
    \ : queries)\n        if (l > r || r > a.size() || x > y || y > b.size())\n  \
    \          throw std::out_of_range(\"subarray multiset range\");\n    if (queries.empty())\
    \ return {};\n    if (!block_width) {\n        const auto q = std::sqrt(std::sqrt(static_cast<long\
    \ double>(queries.size())));\n        block_width = std::max(std::size_t{1},std::size_t(std::max(a.size(),b.size())/q));\n\
    \    }\n\n    using Key = std::int64_t;\n    std::vector<Key> keys(a.begin(),a.end());\n\
    \    keys.insert(keys.end(),b.begin(),b.end());\n    std::sort(keys.begin(),keys.end());\n\
    \    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n    const auto\
    \ encode = [&](std::span<const Key> v) {\n        std::vector<std::size_t> out;\n\
    \        out.reserve(v.size());\n        for (const auto x : v)\n            out.push_back(std::size_t(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin()));\n\
    \        return out;\n    };\n    const std::array<std::vector<std::size_t>,2>\
    \ codes{encode(a),encode(b)};\n    struct Event { std::array<std::size_t,4> order;\
    \ std::size_t id; };\n    std::vector<Event> order;\n    order.reserve(queries.size());\n\
    \    for (std::size_t i = 0; i < queries.size(); ++i) {\n        const auto [l,r,x,y]\
    \ = queries[i];\n        order.push_back({{l/block_width,r/block_width,x/block_width,y},i});\n\
    \    }\n    std::sort(order.begin(),order.end(),[](const Event& x,const Event&\
    \ y) {\n        bool reverse = false;\n        for (std::size_t d = 0; d < x.order.size();\
    \ ++d) {\n            if (x.order[d] != y.order[d]) return reverse ? x.order[d]\
    \ > y.order[d] : x.order[d] < y.order[d];\n            reverse ^= (x.order[d]%2\
    \ != 0);\n        }\n        return x.id < y.id;\n    });\n\n    std::vector<std::array<std::size_t,2>>\
    \ count(keys.size());\n    std::array<std::size_t,2> distinct{};\n    std::size_t\
    \ common = 0,shared = 0;\n    subarray_multiset_detail::MinBitset multiplicity(keys.size()),presence(keys.size());\n\
    \    const auto bump = [&](std::size_t side,std::size_t i,bool insert) {\n   \
    \     const auto code = codes[side][i];\n        auto& f = count[code];\n    \
    \    auto& own = f[side];\n        const auto old = own,other = f[1-side];\n \
    \       if (insert) ++own; else --own;\n        common += std::min(own,other)-std::min(old,other);\n\
    \        if (old == 0 || own == 0) {\n            const auto d = std::size_t(own\
    \ != 0)-std::size_t(old != 0);\n            distinct[side] += d;\n           \
    \ if (other) shared += d;\n            presence.set(code,(own != 0) != (other\
    \ != 0));\n        }\n        if ((old == other) != (own == other)) multiplicity.set(code,own\
    \ != other);\n    };\n    std::array<std::size_t,2> l{},r{};\n    const auto move\
    \ = [&](std::size_t side,std::size_t x,std::size_t y) {\n        while (l[side]\
    \ > x) bump(side,--l[side],true);\n        while (r[side] < y) bump(side,r[side]++,true);\n\
    \        while (l[side] < x) bump(side,l[side]++,false);\n        while (r[side]\
    \ > y) bump(side,--r[side],false);\n    };\n    const auto witness = [&](const\
    \ auto& bits) -> std::optional<SubarrayMultisetMismatch> {\n        if (const\
    \ auto i = bits.first()) return SubarrayMultisetMismatch{keys[*i],count[*i][0],count[*i][1]};\n\
    \        return std::nullopt;\n    };\n    std::vector<SubarrayMultisetRelation>\
    \ out(queries.size());\n    for (const auto& e : order) {\n        const auto\
    \ [x,y,z,w] = queries[e.id];\n        move(0,x,y);\n        move(1,z,w);\n   \
    \     out[e.id] = {y-x,w-z,distinct[0],distinct[1],common,shared,witness(multiplicity),witness(presence)};\n\
    \    }\n    return out;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineSubarrayMultisetRelations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayMultisetRelations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    struct SubarrayMultisetQuery { std::size_t a_left,a_right,b_left,b_right; };\n\
    struct SubarrayMultisetMismatch {\n    std::int64_t key;\n    std::size_t a_count,b_count;\n\
    \    friend bool operator==(const SubarrayMultisetMismatch&,const SubarrayMultisetMismatch&)\
    \ = default;\n};\nstruct SubarrayMultisetRelation {\n    std::size_t a_size,b_size,a_distinct,b_distinct,multiset_intersection,set_intersection;\n\
    \    std::optional<SubarrayMultisetMismatch> first_multiplicity_difference,first_presence_difference;\n\
    \    std::size_t multiset_union() const { return a_size+b_size-multiset_intersection;\
    \ }\n    std::size_t set_union() const { return a_distinct+b_distinct-set_intersection;\
    \ }\n    bool a_submultiset() const { return a_size == multiset_intersection;\
    \ }\n    bool b_submultiset() const { return b_size == multiset_intersection;\
    \ }\n    bool a_subset() const { return a_distinct == set_intersection; }\n  \
    \  bool b_subset() const { return b_distinct == set_intersection; }\n    bool\
    \ same_multiset() const { return !first_multiplicity_difference; }\n    bool same_set()\
    \ const { return !first_presence_difference; }\n    friend bool operator==(const\
    \ SubarrayMultisetRelation&,const SubarrayMultisetRelation&) = default;\n};\n\n\
    namespace subarray_multiset_detail {\nclass MinBitset {\n    std::vector<std::vector<std::uint64_t>>\
    \ layers_;\npublic:\n    explicit MinBitset(std::size_t n) {\n        if (n ==\
    \ 0) return;\n        do {\n            n = n/64 + (n%64 != 0);\n            layers_.emplace_back(n);\n\
    \        } while (n > 1);\n    }\n    void set(std::size_t i,bool flag) {\n  \
    \      for (auto& a : layers_) {\n            const auto bit = std::uint64_t{1}<<(i%64);\n\
    \            i /= 64;\n            auto& word = a[i];\n            const bool\
    \ old = word != 0;\n            if (flag) word |= bit;\n            else word\
    \ &= ~bit;\n            flag = word != 0;\n            if (flag == old) return;\n\
    \        }\n    }\n    std::optional<std::size_t> first() const {\n        if\
    \ (layers_.empty() || layers_.back()[0] == 0) return std::nullopt;\n        std::size_t\
    \ i = 0;\n        for (auto t = layers_.size(); t--;) i = 64*i+std::countr_zero(layers_[t][i]);\n\
    \        return i;\n    }\n};\n}  // namespace subarray_multiset_detail\n\ninline\
    \ std::vector<SubarrayMultisetRelation> offline_subarray_multiset_relations(\n\
    \    std::span<const std::int64_t> a,std::span<const std::int64_t> b,\n    std::span<const\
    \ SubarrayMultisetQuery> queries,std::size_t block_width = 0) {\n    if (a.size()\
    \ > std::numeric_limits<std::uint32_t>::max() ||\n        b.size() > std::numeric_limits<std::uint32_t>::max()\
    \ ||\n        a.size() > std::numeric_limits<std::size_t>::max()-b.size())\n \
    \       throw std::length_error(\"subarray multiset size\");\n    for (auto [l,r,x,y]\
    \ : queries)\n        if (l > r || r > a.size() || x > y || y > b.size())\n  \
    \          throw std::out_of_range(\"subarray multiset range\");\n    if (queries.empty())\
    \ return {};\n    if (!block_width) {\n        const auto q = std::sqrt(std::sqrt(static_cast<long\
    \ double>(queries.size())));\n        block_width = std::max(std::size_t{1},std::size_t(std::max(a.size(),b.size())/q));\n\
    \    }\n\n    using Key = std::int64_t;\n    std::vector<Key> keys(a.begin(),a.end());\n\
    \    keys.insert(keys.end(),b.begin(),b.end());\n    std::sort(keys.begin(),keys.end());\n\
    \    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n    const auto\
    \ encode = [&](std::span<const Key> v) {\n        std::vector<std::size_t> out;\n\
    \        out.reserve(v.size());\n        for (const auto x : v)\n            out.push_back(std::size_t(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin()));\n\
    \        return out;\n    };\n    const std::array<std::vector<std::size_t>,2>\
    \ codes{encode(a),encode(b)};\n    struct Event { std::array<std::size_t,4> order;\
    \ std::size_t id; };\n    std::vector<Event> order;\n    order.reserve(queries.size());\n\
    \    for (std::size_t i = 0; i < queries.size(); ++i) {\n        const auto [l,r,x,y]\
    \ = queries[i];\n        order.push_back({{l/block_width,r/block_width,x/block_width,y},i});\n\
    \    }\n    std::sort(order.begin(),order.end(),[](const Event& x,const Event&\
    \ y) {\n        bool reverse = false;\n        for (std::size_t d = 0; d < x.order.size();\
    \ ++d) {\n            if (x.order[d] != y.order[d]) return reverse ? x.order[d]\
    \ > y.order[d] : x.order[d] < y.order[d];\n            reverse ^= (x.order[d]%2\
    \ != 0);\n        }\n        return x.id < y.id;\n    });\n\n    std::vector<std::array<std::size_t,2>>\
    \ count(keys.size());\n    std::array<std::size_t,2> distinct{};\n    std::size_t\
    \ common = 0,shared = 0;\n    subarray_multiset_detail::MinBitset multiplicity(keys.size()),presence(keys.size());\n\
    \    const auto bump = [&](std::size_t side,std::size_t i,bool insert) {\n   \
    \     const auto code = codes[side][i];\n        auto& f = count[code];\n    \
    \    auto& own = f[side];\n        const auto old = own,other = f[1-side];\n \
    \       if (insert) ++own; else --own;\n        common += std::min(own,other)-std::min(old,other);\n\
    \        if (old == 0 || own == 0) {\n            const auto d = std::size_t(own\
    \ != 0)-std::size_t(old != 0);\n            distinct[side] += d;\n           \
    \ if (other) shared += d;\n            presence.set(code,(own != 0) != (other\
    \ != 0));\n        }\n        if ((old == other) != (own == other)) multiplicity.set(code,own\
    \ != other);\n    };\n    std::array<std::size_t,2> l{},r{};\n    const auto move\
    \ = [&](std::size_t side,std::size_t x,std::size_t y) {\n        while (l[side]\
    \ > x) bump(side,--l[side],true);\n        while (r[side] < y) bump(side,r[side]++,true);\n\
    \        while (l[side] < x) bump(side,l[side]++,false);\n        while (r[side]\
    \ > y) bump(side,--r[side],false);\n    };\n    const auto witness = [&](const\
    \ auto& bits) -> std::optional<SubarrayMultisetMismatch> {\n        if (const\
    \ auto i = bits.first()) return SubarrayMultisetMismatch{keys[*i],count[*i][0],count[*i][1]};\n\
    \        return std::nullopt;\n    };\n    std::vector<SubarrayMultisetRelation>\
    \ out(queries.size());\n    for (const auto& e : order) {\n        const auto\
    \ [x,y,z,w] = queries[e.id];\n        move(0,x,y);\n        move(1,z,w);\n   \
    \     out[e.id] = {y-x,w-z,distinct[0],distinct[1],common,shared,witness(multiplicity),witness(presence)};\n\
    \    }\n    return out;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OfflineSubarrayMultisetRelations.hpp
  requiredBy:
  - tests/daily_offline_subarray_multiset_relations.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OfflineSubarrayMultisetRelations.hpp
layout: document
title: "\u4E8C\u3064\u306E\u533A\u9593\u306E\u96C6\u5408\u30FB\u591A\u91CD\u96C6\u5408\
  \u3092\u53B3\u5BC6\u306B\u6BD4\u8F03\u3059\u308B"
---

二つの静的な整数列 $A,B$ が与えられる。
各照会で $A$ と $B$ から一つずつ区間を指定し、それぞれに含まれる値の集合または多重集合を比較する。

共通部分・和集合の大きさ、等価判定、包含関係、最初に異なる値を求められる。
値の並び順は比較しない。ハッシュ衝突による誤判定はない。

## API

- `offline_subarray_multiset_relations(a,b,queries,block_width)`：照会の結果を元の順で返す。ブロック幅 $0$ は自動設定。
- `SubarrayMultisetQuery{a_left,a_right,b_left,b_right}`：両列の半開区間を指定する。
- `a_size,b_size`：各区間の長さ。 `a_distinct,b_distinct`：各区間の異なる値の種類数。
- `multiset_intersection`、`multiset_union()`：値ごとの個数の小さい方・大きい方をそれぞれ合計する。
- `set_intersection`、`set_union()`：両方または少なくとも一方に現れる値の種類数。
- `a_submultiset()`、`b_submultiset()`、`same_multiset()`：各方向の多重集合包含と等価判定。
- `a_subset()`、`b_subset()`、`same_set()`：重複を除いた集合について同様に判定。
- `first_multiplicity_difference`、`first_presence_difference`：個数・存在の有無が最初に異なる最小のキーと、両側の実際の出現回数。差がなければ `nullopt`。

二列の長さは同じでなくてもよい。同じ列を両引数に渡すこともできる。
値は符号付き64ビット全域。区間外の添字は例外。
すべての照会を最初に渡す必要があり、列の更新は行わない。

## 計算量

長い方の列長を $N$、照会数を $Q$、値の種類数を $K$、ブロック幅を $B$ とする。
値の圧縮と照会の整列は $O(N\log N+Q\log Q)$。 圧縮・整列の対象が $1$ 件以下なら、その作業は定数時間。
四次元 Mo の端点移動回数は
$O(QB+N(1+\lceil N/B\rceil)^3)$。既定のブロック幅は $N/Q^{1/4}$ 程度（最低 $1$）。
端点移動と最初の差の取得は、階層ビット集合で $O(\log_{64}(K+2))$。
領域は $O(N+Q)$。

最大規模で等価判定だけが必要な場合に常に高速とは限らない。
正確な比較に加えて、複数の集合統計や差の証拠をまとめて必要とする場合に向く。

[ABC367 F](https://atcoder.jp/contests/abc367/tasks/abc367_f) は、各照会で `same_multiset()` だけを使う場合に対応する。
