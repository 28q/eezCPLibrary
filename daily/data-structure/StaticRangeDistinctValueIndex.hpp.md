---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_static_range_distinct_value_index.cpp
    title: tests/daily_static_range_distinct_value_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeDistinctValueIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticRangeDistinctValueIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/StaticRangeDistinctValueIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeDistinctValueIndex.hpp.html\n\
    #line 2 \"daily/data-structure/StaticBitVector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\nclass StaticBitVector\
    \ {\n    std::size_t n_;\n    std::vector<std::uint64_t> words_;\n    std::vector<std::size_t>\
    \ prefix_;\n\n    static std::uint64_t mask(std::size_t n) {\n        return n\
    \ == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) - 1;\n    }\n\npublic:\n\
    \    explicit StaticBitVector(const std::vector<bool>& bits)\n        : n_(bits.size()),\
    \ words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size() + 1) {\n        for\
    \ (std::size_t i = 0; i < n_; ++i)\n            if (bits[i]) words_[i / 64] |=\
    \ std::uint64_t(1) << (i % 64);\n        for (std::size_t i = 0; i < words_.size();\
    \ ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n#line 8 \"daily/data-structure/StaticRangeDistinctValueIndex.hpp\"\
    \n#include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#line 14 \"daily/data-structure/StaticRangeDistinctValueIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass StaticRangeDistinctValueIndex {\npublic:\n\
    \    using Key = std::int64_t;\n    struct Hit {\n        Key value;\n       \
    \ std::size_t first;\n        friend bool operator==(const Hit&,const Hit&) =\
    \ default;\n    };\n\nprivate:\n    using I = std::uint32_t;\n    using Range\
    \ = std::pair<std::size_t,std::size_t>;\n    struct Record { I code,previous,original;\
    \ };\n    struct Level { StaticBitVector bits; std::size_t zeros; };\n    struct\
    \ Predecessors {\n        std::vector<I> values;\n        std::vector<Level> levels;\n\
    \        bool direct;\n\n        explicit Predecessors(std::span<const Record>\
    \ items) : direct(items.size() <= 64) {\n            values.reserve(items.size());\n\
    \            for (const auto& p : items) values.push_back(p.previous);\n     \
    \       if (direct) return;\n            std::sort(values.begin(),values.end());\n\
    \            values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \            auto width = std::bit_width(values.size()-1);\n            if (width\
    \ == 0) return;\n            std::vector<I> code,next(items.size());\n       \
    \     code.reserve(items.size());\n            for (const auto& p : items)\n \
    \               code.push_back(I(std::lower_bound(values.begin(),values.end(),p.previous)-values.begin()));\n\
    \            std::vector<bool> bits(items.size());\n            levels.reserve(width);\n\
    \            while (width) {\n                --width;\n                std::size_t\
    \ zeros = 0;\n                for (std::size_t i = 0; i < code.size(); ++i) {\n\
    \                    bits[i] = ((code[i]>>width)&1) != 0;\n                  \
    \  zeros += !bits[i];\n                }\n                levels.push_back({StaticBitVector(bits),zeros});\n\
    \                std::size_t a = 0,b = zeros;\n                for (std::size_t\
    \ i = 0; i < code.size(); ++i) next[bits[i] ? b++ : a++] = code[i];\n        \
    \        code.swap(next);\n            }\n        }\n\n        std::size_t count(Range\
    \ range,std::size_t original_left) const {\n            auto [l,r] = range;\n\
    \            if (direct) {\n                std::size_t n = 0;\n             \
    \   for (; l < r; ++l) n += values[l] <= original_left;\n                return\
    \ n;\n            }\n            const auto cut = std::size_t(std::upper_bound(values.begin(),values.end(),original_left)-values.begin());\n\
    \            if (cut == 0) return 0;\n            if (cut == values.size()) return\
    \ r-l;\n            std::size_t total = 0,bit = levels.size();\n            for\
    \ (const auto& level : levels) {\n                const auto a = level.bits.rank(l),b\
    \ = level.bits.rank(r);\n                if ((cut >> --bit)&1) {\n           \
    \         total += (r-b)-(l-a);\n                    l = level.zeros+a;\n    \
    \                r = level.zeros+b;\n                } else { l -= a; r -= b;\
    \ }\n            }\n            return total;\n        }\n    };\n    struct Node\
    \ {\n        std::size_t left,right;\n        Level split;\n        Predecessors\
    \ prev;\n    };\n    static constexpr auto leaf = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<Key> keys_;\n    std::vector<I> order_;\n    std::vector<Node>\
    \ nodes_;\n    std::size_t root_ = leaf;\n\n    std::size_t build(std::span<Record>\
    \ a,std::span<Record> scratch,std::size_t lo,std::size_t hi) {\n        if (hi-lo\
    \ <= 1) return leaf;\n        const auto m = lo+(hi-lo)/2;\n        std::vector<bool>\
    \ bits(a.size());\n        std::size_t zeros = 0;\n        for (std::size_t i\
    \ = 0; i < a.size(); ++i) {\n            bits[i] = a[i].code >= m;\n         \
    \   zeros += !bits[i];\n        }\n        const auto id = nodes_.size();\n  \
    \      nodes_.push_back({leaf,leaf,{StaticBitVector(bits),zeros},Predecessors(a)});\n\
    \        std::size_t l = 0,r = zeros;\n        for (std::size_t i = 0; i < a.size();\
    \ ++i) scratch[bits[i] ? r++ : l++] = a[i];\n        std::copy(scratch.begin(),scratch.end(),a.begin());\n\
    \        const auto x = build(a.first(zeros),scratch.first(zeros),lo,m);\n   \
    \     const auto y = build(a.subspan(zeros),scratch.subspan(zeros),m,hi);\n  \
    \      nodes_[id].left = x;\n        nodes_[id].right = y;\n        return id;\n\
    \    }\n    static std::pair<Range,Range> split(const Level& z,Range q) {\n  \
    \      const auto [l,r] = q;\n        const auto a = z.bits.rank(l),b = z.bits.rank(r);\n\
    \        return {{l-a,r-b},{a,b}};\n    }\n    std::size_t mass(std::size_t node,Range\
    \ range,std::size_t l) const {\n        if (range.first == range.second) return\
    \ 0;\n        return node == leaf ? 1 : nodes_[node].prev.count(range,l);\n  \
    \  }\n    void check(std::size_t l,std::size_t r) const {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"distinct value range\");\n    }\n    std::size_t\
    \ below(std::size_t l,std::size_t r,std::size_t bound) const {\n        if (!bound\
    \ || l == r) return 0;\n        if (bound >= keys_.size()) return mass(root_,{l,r},l);\n\
    \        auto node = root_;\n        Range q{l,r};\n        std::size_t lo = 0,hi\
    \ = keys_.size(),ans = 0;\n        while (node != leaf) {\n            const auto\
    \ m = lo+(hi-lo)/2;\n            const auto& p = nodes_[node];\n            const\
    \ auto [a,b] = split(p.split,q);\n            if (bound <= m) { node = p.left;\
    \ q = a; hi = m; }\n            else { ans += mass(p.left,a,l); node = p.right;\
    \ q = b; lo = m; }\n        }\n        return ans+(lo < bound && q.first != q.second);\n\
    \    }\n\npublic:\n    explicit StaticRangeDistinctValueIndex(std::span<const\
    \ Key> a) {\n        if (a.size() > std::numeric_limits<I>::max()) throw std::length_error(\"\
    distinct value array\");\n        keys_.assign(a.begin(),a.end());\n        std::sort(keys_.begin(),keys_.end());\n\
    \        keys_.erase(std::unique(keys_.begin(),keys_.end()),keys_.end());\n  \
    \      std::vector<Record> items;\n        std::vector<I> prev(keys_.size());\n\
    \        items.reserve(a.size());\n        for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n            const auto code = I(std::lower_bound(keys_.begin(),keys_.end(),a[i])-keys_.begin());\n\
    \            items.push_back({code,prev[code],I(i)});\n            prev[code]\
    \ = I(i+1);\n        }\n        std::vector<Record> scratch(items.size());\n \
    \       if (!keys_.empty()) nodes_.reserve(keys_.size()-1);\n        root_ = build(items,scratch,0,keys_.size());\n\
    \        order_.reserve(a.size());\n        for (const auto x : items) order_.push_back(x.original);\n\
    \    }\n    std::size_t size() const { return order_.size(); }\n    std::size_t\
    \ count(std::size_t l,std::size_t r) const {\n        check(l,r);\n        return\
    \ mass(root_,{l,r},l);\n    }\n    std::size_t count_less(std::size_t l,std::size_t\
    \ r,Key key) const {\n        check(l,r);\n        return below(l,r,std::size_t(std::lower_bound(keys_.begin(),keys_.end(),key)-keys_.begin()));\n\
    \    }\n    std::size_t count_band(std::size_t l,std::size_t r,Key low,Key high)\
    \ const {\n        check(l,r);\n        if (low > high) return 0;\n        return\
    \ below(l,r,std::size_t(std::upper_bound(keys_.begin(),keys_.end(),high)-keys_.begin()))\n\
    \            -below(l,r,std::size_t(std::lower_bound(keys_.begin(),keys_.end(),low)-keys_.begin()));\n\
    \    }\n    std::optional<Hit> kth(std::size_t l,std::size_t r,std::size_t k)\
    \ const {\n        check(l,r);\n        if (k >= mass(root_,{l,r},l)) return std::nullopt;\n\
    \        auto node = root_;\n        Range q{l,r};\n        std::size_t lo = 0,hi\
    \ = keys_.size(),offset = 0;\n        while (node != leaf) {\n            const\
    \ auto m = lo+(hi-lo)/2;\n            const auto& p = nodes_[node];\n        \
    \    const auto [a,b] = split(p.split,q);\n            const auto left = mass(p.left,a,l);\n\
    \            if (k < left) { node = p.left; q = a; hi = m; }\n            else\
    \ { k -= left; node = p.right; q = b; lo = m; offset += p.split.zeros; }\n   \
    \     }\n        return Hit{keys_[lo],order_[offset+q.first]};\n    }\n};\n\n\
    }  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticRangeDistinctValueIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeDistinctValueIndex.hpp.html\n\
    #include \"StaticBitVector.hpp\"\n#include <algorithm>\n#include <bit>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass StaticRangeDistinctValueIndex {\npublic:\n    using Key\
    \ = std::int64_t;\n    struct Hit {\n        Key value;\n        std::size_t first;\n\
    \        friend bool operator==(const Hit&,const Hit&) = default;\n    };\n\n\
    private:\n    using I = std::uint32_t;\n    using Range = std::pair<std::size_t,std::size_t>;\n\
    \    struct Record { I code,previous,original; };\n    struct Level { StaticBitVector\
    \ bits; std::size_t zeros; };\n    struct Predecessors {\n        std::vector<I>\
    \ values;\n        std::vector<Level> levels;\n        bool direct;\n\n      \
    \  explicit Predecessors(std::span<const Record> items) : direct(items.size()\
    \ <= 64) {\n            values.reserve(items.size());\n            for (const\
    \ auto& p : items) values.push_back(p.previous);\n            if (direct) return;\n\
    \            std::sort(values.begin(),values.end());\n            values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \            auto width = std::bit_width(values.size()-1);\n            if (width\
    \ == 0) return;\n            std::vector<I> code,next(items.size());\n       \
    \     code.reserve(items.size());\n            for (const auto& p : items)\n \
    \               code.push_back(I(std::lower_bound(values.begin(),values.end(),p.previous)-values.begin()));\n\
    \            std::vector<bool> bits(items.size());\n            levels.reserve(width);\n\
    \            while (width) {\n                --width;\n                std::size_t\
    \ zeros = 0;\n                for (std::size_t i = 0; i < code.size(); ++i) {\n\
    \                    bits[i] = ((code[i]>>width)&1) != 0;\n                  \
    \  zeros += !bits[i];\n                }\n                levels.push_back({StaticBitVector(bits),zeros});\n\
    \                std::size_t a = 0,b = zeros;\n                for (std::size_t\
    \ i = 0; i < code.size(); ++i) next[bits[i] ? b++ : a++] = code[i];\n        \
    \        code.swap(next);\n            }\n        }\n\n        std::size_t count(Range\
    \ range,std::size_t original_left) const {\n            auto [l,r] = range;\n\
    \            if (direct) {\n                std::size_t n = 0;\n             \
    \   for (; l < r; ++l) n += values[l] <= original_left;\n                return\
    \ n;\n            }\n            const auto cut = std::size_t(std::upper_bound(values.begin(),values.end(),original_left)-values.begin());\n\
    \            if (cut == 0) return 0;\n            if (cut == values.size()) return\
    \ r-l;\n            std::size_t total = 0,bit = levels.size();\n            for\
    \ (const auto& level : levels) {\n                const auto a = level.bits.rank(l),b\
    \ = level.bits.rank(r);\n                if ((cut >> --bit)&1) {\n           \
    \         total += (r-b)-(l-a);\n                    l = level.zeros+a;\n    \
    \                r = level.zeros+b;\n                } else { l -= a; r -= b;\
    \ }\n            }\n            return total;\n        }\n    };\n    struct Node\
    \ {\n        std::size_t left,right;\n        Level split;\n        Predecessors\
    \ prev;\n    };\n    static constexpr auto leaf = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<Key> keys_;\n    std::vector<I> order_;\n    std::vector<Node>\
    \ nodes_;\n    std::size_t root_ = leaf;\n\n    std::size_t build(std::span<Record>\
    \ a,std::span<Record> scratch,std::size_t lo,std::size_t hi) {\n        if (hi-lo\
    \ <= 1) return leaf;\n        const auto m = lo+(hi-lo)/2;\n        std::vector<bool>\
    \ bits(a.size());\n        std::size_t zeros = 0;\n        for (std::size_t i\
    \ = 0; i < a.size(); ++i) {\n            bits[i] = a[i].code >= m;\n         \
    \   zeros += !bits[i];\n        }\n        const auto id = nodes_.size();\n  \
    \      nodes_.push_back({leaf,leaf,{StaticBitVector(bits),zeros},Predecessors(a)});\n\
    \        std::size_t l = 0,r = zeros;\n        for (std::size_t i = 0; i < a.size();\
    \ ++i) scratch[bits[i] ? r++ : l++] = a[i];\n        std::copy(scratch.begin(),scratch.end(),a.begin());\n\
    \        const auto x = build(a.first(zeros),scratch.first(zeros),lo,m);\n   \
    \     const auto y = build(a.subspan(zeros),scratch.subspan(zeros),m,hi);\n  \
    \      nodes_[id].left = x;\n        nodes_[id].right = y;\n        return id;\n\
    \    }\n    static std::pair<Range,Range> split(const Level& z,Range q) {\n  \
    \      const auto [l,r] = q;\n        const auto a = z.bits.rank(l),b = z.bits.rank(r);\n\
    \        return {{l-a,r-b},{a,b}};\n    }\n    std::size_t mass(std::size_t node,Range\
    \ range,std::size_t l) const {\n        if (range.first == range.second) return\
    \ 0;\n        return node == leaf ? 1 : nodes_[node].prev.count(range,l);\n  \
    \  }\n    void check(std::size_t l,std::size_t r) const {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"distinct value range\");\n    }\n    std::size_t\
    \ below(std::size_t l,std::size_t r,std::size_t bound) const {\n        if (!bound\
    \ || l == r) return 0;\n        if (bound >= keys_.size()) return mass(root_,{l,r},l);\n\
    \        auto node = root_;\n        Range q{l,r};\n        std::size_t lo = 0,hi\
    \ = keys_.size(),ans = 0;\n        while (node != leaf) {\n            const auto\
    \ m = lo+(hi-lo)/2;\n            const auto& p = nodes_[node];\n            const\
    \ auto [a,b] = split(p.split,q);\n            if (bound <= m) { node = p.left;\
    \ q = a; hi = m; }\n            else { ans += mass(p.left,a,l); node = p.right;\
    \ q = b; lo = m; }\n        }\n        return ans+(lo < bound && q.first != q.second);\n\
    \    }\n\npublic:\n    explicit StaticRangeDistinctValueIndex(std::span<const\
    \ Key> a) {\n        if (a.size() > std::numeric_limits<I>::max()) throw std::length_error(\"\
    distinct value array\");\n        keys_.assign(a.begin(),a.end());\n        std::sort(keys_.begin(),keys_.end());\n\
    \        keys_.erase(std::unique(keys_.begin(),keys_.end()),keys_.end());\n  \
    \      std::vector<Record> items;\n        std::vector<I> prev(keys_.size());\n\
    \        items.reserve(a.size());\n        for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n            const auto code = I(std::lower_bound(keys_.begin(),keys_.end(),a[i])-keys_.begin());\n\
    \            items.push_back({code,prev[code],I(i)});\n            prev[code]\
    \ = I(i+1);\n        }\n        std::vector<Record> scratch(items.size());\n \
    \       if (!keys_.empty()) nodes_.reserve(keys_.size()-1);\n        root_ = build(items,scratch,0,keys_.size());\n\
    \        order_.reserve(a.size());\n        for (const auto x : items) order_.push_back(x.original);\n\
    \    }\n    std::size_t size() const { return order_.size(); }\n    std::size_t\
    \ count(std::size_t l,std::size_t r) const {\n        check(l,r);\n        return\
    \ mass(root_,{l,r},l);\n    }\n    std::size_t count_less(std::size_t l,std::size_t\
    \ r,Key key) const {\n        check(l,r);\n        return below(l,r,std::size_t(std::lower_bound(keys_.begin(),keys_.end(),key)-keys_.begin()));\n\
    \    }\n    std::size_t count_band(std::size_t l,std::size_t r,Key low,Key high)\
    \ const {\n        check(l,r);\n        if (low > high) return 0;\n        return\
    \ below(l,r,std::size_t(std::upper_bound(keys_.begin(),keys_.end(),high)-keys_.begin()))\n\
    \            -below(l,r,std::size_t(std::lower_bound(keys_.begin(),keys_.end(),low)-keys_.begin()));\n\
    \    }\n    std::optional<Hit> kth(std::size_t l,std::size_t r,std::size_t k)\
    \ const {\n        check(l,r);\n        if (k >= mass(root_,{l,r},l)) return std::nullopt;\n\
    \        auto node = root_;\n        Range q{l,r};\n        std::size_t lo = 0,hi\
    \ = keys_.size(),offset = 0;\n        while (node != leaf) {\n            const\
    \ auto m = lo+(hi-lo)/2;\n            const auto& p = nodes_[node];\n        \
    \    const auto [a,b] = split(p.split,q);\n            const auto left = mass(p.left,a,l);\n\
    \            if (k < left) { node = p.left; q = a; hi = m; }\n            else\
    \ { k -= left; node = p.right; q = b; lo = m; offset += p.split.zeros; }\n   \
    \     }\n        return Hit{keys_[lo],order_[offset+q.first]};\n    }\n};\n\n\
    }  // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/StaticBitVector.hpp
  isVerificationFile: false
  path: daily/data-structure/StaticRangeDistinctValueIndex.hpp
  requiredBy:
  - tests/daily_static_range_distinct_value_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/StaticRangeDistinctValueIndex.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u7570\u306A\u308B\u5024\u306E\u500B\u6570\u30FB\u9806\
  \u4F4D"
---

静的な整数列に対し、区間 $[l,r)$ に現れる値を重複を除いて昇順に並べる。
その第 $k$ 値と元の列での最初の出現位置、または指定した値域に入る値の種類数を求める。

例えば区間の値が $[5,5,1,7,1]$ なら、順位の対象は $[1,5,7]$ の三種類。

## API

- `StaticRangeDistinctValueIndex(values)`：静的な符号付き64ビット整数列を構築する。 `size()` は列長。
- `count(l,r)`：区間内の種類数。
- `count_less(l,r,x)`：区間内で $x$ 未満の値の種類数。
- `count_band(l,r,lo,hi)`：区間内で閉値域 $[lo,hi]$ に入る値の種類数。
- `kth(l,r,k)`：昇順の $0$ 始まり第 $k$ 値と、区間内でその値が初めて現れる元の添字 `{value,first}`。存在しなければ `nullopt`。

位置の範囲は半開区間。値域が逆なら種類数は $0$。
$N\le 2^{32}-1$。長さの超過は `std::length_error`、不正な位置区間は `std::out_of_range`。値域が逆でも位置区間は先に検査する。空の位置区間では個数は $0$、順位照会は `nullopt`。点更新はできない。

## 計算量

列長を $N$、異なる値の数を $\sigma$ とし、$L_N=\log(N+1)$、$L_\sigma=\log(\sigma+1)$ とする。

- 構築：$O(NL_NL_\sigma)$、全種類数の照会：$O(L_N)$。
- 値域別の種類数と順位照会：$O(L_NL_\sigma)$。
- 領域：$O(NL_\sigma+NL_NL_\sigma/64)$ ワード。大きな節点の順位表は64ビット単位に詰め、小さな節点の照会は高々64要素の直接走査。空列の構築・照会は定数時間。列全体の値が1種類なら各照会は定数時間。

区間内で各値を一度だけ数えるには、その値の区間内最初の出現だけを採用する。
ある位置 $i\in[l,r)$ が採用されるのは、その値の直前出現位置が $l$ 未満のときである。
値を分割する木の各節点で、この条件を満たす位置を数え、順位に応じて左右の子を選ぶ。同じ値の位置は元の添字順で保持するため、選んだ葉で区間内の最初の添字も得られる。

[Library Checker: Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) は全種類数だけを照会する場合。
値の順位や値域別の種類数が不要なら、`PersistentDistinctRange` やオフライン専用実装も使える。
