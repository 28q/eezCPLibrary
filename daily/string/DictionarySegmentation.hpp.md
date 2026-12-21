---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_selection.cpp
    title: tests/daily_text_selection.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DictionarySegmentation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DictionarySegmentation.hpp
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
    \ = DictionarySegmentation<256, SegmentationByteAlphabet>;\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DictionarySegmentation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DictionarySegmentation.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<std::size_t Sigma = 26, class Alphabet =\
    \ LowercaseAlphabet>\nclass DictionarySegmentation {\npublic:\n    static constexpr\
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
    \ = DictionarySegmentation<256, SegmentationByteAlphabet>;\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/DictionarySegmentation.hpp
  requiredBy:
  - tests/daily_text_selection.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DictionarySegmentation.hpp
layout: document
title: "\u8F9E\u66F8\u8A9E\u3078\u306E\u533A\u5207\u308A\u65B9\u306E\u6700\u5C0F\u8A9E\
  \u6570\u30FB\u500B\u6570\u30FB\u5FA9\u5143"
---

## 問題

辞書とテキストに対して、各接頭辞を辞書語で区切る方法の個数・最小語数・最小語数を達成する区切り方を求める。

## API

- `eez::daily::DictionarySegmentation<>(words)`：小文字英字の辞書。全バイトを使う場合は `ByteDictionarySegmentation`。辞書は `span<const string_view>` で渡す。空語は `invalid_argument`。同じ語の登録は1語として数え、復元に最初のIDを使う。
- `analyze(text,mod=1000000007)`：長さ $N+1$ の `min_words` と `ways` を返し、添字は接頭辞の長さ。`ways` は最小語数に限らない全区切り方の個数を正の法 `mod` で割った剰余。法0は `invalid_argument`。
- 結果の `decomposition(prefix)`：最小語数を達成する `{word,begin,end}` の列。 `word` は入力辞書の0始まりID。区間は0始まりの半開区間。不可能なら `nullopt`、空接頭辞なら空列、長さが $N$ を超えると `out_of_range`。
- 分割可能性は `min_words[prefix] != unreachable` で判定する。`ways[prefix]==0` でも分割可能な場合がある。長さ0の最小語数は0、個数は $1\bmod\mathrm{mod}$。

~~~cpp
#include "daily/string/DictionarySegmentation.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"a", "aa", "aa"};
    const eez::daily::DictionarySegmentation dict(words);
    const auto r = dict.analyze("aaa", 100);
    assert(r.min_words[3] == 2 && r.ways[3] == 3);
    assert(r.decomposition(3)->size() == 2);
}
~~~

## 計算量

構築は辞書の総長 $D$、オートマトンの状態数 $S$、文字種数 $\Sigma$ に対して時間 $O(D+S\Sigma)$、空間 $O(D+S\Sigma)$。
テキスト長 $N>0$ に対して解析時間 $O(N+E)$、追加空間 $O(N)$。$E$ は内部で列挙する一致イベント数で、結果の個数では重複語を数えないが、時間には重複IDの分も含まれる。
復元は返す語数に比例する。空のテキストの解析や空接頭辞の復元は定数時間。
