---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_range_presence_bitmap.cpp
    title: tests/daily_dynamic_range_presence_bitmap.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangePresenceBitmap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangePresenceBitmap.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicRangePresenceBitmap.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangePresenceBitmap.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass DynamicRangePresenceBitmap {\npublic:\n    using Value = std::int64_t;\n\
    \nprivate:\n    using Word = std::uint64_t;\n    static Word mask(std::size_t\
    \ k) { return k == 64 ? ~Word{0} : (Word{1}<<k)-1; }\n    static Word bit(std::size_t\
    \ i) { return Word{1}<<(i%64); }\n\npublic:\n    class Snapshot {\n        friend\
    \ DynamicRangePresenceBitmap;\n        std::size_t universe_;\n        std::vector<Word>\
    \ words_;\n        std::vector<std::size_t> before_;\n        Snapshot(std::size_t\
    \ u,std::vector<Word> words)\n            : universe_(u),words_(std::move(words)),before_(words_.size()+1)\
    \ {\n            for (std::size_t i = 0; i < words_.size(); ++i)\n           \
    \     before_[i+1] = before_[i]+std::popcount(words_[i]);\n        }\n       \
    \ std::size_t edge(std::size_t w) const { return w >= words_.size() ? universe_\
    \ : 64*w; }\n        std::optional<std::size_t> select(std::size_t k,bool present)\
    \ const {\n            const auto prefix = [&](std::size_t w) {\n            \
    \    return present ? before_[w] : edge(w)-before_[w];\n            };\n     \
    \       if (k >= prefix(words_.size())) return std::nullopt;\n            std::size_t\
    \ l = 0,r = words_.size();\n            while (r-l > 1) {\n                const\
    \ auto m = l+(r-l)/2;\n                if (prefix(m) <= k) l = m;\n          \
    \      else r = m;\n            }\n            auto w = present ? words_[l] :\
    \ (~words_[l] & mask(edge(l+1)-edge(l)));\n            for (k -= prefix(l); k;\
    \ --k) w &= w-1;\n            return 64*l+std::countr_zero(w);\n        }\n\n\
    \    public:\n        std::size_t universe() const { return universe_; }\n   \
    \     bool contains(std::size_t x) const { return x < universe_ && (words_[x/64]&bit(x));\
    \ }\n        std::size_t rank_present(std::size_t r) const {\n            if (r\
    \ > universe_) throw std::out_of_range(\"presence value range\");\n          \
    \  const auto i = r/64;\n            return before_[i] + (r%64 ? std::popcount(words_[i]&mask(r%64))\
    \ : 0);\n        }\n        std::size_t count_present(std::size_t l,std::size_t\
    \ r) const {\n            if (l > r) throw std::out_of_range(\"presence value\
    \ range\");\n            return rank_present(r)-rank_present(l);\n        }\n\
    \        std::size_t count_missing(std::size_t l,std::size_t r) const {\n    \
    \        return (r-l)-count_present(l,r);\n        }\n        std::optional<std::size_t>\
    \ kth_present(std::size_t k) const { return select(k,true); }\n        std::optional<std::size_t>\
    \ kth_missing(std::size_t k) const { return select(k,false); }\n        std::size_t\
    \ mex() const { return kth_missing(0).value_or(universe_); }\n    };\n\nprivate:\n\
    \    std::vector<Value> a_;\n    std::size_t universe_,width_,blocks_,words_,base_\
    \ = 1;\n    std::vector<std::map<std::size_t,std::size_t>> counts_;\n    std::vector<Word>\
    \ tree_;\n\n    bool tracked(Value x) const { return x >= 0 && std::uint64_t(x)\
    \ < universe_; }\n    std::size_t end(std::size_t b) const {\n        const auto\
    \ l = b*width_;\n        return l+std::min(width_,size()-l);\n    }\n    void\
    \ write_word(std::size_t block,std::size_t x,bool on) {\n        auto p = base_+block;\n\
    \        const auto w = x/64;\n        if (on) tree_[p*words_+w] |= bit(x);\n\
    \        else tree_[p*words_+w] &= ~bit(x);\n        while ((p /= 2) != 0) {\n\
    \            const auto updated = tree_[(2*p)*words_+w] | tree_[(2*p+1)*words_+w];\n\
    \            if (updated == tree_[p*words_+w]) break;\n            tree_[p*words_+w]\
    \ = updated;\n        }\n    }\n    struct Pieces { std::vector<std::size_t> tree_nodes,fringe;\
    \ };\n    Pieces partition(std::size_t l,std::size_t r) const {\n        if (l\
    \ > r || r > size()) throw std::out_of_range(\"presence position range\");\n \
    \       Pieces p;\n        const auto scan = [&](std::size_t x,std::size_t y)\
    \ {\n            for (; x < y; ++x) if (tracked(a_[x])) p.fringe.push_back(std::size_t(a_[x]));\n\
    \        };\n        const auto a = l/width_+(l%width_ != 0), b = r == size()\
    \ ? blocks_ : r/width_;\n        if (a >= b) scan(l,r);\n        else {\n    \
    \        scan(l,a*width_);\n            scan(end(b-1),r);\n            for (auto\
    \ x = base_+a,y = base_+b; x < y; x /= 2,y /= 2) {\n                if (x%2) p.tree_nodes.push_back(x++);\n\
    \                if (y%2) p.tree_nodes.push_back(--y);\n            }\n      \
    \  }\n        return p;\n    }\n\npublic:\n    explicit DynamicRangePresenceBitmap(std::vector<Value>\
    \ values,std::size_t universe,\n                                        std::size_t\
    \ block_width = 256)\n        : a_(std::move(values)),universe_(universe),width_(block_width)\
    \ {\n        if (!width_) throw std::invalid_argument(\"presence block width\"\
    );\n        if (size() > std::numeric_limits<std::uint32_t>::max() ||\n      \
    \      universe_ > std::numeric_limits<std::uint32_t>::max())\n            throw\
    \ std::length_error(\"presence bitmap size\");\n        blocks_ = size()/width_\
    \ + (size()%width_ != 0);\n        words_ = universe_/64 + (universe_%64 != 0);\n\
    \        while (base_ < blocks_) {\n            if (base_ > std::numeric_limits<std::size_t>::max()/4)\n\
    \                throw std::length_error(\"presence bitmap tree\");\n        \
    \    base_ *= 2;\n        }\n        if (words_ && 2*base_ > tree_.max_size()/words_)\n\
    \            throw std::length_error(\"presence bitmap tree\");\n        tree_.resize(2*base_*words_);\n\
    \        counts_.resize(blocks_);\n        for (std::size_t i = 0; i < size();\
    \ ++i) if (tracked(a_[i])) {\n            const auto b=i/width_,x=std::size_t(a_[i]);\n\
    \            ++counts_[b][x];\n            tree_[(base_+b)*words_+x/64] |= bit(x);\n\
    \        }\n        for (auto i = base_; i > 1;) {\n            --i;\n       \
    \     for (std::size_t w = 0; w < words_; ++w)\n                tree_[i*words_+w]\
    \ = tree_[2*i*words_+w] | tree_[(2*i+1)*words_+w];\n        }\n    }\n\n    std::size_t\
    \ size() const { return a_.size(); }\n    std::size_t universe() const { return\
    \ universe_; }\n    Value get(std::size_t i) const { return a_.at(i); }\n    void\
    \ set(std::size_t i,Value value) {\n        auto& old = a_.at(i);\n        if\
    \ (old == value) return;\n        const auto b = i/width_;\n        auto& counts\
    \ = counts_[b];\n        if (tracked(value)) {\n            const auto x = std::size_t(value);\n\
    \            if (++counts[x] == 1) write_word(b,x,true);\n        }\n        if\
    \ (tracked(old)) {\n            const auto x = std::size_t(old);\n           \
    \ const auto it = counts.find(x);\n            if (--it->second == 0) { counts.erase(it);\
    \ write_word(b,x,false); }\n        }\n        old = value;\n    }\n\n    bool\
    \ contains(std::size_t l,std::size_t r,std::size_t x) const {\n        const auto\
    \ p = partition(l,r);\n        if (x >= universe_) return false;\n        for\
    \ (auto n : p.tree_nodes) if (tree_[n*words_+x/64]&bit(x)) return true;\n    \
    \    return std::find(p.fringe.begin(),p.fringe.end(),x) != p.fringe.end();\n\
    \    }\n    Snapshot snapshot(std::size_t l,std::size_t r) const {\n        const\
    \ auto p = partition(l,r);\n        std::vector<Word> w(words_);\n        for\
    \ (auto n : p.tree_nodes)\n            for (std::size_t j = 0; j < words_; ++j)\
    \ w[j] |= tree_[n*words_+j];\n        for (auto x : p.fringe) w[x/64] |= bit(x);\n\
    \        return Snapshot(universe_,std::move(w));\n    }\n    std::size_t mex(std::size_t\
    \ l,std::size_t r) const {\n        auto p = partition(l,r);\n        std::sort(p.fringe.begin(),p.fringe.end());\n\
    \        auto i = p.fringe.begin();\n        for (std::size_t w = 0; w < words_;\
    \ ++w) {\n            Word present = 0;\n            for (auto n : p.tree_nodes)\
    \ present |= tree_[n*words_+w];\n            while (i != p.fringe.end() && *i/64\
    \ == w) present |= bit(*i++);\n            const auto absent = ~present & mask(std::min(std::size_t{64},universe_-64*w));\n\
    \            if (absent) return 64*w+std::countr_zero(absent);\n        }\n  \
    \      return universe_;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangePresenceBitmap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangePresenceBitmap.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass DynamicRangePresenceBitmap {\npublic:\n    using Value = std::int64_t;\n\
    \nprivate:\n    using Word = std::uint64_t;\n    static Word mask(std::size_t\
    \ k) { return k == 64 ? ~Word{0} : (Word{1}<<k)-1; }\n    static Word bit(std::size_t\
    \ i) { return Word{1}<<(i%64); }\n\npublic:\n    class Snapshot {\n        friend\
    \ DynamicRangePresenceBitmap;\n        std::size_t universe_;\n        std::vector<Word>\
    \ words_;\n        std::vector<std::size_t> before_;\n        Snapshot(std::size_t\
    \ u,std::vector<Word> words)\n            : universe_(u),words_(std::move(words)),before_(words_.size()+1)\
    \ {\n            for (std::size_t i = 0; i < words_.size(); ++i)\n           \
    \     before_[i+1] = before_[i]+std::popcount(words_[i]);\n        }\n       \
    \ std::size_t edge(std::size_t w) const { return w >= words_.size() ? universe_\
    \ : 64*w; }\n        std::optional<std::size_t> select(std::size_t k,bool present)\
    \ const {\n            const auto prefix = [&](std::size_t w) {\n            \
    \    return present ? before_[w] : edge(w)-before_[w];\n            };\n     \
    \       if (k >= prefix(words_.size())) return std::nullopt;\n            std::size_t\
    \ l = 0,r = words_.size();\n            while (r-l > 1) {\n                const\
    \ auto m = l+(r-l)/2;\n                if (prefix(m) <= k) l = m;\n          \
    \      else r = m;\n            }\n            auto w = present ? words_[l] :\
    \ (~words_[l] & mask(edge(l+1)-edge(l)));\n            for (k -= prefix(l); k;\
    \ --k) w &= w-1;\n            return 64*l+std::countr_zero(w);\n        }\n\n\
    \    public:\n        std::size_t universe() const { return universe_; }\n   \
    \     bool contains(std::size_t x) const { return x < universe_ && (words_[x/64]&bit(x));\
    \ }\n        std::size_t rank_present(std::size_t r) const {\n            if (r\
    \ > universe_) throw std::out_of_range(\"presence value range\");\n          \
    \  const auto i = r/64;\n            return before_[i] + (r%64 ? std::popcount(words_[i]&mask(r%64))\
    \ : 0);\n        }\n        std::size_t count_present(std::size_t l,std::size_t\
    \ r) const {\n            if (l > r) throw std::out_of_range(\"presence value\
    \ range\");\n            return rank_present(r)-rank_present(l);\n        }\n\
    \        std::size_t count_missing(std::size_t l,std::size_t r) const {\n    \
    \        return (r-l)-count_present(l,r);\n        }\n        std::optional<std::size_t>\
    \ kth_present(std::size_t k) const { return select(k,true); }\n        std::optional<std::size_t>\
    \ kth_missing(std::size_t k) const { return select(k,false); }\n        std::size_t\
    \ mex() const { return kth_missing(0).value_or(universe_); }\n    };\n\nprivate:\n\
    \    std::vector<Value> a_;\n    std::size_t universe_,width_,blocks_,words_,base_\
    \ = 1;\n    std::vector<std::map<std::size_t,std::size_t>> counts_;\n    std::vector<Word>\
    \ tree_;\n\n    bool tracked(Value x) const { return x >= 0 && std::uint64_t(x)\
    \ < universe_; }\n    std::size_t end(std::size_t b) const {\n        const auto\
    \ l = b*width_;\n        return l+std::min(width_,size()-l);\n    }\n    void\
    \ write_word(std::size_t block,std::size_t x,bool on) {\n        auto p = base_+block;\n\
    \        const auto w = x/64;\n        if (on) tree_[p*words_+w] |= bit(x);\n\
    \        else tree_[p*words_+w] &= ~bit(x);\n        while ((p /= 2) != 0) {\n\
    \            const auto updated = tree_[(2*p)*words_+w] | tree_[(2*p+1)*words_+w];\n\
    \            if (updated == tree_[p*words_+w]) break;\n            tree_[p*words_+w]\
    \ = updated;\n        }\n    }\n    struct Pieces { std::vector<std::size_t> tree_nodes,fringe;\
    \ };\n    Pieces partition(std::size_t l,std::size_t r) const {\n        if (l\
    \ > r || r > size()) throw std::out_of_range(\"presence position range\");\n \
    \       Pieces p;\n        const auto scan = [&](std::size_t x,std::size_t y)\
    \ {\n            for (; x < y; ++x) if (tracked(a_[x])) p.fringe.push_back(std::size_t(a_[x]));\n\
    \        };\n        const auto a = l/width_+(l%width_ != 0), b = r == size()\
    \ ? blocks_ : r/width_;\n        if (a >= b) scan(l,r);\n        else {\n    \
    \        scan(l,a*width_);\n            scan(end(b-1),r);\n            for (auto\
    \ x = base_+a,y = base_+b; x < y; x /= 2,y /= 2) {\n                if (x%2) p.tree_nodes.push_back(x++);\n\
    \                if (y%2) p.tree_nodes.push_back(--y);\n            }\n      \
    \  }\n        return p;\n    }\n\npublic:\n    explicit DynamicRangePresenceBitmap(std::vector<Value>\
    \ values,std::size_t universe,\n                                        std::size_t\
    \ block_width = 256)\n        : a_(std::move(values)),universe_(universe),width_(block_width)\
    \ {\n        if (!width_) throw std::invalid_argument(\"presence block width\"\
    );\n        if (size() > std::numeric_limits<std::uint32_t>::max() ||\n      \
    \      universe_ > std::numeric_limits<std::uint32_t>::max())\n            throw\
    \ std::length_error(\"presence bitmap size\");\n        blocks_ = size()/width_\
    \ + (size()%width_ != 0);\n        words_ = universe_/64 + (universe_%64 != 0);\n\
    \        while (base_ < blocks_) {\n            if (base_ > std::numeric_limits<std::size_t>::max()/4)\n\
    \                throw std::length_error(\"presence bitmap tree\");\n        \
    \    base_ *= 2;\n        }\n        if (words_ && 2*base_ > tree_.max_size()/words_)\n\
    \            throw std::length_error(\"presence bitmap tree\");\n        tree_.resize(2*base_*words_);\n\
    \        counts_.resize(blocks_);\n        for (std::size_t i = 0; i < size();\
    \ ++i) if (tracked(a_[i])) {\n            const auto b=i/width_,x=std::size_t(a_[i]);\n\
    \            ++counts_[b][x];\n            tree_[(base_+b)*words_+x/64] |= bit(x);\n\
    \        }\n        for (auto i = base_; i > 1;) {\n            --i;\n       \
    \     for (std::size_t w = 0; w < words_; ++w)\n                tree_[i*words_+w]\
    \ = tree_[2*i*words_+w] | tree_[(2*i+1)*words_+w];\n        }\n    }\n\n    std::size_t\
    \ size() const { return a_.size(); }\n    std::size_t universe() const { return\
    \ universe_; }\n    Value get(std::size_t i) const { return a_.at(i); }\n    void\
    \ set(std::size_t i,Value value) {\n        auto& old = a_.at(i);\n        if\
    \ (old == value) return;\n        const auto b = i/width_;\n        auto& counts\
    \ = counts_[b];\n        if (tracked(value)) {\n            const auto x = std::size_t(value);\n\
    \            if (++counts[x] == 1) write_word(b,x,true);\n        }\n        if\
    \ (tracked(old)) {\n            const auto x = std::size_t(old);\n           \
    \ const auto it = counts.find(x);\n            if (--it->second == 0) { counts.erase(it);\
    \ write_word(b,x,false); }\n        }\n        old = value;\n    }\n\n    bool\
    \ contains(std::size_t l,std::size_t r,std::size_t x) const {\n        const auto\
    \ p = partition(l,r);\n        if (x >= universe_) return false;\n        for\
    \ (auto n : p.tree_nodes) if (tree_[n*words_+x/64]&bit(x)) return true;\n    \
    \    return std::find(p.fringe.begin(),p.fringe.end(),x) != p.fringe.end();\n\
    \    }\n    Snapshot snapshot(std::size_t l,std::size_t r) const {\n        const\
    \ auto p = partition(l,r);\n        std::vector<Word> w(words_);\n        for\
    \ (auto n : p.tree_nodes)\n            for (std::size_t j = 0; j < words_; ++j)\
    \ w[j] |= tree_[n*words_+j];\n        for (auto x : p.fringe) w[x/64] |= bit(x);\n\
    \        return Snapshot(universe_,std::move(w));\n    }\n    std::size_t mex(std::size_t\
    \ l,std::size_t r) const {\n        auto p = partition(l,r);\n        std::sort(p.fringe.begin(),p.fringe.end());\n\
    \        auto i = p.fringe.begin();\n        for (std::size_t w = 0; w < words_;\
    \ ++w) {\n            Word present = 0;\n            for (auto n : p.tree_nodes)\
    \ present |= tree_[n*words_+w];\n            while (i != p.fringe.end() && *i/64\
    \ == w) present |= bit(*i++);\n            const auto absent = ~present & mask(std::min(std::size_t{64},universe_-64*w));\n\
    \            if (absent) return 64*w+std::countr_zero(absent);\n        }\n  \
    \      return universe_;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicRangePresenceBitmap.hpp
  requiredBy:
  - tests/daily_dynamic_range_presence_bitmap.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicRangePresenceBitmap.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u533A\u9593\u306E\u5B58\u5728\u96C6\u5408\u30FB\
  mex\u30FB\u6B20\u756A\u9806\u4F4D"
---

整数列に一点の置換が加わる。
指定した区間 $[l,r)$ に対し、値域 $[0,U)$ の各値が出現するかを調べる。

出現しない最小値、存在・欠番それぞれの個数、昇順の第 $k$ 値を求められる。
同じ位置区間に対して何度も照会する場合は、その時点の存在集合を一度保存して使い回せる。

## API

- `DynamicRangePresenceBitmap(values,universe,block_width)`：初期列、値域の上端 $U$、ブロック幅 $B$ を指定する。既定の幅は $256$。
- `set(i,x)`、`get(i)`：位置 $i$ の値を置換・取得する。 `size()`、`universe()`：列長と値域の上端。
- `contains(l,r,x)`：区間に値 $x$ が存在するか。
- `mex(l,r)`：値域内の最小の欠番。値域がすべて埋まる場合は $U$。
- `snapshot(l,r)`：その時点の存在集合を保存する。保存結果はマスクと順位表を所有し、後の置換や元の管理器の破棄の影響を受けない。
- `Snapshot::contains(x)`、`rank_present(r)`：値の存在、または $[0,r)$ の存在値の個数。
- `Snapshot::count_present(l,r)`、`count_missing(l,r)`：**値域** $[l,r)$ 内の存在値・欠番の種類数。
- `Snapshot::kth_present(k)`、`kth_missing(k)`：存在値・欠番のそれぞれ昇順の $0$ 始まり第 $k$ 値。該当しなければ `nullopt`。
- `Snapshot::mex()`：保存した存在集合の最小欠番。なければ $U$。

区間は半開。負の値や $U$ 以上の値は配列に保持するが、存在集合には含めない。`contains` は値域外の照会値に対し偽。元の配列への照会ではその場合も位置境界を先に検査する。
通常の非負整数全体についての mex が必要なら、例えば $U=N+1$ と指定する。
$N,U\le 2^{32}-1$。添字・位置区間やスナップショットの集計値域が範囲外なら `std::out_of_range`、幅 $0$ は `std::invalid_argument`。$U=0$ は有効で mex は $0$、両順位は常に `nullopt`。

## 計算量

$K=\lceil N/B\rceil$ をブロック数、$W=\lceil U/64\rceil$ を値域マスクのワード数、
$H=\log(K+2)$ とする。

- 構築 $O(1+N\log(B+1)+(K+1)W)$、領域 $O(1+N+(K+1)W)$。保存したスナップショット一つにつき別に $O(W)$ 領域（$W=0$ なら定数）。
- 一点置換 $O(\log(B+1)+H)$。ビットの有無が変わったワードだけを木で更新する。
- 位置区間の存在判定 $O(B+H)$、スナップショットの作成 $O(B+(W+1)H)$。
- 直接の mex は、欠番を見つけるまでに見たワード数を $w$ として $O(B\log(B+1)+(w+1)H)$。
- 保存後の存在・個数照会は $O(1)$、両種類の順位照会と保存後の mex は $O(\log(W+2))$。

値域が極めて広い場合はマスクの領域と照会時間が増える。
[ABC330 E](https://atcoder.jp/contests/abc330/tasks/abc330_e) のように常に列全体の mex だけを求めるなら `MexSet` の方が適する。
この構造は照会する位置区間が変わる場合や、欠番の個数・順位も必要な場合に使う。
