---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_minimum_pattern_window.cpp
    title: tests/daily_minimum_pattern_window.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/MinimumPatternWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumPatternWindow.hpp
  bundledCode: "#line 2 \"daily/string/MinimumPatternWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumPatternWindow.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/string/MinimumPatternWindow.hpp\"\
    \n#include <map>\n#include <optional>\n#include <set>\n#include <span>\n#line\
    \ 14 \"daily/string/MinimumPatternWindow.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ PatternWindowRequirement { std::string_view pattern; std::size_t count; };\n\
    \ntemplate<std::size_t Sigma=26,class Alphabet=LowercaseAlphabet>\nclass MinimumPatternWindow\
    \ {\npublic:\n    using Window=std::pair<std::size_t,std::size_t>;\n\n    explicit\
    \ MinimumPatternWindow(std::span<const PatternWindowRequirement> requirements,\n\
    \                                  Alphabet alphabet={})\n        : MinimumPatternWindow(prepare(requirements),std::move(alphabet))\
    \ {}\n\n    std::size_t pattern_count() const { return quota_.size(); }\n\n  \
    \  std::optional<Window> shortest_window(std::string_view text) const {\n    \
    \    if (quota_.empty()) return Window{0,0};\n        std::optional<Window> out;\n\
    \        std::set<std::pair<Id,Id>> front;\n        scan(text,[&](Id id,std::optional<Id>\
    \ old,Id l,Id r) {\n            if (old) front.erase({*old,id});\n           \
    \ front.emplace(l,id);\n            if (front.size()==quota_.size()) improve(out,{front.begin()->first,r});\n\
    \        });\n        return out;\n    }\n\n    // One result per distinct positive-quota\
    \ pattern, in first-appearance order.\n    std::vector<std::optional<Window>>\
    \ shortest_for_each(std::string_view text) const {\n        std::vector<std::optional<Window>>\
    \ out(quota_.size());\n        scan(text,[&](Id id,std::optional<Id>,Id l,Id r)\
    \ { improve(out[id],{l,r}); });\n        return out;\n    }\n\nprivate:\n    using\
    \ Id=std::size_t;\n    struct Prepared {\n        std::vector<std::string_view>\
    \ words;\n        std::vector<Id> quota;\n    };\n    struct Bucket {\n      \
    \  std::vector<Id> recent;\n        Id head=0;\n    };\n\n    AhoCorasick<Sigma,Alphabet>\
    \ aho_;\n    std::vector<Id> quota_;\n\n    MinimumPatternWindow(Prepared ready,Alphabet\
    \ alphabet)\n        : aho_(ready.words,std::move(alphabet)),quota_(std::move(ready.quota))\
    \ {}\n\n    static Prepared prepare(std::span<const PatternWindowRequirement>\
    \ req) {\n        Prepared ready;\n        std::map<std::string_view,Id> ids;\n\
    \        for (const auto& [word,count]:req) {\n            if (!count) continue;\n\
    \            if (word.empty()) throw std::invalid_argument(\"minimum pattern window\
    \ has an empty pattern\");\n            const auto [it,fresh]=ids.try_emplace(word,ready.words.size());\n\
    \            if (fresh) {\n                ready.words.push_back(word);\n    \
    \            ready.quota.push_back(count);\n            } else {\n           \
    \     auto& q=ready.quota[it->second];\n                if (q>std::numeric_limits<Id>::max()-count)\n\
    \                    throw std::length_error(\"minimum pattern window quota overflow\"\
    );\n                q+=count;\n            }\n        }\n        return ready;\n\
    \    }\n\n    template<class Visit>\n    void scan(std::string_view text,Visit\
    \ visit) const {\n        if (quota_.empty()) return;\n        std::vector<Bucket>\
    \ buckets(quota_.size());\n        aho_.for_each_match(text,[&](Id id,Id left,Id\
    \ right) {\n            auto& b=buckets[id];\n            const auto need=quota_[id];\n\
    \            std::optional<Id> old;\n            if (b.recent.size()<need) {\n\
    \                b.recent.push_back(left);\n                if (b.recent.size()<need)\
    \ return;\n            } else {\n                old=b.recent[b.head];\n     \
    \           b.recent[b.head++]=left;\n                if (b.head==need) b.head=0;\n\
    \            }\n            visit(id,old,b.recent[b.head],right);\n        });\n\
    \    }\n\n    static void improve(std::optional<Window>& out,Window x) {\n   \
    \     const auto len=x.second-x.first;\n        if (!out || std::pair{len,x.first}<std::pair{out->second-out->first,out->first})\
    \ out=x;\n    }\n};\n\nstruct MinimumPatternWindowByteAlphabet {\n    int operator()(char\
    \ c) const { return static_cast<unsigned char>(c); }\n};\nusing ByteMinimumPatternWindow=MinimumPatternWindow<256,MinimumPatternWindowByteAlphabet>;\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumPatternWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/MinimumPatternWindow.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include <cstddef>\n#include <limits>\n#include\
    \ <map>\n#include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct PatternWindowRequirement { std::string_view pattern; std::size_t\
    \ count; };\n\ntemplate<std::size_t Sigma=26,class Alphabet=LowercaseAlphabet>\n\
    class MinimumPatternWindow {\npublic:\n    using Window=std::pair<std::size_t,std::size_t>;\n\
    \n    explicit MinimumPatternWindow(std::span<const PatternWindowRequirement>\
    \ requirements,\n                                  Alphabet alphabet={})\n   \
    \     : MinimumPatternWindow(prepare(requirements),std::move(alphabet)) {}\n\n\
    \    std::size_t pattern_count() const { return quota_.size(); }\n\n    std::optional<Window>\
    \ shortest_window(std::string_view text) const {\n        if (quota_.empty())\
    \ return Window{0,0};\n        std::optional<Window> out;\n        std::set<std::pair<Id,Id>>\
    \ front;\n        scan(text,[&](Id id,std::optional<Id> old,Id l,Id r) {\n   \
    \         if (old) front.erase({*old,id});\n            front.emplace(l,id);\n\
    \            if (front.size()==quota_.size()) improve(out,{front.begin()->first,r});\n\
    \        });\n        return out;\n    }\n\n    // One result per distinct positive-quota\
    \ pattern, in first-appearance order.\n    std::vector<std::optional<Window>>\
    \ shortest_for_each(std::string_view text) const {\n        std::vector<std::optional<Window>>\
    \ out(quota_.size());\n        scan(text,[&](Id id,std::optional<Id>,Id l,Id r)\
    \ { improve(out[id],{l,r}); });\n        return out;\n    }\n\nprivate:\n    using\
    \ Id=std::size_t;\n    struct Prepared {\n        std::vector<std::string_view>\
    \ words;\n        std::vector<Id> quota;\n    };\n    struct Bucket {\n      \
    \  std::vector<Id> recent;\n        Id head=0;\n    };\n\n    AhoCorasick<Sigma,Alphabet>\
    \ aho_;\n    std::vector<Id> quota_;\n\n    MinimumPatternWindow(Prepared ready,Alphabet\
    \ alphabet)\n        : aho_(ready.words,std::move(alphabet)),quota_(std::move(ready.quota))\
    \ {}\n\n    static Prepared prepare(std::span<const PatternWindowRequirement>\
    \ req) {\n        Prepared ready;\n        std::map<std::string_view,Id> ids;\n\
    \        for (const auto& [word,count]:req) {\n            if (!count) continue;\n\
    \            if (word.empty()) throw std::invalid_argument(\"minimum pattern window\
    \ has an empty pattern\");\n            const auto [it,fresh]=ids.try_emplace(word,ready.words.size());\n\
    \            if (fresh) {\n                ready.words.push_back(word);\n    \
    \            ready.quota.push_back(count);\n            } else {\n           \
    \     auto& q=ready.quota[it->second];\n                if (q>std::numeric_limits<Id>::max()-count)\n\
    \                    throw std::length_error(\"minimum pattern window quota overflow\"\
    );\n                q+=count;\n            }\n        }\n        return ready;\n\
    \    }\n\n    template<class Visit>\n    void scan(std::string_view text,Visit\
    \ visit) const {\n        if (quota_.empty()) return;\n        std::vector<Bucket>\
    \ buckets(quota_.size());\n        aho_.for_each_match(text,[&](Id id,Id left,Id\
    \ right) {\n            auto& b=buckets[id];\n            const auto need=quota_[id];\n\
    \            std::optional<Id> old;\n            if (b.recent.size()<need) {\n\
    \                b.recent.push_back(left);\n                if (b.recent.size()<need)\
    \ return;\n            } else {\n                old=b.recent[b.head];\n     \
    \           b.recent[b.head++]=left;\n                if (b.head==need) b.head=0;\n\
    \            }\n            visit(id,old,b.recent[b.head],right);\n        });\n\
    \    }\n\n    static void improve(std::optional<Window>& out,Window x) {\n   \
    \     const auto len=x.second-x.first;\n        if (!out || std::pair{len,x.first}<std::pair{out->second-out->first,out->first})\
    \ out=x;\n    }\n};\n\nstruct MinimumPatternWindowByteAlphabet {\n    int operator()(char\
    \ c) const { return static_cast<unsigned char>(c); }\n};\nusing ByteMinimumPatternWindow=MinimumPatternWindow<256,MinimumPatternWindowByteAlphabet>;\n\
    \n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/MinimumPatternWindow.hpp
  requiredBy:
  - tests/daily_minimum_pattern_window.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/MinimumPatternWindow.hpp
layout: document
title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u51FA\u73FE\u500B\u6570\u3092\u6E80\
  \u305F\u3059\u6700\u77ED\u533A\u9593"
---

## 問題

本文と、連続部分文字列として探す各パターンの必要出現数に対して、すべての必要数を満たす最短区間を求める。
出現どうしの重なりを許す。各パターンを個別に見た最短区間も求められる。

## API

- `eez::daily::MinimumPatternWindow<>(requirements)`：`PatternWindowRequirement{pattern,count}` の列を渡す。既定は英小文字、任意バイトは `ByteMinimumPatternWindow`。
- 同じパターンの必要数は加算する。必要数0は無視する。必要数が正の空パターンは `invalid_argument`、合計の桁あふれは `length_error`。
- `shortest_window(text)`：全必要数を同時に満たす最短区間。条件が空なら `[0,0)`。
- `shortest_for_each(text)`：各パターンの最短区間を、必要数が正の入力要件での初出順に返す。必要数0の先行行は順序に影響しない。`pattern_count()` はこの異なるパターン数。
- 区間は0始まり半開区間。同長なら左端が最小のもの。区間がなければ `std::nullopt`。小文字版では有効なパターンと照会本文は英小文字のみ。ただし要件が空なら本文を検査せずに返す。

~~~cpp
#include "daily/string/MinimumPatternWindow.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const PatternWindowRequirement q[]{ {"aa",2}, {"b",1} };
    const MinimumPatternWindow<> index(q);
    const auto w=index.shortest_window("zaaabbaa");
    assert(w && w->first==1 && w->second==5);
}
~~~

## 計算量

Aho–Corasick で右端順に照合する。パターンごとに必要数だけ新しい出現位置を残す。
現在の右端で全条件を満たせる最も右の左端は、残した各パターンの最古の開始位置の最小値。

入力要件数 $W$ と総文字数 $L$、前処理後の状態数 $S$ とアルファベットサイズ $\Sigma$ に対し、$W\ge2$ で構築時間 $O((L+W)\log W+S\Sigma)$。要件が高々1行なら構築は $O(L+S\Sigma)$。
本文長 $N$、異なる正の要件数 $D$、一致イベント数 $E$ に対し、$D\ge2$ で同時照会 $O(N+E\log D+D)$、個別照会 $O(N+E+D)$。$D=1$ ではどちらも本文と一致イベントを線形に処理する。
要件が空ならどちらの照会も定数時間で返す。追加領域は $O(D+\sum_i\min(c_i,e_i))$（$c_i$ は必要数、$e_i$ は本文での出現数）。必要数が巨大でもその分の領域を前もって確保しない。

## 検証問題

- [Codeforces 963D: Frequency of String](https://codeforces.com/problemset/problem/963/D)（個別照会）
