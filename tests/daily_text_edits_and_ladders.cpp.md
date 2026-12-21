---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: daily/string/DynamicStringHash.hpp
    title: "1\u6587\u5B57\u66F4\u65B0\u3068\u53CC\u65B9\u5411\u533A\u9593\u30CF\u30C3\
      \u30B7\u30E5"
  - icon: ':warning:'
    path: daily/string/GlobMatcher.hpp
    title: "\u4EFB\u610F\u9577\u306E\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u3092\
      \u542B\u3080glob\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/SubsequenceOccurrenceRank.hpp
    title: "\u90E8\u5206\u5217\u306E\u57CB\u3081\u8FBC\u307F\u306E\u500B\u6570\u30FB\
      \u8F9E\u66F8\u9806\u9806\u4F4D\u30FB\u9806\u4F4D\u9078\u629E"
  - icon: ':warning:'
    path: daily/string/WordLadderIndex.hpp
    title: "\u8F9E\u66F8\u5185\u30671\u6587\u5B57\u305A\u3064\u7F6E\u63DB\u3059\u308B\
      \u6700\u77ED\u7D4C\u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \        return lo;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/GlobMatcher.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/GlobMatcher.hpp.html\n#line\
    \ 10 \"daily/string/GlobMatcher.hpp\"\n\nnamespace eez::daily {\n\nclass GlobMatcher\
    \ {\n    using U = std::uint64_t;\n    std::vector<U> star_, any_;\n    std::array<std::vector<U>,\
    \ 256> literal_;\n    std::size_t m_;\n    void close(std::vector<U>& state) const\
    \ {\n        U carry = 0;\n        // No adjacent stars, so one epsilon step suffices.\n\
    \        for (std::size_t w = 0; w < state.size(); ++w) {\n            const U\
    \ take = state[w] & star_[w];\n            state[w] |= (take << 1) | carry;\n\
    \            carry = take >> 63;\n        }\n    }\n    template<class Visit>\n\
    \    void scan(std::string_view text, Visit visit) const {\n        std::vector<U>\
    \ state(star_.size()), next(state.size());\n        state[0] = 1;\n        close(state);\n\
    \        const auto accept = [&] { return bool((state[m_ / 64] >> (m_ % 64)) &\
    \ 1); };\n        visit(0, accept());\n        std::size_t len = 0;\n        for\
    \ (unsigned char c : text) {\n            U carry = 0;\n            const auto&\
    \ literal = literal_[c];\n            for (std::size_t w = 0; w < state.size();\
    \ ++w) {\n                const U x = state[w] & (any_[w] | (literal.empty() ?\
    \ 0 : literal[w]));\n                next[w] = (state[w] & star_[w]) | (x << 1)\
    \ | carry;\n                carry = x >> 63;\n            }\n            close(next);\n\
    \            state.swap(next);\n            visit(++len, accept());\n        }\n\
    \    }\npublic:\n    // ? matches one byte, * any byte sequence, backslash quotes\
    \ one byte.\n    explicit GlobMatcher(std::string_view pattern) {\n        enum\
    \ Kind { literal, one, many };\n        std::vector<std::pair<Kind, unsigned char>>\
    \ tokens;\n        for (std::size_t i = 0; i < pattern.size(); ++i) {\n      \
    \      const auto c = static_cast<unsigned char>(pattern[i]);\n            if\
    \ (c == '\\\\') {\n                if (++i == pattern.size()) throw std::invalid_argument(\"\
    dangling glob escape\");\n                tokens.emplace_back(literal, static_cast<unsigned\
    \ char>(pattern[i]));\n            } else if (c == '?') tokens.emplace_back(one,\
    \ c);\n            else if (c == '*') {\n                if (tokens.empty() ||\
    \ tokens.back().first != many) tokens.emplace_back(many, c);\n            } else\
    \ tokens.emplace_back(literal, c);\n        }\n        m_ = tokens.size();\n \
    \       const auto words = m_ / 64 + 1;\n        star_.resize(words);\n      \
    \  any_.resize(words);\n        for (std::size_t i = 0; i < m_; ++i) {\n     \
    \       const auto [kind, c] = tokens[i];\n            auto& mask = kind == many\
    \ ? star_ : kind == one ? any_ : literal_[c];\n            if (mask.empty()) mask.resize(words);\n\
    \            mask[i / 64] |= U{1} << (i % 64);\n        }\n    }\n    bool matches(std::string_view\
    \ text) const {\n        bool exact = false;\n        scan(text, [&](std::size_t,\
    \ bool matched) { exact = matched; });\n        return exact;\n    }\n    std::vector<std::size_t>\
    \ prefix_lengths(std::string_view text) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t i, bool matched) { if (matched)\
    \ result.push_back(i); });\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/SubsequenceOccurrenceRank.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceOccurrenceRank.hpp.html\n\
    #line 6 \"daily/string/SubsequenceOccurrenceRank.hpp\"\n#include <optional>\n\
    #include <span>\n#line 9 \"daily/string/SubsequenceOccurrenceRank.hpp\"\n#include\
    \ <string>\n#line 12 \"daily/string/SubsequenceOccurrenceRank.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass SubsequenceOccurrenceRank {\npublic:\n    struct Count\
    \ {\n        std::uint64_t value = 0;\n        bool overflow = false;\n      \
    \  friend bool operator==(Count, Count) = default;\n    };\nprivate:\n    static\
    \ Count add(Count a, Count b) {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.overflow || b.overflow || b.value > max - a.value) return {max,\
    \ true};\n        return {a.value + b.value, false};\n    }\n    std::string text_,\
    \ pattern_;\n    std::vector<Count> ways_;\n    const Count& at(std::size_t i,\
    \ std::size_t j) const { return ways_[i * (pattern_.size() + 1) + j]; }\npublic:\n\
    \    SubsequenceOccurrenceRank(std::string_view text, std::string_view pattern)\n\
    \        : text_(text), pattern_(pattern) {\n        const auto n = text_.size(),\
    \ m = pattern_.size();\n        if (n + 1 > ways_.max_size() / (m + 1))\n    \
    \        throw std::length_error(\"subsequence rank table too large\");\n    \
    \    ways_.resize((n + 1) * (m + 1));\n        for (std::size_t i = n + 1; i--\
    \ > 0;) {\n            ways_[i * (m + 1) + m] = {1, false};\n            if (i\
    \ == n) continue;\n            for (std::size_t j = m; j-- > 0;) {\n         \
    \       auto x = at(i + 1, j);\n                if (text_[i] == pattern_[j]) x\
    \ = add(x, at(i + 1, j + 1));\n                ways_[i * (m + 1) + j] = x;\n \
    \           }\n        }\n    }\n    Count count_suffix(std::size_t text_start\
    \ = 0, std::size_t pattern_start = 0) const {\n        if (text_start > text_.size()\
    \ || pattern_start > pattern_.size())\n            throw std::out_of_range(\"\
    subsequence suffix range\");\n        return at(text_start, pattern_start);\n\
    \    }\n    std::optional<std::vector<std::size_t>> kth(std::uint64_t rank) const\
    \ {\n        const auto n = text_.size(), m = pattern_.size();\n        const\
    \ auto c = at(0, 0);\n        if (!c.overflow && rank >= c.value) return std::nullopt;\n\
    \        std::vector<std::size_t> result;\n        result.reserve(m);\n      \
    \  for (std::size_t i = 0, j = 0; i < n && j < m; ++i) if (text_[i] == pattern_[j])\
    \ {\n            const auto go = at(i + 1, j + 1);\n            if (go.overflow\
    \ || rank < go.value) { result.push_back(i); ++j; }\n            else rank -=\
    \ go.value;\n        }\n        return result;\n    }\n    std::optional<Count>\
    \ rank(std::span<const std::size_t> positions) const {\n        if (positions.size()\
    \ != pattern_.size()) return std::nullopt;\n        Count out;\n        for (std::size_t\
    \ i = 0, j = 0; j < positions.size(); ++j) {\n            const auto end = positions[j];\n\
    \            if (end < i || end >= text_.size() || text_[end] != pattern_[j])\
    \ return std::nullopt;\n            for (; i < end; ++i) if (text_[i] == pattern_[j])\
    \ out = add(out, at(i + 1, j + 1));\n            ++i;\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/WordLadderIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/WordLadderIndex.hpp.html\n\
    #line 5 \"daily/string/WordLadderIndex.hpp\"\n#include <functional>\n#line 11\
    \ \"daily/string/WordLadderIndex.hpp\"\n#include <unordered_map>\n#line 13 \"\
    daily/string/WordLadderIndex.hpp\"\n\nnamespace eez::daily {\n\nclass WordLadderIndex\
    \ {\n    struct Key {\n        std::size_t a, b;\n        bool operator==(const\
    \ Key&) const = default;\n    };\n    struct Hash {\n        std::size_t operator()(Key\
    \ k) const {\n            return std::hash<std::size_t>{}(k.a) ^\n           \
    \     (std::hash<std::size_t>{}(k.b) + std::size_t(0x9e3779b9u) + (k.a << 6) +\
    \ (k.a >> 2));\n        }\n    };\n    std::vector<std::size_t> vertex_, id_;\n\
    \    std::vector<std::vector<std::size_t>> edges_, buckets_;\npublic:\n    explicit\
    \ WordLadderIndex(std::span<const std::string_view> words) {\n        if (words.empty())\
    \ return;\n        const auto len = words.front().size();\n        if (len ==\
    \ std::numeric_limits<std::size_t>::max()) throw std::length_error(\"word length\
    \ overflow\");\n        std::unordered_map<Key, std::size_t, Hash> trie, bucket_id;\n\
    \        std::unordered_map<std::size_t, std::size_t> unique;\n        std::vector<std::size_t>\
    \ pre(len + 1), suf(len + 1);\n        const auto append = [&](std::size_t v,\
    \ unsigned char c) {\n            return trie.try_emplace(Key{v, c}, trie.size()\
    \ + 2).first->second;\n        };\n        vertex_.reserve(words.size());\n  \
    \      for (std::size_t i = 0; i < words.size(); ++i) {\n            const auto\
    \ word = words[i];\n            if (word.size() != len) throw std::invalid_argument(\"\
    word ladder lengths differ\");\n            pre[0] = 0;\n            for (std::size_t\
    \ j = 0; j < len; ++j)\n                pre[j + 1] = append(pre[j], static_cast<unsigned\
    \ char>(word[j]));\n            const auto [it, fresh] = unique.try_emplace(pre[len],\
    \ id_.size());\n            const auto v = it->second;\n            vertex_.push_back(v);\n\
    \            if (!fresh) continue;\n            id_.push_back(i);\n          \
    \  edges_.emplace_back();\n            edges_.back().reserve(len);\n         \
    \   suf[len] = 1;\n            for (std::size_t j = len; j > 0; --j)\n       \
    \         suf[j - 1] = append(suf[j], static_cast<unsigned char>(word[j - 1]));\n\
    \            for (std::size_t j = 0; j < len; ++j) {\n                const auto\
    \ [itb, new_bucket] = bucket_id.try_emplace(Key{pre[j], suf[j + 1]}, buckets_.size());\n\
    \                const auto b = itb->second;\n                if (new_bucket)\
    \ buckets_.emplace_back();\n                buckets_[b].push_back(v);\n      \
    \          edges_.back().push_back(b);\n            }\n        }\n    }\n    std::optional<std::vector<std::size_t>>\
    \ shortest_path(std::size_t start, std::size_t target) const {\n        const\
    \ auto s = vertex_.at(start), t = vertex_.at(target), n = id_.size();\n      \
    \  if (s == t) return std::vector<std::size_t>{start};\n        std::vector<std::size_t>\
    \ parent(n, n), q{s};\n        std::vector<bool> used(buckets_.size());\n    \
    \    parent[s] = s;\n        for (std::size_t i = 0; i < q.size() && parent[t]\
    \ == n; ++i) {\n            const auto v = q[i];\n            for (auto b : edges_[v])\
    \ if (!used[b]) {\n                used[b] = true;\n                for (auto\
    \ w : buckets_[b]) if (parent[w] == n) {\n                    parent[w] = v;\n\
    \                    q.push_back(w);\n                }\n            }\n     \
    \   }\n        if (parent[t] == n) return std::nullopt;\n        std::vector<std::size_t>\
    \ result{target};\n        for (auto v = parent[t]; v != s; v = parent[v]) result.push_back(id_[v]);\n\
    \        result.push_back(start);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"tests/daily_text_edits_and_ladders.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_text_edits_and_ladders.cpp\"\n#include\
    \ <numeric>\n#line 12 \"tests/daily_text_edits_and_ladders.cpp\"\n#include <random>\n\
    #line 18 \"tests/daily_text_edits_and_ladders.cpp\"\nusing namespace eez::daily;\n\
    \nstatic std::string word(std::mt19937& g, unsigned n, unsigned alphabet, unsigned\
    \ base = 0) {\n    std::string s(n, '\\0');\n    for (auto& c : s) c = char(base\
    \ + g() % alphabet);\n    return s;\n}\nstatic std::vector<std::size_t> glob_oracle(std::string_view\
    \ text,\n                                           const std::vector<std::pair<char,\
    \ unsigned char>>& tokens) {\n    std::vector<bool> a(text.size() + 1), b(a.size());\n\
    \    a[0] = true;\n    for (const auto& [kind, c] : tokens) {\n        b[0] =\
    \ kind == '*' && a[0];\n        for (std::size_t i = 1; i < a.size(); ++i)\n \
    \           if (kind == '*') b[i] = a[i] || b[i - 1];\n            else b[i] =\
    \ a[i - 1] && (kind == '?' || c == static_cast<unsigned char>(text[i - 1]));\n\
    \        a.swap(b);\n    }\n    std::vector<std::size_t> out;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) if (a[i]) out.push_back(i);\n    return out;\n}\n\n\
    static bool near(std::string_view a, std::string_view b) {\n    std::size_t diff\
    \ = 0;\n    for (std::size_t i = 0; i < a.size(); ++i) diff += a[i] != b[i];\n\
    \    return diff == 1;\n}\nstatic std::optional<std::size_t> ladder_oracle(const\
    \ std::vector<std::string_view>& w, std::size_t s,\n                         \
    \                       std::size_t t) {\n    if (w[s] == w[t]) return 0;\n  \
    \  std::vector<std::size_t> d(w.size(), w.size()), q{s};\n    d[s] = 0;\n    for\
    \ (std::size_t i = 0; i < q.size(); ++i) {\n        const auto v = q[i];\n   \
    \     if (v == t) return d[v];\n        for (std::size_t j = 0; j < w.size();\
    \ ++j)\n            if (d[j] == w.size() && near(w[v], w[j])) { d[j] = d[v] +\
    \ 1; q.push_back(j); }\n    }\n    return std::nullopt;\n}\n\nint main() {\n \
    \   std::mt19937 g(763272);\n    for (int rep = 0; rep < 14500; ++rep) {\n   \
    \     std::vector<std::pair<char, unsigned char>> tokens;\n        std::string\
    \ pattern;\n        for (unsigned n = rep % 7 ? g() % 45 : 61 + g() % 215, i =\
    \ 0; i < n; ++i) {\n            const char kind = \"*?l\"[g() % 3];\n        \
    \    if (kind != 'l') { tokens.emplace_back(kind, 0); pattern.push_back(kind);\
    \ }\n            else {\n                const auto c = static_cast<unsigned char>(g()\
    \ % 2 ? g() % 8 : \"*?\\\\xyz\"[g() % 6]);\n                tokens.emplace_back('l',\
    \ c);\n                if (c == '*' || c == '?' || c == '\\\\' || g() % 3 == 0)\
    \ pattern += '\\\\';\n                pattern += static_cast<char>(c);\n     \
    \       }\n        }\n        const auto text = word(g, g() % 290, g() % 12 +\
    \ 1, rep % 2 ? 0 : 215);\n        const GlobMatcher index(pattern);\n        const\
    \ auto expect = glob_oracle(text, tokens);\n        assert(index.prefix_lengths(text)\
    \ == expect);\n        assert(index.matches(text) == (!expect.empty() && expect.back()\
    \ == text.size()));\n    }\n    {\n        bool bad = false;\n        try { GlobMatcher\
    \ index(\"x\\\\\"); }\n        catch (const std::invalid_argument&) { bad = true;\
    \ }\n        assert(bad);\n        const std::string text(290000, 'x');\n    \
    \    const auto a = GlobMatcher(std::string(131, '?') + \"*x\").prefix_lengths(text);\n\
    \        assert(a.front() == 132 && a.back() == text.size());\n    }\n    for\
    \ (int t = 0; t < 700; ++t) {\n        std::string s = word(g, g() % 240, 5, t\
    \ % 2 ? 250 : 0);\n        const DynamicStringHash::Residues bases{21930733, 53982813};\n\
    \        DynamicStringHash idx(s, bases);\n        for (int rep = 0; rep < 150;\
    \ ++rep) {\n            if (!s.empty() && rep % 4 == 0) {\n                const\
    \ auto i = g() % s.size();\n                const auto c = static_cast<unsigned\
    \ char>(g());\n                idx.set(i, c); s[i] = static_cast<char>(c);\n \
    \               assert(idx.get(i) == c);\n            }\n            const auto\
    \ interval = [&] {\n                auto l = g() % (s.size() + 1), r = g() % (s.size()\
    \ + 1);\n                if (l > r) std::swap(l, r);\n                return std::pair{l,\
    \ r};\n            };\n            const auto [a, b] = interval();\n         \
    \   const auto [c, d] = interval();\n            const auto v = std::string_view(s).substr(a,\
    \ b - a), w = std::string_view(s).substr(c, d - c);\n            const auto got\
    \ = idx.query(a, b);\n            const auto hash = [&](auto begin, auto end)\
    \ {\n                DynamicStringHash::Hash out;\n                for (; begin\
    \ != end; ++begin) {\n                    for (unsigned k = 0; k < 2; ++k)\n \
    \                       out.value[k] = (out.value[k] * bases[k] + static_cast<unsigned\
    \ char>(*begin) + 1) %\n                                       DynamicStringHash::moduli[k];\n\
    \                    ++out.length;\n                }\n                return\
    \ out;\n            };\n            assert(got.forward == hash(v.begin(), v.end())\
    \ && got.reverse == hash(v.rbegin(), v.rend()));\n            assert(idx.probably_equal(a,\
    \ b, c, d) == (v == w));\n            assert(idx.probably_palindrome(a, b) ==\
    \ std::equal(v.begin(), v.end(), v.rbegin()));\n            assert(idx.probable_lcp(a,\
    \ b, c, d) == std::size_t(std::mismatch(v.begin(), v.end(), w.begin(), w.end()).first\
    \ - v.begin()));\n        }\n        auto copy = idx;\n        if (!s.empty())\
    \ {\n            const auto old = copy.get(0);\n            idx.set(0, old ^ 127);\n\
    \            assert(copy.get(0) == old && copy.query(0, 1).forward != idx.query(0,\
    \ 1).forward);\n        }\n    }\n    for (int t = 0; t < 4100; ++t) {\n     \
    \   const auto s = word(g, g() % 13, 4, t % 2 ? 250 : 0), p = word(g, g() % 9,\
    \ 4, t % 2 ? 250 : 0);\n        const SubsequenceOccurrenceRank idx(s, p);\n \
    \       std::vector<std::vector<std::size_t>> ways;\n        for (unsigned mask\
    \ = 0; mask < (1u << s.size()); ++mask) {\n            std::vector<std::size_t>\
    \ selected;\n            std::string v;\n            for (std::size_t i = 0; i\
    \ < s.size(); ++i) if (mask >> i & 1) {\n                selected.push_back(i);\n\
    \                v.push_back(s[i]);\n            }\n            if (v == p) ways.push_back(std::move(selected));\n\
    \        }\n        std::sort(ways.begin(), ways.end());\n        assert(idx.count_suffix()\
    \ == (SubsequenceOccurrenceRank::Count{ways.size(), false}));\n        for (std::size_t\
    \ k = 0; k < ways.size(); ++k) {\n            assert(idx.kth(k) == ways[k]);\n\
    \            assert(idx.rank(ways[k]) == (SubsequenceOccurrenceRank::Count{k,\
    \ false}));\n        }\n        assert(!idx.kth(ways.size()));\n        if (!p.empty())\
    \ assert(!idx.rank(std::vector<std::size_t>(p.size(), s.size())));\n    }\n  \
    \  {\n        const SubsequenceOccurrenceRank idx(std::string(100, 'x'), std::string(50,\
    \ 'x'));\n        const auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        assert(idx.count_suffix().overflow && idx.count_suffix(100, 50).value\
    \ == 1);\n        const auto w = idx.kth(max);\n        assert(w && idx.rank(*w)\
    \ == (SubsequenceOccurrenceRank::Count{max, false}));\n        std::vector<std::size_t>\
    \ last(50);\n        std::iota(last.begin(), last.end(), std::size_t{50});\n \
    \       assert(idx.rank(last)->overflow);\n    }\n    for (int t = 0; t < 4200;\
    \ ++t) {\n        const unsigned len = g() % 8, alph = 1 + g() % 6;\n        std::vector<std::string>\
    \ words(2 + g() % 50);\n        std::vector<std::string_view> view;\n        for\
    \ (auto& w : words) { w = word(g, len, alph, t % 2 ? 240 : 0); view.emplace_back(w);\
    \ }\n        const WordLadderIndex index(view);\n        for (int rep = 0; rep\
    \ < 14; ++rep) {\n            const auto i = g() % words.size(), j = g() % words.size();\n\
    \            const auto expected = ladder_oracle(view, i, j);\n            const\
    \ auto got = index.shortest_path(i, j);\n            assert(got.has_value() ==\
    \ expected.has_value());\n            if (!got) continue;\n            assert(got->size()\
    \ == *expected + 1);\n            assert(got->front() == i && view[got->back()]\
    \ == view[j]);\n            for (std::size_t k = 1; k < got->size(); ++k) assert(near(view[(*got)[k\
    \ - 1]], view[(*got)[k]]));\n        }\n    }\n    {\n        std::vector<std::string>\
    \ words(1 << 14, std::string(14, '0'));\n        std::vector<std::string_view>\
    \ view;\n        for (unsigned i = 0; i < words.size(); ++i) {\n            for\
    \ (unsigned j = 0; j < 14; ++j) words[i][j] = char('0' + (i >> j & 1));\n    \
    \        view.emplace_back(words[i]);\n        }\n        const WordLadderIndex\
    \ idx(view);\n        assert(idx.shortest_path(0, words.size() - 1)->size() ==\
    \ 15);\n    }\n}\n"
  code: "#include \"../daily/string/DynamicStringHash.hpp\"\n#include \"../daily/string/GlobMatcher.hpp\"\
    \n#include \"../daily/string/SubsequenceOccurrenceRank.hpp\"\n#include \"../daily/string/WordLadderIndex.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <span>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nusing namespace eez::daily;\n\nstatic std::string word(std::mt19937&\
    \ g, unsigned n, unsigned alphabet, unsigned base = 0) {\n    std::string s(n,\
    \ '\\0');\n    for (auto& c : s) c = char(base + g() % alphabet);\n    return\
    \ s;\n}\nstatic std::vector<std::size_t> glob_oracle(std::string_view text,\n\
    \                                           const std::vector<std::pair<char,\
    \ unsigned char>>& tokens) {\n    std::vector<bool> a(text.size() + 1), b(a.size());\n\
    \    a[0] = true;\n    for (const auto& [kind, c] : tokens) {\n        b[0] =\
    \ kind == '*' && a[0];\n        for (std::size_t i = 1; i < a.size(); ++i)\n \
    \           if (kind == '*') b[i] = a[i] || b[i - 1];\n            else b[i] =\
    \ a[i - 1] && (kind == '?' || c == static_cast<unsigned char>(text[i - 1]));\n\
    \        a.swap(b);\n    }\n    std::vector<std::size_t> out;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) if (a[i]) out.push_back(i);\n    return out;\n}\n\n\
    static bool near(std::string_view a, std::string_view b) {\n    std::size_t diff\
    \ = 0;\n    for (std::size_t i = 0; i < a.size(); ++i) diff += a[i] != b[i];\n\
    \    return diff == 1;\n}\nstatic std::optional<std::size_t> ladder_oracle(const\
    \ std::vector<std::string_view>& w, std::size_t s,\n                         \
    \                       std::size_t t) {\n    if (w[s] == w[t]) return 0;\n  \
    \  std::vector<std::size_t> d(w.size(), w.size()), q{s};\n    d[s] = 0;\n    for\
    \ (std::size_t i = 0; i < q.size(); ++i) {\n        const auto v = q[i];\n   \
    \     if (v == t) return d[v];\n        for (std::size_t j = 0; j < w.size();\
    \ ++j)\n            if (d[j] == w.size() && near(w[v], w[j])) { d[j] = d[v] +\
    \ 1; q.push_back(j); }\n    }\n    return std::nullopt;\n}\n\nint main() {\n \
    \   std::mt19937 g(763272);\n    for (int rep = 0; rep < 14500; ++rep) {\n   \
    \     std::vector<std::pair<char, unsigned char>> tokens;\n        std::string\
    \ pattern;\n        for (unsigned n = rep % 7 ? g() % 45 : 61 + g() % 215, i =\
    \ 0; i < n; ++i) {\n            const char kind = \"*?l\"[g() % 3];\n        \
    \    if (kind != 'l') { tokens.emplace_back(kind, 0); pattern.push_back(kind);\
    \ }\n            else {\n                const auto c = static_cast<unsigned char>(g()\
    \ % 2 ? g() % 8 : \"*?\\\\xyz\"[g() % 6]);\n                tokens.emplace_back('l',\
    \ c);\n                if (c == '*' || c == '?' || c == '\\\\' || g() % 3 == 0)\
    \ pattern += '\\\\';\n                pattern += static_cast<char>(c);\n     \
    \       }\n        }\n        const auto text = word(g, g() % 290, g() % 12 +\
    \ 1, rep % 2 ? 0 : 215);\n        const GlobMatcher index(pattern);\n        const\
    \ auto expect = glob_oracle(text, tokens);\n        assert(index.prefix_lengths(text)\
    \ == expect);\n        assert(index.matches(text) == (!expect.empty() && expect.back()\
    \ == text.size()));\n    }\n    {\n        bool bad = false;\n        try { GlobMatcher\
    \ index(\"x\\\\\"); }\n        catch (const std::invalid_argument&) { bad = true;\
    \ }\n        assert(bad);\n        const std::string text(290000, 'x');\n    \
    \    const auto a = GlobMatcher(std::string(131, '?') + \"*x\").prefix_lengths(text);\n\
    \        assert(a.front() == 132 && a.back() == text.size());\n    }\n    for\
    \ (int t = 0; t < 700; ++t) {\n        std::string s = word(g, g() % 240, 5, t\
    \ % 2 ? 250 : 0);\n        const DynamicStringHash::Residues bases{21930733, 53982813};\n\
    \        DynamicStringHash idx(s, bases);\n        for (int rep = 0; rep < 150;\
    \ ++rep) {\n            if (!s.empty() && rep % 4 == 0) {\n                const\
    \ auto i = g() % s.size();\n                const auto c = static_cast<unsigned\
    \ char>(g());\n                idx.set(i, c); s[i] = static_cast<char>(c);\n \
    \               assert(idx.get(i) == c);\n            }\n            const auto\
    \ interval = [&] {\n                auto l = g() % (s.size() + 1), r = g() % (s.size()\
    \ + 1);\n                if (l > r) std::swap(l, r);\n                return std::pair{l,\
    \ r};\n            };\n            const auto [a, b] = interval();\n         \
    \   const auto [c, d] = interval();\n            const auto v = std::string_view(s).substr(a,\
    \ b - a), w = std::string_view(s).substr(c, d - c);\n            const auto got\
    \ = idx.query(a, b);\n            const auto hash = [&](auto begin, auto end)\
    \ {\n                DynamicStringHash::Hash out;\n                for (; begin\
    \ != end; ++begin) {\n                    for (unsigned k = 0; k < 2; ++k)\n \
    \                       out.value[k] = (out.value[k] * bases[k] + static_cast<unsigned\
    \ char>(*begin) + 1) %\n                                       DynamicStringHash::moduli[k];\n\
    \                    ++out.length;\n                }\n                return\
    \ out;\n            };\n            assert(got.forward == hash(v.begin(), v.end())\
    \ && got.reverse == hash(v.rbegin(), v.rend()));\n            assert(idx.probably_equal(a,\
    \ b, c, d) == (v == w));\n            assert(idx.probably_palindrome(a, b) ==\
    \ std::equal(v.begin(), v.end(), v.rbegin()));\n            assert(idx.probable_lcp(a,\
    \ b, c, d) == std::size_t(std::mismatch(v.begin(), v.end(), w.begin(), w.end()).first\
    \ - v.begin()));\n        }\n        auto copy = idx;\n        if (!s.empty())\
    \ {\n            const auto old = copy.get(0);\n            idx.set(0, old ^ 127);\n\
    \            assert(copy.get(0) == old && copy.query(0, 1).forward != idx.query(0,\
    \ 1).forward);\n        }\n    }\n    for (int t = 0; t < 4100; ++t) {\n     \
    \   const auto s = word(g, g() % 13, 4, t % 2 ? 250 : 0), p = word(g, g() % 9,\
    \ 4, t % 2 ? 250 : 0);\n        const SubsequenceOccurrenceRank idx(s, p);\n \
    \       std::vector<std::vector<std::size_t>> ways;\n        for (unsigned mask\
    \ = 0; mask < (1u << s.size()); ++mask) {\n            std::vector<std::size_t>\
    \ selected;\n            std::string v;\n            for (std::size_t i = 0; i\
    \ < s.size(); ++i) if (mask >> i & 1) {\n                selected.push_back(i);\n\
    \                v.push_back(s[i]);\n            }\n            if (v == p) ways.push_back(std::move(selected));\n\
    \        }\n        std::sort(ways.begin(), ways.end());\n        assert(idx.count_suffix()\
    \ == (SubsequenceOccurrenceRank::Count{ways.size(), false}));\n        for (std::size_t\
    \ k = 0; k < ways.size(); ++k) {\n            assert(idx.kth(k) == ways[k]);\n\
    \            assert(idx.rank(ways[k]) == (SubsequenceOccurrenceRank::Count{k,\
    \ false}));\n        }\n        assert(!idx.kth(ways.size()));\n        if (!p.empty())\
    \ assert(!idx.rank(std::vector<std::size_t>(p.size(), s.size())));\n    }\n  \
    \  {\n        const SubsequenceOccurrenceRank idx(std::string(100, 'x'), std::string(50,\
    \ 'x'));\n        const auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        assert(idx.count_suffix().overflow && idx.count_suffix(100, 50).value\
    \ == 1);\n        const auto w = idx.kth(max);\n        assert(w && idx.rank(*w)\
    \ == (SubsequenceOccurrenceRank::Count{max, false}));\n        std::vector<std::size_t>\
    \ last(50);\n        std::iota(last.begin(), last.end(), std::size_t{50});\n \
    \       assert(idx.rank(last)->overflow);\n    }\n    for (int t = 0; t < 4200;\
    \ ++t) {\n        const unsigned len = g() % 8, alph = 1 + g() % 6;\n        std::vector<std::string>\
    \ words(2 + g() % 50);\n        std::vector<std::string_view> view;\n        for\
    \ (auto& w : words) { w = word(g, len, alph, t % 2 ? 240 : 0); view.emplace_back(w);\
    \ }\n        const WordLadderIndex index(view);\n        for (int rep = 0; rep\
    \ < 14; ++rep) {\n            const auto i = g() % words.size(), j = g() % words.size();\n\
    \            const auto expected = ladder_oracle(view, i, j);\n            const\
    \ auto got = index.shortest_path(i, j);\n            assert(got.has_value() ==\
    \ expected.has_value());\n            if (!got) continue;\n            assert(got->size()\
    \ == *expected + 1);\n            assert(got->front() == i && view[got->back()]\
    \ == view[j]);\n            for (std::size_t k = 1; k < got->size(); ++k) assert(near(view[(*got)[k\
    \ - 1]], view[(*got)[k]]));\n        }\n    }\n    {\n        std::vector<std::string>\
    \ words(1 << 14, std::string(14, '0'));\n        std::vector<std::string_view>\
    \ view;\n        for (unsigned i = 0; i < words.size(); ++i) {\n            for\
    \ (unsigned j = 0; j < 14; ++j) words[i][j] = char('0' + (i >> j & 1));\n    \
    \        view.emplace_back(words[i]);\n        }\n        const WordLadderIndex\
    \ idx(view);\n        assert(idx.shortest_path(0, words.size() - 1)->size() ==\
    \ 15);\n    }\n}\n"
  dependsOn:
  - daily/string/DynamicStringHash.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/string/GlobMatcher.hpp
  - daily/string/SubsequenceOccurrenceRank.hpp
  - daily/string/WordLadderIndex.hpp
  isVerificationFile: false
  path: tests/daily_text_edits_and_ladders.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_edits_and_ladders.cpp
layout: document
redirect_from:
- /library/tests/daily_text_edits_and_ladders.cpp
- /library/tests/daily_text_edits_and_ladders.cpp.html
title: tests/daily_text_edits_and_ladders.cpp
---
