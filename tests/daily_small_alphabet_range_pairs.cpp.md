---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/SmallAlphabetRangePairs.hpp
    title: "\u5C0F\u3055\u3044\u5024\u57DF\u306E\u533A\u9593\u30E9\u30D9\u30EB\u7F6E\
      \u63DB\u30FB\u30DA\u30A2\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \        }\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_small_alphabet_range_pairs.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_small_alphabet_range_pairs.cpp\"\n\
    #include <numeric>\n#include <random>\n#line 8 \"tests/daily_small_alphabet_range_pairs.cpp\"\
    \n\nusing eez::daily::SmallAlphabetRangePairs;\nvoid validate(SmallAlphabetRangePairs&\
    \ ds, const std::vector<unsigned>& a,\n              std::size_t l, std::size_t\
    \ r) {\n    const unsigned k = ds.alphabet_size();\n    std::vector<std::uint64_t>\
    \ count(k), matrix(k*k);\n    std::uint64_t inversion = 0;\n    for (auto i =\
    \ l; i < r; ++i) {\n        ++count[a[i]];\n        for (auto j = i+1; j < r;\
    \ ++j) {\n            ++matrix[a[i]*k+a[j]];\n            inversion += a[i] >\
    \ a[j];\n        }\n    }\n    auto s = ds.query(l,r);\n    assert(s.counts()\
    \ == count && s.inversions() == inversion);\n    for (unsigned i = 0; i < k; ++i)\n\
    \        for (unsigned j = 0; j < k; ++j) assert(s.pairs(i,j) == matrix[i*k+j]);\n\
    }\nint main() {\n    std::mt19937 gen(1273523);\n    for (unsigned t = 0; t <\
    \ 600; ++t) {\n        const unsigned k = 1 + gen()%12;\n        const std::size_t\
    \ n = t % 75;\n        std::vector<unsigned> a(n), mapping(k);\n        for (auto&\
    \ x : a) x = gen()%k;\n        SmallAlphabetRangePairs ds(k,a,1+gen()%17);\n \
    \       for (int iter = 0; iter < 100; ++iter) {\n            auto l = gen()%(n+1),\
    \ r = gen()%(n+1);\n            if (r < l) std::swap(l,r);\n            if (iter%13\
    \ == 0) l = 0, r = n;\n            if (iter%3 == 0) {\n                const auto\
    \ old = ds.query(l,r);\n                const auto saved = old.inversions();\n\
    \                if (iter%9 == 0) {\n                    const unsigned x = gen()%k;\n\
    \                    ds.fill(l,r,x);\n                    std::fill(a.begin()+l,a.begin()+r,x);\n\
    \                } else {\n                    for (auto& x : mapping) x = gen()%k;\n\
    \                    ds.relabel(l,r,mapping);\n                    for (auto i\
    \ = l; i < r; ++i) a[i] = mapping[a[i]];\n                }\n                assert(old.inversions()\
    \ == saved);\n            }\n            if (iter%3 == 2) {\n                l\
    \ = gen()%(n+1); r = gen()%(n+1);\n                if (r < l) std::swap(l,r);\n\
    \            }\n            validate(ds,a,l,r);\n        }\n        validate(ds,a,0,n);\n\
    \    }\n\n    std::vector<unsigned> order(64);\n    std::iota(order.rbegin(),order.rend(),0u);\n\
    \    SmallAlphabetRangePairs upper(64,order,9);\n    assert(upper.query(0,64).inversions()\
    \ == 2016);\n    const auto& temporary_counts = upper.query(0,64).counts();\n\
    \    assert(temporary_counts.size() == 64 && temporary_counts[63] == 1);\n   \
    \ upper.relabel(0,64,order);\n    assert(upper.query(0,64).inversions() == 0);\n\
    \    upper.fill(1,63,5);\n    assert(upper.query(0,64).pairs(5,5) == 1891);\n\
    \    try { upper.relabel(0,63,{0}); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    order.front() = 64;\n    try { upper.relabel(0,64,order); assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n    assert(upper.query(0,64).pairs(5,5)\
    \ == 1891);\n\n    const std::size_t n = 200000, middle = n/2;\n    std::vector<unsigned>\
    \ binary(n);\n    std::fill(binary.begin(),binary.begin()+middle,1);\n    SmallAlphabetRangePairs\
    \ big(2,binary);\n    assert(big.query(0,n).inversions() == std::uint64_t(middle)*middle);\n\
    \    big.relabel(0,n,{1,0});\n    assert(big.query(0,n).inversions() == 0);\n\
    \    for (std::size_t i = 0; i < middle; ++i) {\n        // Paired flips compose\
    \ to the identity; query between them on first/last few.\n        const std::size_t\
    \ l = (i*23)%middle, r = n - (i*17)%middle;\n        if (i == 0) validate(big,{0,0},0,2);\n\
    \        big.relabel(l,r,{1,0});\n        if (i < 10) {\n            const auto\
    \ v = big.query(l,r);\n            assert(v.inversions() == std::uint64_t(middle-l)*(r-middle));\n\
    \        }\n        big.relabel(l,r,{1,0});\n    }\n    assert(big.query(0,n).inversions()\
    \ == 0);\n}\n"
  code: "#include \"../daily/data-structure/SmallAlphabetRangePairs.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <numeric>\n#include\
    \ <random>\n#include <vector>\n\nusing eez::daily::SmallAlphabetRangePairs;\n\
    void validate(SmallAlphabetRangePairs& ds, const std::vector<unsigned>& a,\n \
    \             std::size_t l, std::size_t r) {\n    const unsigned k = ds.alphabet_size();\n\
    \    std::vector<std::uint64_t> count(k), matrix(k*k);\n    std::uint64_t inversion\
    \ = 0;\n    for (auto i = l; i < r; ++i) {\n        ++count[a[i]];\n        for\
    \ (auto j = i+1; j < r; ++j) {\n            ++matrix[a[i]*k+a[j]];\n         \
    \   inversion += a[i] > a[j];\n        }\n    }\n    auto s = ds.query(l,r);\n\
    \    assert(s.counts() == count && s.inversions() == inversion);\n    for (unsigned\
    \ i = 0; i < k; ++i)\n        for (unsigned j = 0; j < k; ++j) assert(s.pairs(i,j)\
    \ == matrix[i*k+j]);\n}\nint main() {\n    std::mt19937 gen(1273523);\n    for\
    \ (unsigned t = 0; t < 600; ++t) {\n        const unsigned k = 1 + gen()%12;\n\
    \        const std::size_t n = t % 75;\n        std::vector<unsigned> a(n), mapping(k);\n\
    \        for (auto& x : a) x = gen()%k;\n        SmallAlphabetRangePairs ds(k,a,1+gen()%17);\n\
    \        for (int iter = 0; iter < 100; ++iter) {\n            auto l = gen()%(n+1),\
    \ r = gen()%(n+1);\n            if (r < l) std::swap(l,r);\n            if (iter%13\
    \ == 0) l = 0, r = n;\n            if (iter%3 == 0) {\n                const auto\
    \ old = ds.query(l,r);\n                const auto saved = old.inversions();\n\
    \                if (iter%9 == 0) {\n                    const unsigned x = gen()%k;\n\
    \                    ds.fill(l,r,x);\n                    std::fill(a.begin()+l,a.begin()+r,x);\n\
    \                } else {\n                    for (auto& x : mapping) x = gen()%k;\n\
    \                    ds.relabel(l,r,mapping);\n                    for (auto i\
    \ = l; i < r; ++i) a[i] = mapping[a[i]];\n                }\n                assert(old.inversions()\
    \ == saved);\n            }\n            if (iter%3 == 2) {\n                l\
    \ = gen()%(n+1); r = gen()%(n+1);\n                if (r < l) std::swap(l,r);\n\
    \            }\n            validate(ds,a,l,r);\n        }\n        validate(ds,a,0,n);\n\
    \    }\n\n    std::vector<unsigned> order(64);\n    std::iota(order.rbegin(),order.rend(),0u);\n\
    \    SmallAlphabetRangePairs upper(64,order,9);\n    assert(upper.query(0,64).inversions()\
    \ == 2016);\n    const auto& temporary_counts = upper.query(0,64).counts();\n\
    \    assert(temporary_counts.size() == 64 && temporary_counts[63] == 1);\n   \
    \ upper.relabel(0,64,order);\n    assert(upper.query(0,64).inversions() == 0);\n\
    \    upper.fill(1,63,5);\n    assert(upper.query(0,64).pairs(5,5) == 1891);\n\
    \    try { upper.relabel(0,63,{0}); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    order.front() = 64;\n    try { upper.relabel(0,64,order); assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n    assert(upper.query(0,64).pairs(5,5)\
    \ == 1891);\n\n    const std::size_t n = 200000, middle = n/2;\n    std::vector<unsigned>\
    \ binary(n);\n    std::fill(binary.begin(),binary.begin()+middle,1);\n    SmallAlphabetRangePairs\
    \ big(2,binary);\n    assert(big.query(0,n).inversions() == std::uint64_t(middle)*middle);\n\
    \    big.relabel(0,n,{1,0});\n    assert(big.query(0,n).inversions() == 0);\n\
    \    for (std::size_t i = 0; i < middle; ++i) {\n        // Paired flips compose\
    \ to the identity; query between them on first/last few.\n        const std::size_t\
    \ l = (i*23)%middle, r = n - (i*17)%middle;\n        if (i == 0) validate(big,{0,0},0,2);\n\
    \        big.relabel(l,r,{1,0});\n        if (i < 10) {\n            const auto\
    \ v = big.query(l,r);\n            assert(v.inversions() == std::uint64_t(middle-l)*(r-middle));\n\
    \        }\n        big.relabel(l,r,{1,0});\n    }\n    assert(big.query(0,n).inversions()\
    \ == 0);\n}\n"
  dependsOn:
  - daily/data-structure/SmallAlphabetRangePairs.hpp
  isVerificationFile: false
  path: tests/daily_small_alphabet_range_pairs.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_small_alphabet_range_pairs.cpp
layout: document
redirect_from:
- /library/tests/daily_small_alphabet_range_pairs.cpp
- /library/tests/daily_small_alphabet_range_pairs.cpp.html
title: tests/daily_small_alphabet_range_pairs.cpp
---
