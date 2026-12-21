---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/MinimumCostBracketCompletion.hpp
    title: "\u958B\u304D\u62EC\u5F27\u30FB\u9589\u3058\u62EC\u5F27\u306E\u8CBB\u7528\
      \u304C\u3042\u308B\u62EC\u5F27\u5217\u88DC\u5B8C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/MinimumCostBracketCompletion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumCostBracketCompletion.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BracketChoiceCost\
    \ {\n    std::optional<std::int64_t> open, close;\n};\nstruct MinimumCostBracketCompletion\
    \ {\n    std::int64_t cost;\n    std::string word;\n};\n\ninline std::optional<MinimumCostBracketCompletion>\n\
    minimum_cost_bracket_completion(std::span<const BracketChoiceCost> choices) {\n\
    \    const auto n = choices.size();\n    if (n > 9000000) throw std::length_error(\"\
    minimum cost bracket completion length limit\");\n    const auto validate = [](std::optional<std::int64_t>\
    \ c) {\n        constexpr auto limit = 1000000000000LL;\n        if (c && (*c\
    \ < -limit || *c > limit))\n            throw std::invalid_argument(\"minimum\
    \ cost bracket completion cost outside [-1e12,1e12]\");\n    };\n    for (const\
    \ auto& [a,b] : choices) { validate(a); validate(b); }\n    if (n % 2) return\
    \ std::nullopt;\n    using Flip = std::pair<std::int64_t, std::size_t>;\n    std::priority_queue<Flip,std::vector<Flip>,std::greater<>>\
    \ pending;\n    std::string word(n, ')');\n    std::int64_t balance = 0;\n   \
    \ for (std::size_t i = 0; i < n; ++i) {\n        const auto [a,b] = choices[i];\n\
    \        if (b) {\n            --balance;\n            if (a) pending.emplace(*a\
    \ - *b, i);\n        } else if (a) {\n            ++balance;\n            word[i]\
    \ = '(';\n        } else return std::nullopt;\n        if (balance < 0) {\n  \
    \          if (pending.empty()) return std::nullopt;\n            word[pending.top().second]\
    \ = '(';\n            pending.pop();\n            balance += 2;\n        }\n \
    \   }\n    if (balance != 0) return std::nullopt;\n    std::int64_t cost = 0;\n\
    \    for (std::size_t i = 0; i < n; ++i)\n        cost += *(word[i] == '(' ? choices[i].open\
    \ : choices[i].close);\n    return MinimumCostBracketCompletion{cost, std::move(word)};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_minimum_cost_bracket_completion.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <random>\n#include <string_view>\n\
    \nusing namespace eez::daily;\nusing I = std::int64_t;\nusing C = BracketChoiceCost;\n\
    using Vec = std::vector<C>;\nusing Opt = std::optional<I>;\n\nstatic Opt check_word(const\
    \ Vec& c, std::string_view word) {\n    if (word.size() != c.size()) return std::nullopt;\n\
    \    int bal = 0;\n    I cost = 0;\n    for (std::size_t i = 0; i < word.size();\
    \ ++i) {\n        if (word[i] != '(' && word[i] != ')') return std::nullopt;\n\
    \        const bool open = word[i] == '(';\n        const auto v = open ? c[i].open\
    \ : c[i].close;\n        if (!v) return std::nullopt;\n        cost += *v;\n \
    \       bal += open ? 1 : -1;\n        if (bal < 0) return std::nullopt;\n   \
    \ }\n    if (bal != 0) return std::nullopt;\n    return cost;\n}\n\nstatic void\
    \ verify(const Vec& c, Opt expected) {\n    const auto got = minimum_cost_bracket_completion(c);\n\
    \    assert(got.has_value() == expected.has_value());\n    if (got) {\n      \
    \  assert(got->cost == expected);\n        assert(check_word(c, got->word) ==\
    \ expected);\n    }\n}\n\nstatic Opt brute(const Vec& c) {\n    Opt answer;\n\
    \    for (unsigned mask = 0; mask < (1U << c.size()); ++mask) {\n        std::string\
    \ s(c.size(), ')');\n        for (std::size_t i = 0; i < c.size(); ++i) if ((mask\
    \ >> i) & 1) s[i] = '(';\n        const auto cost = check_word(c, s);\n      \
    \  if (cost && (!answer || *cost < *answer)) answer = cost;\n    }\n    return\
    \ answer;\n}\n\nstatic Opt column_dp(const Vec& c) {\n    std::vector<Opt> dp(c.size()\
    \ + 1), next(dp.size());\n    dp[0] = 0;\n    const auto relax = [](Opt& x, I\
    \ y) { if (!x || y < *x) x = y; };\n    for (auto r : c) {\n        std::fill(next.begin(),\
    \ next.end(), std::nullopt);\n        for (std::size_t b = 0; b < dp.size(); ++b)\
    \ if (dp[b]) {\n            if (r.open && b+1 < dp.size()) relax(next[b+1], *dp[b]\
    \ + *r.open);\n            if (r.close && b > 0) relax(next[b-1], *dp[b] + *r.close);\n\
    \        }\n        dp.swap(next);\n    }\n    return dp[0];\n}\n\nint main()\
    \ {\n    const Vec sample{ {0,std::nullopt}, {1,2}, {2,8}, {std::nullopt,0} };\n\
    \    verify(sample,4);\n    assert(minimum_cost_bracket_completion(sample)->word\
    \ == \"()()\");\n    verify({},0);\n    const C opts[]{ {1,std::nullopt}, {std::nullopt,2},\
    \ {2,9}, {-3,-10} };\n    for (unsigned mask = 0; mask < (1U << 16); ++mask) {\n\
    \        Vec c(8);\n        for (unsigned i=0; i<8; ++i) c[i] = opts[(mask >>\
    \ (2*i)) & 3];\n        verify(c,brute(c));\n    }\n    std::mt19937 rng(513003);\n\
    \    for (int t = 0; t < 8300; ++t) {\n        Vec c(rng() % (t % 2 ? 13 : 115));\n\
    \        const auto val = [&]() -> I {\n            if (t % 5 == 0) return (I(rng()%3)-1)*1000000000000LL;\n\
    \            return I(rng()%2001)-1000;\n        };\n        for (auto& p : c)\
    \ {\n            const unsigned m = rng()%32;\n            if (m > 4) p.open =\
    \ val();\n            if (m < 2 || m > 8) p.close = val();\n        }\n      \
    \  verify(c, t % 2 ? brute(c) : column_dp(c));\n    }\n    bool caught = false;\n\
    \    try { (void) minimum_cost_bracket_completion(Vec{ {1000000000001LL,0} });\
    \ }\n    catch (const std::invalid_argument&) { caught = true; }\n    assert(caught);\n\
    \    const Vec large(240000, {1000000000000LL, -1000000000000LL});\n    verify(large,0);\n\
    }\n"
  code: "#include \"../daily/string/MinimumCostBracketCompletion.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n#include <string_view>\n\nusing namespace\
    \ eez::daily;\nusing I = std::int64_t;\nusing C = BracketChoiceCost;\nusing Vec\
    \ = std::vector<C>;\nusing Opt = std::optional<I>;\n\nstatic Opt check_word(const\
    \ Vec& c, std::string_view word) {\n    if (word.size() != c.size()) return std::nullopt;\n\
    \    int bal = 0;\n    I cost = 0;\n    for (std::size_t i = 0; i < word.size();\
    \ ++i) {\n        if (word[i] != '(' && word[i] != ')') return std::nullopt;\n\
    \        const bool open = word[i] == '(';\n        const auto v = open ? c[i].open\
    \ : c[i].close;\n        if (!v) return std::nullopt;\n        cost += *v;\n \
    \       bal += open ? 1 : -1;\n        if (bal < 0) return std::nullopt;\n   \
    \ }\n    if (bal != 0) return std::nullopt;\n    return cost;\n}\n\nstatic void\
    \ verify(const Vec& c, Opt expected) {\n    const auto got = minimum_cost_bracket_completion(c);\n\
    \    assert(got.has_value() == expected.has_value());\n    if (got) {\n      \
    \  assert(got->cost == expected);\n        assert(check_word(c, got->word) ==\
    \ expected);\n    }\n}\n\nstatic Opt brute(const Vec& c) {\n    Opt answer;\n\
    \    for (unsigned mask = 0; mask < (1U << c.size()); ++mask) {\n        std::string\
    \ s(c.size(), ')');\n        for (std::size_t i = 0; i < c.size(); ++i) if ((mask\
    \ >> i) & 1) s[i] = '(';\n        const auto cost = check_word(c, s);\n      \
    \  if (cost && (!answer || *cost < *answer)) answer = cost;\n    }\n    return\
    \ answer;\n}\n\nstatic Opt column_dp(const Vec& c) {\n    std::vector<Opt> dp(c.size()\
    \ + 1), next(dp.size());\n    dp[0] = 0;\n    const auto relax = [](Opt& x, I\
    \ y) { if (!x || y < *x) x = y; };\n    for (auto r : c) {\n        std::fill(next.begin(),\
    \ next.end(), std::nullopt);\n        for (std::size_t b = 0; b < dp.size(); ++b)\
    \ if (dp[b]) {\n            if (r.open && b+1 < dp.size()) relax(next[b+1], *dp[b]\
    \ + *r.open);\n            if (r.close && b > 0) relax(next[b-1], *dp[b] + *r.close);\n\
    \        }\n        dp.swap(next);\n    }\n    return dp[0];\n}\n\nint main()\
    \ {\n    const Vec sample{ {0,std::nullopt}, {1,2}, {2,8}, {std::nullopt,0} };\n\
    \    verify(sample,4);\n    assert(minimum_cost_bracket_completion(sample)->word\
    \ == \"()()\");\n    verify({},0);\n    const C opts[]{ {1,std::nullopt}, {std::nullopt,2},\
    \ {2,9}, {-3,-10} };\n    for (unsigned mask = 0; mask < (1U << 16); ++mask) {\n\
    \        Vec c(8);\n        for (unsigned i=0; i<8; ++i) c[i] = opts[(mask >>\
    \ (2*i)) & 3];\n        verify(c,brute(c));\n    }\n    std::mt19937 rng(513003);\n\
    \    for (int t = 0; t < 8300; ++t) {\n        Vec c(rng() % (t % 2 ? 13 : 115));\n\
    \        const auto val = [&]() -> I {\n            if (t % 5 == 0) return (I(rng()%3)-1)*1000000000000LL;\n\
    \            return I(rng()%2001)-1000;\n        };\n        for (auto& p : c)\
    \ {\n            const unsigned m = rng()%32;\n            if (m > 4) p.open =\
    \ val();\n            if (m < 2 || m > 8) p.close = val();\n        }\n      \
    \  verify(c, t % 2 ? brute(c) : column_dp(c));\n    }\n    bool caught = false;\n\
    \    try { (void) minimum_cost_bracket_completion(Vec{ {1000000000001LL,0} });\
    \ }\n    catch (const std::invalid_argument&) { caught = true; }\n    assert(caught);\n\
    \    const Vec large(240000, {1000000000000LL, -1000000000000LL});\n    verify(large,0);\n\
    }\n"
  dependsOn:
  - daily/string/MinimumCostBracketCompletion.hpp
  isVerificationFile: false
  path: tests/daily_minimum_cost_bracket_completion.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_cost_bracket_completion.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_cost_bracket_completion.cpp
- /library/tests/daily_minimum_cost_bracket_completion.cpp.html
title: tests/daily_minimum_cost_bracket_completion.cpp
---
