---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_edits_and_ladders.cpp
    title: tests/daily_text_edits_and_ladders.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DynamicStringHash.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicStringHash.hpp
  bundledCode: "#line 2 \"daily/string/DynamicStringHash.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DynamicStringHash.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/string/DynamicStringHash.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#line 7 \"daily/string/DynamicStringHash.hpp\"\
    \n#include <cstdint>\n#line 9 \"daily/string/DynamicStringHash.hpp\"\n#include\
    \ <memory>\n#line 11 \"daily/string/DynamicStringHash.hpp\"\n#include <string_view>\n\
    #line 13 \"daily/string/DynamicStringHash.hpp\"\n\nnamespace eez::daily {\n\n\
    class DynamicStringHash {\npublic:\n    using Residues = std::array<std::uint64_t,\
    \ 2>;\n    static constexpr Residues moduli{1000000007, 1000000009};\n    struct\
    \ Hash {\n        std::size_t length = 0;\n        Residues value{};\n       \
    \ friend bool operator==(const Hash&, const Hash&) = default;\n    };\n    struct\
    \ Summary { Hash forward, reverse; };\nprivate:\n    static constexpr Residues\
    \ default_base{911382323, 972663749};\n    struct Join {\n        std::shared_ptr<const\
    \ std::vector<Residues>> power;\n        Hash merge(Hash a, Hash b) const {\n\
    \            for (unsigned k = 0; k < 2; ++k)\n                a.value[k] = (a.value[k]\
    \ * (*power)[b.length][k] + b.value[k]) % moduli[k];\n            a.length +=\
    \ b.length;\n            return a;\n        }\n        Summary operator()(Summary\
    \ a, Summary b) const {\n            return {merge(a.forward, b.forward), merge(b.reverse,\
    \ a.reverse)};\n        }\n    };\n    static Summary item(unsigned char x) {\n\
    \        const std::uint64_t c = std::uint64_t(x) + 1;\n        const Hash h{1,\
    \ {c, c}};\n        return {h, h};\n    }\n    static std::vector<Summary> leaves(std::string_view\
    \ text) {\n        std::vector<Summary> a;\n        a.reserve(text.size());\n\
    \        for (unsigned char x : text) a.push_back(item(x));\n        return a;\n\
    \    }\n    static Join join(std::size_t n, Residues b) {\n        for (unsigned\
    \ k = 0; k < 2; ++k)\n            if (b[k] < 2 || b[k] > moduli[k] - 2) throw\
    \ std::invalid_argument(\"rolling hash base out of range\");\n        if (n ==\
    \ std::numeric_limits<std::size_t>::max()) throw std::length_error(\"hash length\
    \ overflow\");\n        auto p = std::make_shared<std::vector<Residues>>(n + 1);\n\
    \        (*p)[0] = {1, 1};\n        for (std::size_t i = 1; i <= n; ++i)\n   \
    \         for (unsigned k = 0; k < 2; ++k) (*p)[i][k] = (*p)[i - 1][k] * b[k]\
    \ % moduli[k];\n        return {p};\n    }\n    SegmentTree<Summary, Join> tree_;\n\
    \    void check(std::size_t l, std::size_t r) const {\n        if (l > r || r\
    \ > size()) throw std::out_of_range(\"string hash range\");\n    }\npublic:\n\
    \    explicit DynamicStringHash(std::string_view s, Residues bases = default_base)\n\
    \        : tree_(leaves(s), Summary{}, join(s.size(), bases)) {}\n    std::size_t\
    \ size() const { return tree_.size(); }\n    unsigned char get(std::size_t pos)\
    \ const { return static_cast<unsigned char>(tree_.get(pos).forward.value[0] -\
    \ 1); }\n    void set(std::size_t pos, unsigned char value) { tree_.set(pos, item(value));\
    \ }\n    Summary query(std::size_t l, std::size_t r) const { return tree_.fold(l,\
    \ r); }\n    bool probably_equal(std::size_t l, std::size_t r, std::size_t a,\
    \ std::size_t b) const {\n        return query(l, r).forward == query(a, b).forward;\n\
    \    }\n    bool probably_palindrome(std::size_t l, std::size_t r) const {\n \
    \       const auto h = query(l, r);\n        return h.forward == h.reverse;\n\
    \    }\n    std::size_t probable_lcp(std::size_t l, std::size_t r, std::size_t\
    \ a, std::size_t b) const {\n        check(l, r); check(a, b);\n        std::size_t\
    \ lo = 0, hi = std::min(r - l, b - a);\n        while (lo < hi) {\n          \
    \  const auto mid = lo + (hi - lo) / 2 + 1;\n            if (probably_equal(l,\
    \ l + mid, a, a + mid)) lo = mid;\n            else hi = mid - 1;\n        }\n\
    \        return lo;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicStringHash.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DynamicStringHash.hpp.html\n\
    #include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <memory>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass DynamicStringHash {\npublic:\n    using Residues\
    \ = std::array<std::uint64_t, 2>;\n    static constexpr Residues moduli{1000000007,\
    \ 1000000009};\n    struct Hash {\n        std::size_t length = 0;\n        Residues\
    \ value{};\n        friend bool operator==(const Hash&, const Hash&) = default;\n\
    \    };\n    struct Summary { Hash forward, reverse; };\nprivate:\n    static\
    \ constexpr Residues default_base{911382323, 972663749};\n    struct Join {\n\
    \        std::shared_ptr<const std::vector<Residues>> power;\n        Hash merge(Hash\
    \ a, Hash b) const {\n            for (unsigned k = 0; k < 2; ++k)\n         \
    \       a.value[k] = (a.value[k] * (*power)[b.length][k] + b.value[k]) % moduli[k];\n\
    \            a.length += b.length;\n            return a;\n        }\n       \
    \ Summary operator()(Summary a, Summary b) const {\n            return {merge(a.forward,\
    \ b.forward), merge(b.reverse, a.reverse)};\n        }\n    };\n    static Summary\
    \ item(unsigned char x) {\n        const std::uint64_t c = std::uint64_t(x) +\
    \ 1;\n        const Hash h{1, {c, c}};\n        return {h, h};\n    }\n    static\
    \ std::vector<Summary> leaves(std::string_view text) {\n        std::vector<Summary>\
    \ a;\n        a.reserve(text.size());\n        for (unsigned char x : text) a.push_back(item(x));\n\
    \        return a;\n    }\n    static Join join(std::size_t n, Residues b) {\n\
    \        for (unsigned k = 0; k < 2; ++k)\n            if (b[k] < 2 || b[k] >\
    \ moduli[k] - 2) throw std::invalid_argument(\"rolling hash base out of range\"\
    );\n        if (n == std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    hash length overflow\");\n        auto p = std::make_shared<std::vector<Residues>>(n\
    \ + 1);\n        (*p)[0] = {1, 1};\n        for (std::size_t i = 1; i <= n; ++i)\n\
    \            for (unsigned k = 0; k < 2; ++k) (*p)[i][k] = (*p)[i - 1][k] * b[k]\
    \ % moduli[k];\n        return {p};\n    }\n    SegmentTree<Summary, Join> tree_;\n\
    \    void check(std::size_t l, std::size_t r) const {\n        if (l > r || r\
    \ > size()) throw std::out_of_range(\"string hash range\");\n    }\npublic:\n\
    \    explicit DynamicStringHash(std::string_view s, Residues bases = default_base)\n\
    \        : tree_(leaves(s), Summary{}, join(s.size(), bases)) {}\n    std::size_t\
    \ size() const { return tree_.size(); }\n    unsigned char get(std::size_t pos)\
    \ const { return static_cast<unsigned char>(tree_.get(pos).forward.value[0] -\
    \ 1); }\n    void set(std::size_t pos, unsigned char value) { tree_.set(pos, item(value));\
    \ }\n    Summary query(std::size_t l, std::size_t r) const { return tree_.fold(l,\
    \ r); }\n    bool probably_equal(std::size_t l, std::size_t r, std::size_t a,\
    \ std::size_t b) const {\n        return query(l, r).forward == query(a, b).forward;\n\
    \    }\n    bool probably_palindrome(std::size_t l, std::size_t r) const {\n \
    \       const auto h = query(l, r);\n        return h.forward == h.reverse;\n\
    \    }\n    std::size_t probable_lcp(std::size_t l, std::size_t r, std::size_t\
    \ a, std::size_t b) const {\n        check(l, r); check(a, b);\n        std::size_t\
    \ lo = 0, hi = std::min(r - l, b - a);\n        while (lo < hi) {\n          \
    \  const auto mid = lo + (hi - lo) / 2 + 1;\n            if (probably_equal(l,\
    \ l + mid, a, a + mid)) lo = mid;\n            else hi = mid - 1;\n        }\n\
    \        return lo;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/string/DynamicStringHash.hpp
  requiredBy:
  - tests/daily_text_edits_and_ladders.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DynamicStringHash.hpp
layout: document
title: "1\u6587\u5B57\u66F4\u65B0\u3068\u53CC\u65B9\u5411\u533A\u9593\u30CF\u30C3\u30B7\
  \u30E5"
---

## 問題

1バイトずつ更新される固定長の列に対して、区間の双方向ハッシュを求め、等しさ・回文性・共通接頭辞長を推定する。

## API

- `eez::daily::DynamicStringHash(s,bases)`：法 $10^9+7$ と $10^9+9$ で前処理する。基数を指定する場合、各法 $p$ に対して $2\le b\le p-2$ が必要で、違反には `invalid_argument`。
- `get(i)`・`set(i,byte)` の添字は0始まりで、値は `unsigned char`。`size()` はバイト長。
- `query(l,r)`：半開区間の `forward` と `reverse` のハッシュ。それぞれ長さと2つの剰余を含む。
- `probably_equal(l,r,a,b)` と `probably_palindrome(l,r)`：半開区間どうしの一致、または回文性を推定する。長さが異なれば一致しない。
- `probable_lcp(l,r,a,b)`：2つの半開区間の共通接頭辞の長さを推定する。結果は短い区間の長さ以下で、いずれかが空なら0。不正な区間・添字には `out_of_range`。
- 基数は既定でも固定値で、敵対的入力に対する誤り確率は保証しない。ハッシュが異なれば不一致は確実だが、同じ場合は衝突しうる。異なる索引のハッシュを直接比較する場合は両方の基数を一致させる。暗号用途や厳密照合には使わない。

~~~cpp
#include "daily/string/DynamicStringHash.hpp"
#include <cassert>
int main() {
    eez::daily::DynamicStringHash index("abac");
    assert(index.probably_palindrome(0, 3));
    index.set(3, 'b');
    assert(index.probable_lcp(0, 2, 2, 4) == 2);
}
~~~

## 計算量

長さ $N$ に対し、構築時間・空間 $O(N)$（空列は定数）。取得 $O(1)$。
更新・区間ハッシュ・等しさ・回文性の照会は $N\ge2$ で $O(\log N)$、$N\le1$ では定数時間。共通接頭辞長は、短い側の長さ $M$ に対し $M\ge2$ なら $O(\log M\log N)$、$M=1$ なら区間ハッシュの比較1回、$M=0$ なら定数時間。
