---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/string/SuffixPrefixOverlapIndex.hpp
    title: "\u8F9E\u66F8\u306E\u5404\u8A9E\u3068\u306E\u6700\u9577\u63A5\u5C3E\u8F9E\
      \u30FB\u63A5\u982D\u8F9E\u91CD\u306A\u308A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_suffix_prefix_overlap_index.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <random>\n#include <string>\n\
    \nusing namespace eez::daily;\nusing Row = std::vector<std::size_t>;\n\nstatic\
    \ std::size_t brute(std::string_view a, std::string_view b) {\n    for (auto k\
    \ = std::min(a.size(), b.size()); k > 0; --k)\n        if (a.substr(a.size()-k)\
    \ == b.substr(0,k)) return k;\n    return 0;\n}\n\nstatic void verify(const std::vector<std::string>&\
    \ dict, const std::string& target) {\n    const std::vector<std::string_view>\
    \ words(dict.begin(),dict.end());\n    const SuffixPrefixOverlapIndex idx(words);\n\
    \    assert(idx.size() == words.size());\n    const auto oracle = [&](std::string_view\
    \ x) {\n        Row r;\n        for (const auto y : words) r.push_back(brute(x,y));\n\
    \        return r;\n    };\n    for (std::size_t i = 0; i < words.size(); ++i)\
    \ {\n        const auto want = oracle(words[i]);\n        assert(idx.overlaps(i)\
    \ == want && idx.overlaps(words[i]) == want);\n    }\n    assert(idx.overlaps(target)\
    \ == oracle(target));\n    assert(idx.overlaps(\"\") == Row(words.size()));\n\
    \    bool caught = false;\n    try { (void) idx.overlaps(words.size()); } catch\
    \ (const std::out_of_range&) { caught = true; }\n    assert(caught);\n}\n\nint\
    \ main() {\n    verify({}, \"\");\n    verify({ \"\", \"aba\", \"abaab\", \"aba\"\
    , \"baa\", \"bb\", \"\" }, \"bababaab\");\n    verify({ std::string(\"\\0\\xff\\\
    x80\",3), std::string(\"\\xff\\x80\",2), \"\" },\n           std::string(\"hello\\\
    0\\xff\\x80\",8));\n    std::mt19937 rng(470905);\n    for (int t = 0; t < 4800;\
    \ ++t) {\n        std::vector<std::string> dict;\n        const unsigned size\
    \ = rng() % 22;\n        const unsigned alphabet = 1 + rng() % 9;\n        const\
    \ auto word = [&](unsigned max) {\n            std::string s(rng() % (max + 1),\
    \ '\\0');\n            for (char& c : s)\n                c = static_cast<char>(t\
    \ % 3 ? rng() % alphabet : rng() % 256);\n            return s;\n        };\n\
    \        for (unsigned i = 0; i < size; ++i) {\n            if (i && t % 4 ==\
    \ 0) dict.push_back(dict[rng() % i]);\n            else if (i && t % 4 == 1) dict.push_back(dict[rng()\
    \ % i] + word(6));\n            else dict.push_back(word(25));\n        }\n  \
    \      verify(dict, word(100));\n    }\n    const std::string deep(100000, 'x');\n\
    \    std::vector<std::string_view> tails;\n    tails.reserve(4500);\n    for (std::size_t\
    \ i = 0; i < 4500; ++i)\n        tails.emplace_back(deep.data(), i % 64);\n  \
    \  SuffixPrefixOverlapIndex shallow(tails);\n    const auto row = shallow.overlaps(deep);\n\
    \    for (std::size_t i = 0; i < tails.size(); ++i)\n        assert(row[i] ==\
    \ tails[i].size());\n    const std::string_view single[]{deep};\n    const SuffixPrefixOverlapIndex\
    \ large(single);\n    assert(large.overlaps(std::size_t(0)) == Row{deep.size()});\n\
    \    assert(large.overlaps(deep + 'y') == Row{0});\n}\n"
  code: "#include \"../daily/string/SuffixPrefixOverlapIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n#include <string>\n\nusing namespace eez::daily;\n\
    using Row = std::vector<std::size_t>;\n\nstatic std::size_t brute(std::string_view\
    \ a, std::string_view b) {\n    for (auto k = std::min(a.size(), b.size()); k\
    \ > 0; --k)\n        if (a.substr(a.size()-k) == b.substr(0,k)) return k;\n  \
    \  return 0;\n}\n\nstatic void verify(const std::vector<std::string>& dict, const\
    \ std::string& target) {\n    const std::vector<std::string_view> words(dict.begin(),dict.end());\n\
    \    const SuffixPrefixOverlapIndex idx(words);\n    assert(idx.size() == words.size());\n\
    \    const auto oracle = [&](std::string_view x) {\n        Row r;\n        for\
    \ (const auto y : words) r.push_back(brute(x,y));\n        return r;\n    };\n\
    \    for (std::size_t i = 0; i < words.size(); ++i) {\n        const auto want\
    \ = oracle(words[i]);\n        assert(idx.overlaps(i) == want && idx.overlaps(words[i])\
    \ == want);\n    }\n    assert(idx.overlaps(target) == oracle(target));\n    assert(idx.overlaps(\"\
    \") == Row(words.size()));\n    bool caught = false;\n    try { (void) idx.overlaps(words.size());\
    \ } catch (const std::out_of_range&) { caught = true; }\n    assert(caught);\n\
    }\n\nint main() {\n    verify({}, \"\");\n    verify({ \"\", \"aba\", \"abaab\"\
    , \"aba\", \"baa\", \"bb\", \"\" }, \"bababaab\");\n    verify({ std::string(\"\
    \\0\\xff\\x80\",3), std::string(\"\\xff\\x80\",2), \"\" },\n           std::string(\"\
    hello\\0\\xff\\x80\",8));\n    std::mt19937 rng(470905);\n    for (int t = 0;\
    \ t < 4800; ++t) {\n        std::vector<std::string> dict;\n        const unsigned\
    \ size = rng() % 22;\n        const unsigned alphabet = 1 + rng() % 9;\n     \
    \   const auto word = [&](unsigned max) {\n            std::string s(rng() % (max\
    \ + 1), '\\0');\n            for (char& c : s)\n                c = static_cast<char>(t\
    \ % 3 ? rng() % alphabet : rng() % 256);\n            return s;\n        };\n\
    \        for (unsigned i = 0; i < size; ++i) {\n            if (i && t % 4 ==\
    \ 0) dict.push_back(dict[rng() % i]);\n            else if (i && t % 4 == 1) dict.push_back(dict[rng()\
    \ % i] + word(6));\n            else dict.push_back(word(25));\n        }\n  \
    \      verify(dict, word(100));\n    }\n    const std::string deep(100000, 'x');\n\
    \    std::vector<std::string_view> tails;\n    tails.reserve(4500);\n    for (std::size_t\
    \ i = 0; i < 4500; ++i)\n        tails.emplace_back(deep.data(), i % 64);\n  \
    \  SuffixPrefixOverlapIndex shallow(tails);\n    const auto row = shallow.overlaps(deep);\n\
    \    for (std::size_t i = 0; i < tails.size(); ++i)\n        assert(row[i] ==\
    \ tails[i].size());\n    const std::string_view single[]{deep};\n    const SuffixPrefixOverlapIndex\
    \ large(single);\n    assert(large.overlaps(std::size_t(0)) == Row{deep.size()});\n\
    \    assert(large.overlaps(deep + 'y') == Row{0});\n}\n"
  dependsOn:
  - daily/string/SuffixPrefixOverlapIndex.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/daily_suffix_prefix_overlap_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_suffix_prefix_overlap_index.cpp
layout: document
redirect_from:
- /library/tests/daily_suffix_prefix_overlap_index.cpp
- /library/tests/daily_suffix_prefix_overlap_index.cpp.html
title: tests/daily_suffix_prefix_overlap_index.cpp
---
