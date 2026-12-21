---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_layered_histogram_index.cpp
    title: tests/daily_layered_histogram_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/LayeredHistogramIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/LayeredHistogramIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/LayeredHistogramIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LayeredHistogramIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass LayeredHistogramIndex {\n\
    \    using U = std::uint64_t;\n    using Height = std::uint32_t;\n    using Len\
    \ = std::uint32_t;\n\n    struct Run {\n        U count = 0;\n        Len prefix\
    \ = 0, suffix = 0, length = 0, begin = 0;\n        void offer(Len candidate,Len\
    \ start) {\n            if (candidate > length || (candidate == length && start\
    \ < begin)) {\n                length = candidate;\n                begin = start;\n\
    \            }\n        }\n    };\n    struct Summary {\n        Len length =\
    \ 0;\n        std::vector<Run> runs;\n        explicit Summary(unsigned k) : runs(k)\
    \ {}\n        void append(const Summary& b) {\n            for (std::size_t i\
    \ = 0; i < runs.size(); ++i) {\n                auto& x = runs[i];\n         \
    \       const auto& y = b.runs[i];\n                x.count += y.count+U(x.suffix)*y.prefix;\n\
    \                x.offer(y.length,length+y.begin);\n                x.offer(x.suffix+y.prefix,length-x.suffix);\n\
    \                x.prefix = x.prefix == length ? length+y.prefix : x.prefix;\n\
    \                x.suffix = y.suffix == b.length ? b.length+x.suffix : y.suffix;\n\
    \            }\n            length += b.length;\n        }\n    };\n\npublic:\n\
    \    struct Interval { std::size_t l,r; };\n    struct ThresholdResult { U count;\
    \ std::optional<Interval> longest; };\n    struct Rectangle { U area; std::size_t\
    \ l,r; Height height; };\n\n    explicit LayeredHistogramIndex(const std::vector<Height>&\
    \ values,\n            const std::vector<Height>& extra_heights = {},std::size_t\
    \ block_size = 32) {\n        if (!block_size) throw std::invalid_argument(\"\
    LayeredHistogramIndex block size\");\n        if (values.size() > std::numeric_limits<Len>::max())\n\
    \            throw std::length_error(\"LayeredHistogramIndex length\");\n    \
    \    std::set<Height> registered{0};\n        for (const auto* initial : {&values,&extra_heights})\n\
    \            for (const auto h : *initial) {\n                registered.insert(h);\n\
    \                if (registered.size() > 65) throw std::invalid_argument(\"LayeredHistogramIndex\
    \ levels\");\n            }\n        levels_.assign(registered.begin(),registered.end());\n\
    \        k_ = static_cast<unsigned>(levels_.size()-1);\n        a_.reserve(values.size());\n\
    \        for (const auto h : values) a_.push_back(code(h));\n        width_ =\
    \ std::min(block_size,std::max<std::size_t>(1,size()));\n        const std::size_t\
    \ blocks = size()/width_+(size()%width_ != 0);\n        while (base_ < blocks)\
    \ {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"LayeredHistogramIndex\
    \ tree\");\n            base_ *= 2;\n        }\n        tree_.reserve(2*base_);\n\
    \        for (std::size_t i = 0; i < 2*base_; ++i) tree_.emplace_back(k_);\n \
    \       for (std::size_t b = 0; b < blocks; ++b)\n            tree_[base_+b].sum\
    \ = build(edge(b),edge(b+1));\n        for (auto p = base_-1; p; --p) pull(p);\n\
    \    }\n\n    std::size_t size() const { return a_.size(); }\n\n    void clamp(std::size_t\
    \ l,std::size_t r,Height low,Height high) {\n        check(l,r);\n        const\
    \ auto a = code(low), b = code(high);\n        if (low > high) throw std::invalid_argument(\"\
    LayeredHistogramIndex clamp\");\n        if (l != r && (a != 0 || b != k_)) update(1,0,base_,l,r,a,b);\n\
    \    }\n    void chmin(std::size_t l,std::size_t r,Height high) { clamp(l,r,0,high);\
    \ }\n    void chmax(std::size_t l,std::size_t r,Height low) { clamp(l,r,low,levels_.back());\
    \ }\n    void assign(std::size_t l,std::size_t r,Height h) { clamp(l,r,h,h); }\n\
    \n    ThresholdResult at_least(std::size_t l,std::size_t r,Height threshold) {\n\
    \        check(l,r);\n        if (l == r || threshold > levels_.back()) return\
    \ {0,std::nullopt};\n        if (!threshold) return {all_count(static_cast<Len>(r-l)),Interval{l,r}};\n\
    \        const auto t = static_cast<std::size_t>(\n            std::lower_bound(levels_.begin(),levels_.end(),threshold)-levels_.begin()-1);\n\
    \        const auto s = query(l,r);\n        const auto& x = s.runs[t];\n    \
    \    if (!x.length) return {0,std::nullopt};\n        return {x.count,Interval{l+x.begin,l+x.begin+x.length}};\n\
    \    }\n\n    std::optional<Rectangle> largest_rectangle(std::size_t l,std::size_t\
    \ r) {\n        check(l,r);\n        if (l == r) return std::nullopt;\n      \
    \  const auto s = query(l,r);\n        std::optional<Rectangle> result;\n    \
    \    for (unsigned i = 0; i < k_; ++i) {\n            const auto& x = s.runs[i];\n\
    \            if (!x.length) continue;\n            const auto height = levels_[i+1];\n\
    \            const Rectangle candidate{U(height)*x.length,l+x.begin,l+x.begin+x.length,height};\n\
    \            if (!result || candidate.area > result->area ||\n               \
    \ (candidate.area == result->area &&\n                 std::tie(candidate.l,candidate.r,candidate.height)\
    \ <\n                 std::tie(result->l,result->r,result->height))) result =\
    \ candidate;\n        }\n        return result;\n    }\n\nprivate:\n    struct\
    \ Node {\n        explicit Node(unsigned k) : sum(k), high(k) {}\n        Summary\
    \ sum;\n        unsigned low = 0,high;\n    };\n    std::vector<Height> levels_;\n\
    \    std::vector<unsigned> a_;\n    unsigned k_ = 0;\n    std::size_t width_ =\
    \ 1,base_ = 1;\n    std::vector<Node> tree_;\n\n    static U all_count(Len n)\
    \ { return U(n)*(U(n)+1)/2; }\n\n    void check(std::size_t l,std::size_t r) const\
    \ {\n        if (l > r || r > size()) throw std::out_of_range(\"LayeredHistogramIndex\
    \ range\");\n    }\n    unsigned code(Height h) const {\n        const auto it\
    \ = std::lower_bound(levels_.begin(),levels_.end(),h);\n        if (it == levels_.end()\
    \ || *it != h) throw std::out_of_range(\"LayeredHistogramIndex unregistered height\"\
    );\n        return static_cast<unsigned>(it-levels_.begin());\n    }\n    std::size_t\
    \ edge(std::size_t block) const {\n        return block > size()/width_ ? size()\
    \ : block*width_;\n    }\n\n    Summary build(std::size_t start,std::size_t stop)\
    \ const {\n        Summary out(k_);\n        out.length = static_cast<Len>(stop-start);\n\
    \        for (unsigned t = 1; t <= k_; ++t) {\n            auto& run = out.runs[t-1];\n\
    \            for (auto i = start; i < stop; ++i) {\n                if (a_[i]\
    \ >= t) {\n                    ++run.suffix;\n                    const auto used\
    \ = static_cast<Len>(i-start+1);\n                    if (run.suffix == used)\
    \ ++run.prefix;\n                    run.count += run.suffix;\n              \
    \      run.offer(run.suffix,used-run.suffix);\n                } else run.suffix\
    \ = 0;\n            }\n        }\n        return out;\n    }\n    void pull(std::size_t\
    \ p) {\n        tree_[p].sum = tree_[2*p].sum;\n        tree_[p].sum.append(tree_[2*p+1].sum);\n\
    \    }\n    void apply(std::size_t p,unsigned low,unsigned high) {\n        auto&\
    \ node = tree_[p];\n        const auto len = node.sum.length;\n        for (unsigned\
    \ t = 0; t < low; ++t)\n            node.sum.runs[t] = Run{all_count(len),len,len,len,0};\n\
    \        for (unsigned t = high; t < k_; ++t) node.sum.runs[t] = {};\n       \
    \ node.low = std::clamp(node.low,low,high);\n        node.high = std::clamp(node.high,low,high);\n\
    \    }\n    void push(std::size_t p,std::size_t start,std::size_t stop) {\n  \
    \      auto& node = tree_[p];\n        if (node.low == 0 && node.high == k_) return;\n\
    \        if (p < base_) {\n            apply(2*p,node.low,node.high);\n      \
    \      apply(2*p+1,node.low,node.high);\n        } else {\n            for (auto\
    \ i = start; i < stop; ++i)\n                a_[i] = std::clamp(a_[i],node.low,node.high);\n\
    \        }\n        node.low = 0;\n        node.high = k_;\n    }\n    void update(std::size_t\
    \ p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,\n               \
    \ unsigned low,unsigned high) {\n        const auto start = edge(a),stop = edge(b);\n\
    \        if (r <= start || stop <= l) return;\n        if (l <= start && stop\
    \ <= r) {\n            apply(p,low,high);\n            return;\n        }\n  \
    \      push(p,start,stop);\n        if (p >= base_) {\n            for (auto i\
    \ = std::max(l,start); i < std::min(r,stop); ++i)\n                a_[i] = std::clamp(a_[i],low,high);\n\
    \            tree_[p].sum = build(start,stop);\n        } else {\n           \
    \ const auto m = a+(b-a)/2;\n            update(2*p,a,m,l,r,low,high);\n     \
    \       update(2*p+1,m,b,l,r,low,high);\n            pull(p);\n        }\n   \
    \ }\n    void visit(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t\
    \ r,Summary& out) {\n        const auto start = edge(a),stop = edge(b);\n    \
    \    if (r <= start || stop <= l) return;\n        if (l <= start && stop <= r)\
    \ {\n            out.append(tree_[p].sum);\n            return;\n        }\n \
    \       push(p,start,stop);\n        if (p >= base_) out.append(build(std::max(l,start),std::min(r,stop)));\n\
    \        else {\n            const auto m = a+(b-a)/2;\n            visit(2*p,a,m,l,r,out);\n\
    \            visit(2*p+1,m,b,l,r,out);\n        }\n    }\n    Summary query(std::size_t\
    \ l,std::size_t r) {\n        Summary out(k_);\n        visit(1,0,base_,l,r,out);\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/LayeredHistogramIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/LayeredHistogramIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass LayeredHistogramIndex {\n\
    \    using U = std::uint64_t;\n    using Height = std::uint32_t;\n    using Len\
    \ = std::uint32_t;\n\n    struct Run {\n        U count = 0;\n        Len prefix\
    \ = 0, suffix = 0, length = 0, begin = 0;\n        void offer(Len candidate,Len\
    \ start) {\n            if (candidate > length || (candidate == length && start\
    \ < begin)) {\n                length = candidate;\n                begin = start;\n\
    \            }\n        }\n    };\n    struct Summary {\n        Len length =\
    \ 0;\n        std::vector<Run> runs;\n        explicit Summary(unsigned k) : runs(k)\
    \ {}\n        void append(const Summary& b) {\n            for (std::size_t i\
    \ = 0; i < runs.size(); ++i) {\n                auto& x = runs[i];\n         \
    \       const auto& y = b.runs[i];\n                x.count += y.count+U(x.suffix)*y.prefix;\n\
    \                x.offer(y.length,length+y.begin);\n                x.offer(x.suffix+y.prefix,length-x.suffix);\n\
    \                x.prefix = x.prefix == length ? length+y.prefix : x.prefix;\n\
    \                x.suffix = y.suffix == b.length ? b.length+x.suffix : y.suffix;\n\
    \            }\n            length += b.length;\n        }\n    };\n\npublic:\n\
    \    struct Interval { std::size_t l,r; };\n    struct ThresholdResult { U count;\
    \ std::optional<Interval> longest; };\n    struct Rectangle { U area; std::size_t\
    \ l,r; Height height; };\n\n    explicit LayeredHistogramIndex(const std::vector<Height>&\
    \ values,\n            const std::vector<Height>& extra_heights = {},std::size_t\
    \ block_size = 32) {\n        if (!block_size) throw std::invalid_argument(\"\
    LayeredHistogramIndex block size\");\n        if (values.size() > std::numeric_limits<Len>::max())\n\
    \            throw std::length_error(\"LayeredHistogramIndex length\");\n    \
    \    std::set<Height> registered{0};\n        for (const auto* initial : {&values,&extra_heights})\n\
    \            for (const auto h : *initial) {\n                registered.insert(h);\n\
    \                if (registered.size() > 65) throw std::invalid_argument(\"LayeredHistogramIndex\
    \ levels\");\n            }\n        levels_.assign(registered.begin(),registered.end());\n\
    \        k_ = static_cast<unsigned>(levels_.size()-1);\n        a_.reserve(values.size());\n\
    \        for (const auto h : values) a_.push_back(code(h));\n        width_ =\
    \ std::min(block_size,std::max<std::size_t>(1,size()));\n        const std::size_t\
    \ blocks = size()/width_+(size()%width_ != 0);\n        while (base_ < blocks)\
    \ {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"LayeredHistogramIndex\
    \ tree\");\n            base_ *= 2;\n        }\n        tree_.reserve(2*base_);\n\
    \        for (std::size_t i = 0; i < 2*base_; ++i) tree_.emplace_back(k_);\n \
    \       for (std::size_t b = 0; b < blocks; ++b)\n            tree_[base_+b].sum\
    \ = build(edge(b),edge(b+1));\n        for (auto p = base_-1; p; --p) pull(p);\n\
    \    }\n\n    std::size_t size() const { return a_.size(); }\n\n    void clamp(std::size_t\
    \ l,std::size_t r,Height low,Height high) {\n        check(l,r);\n        const\
    \ auto a = code(low), b = code(high);\n        if (low > high) throw std::invalid_argument(\"\
    LayeredHistogramIndex clamp\");\n        if (l != r && (a != 0 || b != k_)) update(1,0,base_,l,r,a,b);\n\
    \    }\n    void chmin(std::size_t l,std::size_t r,Height high) { clamp(l,r,0,high);\
    \ }\n    void chmax(std::size_t l,std::size_t r,Height low) { clamp(l,r,low,levels_.back());\
    \ }\n    void assign(std::size_t l,std::size_t r,Height h) { clamp(l,r,h,h); }\n\
    \n    ThresholdResult at_least(std::size_t l,std::size_t r,Height threshold) {\n\
    \        check(l,r);\n        if (l == r || threshold > levels_.back()) return\
    \ {0,std::nullopt};\n        if (!threshold) return {all_count(static_cast<Len>(r-l)),Interval{l,r}};\n\
    \        const auto t = static_cast<std::size_t>(\n            std::lower_bound(levels_.begin(),levels_.end(),threshold)-levels_.begin()-1);\n\
    \        const auto s = query(l,r);\n        const auto& x = s.runs[t];\n    \
    \    if (!x.length) return {0,std::nullopt};\n        return {x.count,Interval{l+x.begin,l+x.begin+x.length}};\n\
    \    }\n\n    std::optional<Rectangle> largest_rectangle(std::size_t l,std::size_t\
    \ r) {\n        check(l,r);\n        if (l == r) return std::nullopt;\n      \
    \  const auto s = query(l,r);\n        std::optional<Rectangle> result;\n    \
    \    for (unsigned i = 0; i < k_; ++i) {\n            const auto& x = s.runs[i];\n\
    \            if (!x.length) continue;\n            const auto height = levels_[i+1];\n\
    \            const Rectangle candidate{U(height)*x.length,l+x.begin,l+x.begin+x.length,height};\n\
    \            if (!result || candidate.area > result->area ||\n               \
    \ (candidate.area == result->area &&\n                 std::tie(candidate.l,candidate.r,candidate.height)\
    \ <\n                 std::tie(result->l,result->r,result->height))) result =\
    \ candidate;\n        }\n        return result;\n    }\n\nprivate:\n    struct\
    \ Node {\n        explicit Node(unsigned k) : sum(k), high(k) {}\n        Summary\
    \ sum;\n        unsigned low = 0,high;\n    };\n    std::vector<Height> levels_;\n\
    \    std::vector<unsigned> a_;\n    unsigned k_ = 0;\n    std::size_t width_ =\
    \ 1,base_ = 1;\n    std::vector<Node> tree_;\n\n    static U all_count(Len n)\
    \ { return U(n)*(U(n)+1)/2; }\n\n    void check(std::size_t l,std::size_t r) const\
    \ {\n        if (l > r || r > size()) throw std::out_of_range(\"LayeredHistogramIndex\
    \ range\");\n    }\n    unsigned code(Height h) const {\n        const auto it\
    \ = std::lower_bound(levels_.begin(),levels_.end(),h);\n        if (it == levels_.end()\
    \ || *it != h) throw std::out_of_range(\"LayeredHistogramIndex unregistered height\"\
    );\n        return static_cast<unsigned>(it-levels_.begin());\n    }\n    std::size_t\
    \ edge(std::size_t block) const {\n        return block > size()/width_ ? size()\
    \ : block*width_;\n    }\n\n    Summary build(std::size_t start,std::size_t stop)\
    \ const {\n        Summary out(k_);\n        out.length = static_cast<Len>(stop-start);\n\
    \        for (unsigned t = 1; t <= k_; ++t) {\n            auto& run = out.runs[t-1];\n\
    \            for (auto i = start; i < stop; ++i) {\n                if (a_[i]\
    \ >= t) {\n                    ++run.suffix;\n                    const auto used\
    \ = static_cast<Len>(i-start+1);\n                    if (run.suffix == used)\
    \ ++run.prefix;\n                    run.count += run.suffix;\n              \
    \      run.offer(run.suffix,used-run.suffix);\n                } else run.suffix\
    \ = 0;\n            }\n        }\n        return out;\n    }\n    void pull(std::size_t\
    \ p) {\n        tree_[p].sum = tree_[2*p].sum;\n        tree_[p].sum.append(tree_[2*p+1].sum);\n\
    \    }\n    void apply(std::size_t p,unsigned low,unsigned high) {\n        auto&\
    \ node = tree_[p];\n        const auto len = node.sum.length;\n        for (unsigned\
    \ t = 0; t < low; ++t)\n            node.sum.runs[t] = Run{all_count(len),len,len,len,0};\n\
    \        for (unsigned t = high; t < k_; ++t) node.sum.runs[t] = {};\n       \
    \ node.low = std::clamp(node.low,low,high);\n        node.high = std::clamp(node.high,low,high);\n\
    \    }\n    void push(std::size_t p,std::size_t start,std::size_t stop) {\n  \
    \      auto& node = tree_[p];\n        if (node.low == 0 && node.high == k_) return;\n\
    \        if (p < base_) {\n            apply(2*p,node.low,node.high);\n      \
    \      apply(2*p+1,node.low,node.high);\n        } else {\n            for (auto\
    \ i = start; i < stop; ++i)\n                a_[i] = std::clamp(a_[i],node.low,node.high);\n\
    \        }\n        node.low = 0;\n        node.high = k_;\n    }\n    void update(std::size_t\
    \ p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,\n               \
    \ unsigned low,unsigned high) {\n        const auto start = edge(a),stop = edge(b);\n\
    \        if (r <= start || stop <= l) return;\n        if (l <= start && stop\
    \ <= r) {\n            apply(p,low,high);\n            return;\n        }\n  \
    \      push(p,start,stop);\n        if (p >= base_) {\n            for (auto i\
    \ = std::max(l,start); i < std::min(r,stop); ++i)\n                a_[i] = std::clamp(a_[i],low,high);\n\
    \            tree_[p].sum = build(start,stop);\n        } else {\n           \
    \ const auto m = a+(b-a)/2;\n            update(2*p,a,m,l,r,low,high);\n     \
    \       update(2*p+1,m,b,l,r,low,high);\n            pull(p);\n        }\n   \
    \ }\n    void visit(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t\
    \ r,Summary& out) {\n        const auto start = edge(a),stop = edge(b);\n    \
    \    if (r <= start || stop <= l) return;\n        if (l <= start && stop <= r)\
    \ {\n            out.append(tree_[p].sum);\n            return;\n        }\n \
    \       push(p,start,stop);\n        if (p >= base_) out.append(build(std::max(l,start),std::min(r,stop)));\n\
    \        else {\n            const auto m = a+(b-a)/2;\n            visit(2*p,a,m,l,r,out);\n\
    \            visit(2*p+1,m,b,l,r,out);\n        }\n    }\n    Summary query(std::size_t\
    \ l,std::size_t r) {\n        Summary out(k_);\n        visit(1,0,base_,l,r,out);\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/LayeredHistogramIndex.hpp
  requiredBy:
  - tests/daily_layered_histogram_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/LayeredHistogramIndex.hpp
layout: document
title: "\u5C11\u6570\u306E\u9AD8\u3055\u3067\u306E\u52D5\u7684\u30D2\u30B9\u30C8\u30B0\
  \u30E9\u30E0\u6700\u5927\u9577\u65B9\u5F62"
---

幅 $1$ の棒からなるヒストグラムと、区間の高さを上限・下限で切り詰める操作が与えられる。
指定範囲に含まれる、底辺を地面に置いた最大面積の長方形と、その位置・高さを求める。
また、高さがすべて指定値以上の非空部分区間の個数と最長区間も求められる。

初期列に現れる高さと追加登録した高さを合わせ、正の高さの種類が少ないときに使う。
高さの大きさ自体は小さくなくてよい。

## API

- `LayeredHistogramIndex(values,extra_heights={},block_size=32)`：初期列と追加の高さを登録する。高さ $0$ は常に登録される。
- `size()`：棒の本数。
- `clamp(l,r,lo,hi)`：半開区間 $[l,r)$ 内の各高さ $x$ を $\min(\max(x,\mathrm{lo}),\mathrm{hi})$ にする。
- `chmin(l,r,hi)`、 `chmax(l,r,lo)`：上限だけ、下限だけを適用する。
- `assign(l,r,h)`：範囲を高さ $h$ にする。更新の境界値は登録済みの高さを使う。
- `at_least(l,r,h)`：全要素が $h$ 以上の非空部分区間の個数 `count` と最長区間 `longest`。
  最長で同率なら左端が最小。該当区間がなければ `nullopt`。照会用の $h$ は未登録でもよい。
- `largest_rectangle(l,r)`：最大長方形の `area,l,r,height`。同じ面積なら端点・高さの組が辞書順最小。
  正面積の長方形がない場合は `nullopt`。

棒の本数は $2^{32}-1$ 以下、高さは `uint32_t`、面積と区間数は `uint64_t`。
正の高さは最大64種類。照会は内部の遅延情報を伝播するため非 `const`。

## 計算量

登録した正の高さの数を $K$、ブロック幅を $S$、ブロック数を $M=\lceil N/S\rceil$ とする。
追加登録する高さの入力個数を $E$ とする。

- 構築 $O((N+E)\log(K+2)+(N+M+1)(K+1))$。
- 更新・照会 $O((K+1)(S+\log(M+2)))$。
- 領域 $O(N+(M+1)(K+1))$。

各登録レベルについて、その高さ以上の棒だけを $1$ とする。
二つのブロックをつなぐと、左の末尾と右の先頭の $1$ の連続長の積だけ、
境界をまたぐ部分区間が追加される。
範囲の高さを切り詰めたときは、影響を受けるレベルを全て $0$ または $1$ に変える。
固定のヒストグラムで最大長方形を一度だけ求めるなら、単調スタックを使う方が軽い。

## Verify

[LeetCode 84 - Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/)
は、更新なしで高さの種類が64以下の場合に最大長方形 API を適用できる。
元の問題では、高さの種類がさらに多い入力もある。
