---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
    title: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DynamicDictionaryOccurrences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicDictionaryOccurrences.hpp
  bundledCode: "#line 2 \"daily/string/DynamicDictionaryOccurrences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DynamicDictionaryOccurrences.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n#include <cstdint>\n#line 7 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n#include <memory>\n#line 9 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n#include <string>\n#line 11 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n#include <unordered_map>\n#line 14 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<std::size_t Sigma = 26, class Alphabet\
    \ = LowercaseAlphabet>\nclass DynamicDictionaryOccurrences {\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    using U = std::uint64_t;\n    using I = std::size_t;\n    struct\
    \ Wide {\n        U low = 0, high = 0;\n        void add(U x) { low += x; high\
    \ += low < x; }\n    };\n    struct Bucket {\n        std::vector<std::string>\
    \ words;\n        AhoCorasick<Sigma, Alphabet> index;\n        std::vector<U>\
    \ suffix_count;\n        Bucket(std::vector<std::string> w, const Alphabet& alphabet)\n\
    \            : words(std::move(w)), index(words, alphabet), suffix_count(index.states())\
    \ {\n            for (I i = 0; i < words.size(); ++i) ++suffix_count[index.terminal_state(i)];\n\
    \            for (int v : index.bfs_order()) if (v) suffix_count[v] += suffix_count[index.failure(v)];\n\
    \        }\n    };\n    struct Forest {\n        std::vector<std::unique_ptr<Bucket>>\
    \ slots;\n        I events = 0;\n        void push(std::string_view word, const\
    \ Alphabet& alphabet) {\n            if (events == std::numeric_limits<I>::max())\
    \ throw std::length_error(\"dictionary history too large\");\n            I k\
    \ = 0, len = 1;\n            while (k < slots.size() && slots[k]) len += slots[k++]->words.size();\n\
    \            std::vector<std::string> merged;\n            merged.reserve(len);\n\
    \            merged.emplace_back(word);\n            for (I j = 0; j < k; ++j)\n\
    \                merged.insert(merged.end(), slots[j]->words.begin(), slots[j]->words.end());\n\
    \            auto next = std::make_unique<Bucket>(std::move(merged), alphabet);\n\
    \            if (k == slots.size()) slots.emplace_back();\n            for (I\
    \ i = 0; i < k; ++i) slots[i].reset();\n            slots[k] = std::move(next);\n\
    \            ++events;\n        }\n        Wide query(std::string_view text) const\
    \ {\n            Wide total;\n            for (const auto& bucket : slots) if\
    \ (bucket) {\n                int state = 0;\n                for (char ch : text)\
    \ {\n                    state = bucket->index.advance(state, ch);\n         \
    \           total.add(bucket->suffix_count[state]);\n                }\n     \
    \       }\n            return total;\n        }\n    };\n    Alphabet alphabet_;\n\
    \    Forest added_, removed_;\n    std::unordered_map<std::string, I> live_;\n\
    \    void validate(std::string_view text) const {\n        for (char c : text)\n\
    \            if (static_cast<std::size_t>(alphabet_(c)) >= Sigma)\n          \
    \      throw std::invalid_argument(\"character outside alphabet\");\n    }\npublic:\n\
    \    explicit DynamicDictionaryOccurrences(Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {}\n    void insert(std::string_view word) {\n        if (word.empty()) throw\
    \ std::invalid_argument(\"empty dictionary word\");\n        validate(word);\n\
    \        const auto [it, fresh] = live_.try_emplace(std::string(word), 0);\n \
    \       try {\n            added_.push(it->first, alphabet_);\n        } catch\
    \ (...) {\n            if (fresh) live_.erase(it);\n            throw;\n     \
    \   }\n        ++it->second;\n    }\n    bool erase(std::string_view word) {\n\
    \        const auto it = live_.find(std::string(word));\n        if (it == live_.end())\
    \ return false;\n        removed_.push(it->first, alphabet_);\n        if (!--it->second)\
    \ live_.erase(it);\n        return true;\n    }\n    U count(std::string_view\
    \ text) const {\n        validate(text);\n        const auto a = added_.query(text),\
    \ b = removed_.query(text);\n        const U high = a.high - b.high - (a.low <\
    \ b.low);\n        if (high) throw std::overflow_error(\"active occurrence count\
    \ exceeds uint64_t\");\n        return a.low - b.low;\n    }\n    // Discard historical\
    \ insertions/deletions; no change to the active multiset.\n    void compact()\
    \ {\n        Forest next;\n        for (const auto& [word, copies] : live_)\n\
    \            for (I i = 0; i < copies; ++i) next.push(word, alphabet_);\n    \
    \    added_ = std::move(next);\n        removed_ = Forest{};\n    }\n};\n\nstruct\
    \ DynamicDictionaryByteAlphabet {\n    unsigned char operator()(char ch) const\
    \ { return static_cast<unsigned char>(ch); }\n};\nusing ByteDynamicDictionaryOccurrences\
    \ = DynamicDictionaryOccurrences<256, DynamicDictionaryByteAlphabet>;\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicDictionaryOccurrences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DynamicDictionaryOccurrences.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <memory>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <unordered_map>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<std::size_t Sigma = 26, class Alphabet =\
    \ LowercaseAlphabet>\nclass DynamicDictionaryOccurrences {\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    using U = std::uint64_t;\n    using I = std::size_t;\n    struct\
    \ Wide {\n        U low = 0, high = 0;\n        void add(U x) { low += x; high\
    \ += low < x; }\n    };\n    struct Bucket {\n        std::vector<std::string>\
    \ words;\n        AhoCorasick<Sigma, Alphabet> index;\n        std::vector<U>\
    \ suffix_count;\n        Bucket(std::vector<std::string> w, const Alphabet& alphabet)\n\
    \            : words(std::move(w)), index(words, alphabet), suffix_count(index.states())\
    \ {\n            for (I i = 0; i < words.size(); ++i) ++suffix_count[index.terminal_state(i)];\n\
    \            for (int v : index.bfs_order()) if (v) suffix_count[v] += suffix_count[index.failure(v)];\n\
    \        }\n    };\n    struct Forest {\n        std::vector<std::unique_ptr<Bucket>>\
    \ slots;\n        I events = 0;\n        void push(std::string_view word, const\
    \ Alphabet& alphabet) {\n            if (events == std::numeric_limits<I>::max())\
    \ throw std::length_error(\"dictionary history too large\");\n            I k\
    \ = 0, len = 1;\n            while (k < slots.size() && slots[k]) len += slots[k++]->words.size();\n\
    \            std::vector<std::string> merged;\n            merged.reserve(len);\n\
    \            merged.emplace_back(word);\n            for (I j = 0; j < k; ++j)\n\
    \                merged.insert(merged.end(), slots[j]->words.begin(), slots[j]->words.end());\n\
    \            auto next = std::make_unique<Bucket>(std::move(merged), alphabet);\n\
    \            if (k == slots.size()) slots.emplace_back();\n            for (I\
    \ i = 0; i < k; ++i) slots[i].reset();\n            slots[k] = std::move(next);\n\
    \            ++events;\n        }\n        Wide query(std::string_view text) const\
    \ {\n            Wide total;\n            for (const auto& bucket : slots) if\
    \ (bucket) {\n                int state = 0;\n                for (char ch : text)\
    \ {\n                    state = bucket->index.advance(state, ch);\n         \
    \           total.add(bucket->suffix_count[state]);\n                }\n     \
    \       }\n            return total;\n        }\n    };\n    Alphabet alphabet_;\n\
    \    Forest added_, removed_;\n    std::unordered_map<std::string, I> live_;\n\
    \    void validate(std::string_view text) const {\n        for (char c : text)\n\
    \            if (static_cast<std::size_t>(alphabet_(c)) >= Sigma)\n          \
    \      throw std::invalid_argument(\"character outside alphabet\");\n    }\npublic:\n\
    \    explicit DynamicDictionaryOccurrences(Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {}\n    void insert(std::string_view word) {\n        if (word.empty()) throw\
    \ std::invalid_argument(\"empty dictionary word\");\n        validate(word);\n\
    \        const auto [it, fresh] = live_.try_emplace(std::string(word), 0);\n \
    \       try {\n            added_.push(it->first, alphabet_);\n        } catch\
    \ (...) {\n            if (fresh) live_.erase(it);\n            throw;\n     \
    \   }\n        ++it->second;\n    }\n    bool erase(std::string_view word) {\n\
    \        const auto it = live_.find(std::string(word));\n        if (it == live_.end())\
    \ return false;\n        removed_.push(it->first, alphabet_);\n        if (!--it->second)\
    \ live_.erase(it);\n        return true;\n    }\n    U count(std::string_view\
    \ text) const {\n        validate(text);\n        const auto a = added_.query(text),\
    \ b = removed_.query(text);\n        const U high = a.high - b.high - (a.low <\
    \ b.low);\n        if (high) throw std::overflow_error(\"active occurrence count\
    \ exceeds uint64_t\");\n        return a.low - b.low;\n    }\n    // Discard historical\
    \ insertions/deletions; no change to the active multiset.\n    void compact()\
    \ {\n        Forest next;\n        for (const auto& [word, copies] : live_)\n\
    \            for (I i = 0; i < copies; ++i) next.push(word, alphabet_);\n    \
    \    added_ = std::move(next);\n        removed_ = Forest{};\n    }\n};\n\nstruct\
    \ DynamicDictionaryByteAlphabet {\n    unsigned char operator()(char ch) const\
    \ { return static_cast<unsigned char>(ch); }\n};\nusing ByteDynamicDictionaryOccurrences\
    \ = DynamicDictionaryOccurrences<256, DynamicDictionaryByteAlphabet>;\n\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/DynamicDictionaryOccurrences.hpp
  requiredBy:
  - tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DynamicDictionaryOccurrences.hpp
layout: document
title: "\u672A\u767B\u9332\u8A9E\u3092\u8FFD\u52A0\u30FB\u524A\u9664\u3067\u304D\u308B\
  \u8F9E\u66F8\u306E\u90E8\u5206\u6587\u5B57\u5217\u7167\u5408"
---

## 問題

辞書への語の追加・削除と、テキストに現れる現在の全辞書語の出現総数を求める照会を処理する。追加する語は前もって固定しなくてよい。

## API

- `eez::daily::DynamicDictionaryOccurrences<>`：小文字英字版。任意バイトなら `ByteDynamicDictionaryOccurrences`。
- `insert(word)`：空でない語を1個追加する。 `erase(word)`：同一の語を1個除き、存在した場合だけ真を返す。
- `count(text)`：重なりを許して全出現を数え、登録の重複は倍率として扱う。真の答えが `uint64_t` を超えると例外。
- `compact()`：現在の多重集合から構造を再構築し、削除済みの履歴を捨てる。

~~~cpp
#include "daily/string/DynamicDictionaryOccurrences.hpp"
#include <cassert>
int main() {
    eez::daily::DynamicDictionaryOccurrences dictionary;
    dictionary.insert("aba");
    dictionary.insert("ba");
    assert(dictionary.count("ababa") == 4);
    assert(dictionary.erase("ba") && dictionary.count("ababa") == 2);
}
~~~

## 計算量

圧縮後の追加・削除イベント数の合計を $H$ とする。$H\ge2$ なら、各語はその区間で $O(\log H)$ 回のオートマトン構築に参加する。
文字種数を $\Sigma$、イベントの総文字数を $L$ とすると、$H\ge2$ で累積の構築時間は $O(\Sigma(L+H)\log H)$。1イベントなら1つだけ構築し、構築時間は $O(\Sigma L)$。
$H\ge2$ で長さ $N>0$ のテキスト照会は $O(N\log H)$、空テキストでも保存した枠を調べるため $O(\log H)$。$H\le1$ なら非空テキストで $O(N)$、空なら定数時間。
