---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_suffix_prefix_overlap_index.cpp
    title: tests/daily_suffix_prefix_overlap_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/SuffixPrefixOverlapIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/SuffixPrefixOverlapIndex.hpp
  bundledCode: "#line 2 \"daily/string/SuffixPrefixOverlapIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixPrefixOverlapIndex.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 7 \"daily/string/SuffixPrefixOverlapIndex.hpp\"\
    \n#include <map>\n#include <numeric>\n#include <span>\n#line 11 \"daily/string/SuffixPrefixOverlapIndex.hpp\"\
    \n#include <string_view>\n#line 14 \"daily/string/SuffixPrefixOverlapIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SuffixPrefixOverlapIndex {\npublic:\n    explicit\
    \ SuffixPrefixOverlapIndex(std::span<const std::string_view> words) {\n      \
    \  if (words.size() >= std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"too many words for suffix-prefix overlap\
    \ index\");\n        terminal_.reserve(words.size());\n        for (const auto\
    \ word : words) {\n            Id v = 0;\n            for (unsigned char c : word)\
    \ {\n                auto [it, insert] = nodes_[v].edge.try_emplace(c, nodes_.size());\n\
    \                const auto next = it->second;\n                if (insert) {\n\
    \                    const auto depth = nodes_[v].depth + 1;\n               \
    \     nodes_.emplace_back().depth = depth;\n                }\n              \
    \  v = next;\n            }\n            nodes_[v].word_ids.push_back(terminal_.size());\n\
    \            terminal_.push_back(v);\n        }\n        std::vector<Id> bfs{0};\n\
    \        for (Id i = 0; i < bfs.size(); ++i) {\n            const Id v = bfs[i];\n\
    \            for (const auto& [c, u] : nodes_[v].edge) {\n                nodes_[u].fail\
    \ = v == 0 ? 0 : step(nodes_[v].fail, c);\n                bfs.push_back(u);\n\
    \            }\n        }\n\n        std::vector<std::pair<Id, bool>> dfs{ {0,\
    \ false} };\n        order_.reserve(words.size());\n        while (!dfs.empty())\
    \ {\n            const auto [v, exit] = dfs.back();\n            dfs.pop_back();\n\
    \            if (exit) {\n                nodes_[v].end = order_.size();\n   \
    \             continue;\n            }\n            nodes_[v].begin = order_.size();\n\
    \            order_.insert(order_.end(), nodes_[v].word_ids.begin(), nodes_[v].word_ids.end());\n\
    \            dfs.emplace_back(v, true);\n            for (const auto& [c, u] :\
    \ nodes_[v].edge) {\n                (void)c;\n                dfs.emplace_back(u,\
    \ false);\n            }\n        }\n    }\n\n    // Source is a dictionary word\
    \ by original ID, or an arbitrary byte string.\n    std::vector<std::size_t> overlaps(std::size_t\
    \ source) const {\n        if (source >= terminal_.size()) throw std::out_of_range(\"\
    suffix-prefix source ID\");\n        return row(terminal_[source]);\n    }\n \
    \   std::vector<std::size_t> overlaps(std::string_view source) const {\n     \
    \   Id v = 0;\n        for (unsigned char c : source) v = step(v, c);\n      \
    \  return row(v);\n    }\n\n    std::size_t size() const { return terminal_.size();\
    \ }\n\nprivate:\n    using Id = std::size_t;\n    struct Node {\n        std::map<unsigned\
    \ char, Id> edge;\n        std::vector<Id> word_ids;\n        Id fail = 0, begin\
    \ = 0, end = 0, depth = 0;\n    };\n    std::vector<Node> nodes_{1};\n    std::vector<Id>\
    \ terminal_, order_;\n\n    Id step(Id v, unsigned char c) const {\n        while\
    \ (true) {\n            auto it = nodes_[v].edge.find(c);\n            if (it\
    \ != nodes_[v].edge.end()) return it->second;\n            if (!v) return 0;\n\
    \            v = nodes_[v].fail;\n        }\n    }\n\n    std::vector<Id> row(Id\
    \ v) const {\n        std::vector<Id> out(size());\n        if (!v || out.empty())\
    \ return out;\n        // Each component's largest order position is the first\
    \ still-unassigned target.\n        UnionFind groups(static_cast<std::uint32_t>(size()\
    \ + 1));\n        std::vector<std::int32_t> next(size() + 1);\n        std::iota(next.begin(),\
    \ next.end(), std::int32_t(0));\n        for (; v; v = nodes_[v].fail) {\n   \
    \         const auto& node = nodes_[v];\n            auto l = next[groups.leader(static_cast<std::int32_t>(node.begin))];\n\
    \            while (std::size_t(l) < node.end) {\n                out[order_[l]]\
    \ = node.depth;\n                const auto after = next[groups.leader(l + 1)];\n\
    \                groups.merge(l, l + 1);\n                next[groups.leader(l)]\
    \ = after;\n                l = after;\n            }\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SuffixPrefixOverlapIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/SuffixPrefixOverlapIndex.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SuffixPrefixOverlapIndex {\npublic:\n    explicit\
    \ SuffixPrefixOverlapIndex(std::span<const std::string_view> words) {\n      \
    \  if (words.size() >= std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"too many words for suffix-prefix overlap\
    \ index\");\n        terminal_.reserve(words.size());\n        for (const auto\
    \ word : words) {\n            Id v = 0;\n            for (unsigned char c : word)\
    \ {\n                auto [it, insert] = nodes_[v].edge.try_emplace(c, nodes_.size());\n\
    \                const auto next = it->second;\n                if (insert) {\n\
    \                    const auto depth = nodes_[v].depth + 1;\n               \
    \     nodes_.emplace_back().depth = depth;\n                }\n              \
    \  v = next;\n            }\n            nodes_[v].word_ids.push_back(terminal_.size());\n\
    \            terminal_.push_back(v);\n        }\n        std::vector<Id> bfs{0};\n\
    \        for (Id i = 0; i < bfs.size(); ++i) {\n            const Id v = bfs[i];\n\
    \            for (const auto& [c, u] : nodes_[v].edge) {\n                nodes_[u].fail\
    \ = v == 0 ? 0 : step(nodes_[v].fail, c);\n                bfs.push_back(u);\n\
    \            }\n        }\n\n        std::vector<std::pair<Id, bool>> dfs{ {0,\
    \ false} };\n        order_.reserve(words.size());\n        while (!dfs.empty())\
    \ {\n            const auto [v, exit] = dfs.back();\n            dfs.pop_back();\n\
    \            if (exit) {\n                nodes_[v].end = order_.size();\n   \
    \             continue;\n            }\n            nodes_[v].begin = order_.size();\n\
    \            order_.insert(order_.end(), nodes_[v].word_ids.begin(), nodes_[v].word_ids.end());\n\
    \            dfs.emplace_back(v, true);\n            for (const auto& [c, u] :\
    \ nodes_[v].edge) {\n                (void)c;\n                dfs.emplace_back(u,\
    \ false);\n            }\n        }\n    }\n\n    // Source is a dictionary word\
    \ by original ID, or an arbitrary byte string.\n    std::vector<std::size_t> overlaps(std::size_t\
    \ source) const {\n        if (source >= terminal_.size()) throw std::out_of_range(\"\
    suffix-prefix source ID\");\n        return row(terminal_[source]);\n    }\n \
    \   std::vector<std::size_t> overlaps(std::string_view source) const {\n     \
    \   Id v = 0;\n        for (unsigned char c : source) v = step(v, c);\n      \
    \  return row(v);\n    }\n\n    std::size_t size() const { return terminal_.size();\
    \ }\n\nprivate:\n    using Id = std::size_t;\n    struct Node {\n        std::map<unsigned\
    \ char, Id> edge;\n        std::vector<Id> word_ids;\n        Id fail = 0, begin\
    \ = 0, end = 0, depth = 0;\n    };\n    std::vector<Node> nodes_{1};\n    std::vector<Id>\
    \ terminal_, order_;\n\n    Id step(Id v, unsigned char c) const {\n        while\
    \ (true) {\n            auto it = nodes_[v].edge.find(c);\n            if (it\
    \ != nodes_[v].edge.end()) return it->second;\n            if (!v) return 0;\n\
    \            v = nodes_[v].fail;\n        }\n    }\n\n    std::vector<Id> row(Id\
    \ v) const {\n        std::vector<Id> out(size());\n        if (!v || out.empty())\
    \ return out;\n        // Each component's largest order position is the first\
    \ still-unassigned target.\n        UnionFind groups(static_cast<std::uint32_t>(size()\
    \ + 1));\n        std::vector<std::int32_t> next(size() + 1);\n        std::iota(next.begin(),\
    \ next.end(), std::int32_t(0));\n        for (; v; v = nodes_[v].fail) {\n   \
    \         const auto& node = nodes_[v];\n            auto l = next[groups.leader(static_cast<std::int32_t>(node.begin))];\n\
    \            while (std::size_t(l) < node.end) {\n                out[order_[l]]\
    \ = node.depth;\n                const auto after = next[groups.leader(l + 1)];\n\
    \                groups.merge(l, l + 1);\n                next[groups.leader(l)]\
    \ = after;\n                l = after;\n            }\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/string/SuffixPrefixOverlapIndex.hpp
  requiredBy:
  - tests/daily_suffix_prefix_overlap_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/SuffixPrefixOverlapIndex.hpp
layout: document
title: "\u8F9E\u66F8\u306E\u5404\u8A9E\u3068\u306E\u6700\u9577\u63A5\u5C3E\u8F9E\u30FB\
  \u63A5\u982D\u8F9E\u91CD\u306A\u308A"
---

## 問題

辞書の語列 $W$ と始点の語 $S$ に対して、$S$ の接尾辞と $W_i$ の接頭辞が一致する最長の長さを、全 $i$ について求める。
空文字列も一致とみなす。

## API

- `eez::daily::SuffixPrefixOverlapIndex(words)`：`span<const string_view>` の辞書を渡す。各文字を1バイトとして扱う。辞書文字列の参照は保持しないので、構築後に元の文字列を破棄できる。
- `overlaps(source_id)`：辞書の入力順の0始まりの番号を指定し、全辞書語への重なり長を入力順で返す。番号が範囲外なら `out_of_range`。
- `overlaps(source)`：任意の `string_view` を始点として同じ結果を返す。
- `size()`：重複語・空語も含む辞書の語数を返す。
- 自分自身や重複語も別の出力位置を持つ。完全一致の重なりも許す。辞書語数が `INT32_MAX` 以上の場合は `length_error`。

~~~cpp
#include "daily/string/SuffixPrefixOverlapIndex.hpp"
#include <cassert>
#include <string_view>
#include <vector>
int main() {
    const std::string_view words[]{"ababa", "aba", "baa", "x"};
    const eez::daily::SuffixPrefixOverlapIndex index(words);
    assert((index.overlaps(std::size_t(0)) == std::vector<std::size_t>{5, 3, 2, 0}));
    assert((index.overlaps("zzab") == std::vector<std::size_t>{2, 2, 1, 0}));
}
~~~

## 計算量

Aho–Corasick の失敗リンクをたどり、接尾辞になっている辞書内の接頭辞を長い順に列挙する。
各接頭辞を持つ辞書語はトライの部分木にまとまるため、Union-Find でまだ結果を得ていない語だけを走査する。

辞書語数 $D$、総バイト長 $L$ に対して、固定のバイトアルファベットでは構築時間・領域 $O(L+D)$。空辞書の構築は定数時間。
失敗リンク列の長さを $F$ として、辞書IDの照会は時間 $O((D+F)\alpha(D+1))$、追加領域 $O(D)$（$D>0$）。
任意の語 $S$ を渡す場合は、さらに走査時間 $O(|S|)$。空辞書でも任意の語を渡すと走査するが、結果は空配列になる。
