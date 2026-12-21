---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ShortestCommonSupersequenceIndex.hpp
    title: "\u6700\u77ED\u5171\u901A\u8D85\u5217\u306E\u6570\u3048\u4E0A\u3052\u3068\
      \u8F9E\u66F8\u9806\u9078\u629E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/ShortestCommonSupersequenceIndex.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSupersequenceIndex.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T, class Compare = std::less<>>\nclass\
    \ ShortestCommonSupersequenceIndex {\npublic:\n    struct Count {\n        std::uint64_t\
    \ value;\n        bool saturated; // true only when the exact count is greater\
    \ than UINT64_MAX\n    };\n\n    ShortestCommonSupersequenceIndex(std::vector<T>\
    \ a, std::vector<T> b, Compare cmp = {})\n        : a_(std::move(a)), b_(std::move(b)),\
    \ cmp_(std::move(cmp)), width_(b_.size() + 1) {\n        if (a_.size() + 1 > table_.max_size()\
    \ / width_)\n            throw std::length_error(\"shortest common supersequence\
    \ table too large\");\n        table_.resize((a_.size() + 1) * width_);\n    \
    \    for (std::size_t i = a_.size() + 1; i-- > 0;) {\n            for (std::size_t\
    \ j = b_.size() + 1; j-- > 0;) {\n                auto& here = state(i, j);\n\
    \                if (i == a_.size() || j == b_.size())\n                    here\
    \ = {a_.size() - i + b_.size() - j, {1, false}};\n                else if (equivalent(i,\
    \ j)) {\n                    here = state(i + 1, j + 1);\n                   \
    \ ++here.length;\n                } else {\n                    const auto& x\
    \ = state(i + 1, j);\n                    const auto& y = state(i, j + 1);\n \
    \                   here = x.length <= y.length ? x : y;\n                   \
    \ if (x.length == y.length) here.count = add(x.count, y.count);\n            \
    \        ++here.length;\n                }\n            }\n        }\n    }\n\n\
    \    std::size_t length(std::size_t i = 0, std::size_t j = 0) const {\n      \
    \  validate(i, j);\n        return state(i, j).length;\n    }\n\n    Count count(std::size_t\
    \ i = 0, std::size_t j = 0) const {\n        validate(i, j);\n        return state(i,\
    \ j).count;\n    }\n\n    std::optional<std::vector<T>> kth(std::uint64_t k, std::size_t\
    \ i = 0, std::size_t j = 0) const {\n        validate(i, j);\n        const auto\
    \ root = state(i, j);\n        if (!root.count.saturated && k >= root.count.value)\
    \ return std::nullopt;\n        std::vector<T> out;\n        out.reserve(root.length);\n\
    \        while (i < a_.size() && j < b_.size()) {\n            if (equivalent(i,\
    \ j)) {\n                out.push_back(a_[i++]);\n                ++j;\n     \
    \           continue;\n            }\n            const auto& x = state(i + 1,\
    \ j);\n            const auto& y = state(i, j + 1);\n            bool use_a =\
    \ x.length < y.length;\n            if (x.length == y.length) {\n            \
    \    const bool a_first = cmp_(a_[i], b_[j]);\n                const auto first\
    \ = a_first ? x.count : y.count;\n                const bool take_first = first.saturated\
    \ || k < first.value;\n                if (!take_first) k -= first.value;\n  \
    \              use_a = take_first == a_first;\n            }\n            if (use_a)\
    \ out.push_back(a_[i++]);\n            else out.push_back(b_[j++]);\n        }\n\
    \        while (i < a_.size()) out.push_back(a_[i++]);\n        while (j < b_.size())\
    \ out.push_back(b_[j++]);\n        return out;\n    }\n\nprivate:\n    struct\
    \ State {\n        std::size_t length;\n        Count count;\n    };\n\n    std::vector<T>\
    \ a_, b_;\n    Compare cmp_;\n    std::size_t width_;\n    std::vector<State>\
    \ table_;\n\n    State& state(std::size_t i, std::size_t j) { return table_[i\
    \ * width_ + j]; }\n    const State& state(std::size_t i, std::size_t j) const\
    \ { return table_[i * width_ + j]; }\n    bool equivalent(std::size_t i, std::size_t\
    \ j) const {\n        return !cmp_(a_[i], b_[j]) && !cmp_(b_[j], a_[i]);\n   \
    \ }\n    void validate(std::size_t i, std::size_t j) const {\n        if (i >\
    \ a_.size() || j > b_.size())\n            throw std::out_of_range(\"shortest\
    \ common supersequence suffix\");\n    }\n    static Count add(Count a, Count\
    \ b) {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.saturated || b.saturated || a.value > max - b.value)\n        \
    \    return {max, true};\n        return {a.value + b.value, false};\n    }\n\
    };\n\n} // namespace eez::daily\n#line 2 \"tests/daily_shortest_common_supersequence_index.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <random>\n#include <string_view>\n\
    \nusing namespace eez::daily;\nusing Word = std::vector<int>;\n\nstatic bool embeds(const\
    \ Word& text, const Word& pattern) {\n    auto cursor = pattern.begin();\n   \
    \ for (int v : text)\n        if (cursor != pattern.end() && *cursor == v) ++cursor;\n\
    \    return cursor == pattern.end();\n}\n\nstatic std::vector<Word> enumeration(const\
    \ Word& a, const Word& b, int alphabet) {\n    std::vector<Word> good;\n    for\
    \ (std::size_t len = std::max(a.size(), b.size()); good.empty(); ++len) {\n  \
    \      Word word(len);\n        const auto generate = [&](auto&& self, std::size_t\
    \ i) -> void {\n            if (i == len) {\n                if (embeds(word,\
    \ a) && embeds(word, b)) good.push_back(word);\n                return;\n    \
    \        }\n            for (int c = 0; c < alphabet; ++c) {\n               \
    \ word[i] = c;\n                self(self, i + 1);\n            }\n        };\n\
    \        generate(generate, 0);\n    }\n    return good;\n}\n\nstatic void verify(const\
    \ Word& a, const Word& b, int alphabet, bool reverse) {\n    const auto cmp =\
    \ [=](int x, int y) { return reverse ? x > y : x < y; };\n    const ShortestCommonSupersequenceIndex\
    \ index(a, b, cmp);\n    for (auto i = a.begin(); i <= a.end(); ++i) {\n     \
    \   for (auto j = b.begin(); j <= b.end(); ++j) {\n            auto good = enumeration(Word(i,\
    \ a.end()), Word(j, b.end()), alphabet);\n            if (reverse) std::reverse(good.begin(),\
    \ good.end());\n            const auto x = i - a.begin(), y = j - b.begin();\n\
    \            assert(index.length(x, y) == good.front().size());\n            const\
    \ auto count = index.count(x, y);\n            assert(!count.saturated && count.value\
    \ == good.size());\n            for (std::size_t k = 0; k < good.size(); ++k)\n\
    \                assert(index.kth(k, x, y) == good[k]);\n            assert(!index.kth(good.size(),\
    \ x, y));\n            if (j == b.end()) break;\n        }\n        if (i == a.end())\
    \ break;\n    }\n}\n\nstatic Word text(std::string_view s) { return Word(s.begin(),\
    \ s.end()); }\n\nint main() {\n    for (int x = 1; x < 32; ++x) {\n        Word\
    \ a;\n        for (int t = x; t > 1; t >>= 1) a.push_back(t & 1);\n        for\
    \ (int y = 1; y < 32; ++y) {\n            Word b;\n            for (int t = y;\
    \ t > 1; t >>= 1) b.push_back(t & 1);\n            verify(a, b, 2, (x + y) % 2);\n\
    \        }\n    }\n    std::mt19937 rng(441092);\n    for (int t = 0; t < 2100;\
    \ ++t) {\n        Word a(rng() % 5), b(rng() % 5);\n        for (int& c : a) c\
    \ = rng() % 3;\n        for (int& c : b) c = rng() % 3;\n        verify(a, b,\
    \ 3, t % 2);\n    }\n    const ShortestCommonSupersequenceIndex sample1(text(\"\
    abac\"), text(\"cab\"));\n    assert(sample1.length() == 5 && sample1.kth(0) ==\
    \ text(\"cabac\"));\n    const ShortestCommonSupersequenceIndex sample2(text(\"\
    aaaaaaaa\"), text(\"aaaaaaaa\"));\n    assert(sample2.count().value == 1 && sample2.kth(0)\
    \ == text(\"aaaaaaaa\"));\n    const ShortestCommonSupersequenceIndex eq(Word{11,\
    \ 22}, Word{13, 25},\n        [](int a, int b) { return a / 10 < b / 10; });\n\
    \    assert((eq.kth(0) == Word{11, 22}));\n    bool caught = false;\n    try {\
    \ (void) eq.count(3); } catch (const std::out_of_range&) { caught = true; }\n\
    \    assert(caught);\n\n    const ShortestCommonSupersequenceIndex wide(Word(34,\
    \ 0), Word(34, 1));\n    constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \    assert(wide.length() == 68 && wide.count().saturated && wide.count().value\
    \ == max);\n    assert(wide.count(1, 0).value == 14226520737620288370ULL && !wide.count(1,\
    \ 0).saturated);\n    const auto u = wide.kth(max), v = wide.kth(max - 1);\n \
    \   assert(u && v && *u > *v);\n    assert(u->front() == 1 && std::count(u->begin(),\
    \ u->end(), 0) == 34);\n    assert(!wide.kth(wide.count(1, 0).value, 1, 0));\n\
    \n    const ShortestCommonSupersequenceIndex stress(Word(1000, 4), Word(1100,\
    \ 3));\n    assert(stress.length() == 2100 && stress.count().saturated);\n   \
    \ const auto first = stress.kth(0);\n    assert(first && std::is_sorted(first->begin(),\
    \ first->end()));\n}\n"
  code: "#include \"../daily/string/ShortestCommonSupersequenceIndex.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <random>\n#include <string_view>\n\
    \nusing namespace eez::daily;\nusing Word = std::vector<int>;\n\nstatic bool embeds(const\
    \ Word& text, const Word& pattern) {\n    auto cursor = pattern.begin();\n   \
    \ for (int v : text)\n        if (cursor != pattern.end() && *cursor == v) ++cursor;\n\
    \    return cursor == pattern.end();\n}\n\nstatic std::vector<Word> enumeration(const\
    \ Word& a, const Word& b, int alphabet) {\n    std::vector<Word> good;\n    for\
    \ (std::size_t len = std::max(a.size(), b.size()); good.empty(); ++len) {\n  \
    \      Word word(len);\n        const auto generate = [&](auto&& self, std::size_t\
    \ i) -> void {\n            if (i == len) {\n                if (embeds(word,\
    \ a) && embeds(word, b)) good.push_back(word);\n                return;\n    \
    \        }\n            for (int c = 0; c < alphabet; ++c) {\n               \
    \ word[i] = c;\n                self(self, i + 1);\n            }\n        };\n\
    \        generate(generate, 0);\n    }\n    return good;\n}\n\nstatic void verify(const\
    \ Word& a, const Word& b, int alphabet, bool reverse) {\n    const auto cmp =\
    \ [=](int x, int y) { return reverse ? x > y : x < y; };\n    const ShortestCommonSupersequenceIndex\
    \ index(a, b, cmp);\n    for (auto i = a.begin(); i <= a.end(); ++i) {\n     \
    \   for (auto j = b.begin(); j <= b.end(); ++j) {\n            auto good = enumeration(Word(i,\
    \ a.end()), Word(j, b.end()), alphabet);\n            if (reverse) std::reverse(good.begin(),\
    \ good.end());\n            const auto x = i - a.begin(), y = j - b.begin();\n\
    \            assert(index.length(x, y) == good.front().size());\n            const\
    \ auto count = index.count(x, y);\n            assert(!count.saturated && count.value\
    \ == good.size());\n            for (std::size_t k = 0; k < good.size(); ++k)\n\
    \                assert(index.kth(k, x, y) == good[k]);\n            assert(!index.kth(good.size(),\
    \ x, y));\n            if (j == b.end()) break;\n        }\n        if (i == a.end())\
    \ break;\n    }\n}\n\nstatic Word text(std::string_view s) { return Word(s.begin(),\
    \ s.end()); }\n\nint main() {\n    for (int x = 1; x < 32; ++x) {\n        Word\
    \ a;\n        for (int t = x; t > 1; t >>= 1) a.push_back(t & 1);\n        for\
    \ (int y = 1; y < 32; ++y) {\n            Word b;\n            for (int t = y;\
    \ t > 1; t >>= 1) b.push_back(t & 1);\n            verify(a, b, 2, (x + y) % 2);\n\
    \        }\n    }\n    std::mt19937 rng(441092);\n    for (int t = 0; t < 2100;\
    \ ++t) {\n        Word a(rng() % 5), b(rng() % 5);\n        for (int& c : a) c\
    \ = rng() % 3;\n        for (int& c : b) c = rng() % 3;\n        verify(a, b,\
    \ 3, t % 2);\n    }\n    const ShortestCommonSupersequenceIndex sample1(text(\"\
    abac\"), text(\"cab\"));\n    assert(sample1.length() == 5 && sample1.kth(0) ==\
    \ text(\"cabac\"));\n    const ShortestCommonSupersequenceIndex sample2(text(\"\
    aaaaaaaa\"), text(\"aaaaaaaa\"));\n    assert(sample2.count().value == 1 && sample2.kth(0)\
    \ == text(\"aaaaaaaa\"));\n    const ShortestCommonSupersequenceIndex eq(Word{11,\
    \ 22}, Word{13, 25},\n        [](int a, int b) { return a / 10 < b / 10; });\n\
    \    assert((eq.kth(0) == Word{11, 22}));\n    bool caught = false;\n    try {\
    \ (void) eq.count(3); } catch (const std::out_of_range&) { caught = true; }\n\
    \    assert(caught);\n\n    const ShortestCommonSupersequenceIndex wide(Word(34,\
    \ 0), Word(34, 1));\n    constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \    assert(wide.length() == 68 && wide.count().saturated && wide.count().value\
    \ == max);\n    assert(wide.count(1, 0).value == 14226520737620288370ULL && !wide.count(1,\
    \ 0).saturated);\n    const auto u = wide.kth(max), v = wide.kth(max - 1);\n \
    \   assert(u && v && *u > *v);\n    assert(u->front() == 1 && std::count(u->begin(),\
    \ u->end(), 0) == 34);\n    assert(!wide.kth(wide.count(1, 0).value, 1, 0));\n\
    \n    const ShortestCommonSupersequenceIndex stress(Word(1000, 4), Word(1100,\
    \ 3));\n    assert(stress.length() == 2100 && stress.count().saturated);\n   \
    \ const auto first = stress.kth(0);\n    assert(first && std::is_sorted(first->begin(),\
    \ first->end()));\n}\n"
  dependsOn:
  - daily/string/ShortestCommonSupersequenceIndex.hpp
  isVerificationFile: false
  path: tests/daily_shortest_common_supersequence_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_shortest_common_supersequence_index.cpp
layout: document
redirect_from:
- /library/tests/daily_shortest_common_supersequence_index.cpp
- /library/tests/daily_shortest_common_supersequence_index.cpp.html
title: tests/daily_shortest_common_supersequence_index.cpp
---
