---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/string/WordLadderIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordLadderIndex.hpp
  bundledCode: "#line 2 \"daily/string/WordLadderIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordLadderIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <unordered_map>\n#include <vector>\n\nnamespace eez::daily {\n\nclass\
    \ WordLadderIndex {\n    struct Key {\n        std::size_t a, b;\n        bool\
    \ operator==(const Key&) const = default;\n    };\n    struct Hash {\n       \
    \ std::size_t operator()(Key k) const {\n            return std::hash<std::size_t>{}(k.a)\
    \ ^\n                (std::hash<std::size_t>{}(k.b) + std::size_t(0x9e3779b9u)\
    \ + (k.a << 6) + (k.a >> 2));\n        }\n    };\n    std::vector<std::size_t>\
    \ vertex_, id_;\n    std::vector<std::vector<std::size_t>> edges_, buckets_;\n\
    public:\n    explicit WordLadderIndex(std::span<const std::string_view> words)\
    \ {\n        if (words.empty()) return;\n        const auto len = words.front().size();\n\
    \        if (len == std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    word length overflow\");\n        std::unordered_map<Key, std::size_t, Hash> trie,\
    \ bucket_id;\n        std::unordered_map<std::size_t, std::size_t> unique;\n \
    \       std::vector<std::size_t> pre(len + 1), suf(len + 1);\n        const auto\
    \ append = [&](std::size_t v, unsigned char c) {\n            return trie.try_emplace(Key{v,\
    \ c}, trie.size() + 2).first->second;\n        };\n        vertex_.reserve(words.size());\n\
    \        for (std::size_t i = 0; i < words.size(); ++i) {\n            const auto\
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
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordLadderIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordLadderIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <unordered_map>\n#include <vector>\n\nnamespace eez::daily {\n\nclass\
    \ WordLadderIndex {\n    struct Key {\n        std::size_t a, b;\n        bool\
    \ operator==(const Key&) const = default;\n    };\n    struct Hash {\n       \
    \ std::size_t operator()(Key k) const {\n            return std::hash<std::size_t>{}(k.a)\
    \ ^\n                (std::hash<std::size_t>{}(k.b) + std::size_t(0x9e3779b9u)\
    \ + (k.a << 6) + (k.a >> 2));\n        }\n    };\n    std::vector<std::size_t>\
    \ vertex_, id_;\n    std::vector<std::vector<std::size_t>> edges_, buckets_;\n\
    public:\n    explicit WordLadderIndex(std::span<const std::string_view> words)\
    \ {\n        if (words.empty()) return;\n        const auto len = words.front().size();\n\
    \        if (len == std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    word length overflow\");\n        std::unordered_map<Key, std::size_t, Hash> trie,\
    \ bucket_id;\n        std::unordered_map<std::size_t, std::size_t> unique;\n \
    \       std::vector<std::size_t> pre(len + 1), suf(len + 1);\n        const auto\
    \ append = [&](std::size_t v, unsigned char c) {\n            return trie.try_emplace(Key{v,\
    \ c}, trie.size() + 2).first->second;\n        };\n        vertex_.reserve(words.size());\n\
    \        for (std::size_t i = 0; i < words.size(); ++i) {\n            const auto\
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
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordLadderIndex.hpp
  requiredBy:
  - tests/daily_text_edits_and_ladders.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordLadderIndex.hpp
layout: document
title: "\u8F9E\u66F8\u5185\u30671\u6587\u5B57\u305A\u3064\u7F6E\u63DB\u3059\u308B\u6700\
  \u77ED\u7D4C\u8DEF"
---

## 問題

同じ長さの辞書語の集合に対して、毎回1バイトだけを置換して別の辞書語に移る。
指定した語から別の語までの最短経路を求める。

## API

- `eez::daily::WordLadderIndex(words)`：同じバイト長の語を `span<const string_view>` で渡す。
- `shortest_path(start,target)`：入力順のIDで始点と終点を指定する。最短経路のID列、到達不能なら `nullopt`。
- 同じ内容の語は同じ頂点。始点と終点の内容が同じなら始点IDだけを返す。それ以外の途中の語には、その内容の最初のIDを使う。

~~~cpp
#include "daily/string/WordLadderIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"hit", "hot", "dot", "dog", "cog"};
    const eez::daily::WordLadderIndex index(words);
    const auto path = index.shortest_path(0, 4);
    assert(path && path->size() == 5);
}
~~~

## 計算量

入力語数 $W$、異なる語数 $V$、語長 $L$ とする。
$L>0$ の場合、構築期待時間 $O(WL)$、格納空間 $O(VL+W)$。$L=0$ の場合は時間・空間とも $O(W)$。$W=0$ の場合は定数時間・領域。
照会時間と追加空間は最悪 $O(VL)$。1位置を除いた残りが等しい語のグループをBFSで1回ずつ処理する。$V=0$ または $L=0$ の場合は定数時間・領域。
