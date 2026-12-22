---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_cover_and_fuzzy.cpp
    title: tests/daily_text_cover_and_fuzzy.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ApproximateDictionary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ApproximateDictionary.hpp
  bundledCode: "#line 2 \"daily/string/ApproximateDictionary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ApproximateDictionary.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass ApproximateDictionary {\n\
    \    struct Node {\n        std::vector<std::pair<unsigned char, std::size_t>>\
    \ children;\n        std::vector<std::size_t> words;\n    };\n    std::vector<Node>\
    \ nodes_{1};\npublic:\n    struct Hit { std::size_t id, distance; };\n    explicit\
    \ ApproximateDictionary(std::span<const std::string_view> words) {\n        std::vector<std::size_t>\
    \ ids(words.size()), path{0};\n        std::iota(ids.begin(), ids.end(), std::size_t{0});\n\
    \        std::sort(ids.begin(), ids.end(), [&](auto x, auto y) {\n           \
    \ return words[x] == words[y] ? x < y : words[x] < words[y];\n        });\n  \
    \      std::string_view previous;\n        for (auto i : ids) {\n            const\
    \ auto w = words[i];\n            std::size_t l = 0;\n            while (l < w.size()\
    \ && l < previous.size() && w[l] == previous[l]) ++l;\n            path.resize(l\
    \ + 1);\n            for (; l < w.size(); ++l) {\n                const auto child\
    \ = nodes_.size();\n                nodes_[path.back()].children.emplace_back(static_cast<unsigned\
    \ char>(w[l]), child);\n                nodes_.emplace_back();\n             \
    \   path.push_back(child);\n            }\n            nodes_[path.back()].words.push_back(i);\n\
    \            previous = w;\n        }\n    }\n    template<class Visit>\n    void\
    \ for_each_within(std::string_view pattern, std::size_t limit, Visit visit) const\
    \ {\n        using I = std::size_t;\n        struct Frame { I node, depth, lo,\
    \ next = 0; std::vector<I> row; };\n        constexpr auto max = std::numeric_limits<I>::max();\n\
    \        const I m = pattern.size(), cap = limit == max ? max : limit + 1;\n \
    \       if (m == max) throw std::length_error(\"approximate dictionary pattern\
    \ too long\");\n        const auto inc = [&](I v, bool a) { return a && v != cap\
    \ ? v + 1 : v; };\n        std::vector<Frame> stack;\n        std::vector<I> base(std::min(limit,\
    \ m) + 1);\n        std::iota(base.begin(), base.end(), I{0});\n        stack.push_back({0,\
    \ 0, 0, 0, std::move(base)});\n        const auto emit = [&](const Frame& frame)\
    \ {\n            if (m - frame.lo >= frame.row.size() || frame.row[m - frame.lo]\
    \ > limit) return;\n            for (auto id : nodes_[frame.node].words) visit(Hit{id,\
    \ frame.row[m - frame.lo]});\n        };\n        emit(stack.back());\n      \
    \  while (!stack.empty()) {\n            auto& a = stack.back();\n           \
    \ const auto& children = nodes_[a.node].children;\n            if (a.next == children.size())\
    \ { stack.pop_back(); continue; }\n            const auto [x, v] = children[a.next++];\n\
    \            const I d = a.depth + 1, lo = d > limit ? d - limit : 0;\n      \
    \      if (lo > m) continue;\n            const I hi = d >= m || limit >= m -\
    \ d ? m : d + limit;\n            std::vector<I> row(hi - lo + 1, cap);\n    \
    \        const auto prev = [&](I j) {\n                return j >= a.lo && j -\
    \ a.lo < a.row.size() ? a.row[j - a.lo] : cap;\n            };\n            bool\
    \ live = false;\n            for (I j = lo; j <= hi; ++j) {\n                I\
    \ score = j ? std::min(inc(prev(j), true),\n                                 \
    \      inc(prev(j - 1), x != static_cast<unsigned char>(pattern[j - 1])))\n  \
    \                          : d;\n                if (j > lo) score = std::min(score,\
    \ inc(row[j - lo - 1], true));\n                row[j - lo] = score;\n       \
    \         live |= score <= limit;\n            }\n            if (!live) continue;\n\
    \            stack.push_back({v, d, lo, 0, std::move(row)});\n            emit(stack.back());\n\
    \        }\n    }\n\n    std::vector<Hit> within(std::string_view pattern, std::size_t\
    \ limit) const {\n        std::vector<Hit> result;\n        for_each_within(pattern,\
    \ limit, [&](Hit hit) { result.push_back(hit); });\n        return result;\n \
    \   }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ApproximateDictionary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ApproximateDictionary.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass ApproximateDictionary {\n\
    \    struct Node {\n        std::vector<std::pair<unsigned char, std::size_t>>\
    \ children;\n        std::vector<std::size_t> words;\n    };\n    std::vector<Node>\
    \ nodes_{1};\npublic:\n    struct Hit { std::size_t id, distance; };\n    explicit\
    \ ApproximateDictionary(std::span<const std::string_view> words) {\n        std::vector<std::size_t>\
    \ ids(words.size()), path{0};\n        std::iota(ids.begin(), ids.end(), std::size_t{0});\n\
    \        std::sort(ids.begin(), ids.end(), [&](auto x, auto y) {\n           \
    \ return words[x] == words[y] ? x < y : words[x] < words[y];\n        });\n  \
    \      std::string_view previous;\n        for (auto i : ids) {\n            const\
    \ auto w = words[i];\n            std::size_t l = 0;\n            while (l < w.size()\
    \ && l < previous.size() && w[l] == previous[l]) ++l;\n            path.resize(l\
    \ + 1);\n            for (; l < w.size(); ++l) {\n                const auto child\
    \ = nodes_.size();\n                nodes_[path.back()].children.emplace_back(static_cast<unsigned\
    \ char>(w[l]), child);\n                nodes_.emplace_back();\n             \
    \   path.push_back(child);\n            }\n            nodes_[path.back()].words.push_back(i);\n\
    \            previous = w;\n        }\n    }\n    template<class Visit>\n    void\
    \ for_each_within(std::string_view pattern, std::size_t limit, Visit visit) const\
    \ {\n        using I = std::size_t;\n        struct Frame { I node, depth, lo,\
    \ next = 0; std::vector<I> row; };\n        constexpr auto max = std::numeric_limits<I>::max();\n\
    \        const I m = pattern.size(), cap = limit == max ? max : limit + 1;\n \
    \       if (m == max) throw std::length_error(\"approximate dictionary pattern\
    \ too long\");\n        const auto inc = [&](I v, bool a) { return a && v != cap\
    \ ? v + 1 : v; };\n        std::vector<Frame> stack;\n        std::vector<I> base(std::min(limit,\
    \ m) + 1);\n        std::iota(base.begin(), base.end(), I{0});\n        stack.push_back({0,\
    \ 0, 0, 0, std::move(base)});\n        const auto emit = [&](const Frame& frame)\
    \ {\n            if (m - frame.lo >= frame.row.size() || frame.row[m - frame.lo]\
    \ > limit) return;\n            for (auto id : nodes_[frame.node].words) visit(Hit{id,\
    \ frame.row[m - frame.lo]});\n        };\n        emit(stack.back());\n      \
    \  while (!stack.empty()) {\n            auto& a = stack.back();\n           \
    \ const auto& children = nodes_[a.node].children;\n            if (a.next == children.size())\
    \ { stack.pop_back(); continue; }\n            const auto [x, v] = children[a.next++];\n\
    \            const I d = a.depth + 1, lo = d > limit ? d - limit : 0;\n      \
    \      if (lo > m) continue;\n            const I hi = d >= m || limit >= m -\
    \ d ? m : d + limit;\n            std::vector<I> row(hi - lo + 1, cap);\n    \
    \        const auto prev = [&](I j) {\n                return j >= a.lo && j -\
    \ a.lo < a.row.size() ? a.row[j - a.lo] : cap;\n            };\n            bool\
    \ live = false;\n            for (I j = lo; j <= hi; ++j) {\n                I\
    \ score = j ? std::min(inc(prev(j), true),\n                                 \
    \      inc(prev(j - 1), x != static_cast<unsigned char>(pattern[j - 1])))\n  \
    \                          : d;\n                if (j > lo) score = std::min(score,\
    \ inc(row[j - lo - 1], true));\n                row[j - lo] = score;\n       \
    \         live |= score <= limit;\n            }\n            if (!live) continue;\n\
    \            stack.push_back({v, d, lo, 0, std::move(row)});\n            emit(stack.back());\n\
    \        }\n    }\n\n    std::vector<Hit> within(std::string_view pattern, std::size_t\
    \ limit) const {\n        std::vector<Hit> result;\n        for_each_within(pattern,\
    \ limit, [&](Hit hit) { result.push_back(hit); });\n        return result;\n \
    \   }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ApproximateDictionary.hpp
  requiredBy:
  - tests/daily_text_cover_and_fuzzy.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ApproximateDictionary.hpp
layout: document
title: "\u7DE8\u96C6\u8DDD\u96E2\u306E\u4E0A\u9650\u3067\u8F9E\u66F8\u8A9E\u3092\u63A2\
  \u3059"
---

## 問題

固定辞書と照会語 $P$、上限 $K$ に対して、挿入・削除・置換を各1回とする編集距離が $K$ 以下の辞書語をすべて求める。

## API

- `eez::daily::ApproximateDictionary(words)`：バイト列の辞書を `span<const string_view>` で渡す。空語・重複語も入力IDごとに登録する。
- `within(pattern,limit)`： `{id,distance}` を辞書順に返す。同一語のIDは昇順。
- `for_each_within(pattern,limit,callback)`：同じ結果を1件ずつ渡す。バイトの大小は符号なしとして扱う。隣接交換は操作に含めない。

~~~cpp
#include "daily/string/ApproximateDictionary.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"book", "back", "books", "book"};
    const eez::daily::ApproximateDictionary dictionary(words);
    const auto hits = dictionary.within("boo", 1);
    assert(hits.size() == 2 && hits[0].id == 0 && hits[1].id == 3);
}
~~~

## 計算量

辞書の総長 $L$、語数 $W$、最長語長 $H$ に対し、$W\ge2$ で構築時間 $O(W(H+1)\log W)$、空間 $O(L+W)$。1語なら構築時間は語長に線形、空の辞書または空語1個なら定数時間。
照会語長 $M$、帯の幅 $B=\min(M+1,2K+1)$、調べる辺数 $V$、結果数 $A$ に対して照会時間 $O((V+1)B+A)$、作業空間 $O((H+1)B)$。
