---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_subarray_budget.cpp
    title: tests/daily_dynamic_subarray_budget.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubarrayBudget.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicSubarrayBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicSubarrayBudget {\n    using U = std::uint64_t;\n\
    \    using Len = std::uint32_t;\n    struct Entry {\n        U count = 0;\n  \
    \      Len prefix = 0, suffix = 0, best = 0, begin = 0;\n        void offer(Len\
    \ length, Len start) {\n            if (length > best || (length == best && start\
    \ < begin)) {\n                best = length;\n                begin = start;\n\
    \            }\n        }\n    };\n    struct Summary {\n        Len length =\
    \ 0;\n        unsigned total = 0;\n        std::vector<Entry> budget;\n      \
    \  explicit Summary(unsigned cap) : budget(cap+1) {}\n    };\n\npublic:\n    struct\
    \ Interval {\n        std::size_t l, r;\n    };\n    struct Result {\n       \
    \ U count;\n        std::optional<Interval> longest;\n    };\n\n    DynamicSubarrayBudget(std::vector<U>\
    \ costs, unsigned cap, std::size_t block_size = 32)\n        : a_(std::move(costs)),\
    \ cap_(cap) {\n        if (cap_ > 64 || !block_size) throw std::invalid_argument(\"\
    DynamicSubarrayBudget settings\");\n        if (size() > std::numeric_limits<Len>::max())\
    \ throw std::length_error(\"DynamicSubarrayBudget size\");\n        width_ = std::min(block_size,std::max<std::size_t>(1,size()));\n\
    \        const auto blocks = size()/width_ + (size()%width_ != 0);\n        while\
    \ (base_ < blocks) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    DynamicSubarrayBudget tree\");\n            base_ *= 2;\n        }\n        tree_.reserve(2*base_);\n\
    \        for (std::size_t i = 0; i < 2*base_; ++i) tree_.emplace_back(cap_);\n\
    \        for (std::size_t b = 0; b < blocks; ++b) tree_[base_+b] = build(edge(b),edge(b+1));\n\
    \        for (auto p = base_-1; p; --p) pull(p);\n    }\n\n    std::size_t size()\
    \ const { return a_.size(); }\n    unsigned budget_cap() const { return cap_;\
    \ }\n    U get(std::size_t i) const { return a_.at(i); }\n\n    void set(std::size_t\
    \ i, U cost) {\n        if (a_.at(i) == cost) return;\n        const auto b =\
    \ i/width_;\n        a_[i] = cost;\n        tree_[base_+b] = build(edge(b),edge(b+1));\n\
    \        for (auto p = (base_+b)/2; p; p /= 2) pull(p);\n    }\n\n    Result query(std::size_t\
    \ l, std::size_t r, unsigned budget) const {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"DynamicSubarrayBudget range\");\n        if (budget\
    \ > cap_) throw std::out_of_range(\"DynamicSubarrayBudget budget\");\n       \
    \ if (l == r) return {0,std::nullopt};\n        const auto first = l/width_ +\
    \ (l%width_ != 0), last = r/width_;\n        Summary summary(cap_);\n        if\
    \ (first >= last) summary = build(l,r);\n        else {\n            auto left\
    \ = build(l,first*width_), right = build(last*width_,r);\n            for (auto\
    \ a = first+base_, b = last+base_; a < b; a /= 2, b /= 2) {\n                if\
    \ (a%2) left = join(left,tree_[a++]);\n                if (b%2) right = join(tree_[--b],right);\n\
    \            }\n            summary = join(left,right);\n        }\n        const\
    \ auto& x = summary.budget[budget];\n        if (!x.best) return {x.count,std::nullopt};\n\
    \        return {x.count,Interval{l+x.begin,l+x.begin+x.best}};\n    }\n\nprivate:\n\
    \    std::vector<U> a_;\n    unsigned cap_;\n    std::size_t width_ = 1, base_\
    \ = 1;\n    std::vector<Summary> tree_;\n\n    std::size_t edge(std::size_t block)\
    \ const {\n        return block > size()/width_ ? size() : block*width_;\n   \
    \ }\n\n    unsigned penalty(std::size_t i) const {\n        return static_cast<unsigned>(std::min(a_[i],U{cap_+1}));\n\
    \    }\n\n    Summary build(std::size_t l,std::size_t r) const {\n        Summary\
    \ out(cap_);\n        out.length = static_cast<Len>(r-l);\n        for (std::size_t\
    \ i = l; i < r && out.total <= cap_; ++i)\n            out.total = std::min(cap_+1,out.total+penalty(i));\n\
    \        for (unsigned k = 0; k <= cap_; ++k) {\n            auto& x = out.budget[k];\n\
    \            unsigned sum = 0;\n            auto left = l;\n            for (auto\
    \ j = l; j < r; ++j) {\n                sum += penalty(j);\n                while\
    \ (sum > k) sum -= penalty(left++);\n                const auto len = static_cast<Len>(j+1-left);\n\
    \                if (left == l) x.prefix = len;\n                if (j+1 == r)\
    \ x.suffix = len;\n                x.count += len;\n                x.offer(len,static_cast<Len>(left-l));\n\
    \            }\n        }\n        return out;\n    }\n\n    Summary join(const\
    \ Summary& a,const Summary& b) const {\n        if (!a.length) return b;\n   \
    \     if (!b.length) return a;\n        Summary out(cap_);\n        out.length\
    \ = a.length+b.length;\n        out.total = std::min(cap_+1,a.total+b.total);\n\
    \        for (unsigned k = 0; k <= cap_; ++k) {\n            const auto& p = a.budget[k];\n\
    \            const auto& q = b.budget[k];\n            auto& x = out.budget[k];\n\
    \            x.prefix = a.total > k ? p.prefix : a.length+b.budget[k-a.total].prefix;\n\
    \            x.suffix = b.total > k ? q.suffix : b.length+a.budget[k-b.total].suffix;\n\
    \            x.count = p.count+q.count;\n            x.offer(p.best,p.begin);\n\
    \            x.offer(q.best,a.length+q.begin);\n            Len previous = 0;\n\
    \            for (unsigned i = 0; i <= k; ++i) {\n                const Len left\
    \ = a.budget[i].suffix;\n                const Len right = b.budget[k-i].prefix;\n\
    \                // Suffix lengths 1..left all fit; their newly admitted count\
    \ is left-previous.\n                x.count += U(left-previous)*right;\n    \
    \            previous = left;\n                if (left && right) x.offer(left+right,a.length-left);\n\
    \            }\n        }\n        return out;\n    }\n\n    void pull(std::size_t\
    \ p) { tree_[p] = join(tree_[2*p],tree_[2*p+1]); }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubarrayBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicSubarrayBudget {\n    using U = std::uint64_t;\n\
    \    using Len = std::uint32_t;\n    struct Entry {\n        U count = 0;\n  \
    \      Len prefix = 0, suffix = 0, best = 0, begin = 0;\n        void offer(Len\
    \ length, Len start) {\n            if (length > best || (length == best && start\
    \ < begin)) {\n                best = length;\n                begin = start;\n\
    \            }\n        }\n    };\n    struct Summary {\n        Len length =\
    \ 0;\n        unsigned total = 0;\n        std::vector<Entry> budget;\n      \
    \  explicit Summary(unsigned cap) : budget(cap+1) {}\n    };\n\npublic:\n    struct\
    \ Interval {\n        std::size_t l, r;\n    };\n    struct Result {\n       \
    \ U count;\n        std::optional<Interval> longest;\n    };\n\n    DynamicSubarrayBudget(std::vector<U>\
    \ costs, unsigned cap, std::size_t block_size = 32)\n        : a_(std::move(costs)),\
    \ cap_(cap) {\n        if (cap_ > 64 || !block_size) throw std::invalid_argument(\"\
    DynamicSubarrayBudget settings\");\n        if (size() > std::numeric_limits<Len>::max())\
    \ throw std::length_error(\"DynamicSubarrayBudget size\");\n        width_ = std::min(block_size,std::max<std::size_t>(1,size()));\n\
    \        const auto blocks = size()/width_ + (size()%width_ != 0);\n        while\
    \ (base_ < blocks) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    DynamicSubarrayBudget tree\");\n            base_ *= 2;\n        }\n        tree_.reserve(2*base_);\n\
    \        for (std::size_t i = 0; i < 2*base_; ++i) tree_.emplace_back(cap_);\n\
    \        for (std::size_t b = 0; b < blocks; ++b) tree_[base_+b] = build(edge(b),edge(b+1));\n\
    \        for (auto p = base_-1; p; --p) pull(p);\n    }\n\n    std::size_t size()\
    \ const { return a_.size(); }\n    unsigned budget_cap() const { return cap_;\
    \ }\n    U get(std::size_t i) const { return a_.at(i); }\n\n    void set(std::size_t\
    \ i, U cost) {\n        if (a_.at(i) == cost) return;\n        const auto b =\
    \ i/width_;\n        a_[i] = cost;\n        tree_[base_+b] = build(edge(b),edge(b+1));\n\
    \        for (auto p = (base_+b)/2; p; p /= 2) pull(p);\n    }\n\n    Result query(std::size_t\
    \ l, std::size_t r, unsigned budget) const {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"DynamicSubarrayBudget range\");\n        if (budget\
    \ > cap_) throw std::out_of_range(\"DynamicSubarrayBudget budget\");\n       \
    \ if (l == r) return {0,std::nullopt};\n        const auto first = l/width_ +\
    \ (l%width_ != 0), last = r/width_;\n        Summary summary(cap_);\n        if\
    \ (first >= last) summary = build(l,r);\n        else {\n            auto left\
    \ = build(l,first*width_), right = build(last*width_,r);\n            for (auto\
    \ a = first+base_, b = last+base_; a < b; a /= 2, b /= 2) {\n                if\
    \ (a%2) left = join(left,tree_[a++]);\n                if (b%2) right = join(tree_[--b],right);\n\
    \            }\n            summary = join(left,right);\n        }\n        const\
    \ auto& x = summary.budget[budget];\n        if (!x.best) return {x.count,std::nullopt};\n\
    \        return {x.count,Interval{l+x.begin,l+x.begin+x.best}};\n    }\n\nprivate:\n\
    \    std::vector<U> a_;\n    unsigned cap_;\n    std::size_t width_ = 1, base_\
    \ = 1;\n    std::vector<Summary> tree_;\n\n    std::size_t edge(std::size_t block)\
    \ const {\n        return block > size()/width_ ? size() : block*width_;\n   \
    \ }\n\n    unsigned penalty(std::size_t i) const {\n        return static_cast<unsigned>(std::min(a_[i],U{cap_+1}));\n\
    \    }\n\n    Summary build(std::size_t l,std::size_t r) const {\n        Summary\
    \ out(cap_);\n        out.length = static_cast<Len>(r-l);\n        for (std::size_t\
    \ i = l; i < r && out.total <= cap_; ++i)\n            out.total = std::min(cap_+1,out.total+penalty(i));\n\
    \        for (unsigned k = 0; k <= cap_; ++k) {\n            auto& x = out.budget[k];\n\
    \            unsigned sum = 0;\n            auto left = l;\n            for (auto\
    \ j = l; j < r; ++j) {\n                sum += penalty(j);\n                while\
    \ (sum > k) sum -= penalty(left++);\n                const auto len = static_cast<Len>(j+1-left);\n\
    \                if (left == l) x.prefix = len;\n                if (j+1 == r)\
    \ x.suffix = len;\n                x.count += len;\n                x.offer(len,static_cast<Len>(left-l));\n\
    \            }\n        }\n        return out;\n    }\n\n    Summary join(const\
    \ Summary& a,const Summary& b) const {\n        if (!a.length) return b;\n   \
    \     if (!b.length) return a;\n        Summary out(cap_);\n        out.length\
    \ = a.length+b.length;\n        out.total = std::min(cap_+1,a.total+b.total);\n\
    \        for (unsigned k = 0; k <= cap_; ++k) {\n            const auto& p = a.budget[k];\n\
    \            const auto& q = b.budget[k];\n            auto& x = out.budget[k];\n\
    \            x.prefix = a.total > k ? p.prefix : a.length+b.budget[k-a.total].prefix;\n\
    \            x.suffix = b.total > k ? q.suffix : b.length+a.budget[k-b.total].suffix;\n\
    \            x.count = p.count+q.count;\n            x.offer(p.best,p.begin);\n\
    \            x.offer(q.best,a.length+q.begin);\n            Len previous = 0;\n\
    \            for (unsigned i = 0; i <= k; ++i) {\n                const Len left\
    \ = a.budget[i].suffix;\n                const Len right = b.budget[k-i].prefix;\n\
    \                // Suffix lengths 1..left all fit; their newly admitted count\
    \ is left-previous.\n                x.count += U(left-previous)*right;\n    \
    \            previous = left;\n                if (left && right) x.offer(left+right,a.length-left);\n\
    \            }\n        }\n        return out;\n    }\n\n    void pull(std::size_t\
    \ p) { tree_[p] = join(tree_[2*p],tree_[2*p+1]); }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicSubarrayBudget.hpp
  requiredBy:
  - tests/daily_dynamic_subarray_budget.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicSubarrayBudget.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u30FB\u533A\u9593\u548C\u304C\u4E0A\u9650\u4EE5\
  \u4E0B\u306E\u9023\u7D9A\u533A\u9593\u306E\u500B\u6570\u3068\u6700\u9577\u9577"
---

各位置の非負コストと、コストの置換・区間照会が与えられる。
照会で指定した範囲の中から、合計コストが予算以下になる空でない部分区間の個数と、
そのうち最長の区間を求める。

例えば、通過に費用がかかるマスを含む列で、費用が途中で変わる場合に使える。
費用を $0$ または $1$ にすれば「例外を最大 $k$ 個まで含んでよい連続範囲」も数えられる。

## API

- `DynamicSubarrayBudget(costs,cap,block_size=32)`： `uint64_t` のコスト列から構築する。
  最大予算 `cap` は $0$ 以上 $64$ 以下、ブロック幅は正、列長は $2^{32}-1$ 以下。
- `size()`、 `budget_cap()`：列長と最大予算。
- `set(i,cost)`、 `get(i)`：一点の置換、参照。
- `query(l,r,budget)`：半開区間 $[l,r)$ に完全に含まれる区間を照会する。予算は構築時の上限以下。
- `Result::count`：空でない予算内部分区間の総数。値列が同じでも添字が違えば別に数える。
- `Result::longest`：最長区間の半開端点 `l,r`。同じ長さなら左端が最小のものを返す。
  予算内の非空区間がないときは `nullopt`。

コスト自体には予算上限を超える値も登録できる。その位置を含む部分区間は条件を満たさない。
非負コストが前提。負値や区間一括更新は扱わない。

## 計算量

最大予算を $K$、 $B=K+1$、ブロック幅を $S$、ブロック数を $M=\lceil N/S\rceil$ とする。

- 構築 $O(NB+(M+1)B^2)$、領域 $O(N+(M+1)B)$。
- 点置換・照会 $O(SB+B^2\log(M+2))$。
- 一点参照 $O(1)$。

各予算で、最長の予算内接頭辞・接尾辞と、内部の個数・最長区間を保持する。
隣接ブロックを結合するとき、左の接尾辞をちょうど予算 $i$ で使う組は、
予算 $i$ と $i-1$ で許される接尾辞の個数の差で得られる。
これに残予算で許される右の接頭辞の個数を掛けると、境界をまたぐ組を重複なく数えられる。
更新なしで全体の最長だけを一度求める場合は、二ポインタの方が軽い。

## Verify

[AtCoder ABC229 D - Longest X](https://atcoder.jp/contests/abc229/tasks/abc229_d)
で、コストが二値、実際に必要な予算が $64$ 以下の場合は、最長区間の機能を適用できる。
元の問題には、より大きい予算制約がある。
