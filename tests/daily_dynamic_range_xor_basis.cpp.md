---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicRangeXorBasis.hpp
    title: "\u70B9\u66F4\u65B0\u3064\u304D\u533A\u9593\u90E8\u5206\u96C6\u5408 XOR\
      \ \u57FA\u5E95"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicRangeXorBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeXorBasis.hpp.html\n\
    #include <array>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral UInt>\n\
    requires (!std::same_as<UInt, bool>)\nclass DynamicRangeXorBasis {\n    static\
    \ constexpr int W = std::numeric_limits<UInt>::digits;\npublic:\n    class Basis\
    \ {\n        friend class DynamicRangeXorBasis;\n        std::array<UInt, W> pivot_{};\n\
    \        std::size_t length_ = 0;\n        int rank_ = 0;\n\n        void insert(UInt\
    \ x) {\n            while (x) {\n                const int b = std::bit_width(x)\
    \ - 1;\n                if (!pivot_[b]) {\n                    pivot_[b] = x;\n\
    \                    ++rank_;\n                    return;\n                }\n\
    \                x ^= pivot_[b];\n            }\n        }\n\n        void join(const\
    \ Basis& rhs) {\n            if (rank_ == W) return;\n            if (rhs.rank_\
    \ == W) {\n                pivot_ = rhs.pivot_;\n                rank_ = W;\n\
    \                return;\n            }\n            for (const UInt x : rhs.pivot_)\
    \ insert(x);\n        }\n\n    public:\n        int rank() const { return rank_;\
    \ }\n\n        bool contains(UInt x) const {\n            while (x) {\n      \
    \          const int b = std::bit_width(x) - 1;\n                if (!pivot_[b])\
    \ return false;\n                x ^= pivot_[b];\n            }\n            return\
    \ true;\n        }\n\n        // Every reachable target is attained by exactly\
    \ 2^exponent index subsets.\n        std::optional<std::size_t> multiplicity_exponent(UInt\
    \ target, UInt seed = 0) const {\n            if (!contains(static_cast<UInt>(target\
    \ ^ seed))) return std::nullopt;\n            return length_ - rank_;\n      \
    \  }\n\n        UInt minimum(UInt seed = 0) const {\n            for (int b =\
    \ W - 1; b >= 0; --b)\n                if (static_cast<UInt>(seed ^ pivot_[b])\
    \ < seed) seed ^= pivot_[b];\n            return seed;\n        }\n\n        UInt\
    \ maximum(UInt seed = 0) const {\n            for (int b = W - 1; b >= 0; --b)\n\
    \                if (static_cast<UInt>(seed ^ pivot_[b]) > seed) seed ^= pivot_[b];\n\
    \            return seed;\n        }\n\n        // k indexes distinct unsigned\
    \ values of seed XOR subset XOR.\n        std::optional<UInt> kth(UInt k, UInt\
    \ seed = 0) const {\n            if (rank_ < W && (k >> rank_)) return std::nullopt;\n\
    \            int remaining = rank_;\n            for (int b = W - 1; b >= 0; --b)\
    \ if (pivot_[b]) {\n                const bool want = (k >> --remaining) & UInt{1};\n\
    \                if (want != static_cast<bool>((seed >> b) & UInt{1})) seed ^=\
    \ pivot_[b];\n            }\n            return seed;\n        }\n\n        UInt\
    \ count_less(UInt bound, UInt seed = 0) const {\n            UInt answer = 0;\n\
    \            // While higher bits match, a free pivot splits completions equally.\n\
    \            // At a fixed bit, the number of remaining pivots is at most W -\
    \ 1.\n            int remaining = rank_;\n            for (int b = W - 1; b >=\
    \ 0; --b) {\n                const bool wanted = (bound >> b) & UInt{1};\n   \
    \             const bool current = (seed >> b) & UInt{1};\n                if\
    \ (pivot_[b]) {\n                    --remaining;\n                    if (wanted)\
    \ answer += static_cast<UInt>(UInt{1} << remaining);\n                    if (wanted\
    \ != current) seed ^= pivot_[b];\n                } else if (wanted != current)\
    \ {\n                    if (wanted) answer += static_cast<UInt>(UInt{1} << remaining);\n\
    \                    return answer;\n                }\n            }\n      \
    \      return answer;\n        }\n    };\n\n    explicit DynamicRangeXorBasis(std::vector<UInt>\
    \ values, std::size_t block_size = W)\n        : values_(std::move(values)), block_(block_size)\
    \ {\n        if (!block_) throw std::invalid_argument(\"DynamicRangeXorBasis block\
    \ size\");\n        const std::size_t blocks = size() / block_ + (size() % block_\
    \ != 0);\n        while (base_ < blocks) {\n            if (base_ > tree_.max_size()\
    \ / 4) throw std::length_error(\"DynamicRangeXorBasis size\");\n            base_\
    \ *= 2;\n        }\n        tree_.resize(base_ * 2);\n        for (std::size_t\
    \ i = 0; i < blocks; ++i) rebuild(i);\n        for (std::size_t i = base_ - 1;\
    \ i; --i) pull(i);\n    }\n\n    std::size_t size() const { return values_.size();\
    \ }\n    UInt get(std::size_t i) const { return values_.at(i); }\n    void set(std::size_t\
    \ i, UInt x) {\n        if (values_.at(i) == x) return;\n        values_[i] =\
    \ x;\n        const std::size_t block_index = i / block_;\n        rebuild(block_index);\n\
    \        for (std::size_t p = (base_ + block_index) / 2; p; p /= 2) pull(p);\n\
    \    }\n\n    Basis query(std::size_t l, std::size_t r) const {\n        if (l\
    \ > r || r > size()) throw std::out_of_range(\"DynamicRangeXorBasis range\");\n\
    \        Basis ans;\n        const std::size_t first = l / block_ + (l % block_\
    \ != 0);\n        const std::size_t last = r / block_;\n        if (first >= last)\
    \ {\n            for (std::size_t i = l; i < r; ++i) ans.insert(values_[i]);\n\
    \            ans.length_ = r - l;\n            return ans;\n        }\n      \
    \  for (std::size_t i = l; i < first * block_; ++i) ans.insert(values_[i]);\n\
    \        for (std::size_t i = last * block_; i < r; ++i) ans.insert(values_[i]);\n\
    \        for (std::size_t a = first + base_, b = last + base_; a < b; a /= 2,\
    \ b /= 2) {\n            if (a % 2) ans.join(tree_[a++]);\n            if (b %\
    \ 2) ans.join(tree_[--b]);\n        }\n        ans.length_ = r - l;\n        return\
    \ ans;\n    }\n\nprivate:\n    std::vector<UInt> values_;\n    std::size_t block_,\
    \ base_ = 1;\n    std::vector<Basis> tree_;\n\n    void pull(std::size_t p) {\n\
    \        tree_[p] = tree_[2 * p];\n        tree_[p].join(tree_[2 * p + 1]);\n\
    \    }\n\n    void rebuild(std::size_t b) {\n        Basis next;\n        const\
    \ std::size_t l = b * block_;\n        const std::size_t length = (size() - l\
    \ < block_) ? size() - l : block_;\n        for (std::size_t i = l; i < l + length;\
    \ ++i) next.insert(values_[i]);\n        tree_[base_ + b] = next;\n    }\n};\n\
    \n} // namespace eez::daily\n#line 2 \"tests/daily_dynamic_range_xor_basis.cpp\"\
    \n\n#include <algorithm>\n#line 5 \"tests/daily_dynamic_range_xor_basis.cpp\"\n\
    #include <cassert>\n#include <cstdint>\n#line 8 \"tests/daily_dynamic_range_xor_basis.cpp\"\
    \n#include <random>\n#line 10 \"tests/daily_dynamic_range_xor_basis.cpp\"\n\n\
    using eez::daily::DynamicRangeXorBasis;\nint main() {\n    using Small = std::uint8_t;\n\
    \    std::mt19937 gen(70135811);\n    for (unsigned run = 0; run < 500; ++run)\
    \ {\n        const std::size_t n = run % 65;\n        const std::size_t block\
    \ = 1 + gen() % 17;\n        std::vector<Small> a(n);\n        const unsigned\
    \ alphabet = 1u << (run % 9);\n        for (auto& x : a) x = gen() % alphabet;\n\
    \        DynamicRangeXorBasis<Small> ds(a, block);\n        for (int iteration\
    \ = 0; iteration < 90; ++iteration) {\n            if (n && gen() % 3 == 0) {\n\
    \                const auto i = gen() % n;\n                ds.set(i, a[i] = gen()\
    \ % alphabet);\n                assert(ds.get(i) == a[i]);\n            }\n  \
    \          std::size_t l = gen() % (n + 1), r = gen() % (n + 1);\n           \
    \ if (l > r) std::swap(l, r);\n            if (iteration % 3 == 0) r = std::min(r,\
    \ l + 9);\n            const Small seed = gen();\n            const auto result\
    \ = ds.query(l, r);\n            std::array<std::uint64_t, 256> dp{};\n      \
    \      dp[seed] = 1;\n            for (std::size_t i = l; i < r; ++i) {\n    \
    \            const auto before = dp;\n                for (unsigned v = 0; v <\
    \ dp.size(); ++v) {\n                    // For long intervals propagate existence\
    \ only to avoid count overflow.\n                    dp[v] = (r - l < 63) ? before[v]\
    \ + before[v ^ a[i]]\n                                         : bool(before[v]\
    \ || before[v ^ a[i]]);\n                }\n            }\n            unsigned\
    \ k = 0;\n            for (unsigned v = 0; v < dp.size(); ++v) {\n           \
    \     assert(result.count_less(v, seed) == k);\n                assert(result.contains(v\
    \ ^ seed) == (dp[v] != 0));\n                auto exponent = result.multiplicity_exponent(v,\
    \ seed);\n                assert(bool(exponent) == (dp[v] != 0));\n          \
    \      if (dp[v]) {\n                    assert(*exponent == r - l - result.rank());\n\
    \                    if (r - l < 63) assert(dp[v] == (std::uint64_t{1} << *exponent));\n\
    \                    assert(result.kth(k++, seed) == v);\n                }\n\
    \            }\n            assert(k == (1u << result.rank()));\n            if\
    \ (k < 256) assert(!result.kth(k, seed));\n            assert(result.minimum(seed)\
    \ == result.kth(0, seed));\n            assert(result.maximum(seed) == result.kth(k\
    \ - 1, seed));\n        }\n    }\n    using Wide = std::uint64_t;\n    constexpr\
    \ Wide top = std::numeric_limits<Wide>::max();\n    std::vector<Wide> powers(64);\n\
    \    for (int b = 0; b < 64; ++b) powers[b] = Wide{1} << b;\n    DynamicRangeXorBasis<Wide>\
    \ full(powers, 7);\n    auto all = full.query(0, 64);\n    for (Wide x : std::array<Wide,\
    \ 7>{0, 1, 2, top / 2, top / 2 + 1, top - 1, top}) {\n        assert(all.kth(x,\
    \ top) == x);\n        assert(all.count_less(x, top) == x);\n    }\n    full.set(63,\
    \ 1);\n    all = full.query(0, 64);\n    assert(all.rank() == 63 && all.kth(0,\
    \ top) == top / 2 + 1);\n    assert(all.count_less(top, top) == top / 2 && all.multiplicity_exponent(top,\
    \ top) == 1);\n    assert(all.count_less(top / 2, top) == 0);\n    assert(!all.kth(top\
    \ / 2 + 1));\n    const DynamicRangeXorBasis<Wide> huge_block(powers, std::numeric_limits<std::size_t>::max());\n\
    \    assert(huge_block.query(1, 64).rank() == 63);\n    const DynamicRangeXorBasis<std::uint16_t>\
    \ narrow({65535}, 1);\n    assert(narrow.query(0, 1).maximum() == 65535);\n  \
    \  const DynamicRangeXorBasis<Wide> empty({});\n    assert(empty.query(0, 0).kth(0,\
    \ top) == top);\n    try {\n        (void)empty.query(1, 1);\n        assert(false);\n\
    \    } catch (const std::out_of_range&) {}\n    try {\n        full.set(64, 12);\n\
    \        assert(false);\n    } catch (const std::out_of_range&) {}\n    try {\n\
    \        (void)DynamicRangeXorBasis<Wide>({}, 0);\n        assert(false);\n  \
    \  } catch (const std::invalid_argument&) {}\n\n    std::vector<Wide> large(120000,\
    \ 0);\n    for (int b = 0; b < 64; ++b) large[1000 * b] = Wide{1} << b;\n    DynamicRangeXorBasis<Wide>\
    \ long_range(std::move(large));\n    assert(long_range.query(0, 120000).maximum()\
    \ == top);\n    long_range.set(63000, 0);\n    assert(long_range.query(0, 120000).maximum()\
    \ == top / 2);\n}\n"
  code: "#include \"../daily/data-structure/DynamicRangeXorBasis.hpp\"\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <random>\n#include <vector>\n\nusing eez::daily::DynamicRangeXorBasis;\n\
    int main() {\n    using Small = std::uint8_t;\n    std::mt19937 gen(70135811);\n\
    \    for (unsigned run = 0; run < 500; ++run) {\n        const std::size_t n =\
    \ run % 65;\n        const std::size_t block = 1 + gen() % 17;\n        std::vector<Small>\
    \ a(n);\n        const unsigned alphabet = 1u << (run % 9);\n        for (auto&\
    \ x : a) x = gen() % alphabet;\n        DynamicRangeXorBasis<Small> ds(a, block);\n\
    \        for (int iteration = 0; iteration < 90; ++iteration) {\n            if\
    \ (n && gen() % 3 == 0) {\n                const auto i = gen() % n;\n       \
    \         ds.set(i, a[i] = gen() % alphabet);\n                assert(ds.get(i)\
    \ == a[i]);\n            }\n            std::size_t l = gen() % (n + 1), r = gen()\
    \ % (n + 1);\n            if (l > r) std::swap(l, r);\n            if (iteration\
    \ % 3 == 0) r = std::min(r, l + 9);\n            const Small seed = gen();\n \
    \           const auto result = ds.query(l, r);\n            std::array<std::uint64_t,\
    \ 256> dp{};\n            dp[seed] = 1;\n            for (std::size_t i = l; i\
    \ < r; ++i) {\n                const auto before = dp;\n                for (unsigned\
    \ v = 0; v < dp.size(); ++v) {\n                    // For long intervals propagate\
    \ existence only to avoid count overflow.\n                    dp[v] = (r - l\
    \ < 63) ? before[v] + before[v ^ a[i]]\n                                     \
    \    : bool(before[v] || before[v ^ a[i]]);\n                }\n            }\n\
    \            unsigned k = 0;\n            for (unsigned v = 0; v < dp.size();\
    \ ++v) {\n                assert(result.count_less(v, seed) == k);\n         \
    \       assert(result.contains(v ^ seed) == (dp[v] != 0));\n                auto\
    \ exponent = result.multiplicity_exponent(v, seed);\n                assert(bool(exponent)\
    \ == (dp[v] != 0));\n                if (dp[v]) {\n                    assert(*exponent\
    \ == r - l - result.rank());\n                    if (r - l < 63) assert(dp[v]\
    \ == (std::uint64_t{1} << *exponent));\n                    assert(result.kth(k++,\
    \ seed) == v);\n                }\n            }\n            assert(k == (1u\
    \ << result.rank()));\n            if (k < 256) assert(!result.kth(k, seed));\n\
    \            assert(result.minimum(seed) == result.kth(0, seed));\n          \
    \  assert(result.maximum(seed) == result.kth(k - 1, seed));\n        }\n    }\n\
    \    using Wide = std::uint64_t;\n    constexpr Wide top = std::numeric_limits<Wide>::max();\n\
    \    std::vector<Wide> powers(64);\n    for (int b = 0; b < 64; ++b) powers[b]\
    \ = Wide{1} << b;\n    DynamicRangeXorBasis<Wide> full(powers, 7);\n    auto all\
    \ = full.query(0, 64);\n    for (Wide x : std::array<Wide, 7>{0, 1, 2, top / 2,\
    \ top / 2 + 1, top - 1, top}) {\n        assert(all.kth(x, top) == x);\n     \
    \   assert(all.count_less(x, top) == x);\n    }\n    full.set(63, 1);\n    all\
    \ = full.query(0, 64);\n    assert(all.rank() == 63 && all.kth(0, top) == top\
    \ / 2 + 1);\n    assert(all.count_less(top, top) == top / 2 && all.multiplicity_exponent(top,\
    \ top) == 1);\n    assert(all.count_less(top / 2, top) == 0);\n    assert(!all.kth(top\
    \ / 2 + 1));\n    const DynamicRangeXorBasis<Wide> huge_block(powers, std::numeric_limits<std::size_t>::max());\n\
    \    assert(huge_block.query(1, 64).rank() == 63);\n    const DynamicRangeXorBasis<std::uint16_t>\
    \ narrow({65535}, 1);\n    assert(narrow.query(0, 1).maximum() == 65535);\n  \
    \  const DynamicRangeXorBasis<Wide> empty({});\n    assert(empty.query(0, 0).kth(0,\
    \ top) == top);\n    try {\n        (void)empty.query(1, 1);\n        assert(false);\n\
    \    } catch (const std::out_of_range&) {}\n    try {\n        full.set(64, 12);\n\
    \        assert(false);\n    } catch (const std::out_of_range&) {}\n    try {\n\
    \        (void)DynamicRangeXorBasis<Wide>({}, 0);\n        assert(false);\n  \
    \  } catch (const std::invalid_argument&) {}\n\n    std::vector<Wide> large(120000,\
    \ 0);\n    for (int b = 0; b < 64; ++b) large[1000 * b] = Wide{1} << b;\n    DynamicRangeXorBasis<Wide>\
    \ long_range(std::move(large));\n    assert(long_range.query(0, 120000).maximum()\
    \ == top);\n    long_range.set(63000, 0);\n    assert(long_range.query(0, 120000).maximum()\
    \ == top / 2);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicRangeXorBasis.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_range_xor_basis.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_range_xor_basis.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_range_xor_basis.cpp
- /library/tests/daily_dynamic_range_xor_basis.cpp.html
title: tests/daily_dynamic_range_xor_basis.cpp
---
