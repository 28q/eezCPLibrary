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
    - https://28q.github.io/eezCPLibrary/daily/string/GappedPattern.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/GappedPattern.hpp
  bundledCode: "#line 2 \"daily/string/GappedPattern.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/GappedPattern.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/string/GappedPattern.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/string/GappedPattern.hpp\"\n#include <optional>\n\
    #include <span>\n#line 13 \"daily/string/GappedPattern.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>\n\
    class GappedPattern {\npublic:\n    struct Gap { std::size_t min, max; };\n  \
    \  using Interval = std::pair<std::size_t, std::size_t>;\n    struct Result {\n\
    \        std::vector<std::size_t> ends;\n        std::optional<std::vector<Interval>>\
    \ earliest_ending;\n    };\nprivate:\n    static std::span<const std::string_view>\
    \ checked(std::span<const std::string_view> blocks,\n                        \
    \                              std::span<const Gap> gaps) {\n        if (blocks.empty()\
    \ || gaps.size() != blocks.size() - 1)\n            throw std::invalid_argument(\"\
    gapped pattern length\");\n        for (auto b : blocks) if (b.empty()) throw\
    \ std::invalid_argument(\"empty literal block\");\n        for (const auto& g\
    \ : gaps) if (g.min > g.max) throw std::invalid_argument(\"inverted gap\");\n\
    \        return blocks;\n    }\n    AhoCorasick<Sigma, Alphabet> aho_;\n    std::vector<Gap>\
    \ gaps_;\n    std::size_t k_;\npublic:\n    GappedPattern(std::span<const std::string_view>\
    \ blocks, std::span<const Gap> gaps, Alphabet alphabet = {})\n        : aho_(checked(blocks,\
    \ gaps), std::move(alphabet)), gaps_(gaps.begin(), gaps.end()), k_(blocks.size())\
    \ {}\n    Result analyze(std::string_view text) const {\n        using I = std::size_t;\n\
    \        constexpr auto none = std::numeric_limits<I>::max();\n        std::vector<std::vector<Interval>>\
    \ hits(k_);\n        aho_.for_each_match(text, [&](I id, I l, I r) { hits[id].emplace_back(l,\
    \ r); });\n        std::vector<std::vector<I>> parents(k_);\n        for (I i\
    \ = 1; i < k_; ++i) {\n            const auto [lo, hi] = gaps_[i - 1];\n     \
    \       const auto& prev = hits[i - 1];\n            I j = 0;\n            auto&\
    \ reach = parents[i];\n            reach.resize(hits[i].size(), none);\n     \
    \       for (I x = 0; x < hits[i].size(); ++x) {\n                const auto l\
    \ = hits[i][x].first;\n                if (l < lo) continue;\n               \
    \ const I from = l < hi ? 0 : l - hi, to = l - lo;\n                while (j <\
    \ prev.size() && (prev[j].second < from || (i > 1 && parents[i - 1][j] == none)))\
    \ ++j;\n                if (j < prev.size() && prev[j].second <= to) reach[x]\
    \ = j;\n            }\n        }\n        Result result;\n        for (I x = 0;\
    \ x < hits.back().size(); ++x) {\n            if (k_ > 1 && parents.back()[x]\
    \ == none) continue;\n            result.ends.push_back(hits.back()[x].second);\n\
    \            if (result.earliest_ending) continue;\n            auto& lists =\
    \ result.earliest_ending.emplace(k_);\n            I at = x;\n            for\
    \ (I j = k_; j > 0; --j) {\n                lists[j - 1] = hits[j - 1][at];\n\
    \                if (j > 1) at = parents[j - 1][at];\n            }\n        }\n\
    \        return result;\n    }\n};\n\nstruct GappedByteAlphabet {\n    unsigned\
    \ char operator()(char c) const { return static_cast<unsigned char>(c); }\n};\n\
    using ByteGappedPattern = GappedPattern<256, GappedByteAlphabet>;\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GappedPattern.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/GappedPattern.hpp.html\n#include\
    \ \"AhoCorasick.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::size_t\
    \ Sigma = 26, class Alphabet = LowercaseAlphabet>\nclass GappedPattern {\npublic:\n\
    \    struct Gap { std::size_t min, max; };\n    using Interval = std::pair<std::size_t,\
    \ std::size_t>;\n    struct Result {\n        std::vector<std::size_t> ends;\n\
    \        std::optional<std::vector<Interval>> earliest_ending;\n    };\nprivate:\n\
    \    static std::span<const std::string_view> checked(std::span<const std::string_view>\
    \ blocks,\n                                                      std::span<const\
    \ Gap> gaps) {\n        if (blocks.empty() || gaps.size() != blocks.size() - 1)\n\
    \            throw std::invalid_argument(\"gapped pattern length\");\n       \
    \ for (auto b : blocks) if (b.empty()) throw std::invalid_argument(\"empty literal\
    \ block\");\n        for (const auto& g : gaps) if (g.min > g.max) throw std::invalid_argument(\"\
    inverted gap\");\n        return blocks;\n    }\n    AhoCorasick<Sigma, Alphabet>\
    \ aho_;\n    std::vector<Gap> gaps_;\n    std::size_t k_;\npublic:\n    GappedPattern(std::span<const\
    \ std::string_view> blocks, std::span<const Gap> gaps, Alphabet alphabet = {})\n\
    \        : aho_(checked(blocks, gaps), std::move(alphabet)), gaps_(gaps.begin(),\
    \ gaps.end()), k_(blocks.size()) {}\n    Result analyze(std::string_view text)\
    \ const {\n        using I = std::size_t;\n        constexpr auto none = std::numeric_limits<I>::max();\n\
    \        std::vector<std::vector<Interval>> hits(k_);\n        aho_.for_each_match(text,\
    \ [&](I id, I l, I r) { hits[id].emplace_back(l, r); });\n        std::vector<std::vector<I>>\
    \ parents(k_);\n        for (I i = 1; i < k_; ++i) {\n            const auto [lo,\
    \ hi] = gaps_[i - 1];\n            const auto& prev = hits[i - 1];\n         \
    \   I j = 0;\n            auto& reach = parents[i];\n            reach.resize(hits[i].size(),\
    \ none);\n            for (I x = 0; x < hits[i].size(); ++x) {\n             \
    \   const auto l = hits[i][x].first;\n                if (l < lo) continue;\n\
    \                const I from = l < hi ? 0 : l - hi, to = l - lo;\n          \
    \      while (j < prev.size() && (prev[j].second < from || (i > 1 && parents[i\
    \ - 1][j] == none))) ++j;\n                if (j < prev.size() && prev[j].second\
    \ <= to) reach[x] = j;\n            }\n        }\n        Result result;\n   \
    \     for (I x = 0; x < hits.back().size(); ++x) {\n            if (k_ > 1 &&\
    \ parents.back()[x] == none) continue;\n            result.ends.push_back(hits.back()[x].second);\n\
    \            if (result.earliest_ending) continue;\n            auto& lists =\
    \ result.earliest_ending.emplace(k_);\n            I at = x;\n            for\
    \ (I j = k_; j > 0; --j) {\n                lists[j - 1] = hits[j - 1][at];\n\
    \                if (j > 1) at = parents[j - 1][at];\n            }\n        }\n\
    \        return result;\n    }\n};\n\nstruct GappedByteAlphabet {\n    unsigned\
    \ char operator()(char c) const { return static_cast<unsigned char>(c); }\n};\n\
    using ByteGappedPattern = GappedPattern<256, GappedByteAlphabet>;\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/GappedPattern.hpp
  requiredBy:
  - tests/daily_text_grammar_and_packing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/GappedPattern.hpp
layout: document
title: "\u6587\u5B57\u30D6\u30ED\u30C3\u30AF\u3092\u6307\u5B9A\u7BC4\u56F2\u306E\u9593\
  \u9694\u3067\u3064\u306A\u3050\u7167\u5408"
---

## 問題

固定した文字列ブロックの並びと、隣り合うブロック間に置ける文字数の上下限に対して、テキスト内で全ブロックを順に照合できる終端と、その配置の一例を求める。

## API

- `eez::daily::GappedPattern<>(blocks,gaps)`：小文字英字版。任意バイトなら `ByteGappedPattern`。空でないブロックを $K\ge1$ 個と、ちょうど $K-1$ 個の `Gap{min,max}` を渡す。各間隔は非負の閉区間。ブロック不足、空ブロック、個数不一致、逆転した間隔は `std::invalid_argument`。
- `analyze(text)`：最後のブロックの半開区間右端を、重複なしの昇順で `ends` に返す。最も早く終わる配置1つを `earliest_ending` に、ブロック順の半開区間の列で返す。一致がなければ `ends` は空、`earliest_ending` は `std::nullopt`。
- 間隔は、前ブロックの半開区間の右端と次の左端との差。ブロックの外側には制約を課さない。小文字英字版ではブロック・テキストともに英小文字以外を含めると `std::invalid_argument`。

~~~cpp
#include "daily/string/GappedPattern.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view p[]{"ab", "cd"};
    const eez::daily::GappedPattern<>::Gap gap[] = { {1, 2} };
    const eez::daily::GappedPattern matcher(p, gap);
    const auto a = matcher.analyze("abxcdabcd");
    assert(a.ends.size() == 1 && a.ends[0] == 5);
}
~~~

## 計算量

ブロック総長 $D$、文字種数 $\Sigma$、オートマトン状態数 $S$ に対して構築時間 $O(D+S\Sigma)$、保持領域 $O(S\Sigma+K)$。
テキスト長 $N$、一致イベント総数 $E$（同じ文字列が別のブロックにある場合は別々に数える）、ブロック数 $K$ に対して、1照会の時間 $O(N+E+K)$、追加空間 $O(E+K)$。
