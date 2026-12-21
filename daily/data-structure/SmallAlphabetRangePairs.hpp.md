---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_small_alphabet_range_pairs.cpp
    title: tests/daily_small_alphabet_range_pairs.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangePairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SmallAlphabetRangePairs.hpp
  bundledCode: "#line 2 \"daily/data-structure/SmallAlphabetRangePairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass SmallAlphabetRangePairs {\n    using U = std::uint64_t;\npublic:\n\
    \    class Summary {\n        friend class SmallAlphabetRangePairs;\n        unsigned\
    \ k_;\n        std::vector<U> counts_, pairs_;\n        explicit Summary(unsigned\
    \ k) : k_(k), counts_(k), pairs_(static_cast<std::size_t>(k)*k) {}\n\n       \
    \ void clear() {\n            std::fill(counts_.begin(), counts_.end(), 0);\n\
    \            std::fill(pairs_.begin(), pairs_.end(), 0);\n        }\n\n      \
    \  void append(unsigned x) {\n            for (unsigned a = 0; a < k_; ++a) pairs_[a*k_+x]\
    \ += counts_[a];\n            ++counts_[x];\n        }\n\n        void append(const\
    \ Summary& rhs) {\n            for (unsigned a = 0; a < k_; ++a)\n           \
    \     for (unsigned b = 0; b < k_; ++b)\n                    pairs_[a*k_+b] +=\
    \ rhs.pairs_[a*k_+b] + counts_[a] * rhs.counts_[b];\n            for (unsigned\
    \ a = 0; a < k_; ++a) counts_[a] += rhs.counts_[a];\n        }\n    public:\n\
    \        const std::vector<U>& counts() const & { return counts_; }\n        std::vector<U>\
    \ counts() && { return counts_; }\n        U pairs(unsigned first, unsigned second)\
    \ const {\n            if (first >= k_ || second >= k_) throw std::out_of_range(\"\
    SmallAlphabetRangePairs symbol\");\n            return pairs_[first*k_+second];\n\
    \        }\n        U inversions() const {\n            U answer = 0;\n      \
    \      for (unsigned a = 0; a < k_; ++a)\n                for (unsigned b = 0;\
    \ b < a; ++b) answer += pairs_[a*k_+b];\n            return answer;\n        }\n\
    \    };\n\n    explicit SmallAlphabetRangePairs(unsigned alphabet, std::vector<unsigned>\
    \ values,\n                                     std::size_t block_size = 32)\n\
    \        : k_(check_alphabet(alphabet)), a_(std::move(values)), scratch_(k_) {\n\
    \        if (!block_size) throw std::invalid_argument(\"SmallAlphabetRangePairs\
    \ block\");\n        if (size() > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"SmallAlphabetRangePairs size\");\n    \
    \    for (auto x : a_) check_symbol(x);\n        width_ = std::min(block_size,\
    \ std::max<std::size_t>(1, size()));\n        const std::size_t blocks = size()\
    \ / width_ + (size() % width_ != 0);\n        while (base_ < blocks) {\n     \
    \       if (base_ > nodes_.max_size() / 4) throw std::length_error(\"SmallAlphabetRangePairs\
    \ tree\");\n            base_ *= 2;\n        }\n        nodes_.reserve(2 * base_);\n\
    \        for (std::size_t i = 0; i < 2 * base_; ++i) nodes_.emplace_back(k_);\n\
    \        for (std::size_t i = 0; i < blocks; ++i) rebuild(base_+i, edge(i), edge(i+1));\n\
    \        for (std::size_t i = base_ - 1; i != 0; --i) pull(i);\n    }\n\n    std::size_t\
    \ size() const { return a_.size(); }\n    unsigned alphabet_size() const { return\
    \ k_; }\n\n    void relabel(std::size_t l, std::size_t r, const std::vector<unsigned>&\
    \ mapping) {\n        check_range(l, r);\n        if (mapping.size() != k_) throw\
    \ std::invalid_argument(\"SmallAlphabetRangePairs map length\");\n        bool\
    \ changed = false;\n        for (unsigned i = 0; i < k_; ++i) {\n            check_symbol(mapping[i]);\n\
    \            changed |= i != mapping[i];\n        }\n        if (l != r && changed)\
    \ update(1, 0, base_, l, r, mapping);\n    }\n\n    void fill(std::size_t l, std::size_t\
    \ r, unsigned x) {\n        check_symbol(x);\n        relabel(l,r,std::vector<unsigned>(k_,x));\n\
    \    }\n\n    Summary query(std::size_t l, std::size_t r) {\n        check_range(l,\
    \ r);\n        Summary answer(k_);\n        if (l != r) visit(1,0,base_,l,r,answer);\n\
    \        return answer;\n    }\n\nprivate:\n    struct Node {\n        explicit\
    \ Node(unsigned k) : sum(k), tag(k) {\n            for (unsigned i = 0; i < k;\
    \ ++i) tag[i] = i;\n        }\n        Summary sum;\n        std::vector<unsigned>\
    \ tag;\n        bool pending = false;\n    };\n    unsigned k_;\n    std::vector<unsigned>\
    \ a_;\n    Summary scratch_;\n    std::size_t width_ = 1, base_ = 1;\n    std::vector<Node>\
    \ nodes_;\n\n    static unsigned check_alphabet(unsigned k) {\n        if (!k\
    \ || k > 64) throw std::invalid_argument(\"SmallAlphabetRangePairs alphabet\"\
    );\n        return k;\n    }\n\n    void check_symbol(unsigned x) const {\n  \
    \      if (x >= k_) throw std::out_of_range(\"SmallAlphabetRangePairs symbol\"\
    );\n    }\n\n    void check_range(std::size_t l, std::size_t r) const {\n    \
    \    if (l > r || r > size()) throw std::out_of_range(\"SmallAlphabetRangePairs\
    \ range\");\n    }\n\n    std::size_t edge(std::size_t block) const {\n      \
    \  return block > size() / width_ ? size() : block * width_;\n    }\n\n    void\
    \ rebuild(std::size_t p, std::size_t start, std::size_t stop) {\n        auto&\
    \ sum = nodes_[p].sum;\n        sum.clear();\n        for (std::size_t i = start;\
    \ i < stop; ++i) sum.append(a_[i]);\n    }\n\n    void pull(std::size_t p) {\n\
    \        nodes_[p].sum = nodes_[2*p].sum;\n        nodes_[p].sum.append(nodes_[2*p+1].sum);\n\
    \    }\n\n    void apply(std::size_t p, const std::vector<unsigned>& mapping)\
    \ {\n        auto& node = nodes_[p];\n        scratch_.clear();\n        for (unsigned\
    \ a = 0; a < k_; ++a) {\n            scratch_.counts_[mapping[a]] += node.sum.counts_[a];\n\
    \            for (unsigned b = 0; b < k_; ++b)\n                scratch_.pairs_[mapping[a]*k_+mapping[b]]\
    \ += node.sum.pairs_[a*k_+b];\n        }\n        std::swap(scratch_, node.sum);\n\
    \        for (unsigned i = 0; i < k_; ++i) node.tag[i] = mapping[node.tag[i]];\n\
    \        node.pending = true;\n    }\n\n    void push(std::size_t p, std::size_t\
    \ start, std::size_t stop) {\n        auto& node = nodes_[p];\n        if (!node.pending)\
    \ return;\n        if (p < base_) {\n            apply(2*p, node.tag);\n     \
    \       apply(2*p+1, node.tag);\n        } else {\n            for (std::size_t\
    \ i = start; i < stop; ++i) a_[i] = node.tag[a_[i]];\n        }\n        for (unsigned\
    \ i = 0; i < k_; ++i) node.tag[i] = i;\n        node.pending = false;\n    }\n\
    \n    void update(std::size_t p, std::size_t a, std::size_t b, std::size_t l,\
    \ std::size_t r,\n                const std::vector<unsigned>& mapping) {\n  \
    \      const auto start = edge(a), stop = edge(b);\n        if (stop <= l || r\
    \ <= start) return;\n        if (l <= start && stop <= r) {\n            apply(p,mapping);\n\
    \            return;\n        }\n        push(p,start,stop);\n        if (p >=\
    \ base_) {\n            for (auto i = std::max(start,l); i < std::min(stop,r);\
    \ ++i) a_[i] = mapping[a_[i]];\n            rebuild(p,start,stop);\n        }\
    \ else {\n            const auto m = a + (b-a)/2;\n            update(2*p,a,m,l,r,mapping);\n\
    \            update(2*p+1,m,b,l,r,mapping);\n            pull(p);\n        }\n\
    \    }\n\n    void visit(std::size_t p, std::size_t a, std::size_t b, std::size_t\
    \ l, std::size_t r,\n               Summary& answer) {\n        const auto start\
    \ = edge(a), stop = edge(b);\n        if (stop <= l || r <= start) return;\n \
    \       if (l <= start && stop <= r) {\n            answer.append(nodes_[p].sum);\n\
    \            return;\n        }\n        push(p,start,stop);\n        if (p >=\
    \ base_) {\n            for (auto i = std::max(start,l); i < std::min(stop,r);\
    \ ++i) answer.append(a_[i]);\n        } else {\n            const auto m = a +\
    \ (b-a)/2;\n            visit(2*p,a,m,l,r,answer);\n            visit(2*p+1,m,b,l,r,answer);\n\
    \        }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SmallAlphabetRangePairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass SmallAlphabetRangePairs {\n    using U = std::uint64_t;\npublic:\n\
    \    class Summary {\n        friend class SmallAlphabetRangePairs;\n        unsigned\
    \ k_;\n        std::vector<U> counts_, pairs_;\n        explicit Summary(unsigned\
    \ k) : k_(k), counts_(k), pairs_(static_cast<std::size_t>(k)*k) {}\n\n       \
    \ void clear() {\n            std::fill(counts_.begin(), counts_.end(), 0);\n\
    \            std::fill(pairs_.begin(), pairs_.end(), 0);\n        }\n\n      \
    \  void append(unsigned x) {\n            for (unsigned a = 0; a < k_; ++a) pairs_[a*k_+x]\
    \ += counts_[a];\n            ++counts_[x];\n        }\n\n        void append(const\
    \ Summary& rhs) {\n            for (unsigned a = 0; a < k_; ++a)\n           \
    \     for (unsigned b = 0; b < k_; ++b)\n                    pairs_[a*k_+b] +=\
    \ rhs.pairs_[a*k_+b] + counts_[a] * rhs.counts_[b];\n            for (unsigned\
    \ a = 0; a < k_; ++a) counts_[a] += rhs.counts_[a];\n        }\n    public:\n\
    \        const std::vector<U>& counts() const & { return counts_; }\n        std::vector<U>\
    \ counts() && { return counts_; }\n        U pairs(unsigned first, unsigned second)\
    \ const {\n            if (first >= k_ || second >= k_) throw std::out_of_range(\"\
    SmallAlphabetRangePairs symbol\");\n            return pairs_[first*k_+second];\n\
    \        }\n        U inversions() const {\n            U answer = 0;\n      \
    \      for (unsigned a = 0; a < k_; ++a)\n                for (unsigned b = 0;\
    \ b < a; ++b) answer += pairs_[a*k_+b];\n            return answer;\n        }\n\
    \    };\n\n    explicit SmallAlphabetRangePairs(unsigned alphabet, std::vector<unsigned>\
    \ values,\n                                     std::size_t block_size = 32)\n\
    \        : k_(check_alphabet(alphabet)), a_(std::move(values)), scratch_(k_) {\n\
    \        if (!block_size) throw std::invalid_argument(\"SmallAlphabetRangePairs\
    \ block\");\n        if (size() > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"SmallAlphabetRangePairs size\");\n    \
    \    for (auto x : a_) check_symbol(x);\n        width_ = std::min(block_size,\
    \ std::max<std::size_t>(1, size()));\n        const std::size_t blocks = size()\
    \ / width_ + (size() % width_ != 0);\n        while (base_ < blocks) {\n     \
    \       if (base_ > nodes_.max_size() / 4) throw std::length_error(\"SmallAlphabetRangePairs\
    \ tree\");\n            base_ *= 2;\n        }\n        nodes_.reserve(2 * base_);\n\
    \        for (std::size_t i = 0; i < 2 * base_; ++i) nodes_.emplace_back(k_);\n\
    \        for (std::size_t i = 0; i < blocks; ++i) rebuild(base_+i, edge(i), edge(i+1));\n\
    \        for (std::size_t i = base_ - 1; i != 0; --i) pull(i);\n    }\n\n    std::size_t\
    \ size() const { return a_.size(); }\n    unsigned alphabet_size() const { return\
    \ k_; }\n\n    void relabel(std::size_t l, std::size_t r, const std::vector<unsigned>&\
    \ mapping) {\n        check_range(l, r);\n        if (mapping.size() != k_) throw\
    \ std::invalid_argument(\"SmallAlphabetRangePairs map length\");\n        bool\
    \ changed = false;\n        for (unsigned i = 0; i < k_; ++i) {\n            check_symbol(mapping[i]);\n\
    \            changed |= i != mapping[i];\n        }\n        if (l != r && changed)\
    \ update(1, 0, base_, l, r, mapping);\n    }\n\n    void fill(std::size_t l, std::size_t\
    \ r, unsigned x) {\n        check_symbol(x);\n        relabel(l,r,std::vector<unsigned>(k_,x));\n\
    \    }\n\n    Summary query(std::size_t l, std::size_t r) {\n        check_range(l,\
    \ r);\n        Summary answer(k_);\n        if (l != r) visit(1,0,base_,l,r,answer);\n\
    \        return answer;\n    }\n\nprivate:\n    struct Node {\n        explicit\
    \ Node(unsigned k) : sum(k), tag(k) {\n            for (unsigned i = 0; i < k;\
    \ ++i) tag[i] = i;\n        }\n        Summary sum;\n        std::vector<unsigned>\
    \ tag;\n        bool pending = false;\n    };\n    unsigned k_;\n    std::vector<unsigned>\
    \ a_;\n    Summary scratch_;\n    std::size_t width_ = 1, base_ = 1;\n    std::vector<Node>\
    \ nodes_;\n\n    static unsigned check_alphabet(unsigned k) {\n        if (!k\
    \ || k > 64) throw std::invalid_argument(\"SmallAlphabetRangePairs alphabet\"\
    );\n        return k;\n    }\n\n    void check_symbol(unsigned x) const {\n  \
    \      if (x >= k_) throw std::out_of_range(\"SmallAlphabetRangePairs symbol\"\
    );\n    }\n\n    void check_range(std::size_t l, std::size_t r) const {\n    \
    \    if (l > r || r > size()) throw std::out_of_range(\"SmallAlphabetRangePairs\
    \ range\");\n    }\n\n    std::size_t edge(std::size_t block) const {\n      \
    \  return block > size() / width_ ? size() : block * width_;\n    }\n\n    void\
    \ rebuild(std::size_t p, std::size_t start, std::size_t stop) {\n        auto&\
    \ sum = nodes_[p].sum;\n        sum.clear();\n        for (std::size_t i = start;\
    \ i < stop; ++i) sum.append(a_[i]);\n    }\n\n    void pull(std::size_t p) {\n\
    \        nodes_[p].sum = nodes_[2*p].sum;\n        nodes_[p].sum.append(nodes_[2*p+1].sum);\n\
    \    }\n\n    void apply(std::size_t p, const std::vector<unsigned>& mapping)\
    \ {\n        auto& node = nodes_[p];\n        scratch_.clear();\n        for (unsigned\
    \ a = 0; a < k_; ++a) {\n            scratch_.counts_[mapping[a]] += node.sum.counts_[a];\n\
    \            for (unsigned b = 0; b < k_; ++b)\n                scratch_.pairs_[mapping[a]*k_+mapping[b]]\
    \ += node.sum.pairs_[a*k_+b];\n        }\n        std::swap(scratch_, node.sum);\n\
    \        for (unsigned i = 0; i < k_; ++i) node.tag[i] = mapping[node.tag[i]];\n\
    \        node.pending = true;\n    }\n\n    void push(std::size_t p, std::size_t\
    \ start, std::size_t stop) {\n        auto& node = nodes_[p];\n        if (!node.pending)\
    \ return;\n        if (p < base_) {\n            apply(2*p, node.tag);\n     \
    \       apply(2*p+1, node.tag);\n        } else {\n            for (std::size_t\
    \ i = start; i < stop; ++i) a_[i] = node.tag[a_[i]];\n        }\n        for (unsigned\
    \ i = 0; i < k_; ++i) node.tag[i] = i;\n        node.pending = false;\n    }\n\
    \n    void update(std::size_t p, std::size_t a, std::size_t b, std::size_t l,\
    \ std::size_t r,\n                const std::vector<unsigned>& mapping) {\n  \
    \      const auto start = edge(a), stop = edge(b);\n        if (stop <= l || r\
    \ <= start) return;\n        if (l <= start && stop <= r) {\n            apply(p,mapping);\n\
    \            return;\n        }\n        push(p,start,stop);\n        if (p >=\
    \ base_) {\n            for (auto i = std::max(start,l); i < std::min(stop,r);\
    \ ++i) a_[i] = mapping[a_[i]];\n            rebuild(p,start,stop);\n        }\
    \ else {\n            const auto m = a + (b-a)/2;\n            update(2*p,a,m,l,r,mapping);\n\
    \            update(2*p+1,m,b,l,r,mapping);\n            pull(p);\n        }\n\
    \    }\n\n    void visit(std::size_t p, std::size_t a, std::size_t b, std::size_t\
    \ l, std::size_t r,\n               Summary& answer) {\n        const auto start\
    \ = edge(a), stop = edge(b);\n        if (stop <= l || r <= start) return;\n \
    \       if (l <= start && stop <= r) {\n            answer.append(nodes_[p].sum);\n\
    \            return;\n        }\n        push(p,start,stop);\n        if (p >=\
    \ base_) {\n            for (auto i = std::max(start,l); i < std::min(stop,r);\
    \ ++i) answer.append(a_[i]);\n        } else {\n            const auto m = a +\
    \ (b-a)/2;\n            visit(2*p,a,m,l,r,answer);\n            visit(2*p+1,m,b,l,r,answer);\n\
    \        }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SmallAlphabetRangePairs.hpp
  requiredBy:
  - tests/daily_small_alphabet_range_pairs.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/SmallAlphabetRangePairs.hpp
layout: document
title: "\u5C0F\u3055\u3044\u5024\u57DF\u306E\u533A\u9593\u30E9\u30D9\u30EB\u7F6E\u63DB\
  \u30FB\u30DA\u30A2\u6570"
---

ラベルが $0$ 以上 $K$ 未満の列と、区間内のラベルを一括で写す操作が与えられる。
任意の添字区間で、各ラベルの個数と、先にラベル $a$、後にラベル $b$ が現れる添字の組の個数を求める。

例えば、2 値の反転は写像 $0\mapsto1,\;1\mapsto0$ で表せる。その後の転倒数は
「$1$ が先で $0$ が後」の組の個数である。同じラベルへの統合・区間一律代入もできる。

## API

- `SmallAlphabetRangePairs(K,values,block_size=32)`：ラベル列を構築する。 $1\le K\le64$、 $N\le2^{32}-1$、ブロック幅は正。
- `size()`、 `alphabet_size()`：列長とラベル数。
- `relabel(l,r,mapping)`： $[l,r)$ 内の全ての値 $x$ を同時に `mapping[x]` に置き換える。写像は $K$ 要素で、全単射でなくてもよい。
- `fill(l,r,x)`： $[l,r)$ 内の全ての要素を $x$ にする。
- `query(l,r)`： $[l,r)$ の集計 `Summary` を返す。
- `summary.counts()[x]`： $x$ の出現数。
- `summary.pairs(a,b)`： $l\le i<j<r$、 $A_i=a$、 $A_j=b$ をすべて満たす $(i,j)$ の数。同一ラベル同士も照会できる。
- `summary.inversions()`： $l\le i<j<r$、 $A_i>A_j$ を満たす添字の数。

空区間の個数はすべて $0$。計数は `uint64_t`。
取得済みの集計は、その後の列の変更の影響を受けない。
`query` は内部の遅延情報を伝播するため、非 `const`。

## 計算量

ブロック幅を $S$、ブロック数を $M=\lceil N/S\rceil$ とする。

- 構築 $O(NK+(M+1)K^2)$、領域 $O(N+(M+1)K^2)$。
- 区間ラベル置換・集計取得 $O(SK+K^2\log(M+2))$。
- 集計取得後、1 種類のラベル数・組の数は $O(1)$、転倒数は $O(K^2)$。

連続する二つの区間をつなぐと、既存の組に加え、
左の $a$ の個数と右の $b$ の個数の積だけ $(a,b)$ が増える。
区間置換ではペア表の両軸を写し、しばらく子には伝えない。
ブロック化で領域を抑えているが、 $K$ が大きいとペア表は重くなる。

## Verify

[AtCoder Library Practice Contest L](https://atcoder.jp/contests/practice2/tasks/practice2_l)
は二値の区間反転と転倒数照会の場合。
