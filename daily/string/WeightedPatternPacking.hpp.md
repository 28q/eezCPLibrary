---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_grammar_and_packing.cpp
    title: tests/daily_text_grammar_and_packing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WeightedPatternPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedPatternPacking.hpp
  bundledCode: "#line 2 \"daily/string/WeightedPatternPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedPatternPacking.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/string/WeightedPatternPacking.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/string/WeightedPatternPacking.hpp\"\n\
    #include <cstdint>\n#line 8 \"daily/string/WeightedPatternPacking.hpp\"\n#include\
    \ <span>\n#line 13 \"daily/string/WeightedPatternPacking.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>\n\
    class WeightedPatternPacking {\npublic:\n    struct Match { std::size_t word,\
    \ begin, end; };\n    struct Result { std::uint64_t weight; std::vector<Match>\
    \ matches; };\nprivate:\n    static std::span<const std::string_view> checked(std::span<const\
    \ std::string_view> words,\n                                                 \
    \     std::span<const std::uint64_t> weights) {\n        if (words.size() != weights.size())\
    \ throw std::invalid_argument(\"pattern packing weight count\");\n        for\
    \ (auto w : words) if (w.empty()) throw std::invalid_argument(\"empty packing\
    \ pattern\");\n        return words;\n    }\n    AhoCorasick<Sigma, Alphabet>\
    \ aho_;\n    std::vector<std::uint64_t> weights_;\npublic:\n    WeightedPatternPacking(std::span<const\
    \ std::string_view> words, std::span<const std::uint64_t> weights,\n         \
    \                  Alphabet alphabet = {})\n        : aho_(checked(words, weights),\
    \ std::move(alphabet)), weights_(weights.begin(), weights.end()) {}\n\n    Result\
    \ maximize(std::string_view text, std::size_t gap = 0) const {\n        using\
    \ I = std::size_t;\n        if (text.size() == std::numeric_limits<I>::max())\
    \ throw std::length_error(\"packing text too large\");\n        const auto n =\
    \ text.size();\n        std::vector<std::uint64_t> best(n + 1);\n        std::vector<Match>\
    \ take(n + 1);\n        I reached = 0;\n        const auto advance = [&](I r)\
    \ {\n            while (reached < r) {\n                best[reached + 1] = best[reached];\n\
    \                ++reached;\n            }\n        };\n        aho_.for_each_match(text,\
    \ [&](I id, I l, I r) {\n            advance(r);\n            const auto v = best[l\
    \ < gap ? 0 : l - gap], w = weights_[id];\n            if (w > std::numeric_limits<std::uint64_t>::max()\
    \ - v)\n                throw std::overflow_error(\"packing optimum exceeds uint64_t\"\
    );\n            if (v + w > best[r]) {\n                best[r] = v + w;\n   \
    \             take[r] = {id, l, r};\n            }\n        });\n        advance(n);\n\
    \        Result out{best[n], {}};\n        for (I r = n; r;) {\n            const\
    \ auto pick = take[r];\n            if (!pick.end) { --r; continue; }\n      \
    \      out.matches.push_back(pick);\n            r = pick.begin < gap ? 0 : pick.begin\
    \ - gap;\n        }\n        std::reverse(out.matches.begin(), out.matches.end());\n\
    \        return out;\n    }\n};\n\nstruct PackingByteAlphabet {\n    unsigned\
    \ char operator()(char c) const { return static_cast<unsigned char>(c); }\n};\n\
    using ByteWeightedPatternPacking = WeightedPatternPacking<256, PackingByteAlphabet>;\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedPatternPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WeightedPatternPacking.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>\n\
    class WeightedPatternPacking {\npublic:\n    struct Match { std::size_t word,\
    \ begin, end; };\n    struct Result { std::uint64_t weight; std::vector<Match>\
    \ matches; };\nprivate:\n    static std::span<const std::string_view> checked(std::span<const\
    \ std::string_view> words,\n                                                 \
    \     std::span<const std::uint64_t> weights) {\n        if (words.size() != weights.size())\
    \ throw std::invalid_argument(\"pattern packing weight count\");\n        for\
    \ (auto w : words) if (w.empty()) throw std::invalid_argument(\"empty packing\
    \ pattern\");\n        return words;\n    }\n    AhoCorasick<Sigma, Alphabet>\
    \ aho_;\n    std::vector<std::uint64_t> weights_;\npublic:\n    WeightedPatternPacking(std::span<const\
    \ std::string_view> words, std::span<const std::uint64_t> weights,\n         \
    \                  Alphabet alphabet = {})\n        : aho_(checked(words, weights),\
    \ std::move(alphabet)), weights_(weights.begin(), weights.end()) {}\n\n    Result\
    \ maximize(std::string_view text, std::size_t gap = 0) const {\n        using\
    \ I = std::size_t;\n        if (text.size() == std::numeric_limits<I>::max())\
    \ throw std::length_error(\"packing text too large\");\n        const auto n =\
    \ text.size();\n        std::vector<std::uint64_t> best(n + 1);\n        std::vector<Match>\
    \ take(n + 1);\n        I reached = 0;\n        const auto advance = [&](I r)\
    \ {\n            while (reached < r) {\n                best[reached + 1] = best[reached];\n\
    \                ++reached;\n            }\n        };\n        aho_.for_each_match(text,\
    \ [&](I id, I l, I r) {\n            advance(r);\n            const auto v = best[l\
    \ < gap ? 0 : l - gap], w = weights_[id];\n            if (w > std::numeric_limits<std::uint64_t>::max()\
    \ - v)\n                throw std::overflow_error(\"packing optimum exceeds uint64_t\"\
    );\n            if (v + w > best[r]) {\n                best[r] = v + w;\n   \
    \             take[r] = {id, l, r};\n            }\n        });\n        advance(n);\n\
    \        Result out{best[n], {}};\n        for (I r = n; r;) {\n            const\
    \ auto pick = take[r];\n            if (!pick.end) { --r; continue; }\n      \
    \      out.matches.push_back(pick);\n            r = pick.begin < gap ? 0 : pick.begin\
    \ - gap;\n        }\n        std::reverse(out.matches.begin(), out.matches.end());\n\
    \        return out;\n    }\n};\n\nstruct PackingByteAlphabet {\n    unsigned\
    \ char operator()(char c) const { return static_cast<unsigned char>(c); }\n};\n\
    using ByteWeightedPatternPacking = WeightedPatternPacking<256, PackingByteAlphabet>;\n\
    \n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/WeightedPatternPacking.hpp
  requiredBy:
  - tests/daily_text_grammar_and_packing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WeightedPatternPacking.hpp
layout: document
title: "\u91CD\u306A\u3089\u306A\u3044\u8F9E\u66F8\u30D1\u30BF\u30FC\u30F3\u306E\u6700\
  \u5927\u91CD\u307F\u9078\u629E"
---

## 問題

重み付き辞書・テキスト・必要な間隔に対して、重なりを避けて選べる辞書語の出現の重み合計の最大値と選び方を求める。

## API

- `eez::daily::WeightedPatternPacking<>(words,weights)`：小文字英字版。任意バイトなら `ByteWeightedPatternPacking`。語は空でなく、重みは各語IDに対する `uint64_t`。空語・語数と重み数の不一致は `invalid_argument`。同一内容の語でもIDと重みは区別する。
- `maximize(text,gap=0)`：最大値の `weight` と、選んだ出現を本文の順に並べた `matches` を返す。各要素は `word,begin,end` で、`word` は入力辞書の0始まりID、区間は0始まりの半開区間。
- 連続する採用出現の間に少なくとも `gap` バイトを空ける。本文の先頭や末尾には間隔の指定はなく、空の選択も許す。`gap=0` なら隣接してもよい。最大値が `UINT64_MAX` を超えれば `overflow_error`。最大値が同じ場合の選び方は保証しない。

~~~cpp
#include "daily/string/WeightedPatternPacking.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view p[]{"aa", "a"};
    const std::uint64_t weights[]{5, 2};
    const eez::daily::WeightedPatternPacking matcher(p, weights);
    const auto r = matcher.maximize("aaaaa", 1);
    assert(r.weight == 10 && r.matches.size() == 2);
}
~~~

## 計算量

辞書総長 $D$、文字種数 $\Sigma$、オートマトン状態数 $S$ に対して構築 $O(D+S\Sigma)$。
テキスト長 $N>0$、重複IDを含む辞書出現イベント数 $E$ に対し、選択・復元は時間 $O(N+E)$、追加空間 $O(N)$。空のテキストでは定数時間・空間。
