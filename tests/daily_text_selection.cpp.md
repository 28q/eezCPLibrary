---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/DictionarySegmentation.hpp
    title: "\u8F9E\u66F8\u8A9E\u3078\u306E\u533A\u5207\u308A\u65B9\u306E\u6700\u5C0F\
      \u8A9E\u6570\u30FB\u500B\u6570\u30FB\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/string/DynamicParentheses.hpp
    title: "\u66F4\u65B0\u3067\u304D\u308B\u62EC\u5F27\u5217\u306E\u533A\u9593\u5224\
      \u5B9A\u3068\u5BFE\u5FDC\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/string/LexicographicQuotaSubsequence.hpp
    title: "\u8A18\u53F7\u3054\u3068\u306E\u9078\u629E\u6570\u3092\u6307\u5B9A\u3057\
      \u305F\u8F9E\u66F8\u9806\u6700\u5C0F\u90E8\u5206\u5217"
  - icon: ':warning:'
    path: daily/string/MinimumSubsequenceWindow.hpp
    title: "\u30D1\u30BF\u30FC\u30F3\u3092\u90E8\u5206\u5217\u3068\u3057\u3066\u542B\
      \u3080\u6700\u77ED\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DictionarySegmentation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DictionarySegmentation.hpp.html\n\
    #line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LowercaseAlphabet {\n    int operator()(char c) const { return c\
    \ >= 'a' && c <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26,\
    \ class Alphabet = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma\
    \ > 0);\n    using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
    \    struct Node {\n        std::array<int, Sigma> next{};\n        int parent\
    \ = 0, failure = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet\
    \ alphabet_;\n    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_,\
    \ bfs_{0};\n    std::vector<Size> lengths_, next_id_;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton\
    \ state\");\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
    \        if (x >= Sigma) throw std::invalid_argument(\"character outside alphabet\"\
    );\n        return x;\n    }\n\npublic:\n    template<class Dict>\n    explicit\
    \ AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {\n        for (const std::string_view p : patterns) {\n            int v =\
    \ 0;\n            for (char c : p) {\n                const auto x = letter(c);\n\
    \                if (!nodes_[v].next[x]) {\n                    if (nodes_.size()\
    \ >= Size(std::numeric_limits<int>::max()))\n                        throw std::length_error(\"\
    too many automaton states\");\n                    nodes_[v].next[x] = states();\n\
    \                    nodes_.emplace_back();\n                    nodes_.back().parent\
    \ = v;\n                }\n                v = nodes_[v].next[x];\n          \
    \  }\n            next_id_.push_back(nodes_[v].ids);\n            nodes_[v].ids\
    \ = terminals_.size();\n            terminals_.push_back(v);\n            lengths_.push_back(p.size());\n\
    \        }\n        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);\n \
    \       for (Size i = 1; i < bfs_.size(); ++i) {\n            const auto v = bfs_[i],\
    \ f = nodes_[v].failure;\n            nodes_[v].output = nodes_[f].ids == none\
    \ ? nodes_[f].output : f;\n            for (Size x = 0; x < Sigma; ++x) {\n  \
    \              const int u = nodes_[v].next[x], w = nodes_[f].next[x];\n     \
    \           if (!u) nodes_[v].next[x] = w;\n                else {\n         \
    \           nodes_[u].failure = w;\n                    bfs_.push_back(u);\n \
    \               }\n            }\n        }\n    }\n\n    int states() const {\
    \ return static_cast<int>(nodes_.size()); }\n    int advance(int v, char c) const\
    \ { check(v); return nodes_[v].next[letter(c)]; }\n    int parent(int v) const\
    \ { check(v); return nodes_[v].parent; }\n    int failure(int v) const { check(v);\
    \ return nodes_[v].failure; }\n    int terminal_state(Size id) const { return\
    \ terminals_.at(id); }\n    const std::vector<int>& bfs_order() const { return\
    \ bfs_; }\n\n    template<class Visit>\n    void for_each_output(int v, Visit&&\
    \ visit) const {\n        check(v);\n        for (; v >= 0; v = nodes_[v].output)\n\
    \            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);\n\
    \    }\n\n    template<class Visit>\n    void for_each_match(std::string_view\
    \ text, Visit&& visit) const {\n        int v = 0;\n        Size r = 0;\n    \
    \    auto output = [&](Size id) { visit(id, r - lengths_[id], r); };\n       \
    \ for_each_output(v, output);\n        for (char c : text) {\n            ++r;\n\
    \            v = advance(v, c);\n            for_each_output(v, output);\n   \
    \     }\n    }\n\n    std::vector<Size> occurrence_counts(std::string_view text)\
    \ const {\n        std::vector<Size> sum(nodes_.size());\n        int v = 0;\n\
    \        ++sum[0];\n        for (char c : text) {\n            v = advance(v,\
    \ c);\n            ++sum[v];\n        }\n        for (Size i = bfs_.size(); i\
    \ > 1; --i) {\n            const auto u = bfs_[i - 1];\n            sum[nodes_[u].failure]\
    \ += sum[u];\n        }\n        std::vector<Size> out;\n        out.reserve(terminals_.size());\n\
    \        for (int u : terminals_) out.push_back(sum[u]);\n        return out;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/string/DictionarySegmentation.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/string/DictionarySegmentation.hpp\"\n\
    #include <cstdint>\n#line 8 \"daily/string/DictionarySegmentation.hpp\"\n#include\
    \ <optional>\n#include <span>\n#line 14 \"daily/string/DictionarySegmentation.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<std::size_t Sigma = 26, class Alphabet\
    \ = LowercaseAlphabet>\nclass DictionarySegmentation {\npublic:\n    static constexpr\
    \ auto unreachable = std::numeric_limits<std::size_t>::max();\n    struct Piece\
    \ { std::size_t word, begin, end; };\n    struct Result {\n        std::vector<std::size_t>\
    \ min_words;\n        std::vector<std::uint64_t> ways;\n        std::vector<Piece>\
    \ last;\n        std::optional<std::vector<Piece>> decomposition(std::size_t prefix)\
    \ const {\n            if (min_words.at(prefix) == unreachable) return std::nullopt;\n\
    \            std::vector<Piece> out;\n            out.reserve(min_words[prefix]);\n\
    \            while (prefix) {\n                out.push_back(last[prefix]);\n\
    \                prefix = out.back().begin;\n            }\n            std::reverse(out.begin(),\
    \ out.end());\n            return out;\n        }\n    };\nprivate:\n    static\
    \ std::span<const std::string_view> checked(std::span<const std::string_view>\
    \ words) {\n        for (auto w : words)\n            if (w.empty()) throw std::invalid_argument(\"\
    dictionary contains an empty word\");\n        return words;\n    }\n    AhoCorasick<Sigma,\
    \ Alphabet> aho_;\n    std::vector<bool> keep_;\npublic:\n    explicit DictionarySegmentation(std::span<const\
    \ std::string_view> words, Alphabet alphabet = {})\n        : aho_(checked(words),\
    \ std::move(alphabet)), keep_(words.size()) {\n        std::vector<bool> seen(aho_.states());\n\
    \        for (std::size_t i = 0; i < words.size(); ++i) {\n            const auto\
    \ state = aho_.terminal_state(i);\n            keep_[i] = !seen[state];\n    \
    \        seen[state] = true;\n        }\n    }\n    Result analyze(std::string_view\
    \ text, std::uint64_t mod = 1000000007) const {\n        if (!mod) throw std::invalid_argument(\"\
    segmentation modulus must be positive\");\n        if (text.size() == unreachable)\
    \ throw std::length_error(\"text too large\");\n        const auto n = text.size()\
    \ + 1;\n        Result out{std::vector<std::size_t>(n, unreachable), std::vector<std::uint64_t>(n),\n\
    \                   std::vector<Piece>(n)};\n        out.min_words[0] = 0;\n \
    \       out.ways[0] = 1 % mod;\n        aho_.for_each_match(text, [&](std::size_t\
    \ id, std::size_t l, std::size_t r) {\n            if (!keep_[id] || out.min_words[l]\
    \ == unreachable) return;\n            auto& dest = out.ways[r];\n           \
    \ const auto src = out.ways[l];\n            dest = src >= mod - dest ? src -\
    \ (mod - dest) : src + dest;\n            if (out.min_words[l] + 1 < out.min_words[r])\
    \ {\n                out.min_words[r] = out.min_words[l] + 1;\n              \
    \  out.last[r] = {id, l, r};\n            }\n        });\n        return out;\n\
    \    }\n};\n\nstruct SegmentationByteAlphabet {\n    unsigned char operator()(char\
    \ c) const { return static_cast<unsigned char>(c); }\n};\nusing ByteDictionarySegmentation\
    \ = DictionarySegmentation<256, SegmentationByteAlphabet>;\n\n} // namespace eez::daily\n\
    #line 2 \"daily/string/DynamicParentheses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DynamicParentheses.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace segment_tree_detail {\ninline std::size_t leaves(std::size_t\
    \ n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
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
    } // namespace eez::daily\n#line 10 \"daily/string/DynamicParentheses.hpp\"\n\n\
    namespace eez::daily {\n\nclass DynamicParentheses {\npublic:\n    struct Summary\
    \ {\n        std::size_t unmatched_open, unmatched_close;\n        bool balanced()\
    \ const { return !unmatched_open && !unmatched_close; }\n    };\nprivate:\n  \
    \  struct Join {\n        Summary operator()(Summary a, Summary b) const {\n \
    \           const auto k = std::min(a.unmatched_open, b.unmatched_close);\n  \
    \          return {a.unmatched_open - k + b.unmatched_open,\n                \
    \    a.unmatched_close + b.unmatched_close - k};\n        }\n    };\n    static\
    \ Summary encode(char c) {\n        if (c == '(') return {1, 0};\n        if (c\
    \ == ')') return {0, 1};\n        throw std::invalid_argument(\"expected a parenthesis\"\
    );\n    }\n    static std::vector<Summary> encode(std::string_view s) {\n    \
    \    std::vector<Summary> out;\n        out.reserve(s.size());\n        for (char\
    \ c : s) out.push_back(encode(c));\n        return out;\n    }\n    SegmentTree<Summary,\
    \ Join> tree_;\npublic:\n    explicit DynamicParentheses(std::string_view s) :\
    \ tree_(encode(s), {0, 0}, Join{}) {}\n    std::size_t size() const { return tree_.size();\
    \ }\n    char get(std::size_t i) const { return tree_.get(i).unmatched_open ?\
    \ '(' : ')'; }\n    void set(std::size_t i, char symbol) { tree_.set(i, encode(symbol));\
    \ }\n    void flip(std::size_t i) { set(i, get(i) == '(' ? ')' : '('); }\n   \
    \ Summary query(std::size_t l, std::size_t r) const { return tree_.fold(l, r);\
    \ }\n\n    std::optional<std::size_t> first_unmatched_close(std::size_t l, std::size_t\
    \ r) const {\n        if (l > r || r > size()) throw std::out_of_range(\"parentheses\
    \ interval\");\n        const auto j = tree_.max_right(l, [](Summary s) { return\
    \ !s.unmatched_close; });\n        if (j < r) return j;\n        return std::nullopt;\n\
    \    }\n    std::optional<std::size_t> match(std::size_t i) const {\n        if\
    \ (get(i) == '(') return first_unmatched_close(i + 1, size());\n        const\
    \ auto j = tree_.min_left(i, [](Summary s) { return !s.unmatched_open; });\n \
    \       if (!j) return std::nullopt;\n        return j - 1;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/string/LexicographicQuotaSubsequence.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicQuotaSubsequence.hpp.html\n\
    #line 4 \"daily/string/LexicographicQuotaSubsequence.hpp\"\n#include <functional>\n\
    #include <map>\n#line 10 \"daily/string/LexicographicQuotaSubsequence.hpp\"\n\n\
    namespace eez::daily {\n\n// Choose exactly the requested multiplicities. Symbols\
    \ with no quota are not selected.\n// Repeated quota entries are summed. Result\
    \ is a list of positions, or no solution.\ntemplate<class T, class Compare = std::less<T>>\n\
    std::optional<std::vector<std::size_t>> lexicographic_quota_subsequence(\n   \
    \ std::span<const T> text, std::span<const std::pair<T, std::size_t>> quotas,\
    \ Compare cmp = {}) {\n    struct Count { std::size_t quota = 0, remaining = 0,\
    \ used = 0; };\n    std::map<T, Count, Compare> counts(cmp);\n    std::size_t\
    \ total = 0;\n    for (const auto& [value, k] : quotas) {\n        if (k > text.size()\
    \ - total) return std::nullopt;\n        if (k) counts[value].quota += k;\n  \
    \      total += k;\n    }\n    if (!total) return std::vector<std::size_t>{};\n\
    \    for (const auto& v : text)\n        if (const auto it = counts.find(v); it\
    \ != counts.end()) ++it->second.remaining;\n    for (const auto& [value, x] :\
    \ counts)\n        if (x.remaining < x.quota) return std::nullopt;\n    std::vector<std::pair<typename\
    \ decltype(counts)::iterator, std::size_t>> stack;\n    stack.reserve(total);\n\
    \    for (std::size_t i = 0; i < text.size(); ++i) {\n        const auto it =\
    \ counts.find(text[i]);\n        if (it == counts.end()) continue;\n        auto&\
    \ x = it->second;\n        --x.remaining;\n        if (x.used == x.quota) continue;\n\
    \        while (!stack.empty() && cmp(it->first, stack.back().first->first)) {\n\
    \            auto& y = stack.back().first->second;\n            if (y.used + y.remaining\
    \ <= y.quota) break;\n            --y.used;\n            stack.pop_back();\n \
    \       }\n        ++x.used;\n        stack.emplace_back(it, i);\n    }\n    std::vector<std::size_t>\
    \ out;\n    out.reserve(total);\n    for (const auto& [it, pos] : stack) out.push_back(pos);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/string/MinimumSubsequenceWindow.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/MinimumSubsequenceWindow.hpp.html\n\
    #line 10 \"daily/string/MinimumSubsequenceWindow.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass MinimumSubsequenceWindow {\n    std::array<std::vector<std::size_t>,\
    \ 256> positions_;\n    std::size_t m_;\npublic:\n    using Interval = std::pair<std::size_t,\
    \ std::size_t>;\n    explicit MinimumSubsequenceWindow(std::string_view pattern)\
    \ : m_(pattern.size()) {\n        for (std::size_t i = m_; i > 0; --i)\n     \
    \       positions_[static_cast<unsigned char>(pattern[i - 1])].push_back(i - 1);\n\
    \    }\n    // Shortest containing window, ties by smallest left endpoint; half-open.\n\
    \    std::optional<Interval> query(std::string_view text) const {\n        if\
    \ (!m_) return Interval{0, 0};\n        if (text.size() < m_) return std::nullopt;\n\
    \        constexpr auto missing = std::numeric_limits<std::size_t>::max();\n \
    \       std::vector<std::size_t> start(m_, missing);\n        std::optional<Interval>\
    \ best;\n        for (std::size_t i = 0; i < text.size(); ++i) {\n           \
    \ for (const auto j : positions_[static_cast<unsigned char>(text[i])]) {\n   \
    \             if (j && start[j - 1] == missing) continue;\n                start[j]\
    \ = j ? start[j - 1] : i;\n                if (j + 1 != m_) continue;\n      \
    \          const auto l = start[j], r = i + 1;\n                if (r - l == m_)\
    \ return Interval{l, r};\n                if (!best || r - l < best->second -\
    \ best->first ||\n                    (r - l == best->second - best->first &&\
    \ l < best->first))\n                    best = {l, r};\n            }\n     \
    \   }\n        return best;\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"\
    tests/daily_text_selection.cpp\"\n#include <cassert>\n#line 12 \"tests/daily_text_selection.cpp\"\
    \n#include <random>\n#include <set>\n#include <string>\n#line 18 \"tests/daily_text_selection.cpp\"\
    \nusing namespace eez::daily;\n\nstatic std::string word(std::mt19937& rng, unsigned\
    \ n, unsigned alphabet, unsigned offset = 0) {\n    std::string out(n, char(offset));\n\
    \    for (auto& c : out) c = char(offset + rng() % alphabet);\n    return out;\n\
    }\n\nstatic std::optional<std::pair<std::size_t, std::size_t>> min_window_oracle(std::string_view\
    \ text,\n                                                                    \
    \       std::string_view pat) {\n    for (std::size_t len = pat.size(); len <=\
    \ text.size(); ++len)\n        for (std::size_t l = 0; l + len <= text.size();\
    \ ++l) {\n            std::size_t m = 0;\n            for (std::size_t i = l;\
    \ i < l + len && m < pat.size(); ++i) m += text[i] == pat[m];\n            if\
    \ (m == pat.size()) return std::pair{l, l + len};\n        }\n    return std::nullopt;\n\
    }\n\nstatic std::uint64_t add_mod_oracle(std::uint64_t a, std::uint64_t b, std::uint64_t\
    \ mod) {\n    const auto x = a + b;\n    if (x < a) { // one carry; evaluate 2^64\
    \ + x - mod without a wide type.\n        return x + (std::numeric_limits<std::uint64_t>::max()\
    \ - mod) + 1;\n    }\n    return x % mod;\n}\n\nint main() {\n    std::mt19937\
    \ g(5663742);\n    for (int t = 0; t < 730; ++t) {\n        auto s = word(g, g()\
    \ % 83, 2, '(');\n        DynamicParentheses index(s);\n        for (int k = 0;\
    \ k < 170; ++k) {\n            if (!s.empty() && g() % 3 == 0) {\n           \
    \     const auto pos = g() % s.size();\n                if (g() % 2) {\n     \
    \               index.flip(pos);\n                    s[pos] = s[pos] == '(' ?\
    \ ')' : '(';\n                } else {\n                    s[pos] = char('('\
    \ + g() % 2);\n                    index.set(pos, s[pos]);\n                }\n\
    \                assert(index.get(pos) == s[pos]);\n            }\n          \
    \  auto l = g() % (s.size() + 1), r = g() % (s.size() + 1);\n            if (l\
    \ > r) std::swap(l, r);\n            std::size_t open = 0, close = 0;\n      \
    \      std::optional<std::size_t> first;\n            for (auto i = l; i < r;\
    \ ++i)\n                if (s[i] == '(') ++open;\n                else if (open)\
    \ --open;\n                else { ++close; if (!first) first = i; }\n        \
    \    const auto got = index.query(l, r);\n            assert(got.unmatched_open\
    \ == open && got.unmatched_close == close);\n            assert(got.balanced()\
    \ == (!open && !close));\n            assert(index.first_unmatched_close(l, r)\
    \ == first);\n            if (s.empty()) continue;\n            const auto i =\
    \ g() % s.size();\n            std::vector<std::size_t> stack;\n            std::optional<std::size_t>\
    \ match;\n            for (std::size_t j = 0; j < s.size(); ++j)\n           \
    \     if (s[j] == '(') stack.push_back(j);\n                else if (!stack.empty())\
    \ {\n                    if (j == i) match = stack.back();\n                 \
    \   if (stack.back() == i) match = j;\n                    stack.pop_back();\n\
    \                }\n            assert(index.match(i) == match);\n        }\n\
    \    }\n    for (int t = 0; t < 4800; ++t) {\n        const auto s = word(g, g()\
    \ % 13, 5);\n        std::vector<std::pair<char, std::size_t>> q;\n        std::array<std::size_t,\
    \ 5> need{};\n        for (int j = 0; j < 7; ++j) {\n            const char c\
    \ = char(g() % 5);\n            const auto k = g() % 3;\n            q.emplace_back(c,\
    \ k);\n            need[static_cast<unsigned char>(c)] += k;\n        }\n    \
    \    for (bool descending : {false, true}) {\n            const auto cmp = [=](char\
    \ x, char y) { return descending ? x > y : x < y; };\n            std::optional<std::string>\
    \ best;\n            for (unsigned mask = 0; mask < (1u << s.size()); ++mask)\
    \ {\n                std::string word;\n                std::array<std::size_t,\
    \ 5> used{};\n                for (std::size_t k = 0; k < s.size(); ++k) if (mask\
    \ >> k & 1) {\n                    ++used[static_cast<unsigned char>(s[k])];\n\
    \                    word.push_back(s[k]);\n                }\n              \
    \  if (used == need && (!best || std::lexicographical_compare(word.begin(), word.end(),\n\
    \                                                                          best->begin(),\
    \ best->end(), cmp)))\n                    best = word;\n            }\n     \
    \       const auto got = lexicographic_quota_subsequence<char>(s, q, cmp);\n \
    \           assert(got.has_value() == best.has_value());\n            if (got)\
    \ {\n                std::string w;\n                for (auto j : *got) { assert(j\
    \ < s.size()); w.push_back(s[j]); }\n                assert(w == *best && std::is_sorted(got->begin(),\
    \ got->end()));\n            }\n        }\n    }\n    for (int t = 0; t < 16000;\
    \ ++t) {\n        const unsigned offset = t % 2 ? 250 : 0;\n        const auto\
    \ s = word(g, g() % 44, 4, offset);\n        const auto p = word(g, g() % 15,\
    \ 4, offset);\n        assert(MinimumSubsequenceWindow(p).query(s) == min_window_oracle(s,\
    \ p));\n    }\n    for (int t = 0; t < 2500; ++t) {\n        std::vector<std::string>\
    \ words(g() % 15);\n        std::vector<std::string_view> view;\n        for (auto&\
    \ w : words) { w = word(g, 1 + g() % 5, 4, 250); view.emplace_back(w); }\n   \
    \     const auto s = word(g, g() % 65, 4, 250);\n        const auto mod = t %\
    \ 5 == 0 ? std::numeric_limits<std::uint64_t>::max() : 1 + g() % 8;\n        const\
    \ ByteDictionarySegmentation dict(view);\n        const auto got = dict.analyze(s,\
    \ mod);\n        constexpr auto inf = ByteDictionarySegmentation::unreachable;\n\
    \        std::vector<std::size_t> best(s.size() + 1, inf);\n        std::vector<std::uint64_t>\
    \ ways(s.size() + 1);\n        best[0] = 0;\n        ways[0] = 1 % mod;\n    \
    \    std::set<std::string_view> distinct(view.begin(), view.end());\n        for\
    \ (std::size_t r = 1; r <= s.size(); ++r)\n            for (auto w : distinct)\
    \ if (r >= w.size() && s.substr(r - w.size(), w.size()) == w) {\n            \
    \    const auto l = r - w.size();\n                if (best[l] == inf) continue;\n\
    \                best[r] = std::min(best[r], best[l] + 1);\n                ways[r]\
    \ = add_mod_oracle(ways[r], ways[l], mod);\n            }\n        assert(got.min_words\
    \ == best && got.ways == ways);\n        for (std::size_t r = 0; r <= s.size();\
    \ ++r) {\n            const auto w = got.decomposition(r);\n            assert(w.has_value()\
    \ == (best[r] != inf));\n            if (w) {\n                std::size_t at\
    \ = 0;\n                assert(w->size() == best[r]);\n                for (const\
    \ auto& piece : *w) {\n                    assert(piece.begin == at && piece.word\
    \ < words.size());\n                    assert(s.substr(at, piece.end - at) ==\
    \ words[piece.word]);\n                    at = piece.end;\n                }\n\
    \                assert(at == r);\n            }\n        }\n    }\n    {\n  \
    \      const std::string_view words[] = {\"a\", \"aa\", \"a\"};\n        const\
    \ DictionarySegmentation dict(words);\n        constexpr auto mod = std::numeric_limits<std::uint64_t>::max()\
    \ - 42;\n        constexpr std::size_t n = 300000;\n        const std::string\
    \ s(n, 'a');\n        const auto out = dict.analyze(s, mod);\n        std::uint64_t\
    \ a = 1, b = 1;\n        for (std::size_t i = 2; i <= n; ++i) { auto c = add_mod_oracle(a,\
    \ b, mod); a = b; b = c; }\n        assert(out.ways.back() == b && out.min_words.back()\
    \ == n / 2);\n        const auto match = MinimumSubsequenceWindow(std::string(9000,\
    \ 'a')).query(s);\n        assert(match && match->first == 0 && match->second\
    \ == 9000);\n        const DynamicParentheses ix(std::string(n / 2, '(') + std::string(n\
    \ / 2, ')'));\n        assert(ix.query(0, n).balanced() && ix.match(0) == n -\
    \ 1 && ix.match(n - 1) == 0);\n    }\n}\n"
  code: "#include \"../daily/string/DictionarySegmentation.hpp\"\n#include \"../daily/string/DynamicParentheses.hpp\"\
    \n#include \"../daily/string/LexicographicQuotaSubsequence.hpp\"\n#include \"\
    ../daily/string/MinimumSubsequenceWindow.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <random>\n#include <set>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\nusing namespace\
    \ eez::daily;\n\nstatic std::string word(std::mt19937& rng, unsigned n, unsigned\
    \ alphabet, unsigned offset = 0) {\n    std::string out(n, char(offset));\n  \
    \  for (auto& c : out) c = char(offset + rng() % alphabet);\n    return out;\n\
    }\n\nstatic std::optional<std::pair<std::size_t, std::size_t>> min_window_oracle(std::string_view\
    \ text,\n                                                                    \
    \       std::string_view pat) {\n    for (std::size_t len = pat.size(); len <=\
    \ text.size(); ++len)\n        for (std::size_t l = 0; l + len <= text.size();\
    \ ++l) {\n            std::size_t m = 0;\n            for (std::size_t i = l;\
    \ i < l + len && m < pat.size(); ++i) m += text[i] == pat[m];\n            if\
    \ (m == pat.size()) return std::pair{l, l + len};\n        }\n    return std::nullopt;\n\
    }\n\nstatic std::uint64_t add_mod_oracle(std::uint64_t a, std::uint64_t b, std::uint64_t\
    \ mod) {\n    const auto x = a + b;\n    if (x < a) { // one carry; evaluate 2^64\
    \ + x - mod without a wide type.\n        return x + (std::numeric_limits<std::uint64_t>::max()\
    \ - mod) + 1;\n    }\n    return x % mod;\n}\n\nint main() {\n    std::mt19937\
    \ g(5663742);\n    for (int t = 0; t < 730; ++t) {\n        auto s = word(g, g()\
    \ % 83, 2, '(');\n        DynamicParentheses index(s);\n        for (int k = 0;\
    \ k < 170; ++k) {\n            if (!s.empty() && g() % 3 == 0) {\n           \
    \     const auto pos = g() % s.size();\n                if (g() % 2) {\n     \
    \               index.flip(pos);\n                    s[pos] = s[pos] == '(' ?\
    \ ')' : '(';\n                } else {\n                    s[pos] = char('('\
    \ + g() % 2);\n                    index.set(pos, s[pos]);\n                }\n\
    \                assert(index.get(pos) == s[pos]);\n            }\n          \
    \  auto l = g() % (s.size() + 1), r = g() % (s.size() + 1);\n            if (l\
    \ > r) std::swap(l, r);\n            std::size_t open = 0, close = 0;\n      \
    \      std::optional<std::size_t> first;\n            for (auto i = l; i < r;\
    \ ++i)\n                if (s[i] == '(') ++open;\n                else if (open)\
    \ --open;\n                else { ++close; if (!first) first = i; }\n        \
    \    const auto got = index.query(l, r);\n            assert(got.unmatched_open\
    \ == open && got.unmatched_close == close);\n            assert(got.balanced()\
    \ == (!open && !close));\n            assert(index.first_unmatched_close(l, r)\
    \ == first);\n            if (s.empty()) continue;\n            const auto i =\
    \ g() % s.size();\n            std::vector<std::size_t> stack;\n            std::optional<std::size_t>\
    \ match;\n            for (std::size_t j = 0; j < s.size(); ++j)\n           \
    \     if (s[j] == '(') stack.push_back(j);\n                else if (!stack.empty())\
    \ {\n                    if (j == i) match = stack.back();\n                 \
    \   if (stack.back() == i) match = j;\n                    stack.pop_back();\n\
    \                }\n            assert(index.match(i) == match);\n        }\n\
    \    }\n    for (int t = 0; t < 4800; ++t) {\n        const auto s = word(g, g()\
    \ % 13, 5);\n        std::vector<std::pair<char, std::size_t>> q;\n        std::array<std::size_t,\
    \ 5> need{};\n        for (int j = 0; j < 7; ++j) {\n            const char c\
    \ = char(g() % 5);\n            const auto k = g() % 3;\n            q.emplace_back(c,\
    \ k);\n            need[static_cast<unsigned char>(c)] += k;\n        }\n    \
    \    for (bool descending : {false, true}) {\n            const auto cmp = [=](char\
    \ x, char y) { return descending ? x > y : x < y; };\n            std::optional<std::string>\
    \ best;\n            for (unsigned mask = 0; mask < (1u << s.size()); ++mask)\
    \ {\n                std::string word;\n                std::array<std::size_t,\
    \ 5> used{};\n                for (std::size_t k = 0; k < s.size(); ++k) if (mask\
    \ >> k & 1) {\n                    ++used[static_cast<unsigned char>(s[k])];\n\
    \                    word.push_back(s[k]);\n                }\n              \
    \  if (used == need && (!best || std::lexicographical_compare(word.begin(), word.end(),\n\
    \                                                                          best->begin(),\
    \ best->end(), cmp)))\n                    best = word;\n            }\n     \
    \       const auto got = lexicographic_quota_subsequence<char>(s, q, cmp);\n \
    \           assert(got.has_value() == best.has_value());\n            if (got)\
    \ {\n                std::string w;\n                for (auto j : *got) { assert(j\
    \ < s.size()); w.push_back(s[j]); }\n                assert(w == *best && std::is_sorted(got->begin(),\
    \ got->end()));\n            }\n        }\n    }\n    for (int t = 0; t < 16000;\
    \ ++t) {\n        const unsigned offset = t % 2 ? 250 : 0;\n        const auto\
    \ s = word(g, g() % 44, 4, offset);\n        const auto p = word(g, g() % 15,\
    \ 4, offset);\n        assert(MinimumSubsequenceWindow(p).query(s) == min_window_oracle(s,\
    \ p));\n    }\n    for (int t = 0; t < 2500; ++t) {\n        std::vector<std::string>\
    \ words(g() % 15);\n        std::vector<std::string_view> view;\n        for (auto&\
    \ w : words) { w = word(g, 1 + g() % 5, 4, 250); view.emplace_back(w); }\n   \
    \     const auto s = word(g, g() % 65, 4, 250);\n        const auto mod = t %\
    \ 5 == 0 ? std::numeric_limits<std::uint64_t>::max() : 1 + g() % 8;\n        const\
    \ ByteDictionarySegmentation dict(view);\n        const auto got = dict.analyze(s,\
    \ mod);\n        constexpr auto inf = ByteDictionarySegmentation::unreachable;\n\
    \        std::vector<std::size_t> best(s.size() + 1, inf);\n        std::vector<std::uint64_t>\
    \ ways(s.size() + 1);\n        best[0] = 0;\n        ways[0] = 1 % mod;\n    \
    \    std::set<std::string_view> distinct(view.begin(), view.end());\n        for\
    \ (std::size_t r = 1; r <= s.size(); ++r)\n            for (auto w : distinct)\
    \ if (r >= w.size() && s.substr(r - w.size(), w.size()) == w) {\n            \
    \    const auto l = r - w.size();\n                if (best[l] == inf) continue;\n\
    \                best[r] = std::min(best[r], best[l] + 1);\n                ways[r]\
    \ = add_mod_oracle(ways[r], ways[l], mod);\n            }\n        assert(got.min_words\
    \ == best && got.ways == ways);\n        for (std::size_t r = 0; r <= s.size();\
    \ ++r) {\n            const auto w = got.decomposition(r);\n            assert(w.has_value()\
    \ == (best[r] != inf));\n            if (w) {\n                std::size_t at\
    \ = 0;\n                assert(w->size() == best[r]);\n                for (const\
    \ auto& piece : *w) {\n                    assert(piece.begin == at && piece.word\
    \ < words.size());\n                    assert(s.substr(at, piece.end - at) ==\
    \ words[piece.word]);\n                    at = piece.end;\n                }\n\
    \                assert(at == r);\n            }\n        }\n    }\n    {\n  \
    \      const std::string_view words[] = {\"a\", \"aa\", \"a\"};\n        const\
    \ DictionarySegmentation dict(words);\n        constexpr auto mod = std::numeric_limits<std::uint64_t>::max()\
    \ - 42;\n        constexpr std::size_t n = 300000;\n        const std::string\
    \ s(n, 'a');\n        const auto out = dict.analyze(s, mod);\n        std::uint64_t\
    \ a = 1, b = 1;\n        for (std::size_t i = 2; i <= n; ++i) { auto c = add_mod_oracle(a,\
    \ b, mod); a = b; b = c; }\n        assert(out.ways.back() == b && out.min_words.back()\
    \ == n / 2);\n        const auto match = MinimumSubsequenceWindow(std::string(9000,\
    \ 'a')).query(s);\n        assert(match && match->first == 0 && match->second\
    \ == 9000);\n        const DynamicParentheses ix(std::string(n / 2, '(') + std::string(n\
    \ / 2, ')'));\n        assert(ix.query(0, n).balanced() && ix.match(0) == n -\
    \ 1 && ix.match(n - 1) == 0);\n    }\n}\n"
  dependsOn:
  - daily/string/DictionarySegmentation.hpp
  - daily/string/AhoCorasick.hpp
  - daily/string/DynamicParentheses.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/string/LexicographicQuotaSubsequence.hpp
  - daily/string/MinimumSubsequenceWindow.hpp
  isVerificationFile: false
  path: tests/daily_text_selection.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_selection.cpp
layout: document
redirect_from:
- /library/tests/daily_text_selection.cpp
- /library/tests/daily_text_selection.cpp.html
title: tests/daily_text_selection.cpp
---
