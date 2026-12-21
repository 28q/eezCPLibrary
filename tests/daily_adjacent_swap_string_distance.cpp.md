---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/string/AdjacentSwapStringDistance.hpp
    title: "\u91CD\u8907\u8981\u7D20\u304C\u3042\u308B\u5217\u306E\u96A3\u63A5\u4EA4\
      \u63DB\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/AdjacentSwapStringDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <numeric>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct InversionProfile {\n   \
    \ std::uint64_t total = 0;\n    std::vector<std::size_t> greater_before, smaller_after;\n\
    };\nnamespace inversion_detail {\ntemplate<bool profile, class Seq, class Less>\n\
    InversionProfile solve(const Seq& a, Less less) {\n    const std::size_t n = a.size();\n\
    \    std::vector<std::size_t> id(n), tmp(n);\n    std::iota(id.begin(), id.end(),\
    \ std::size_t{0});\n    InversionProfile out;\n    if constexpr (profile) { out.greater_before.resize(n);\
    \ out.smaller_after.resize(n); }\n    auto sort = [&](auto&& self, std::size_t\
    \ l, std::size_t r) -> void {\n        if (r-l < 2) return;\n        auto m =\
    \ l+(r-l)/2;\n        self(self,l,m); self(self,m,r);\n        auto i=l, j=m;\n\
    \        for (auto k=l; k<r; ++k) {\n            if (j<r && (i==m || less(a[id[j]],a[id[i]])))\
    \ {\n                out.total += m-i;\n                if constexpr (profile)\
    \ out.greater_before[id[j]] += m-i;\n                tmp[k] = id[j++];\n     \
    \       } else {\n                if constexpr (profile) out.smaller_after[id[i]]\
    \ += j-m;\n                tmp[k] = id[i++];\n            }\n        }\n     \
    \   for (auto k=l; k<r; ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return\
    \ out;\n}\n} // namespace inversion_detail\n\ntemplate<class Seq, class Less =\
    \ std::less<>>\nstd::uint64_t inversion_count(const Seq& a, Less less = {}) {\n\
    \    return inversion_detail::solve<false>(a,less).total;\n}\ntemplate<class Seq,\
    \ class Less = std::less<>>\nInversionProfile inversion_profile(const Seq& a,\
    \ Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n}\n\n\
    } // namespace eez::daily\n#line 4 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n#include <array>\n#include <concepts>\n#line 8 \"daily/string/AdjacentSwapStringDistance.hpp\"\
    \n#include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <type_traits>\n#include <utility>\n\
    #line 17 \"daily/string/AdjacentSwapStringDistance.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct AdjacentSwapStringDistance {\n    std::uint64_t swaps;\n    // For\
    \ each target position, the matched original source index.\n    std::vector<std::size_t>\
    \ source_indices;\n};\n\nnamespace adjacent_swap_string_detail {\nstruct Positions\
    \ { std::vector<std::size_t> indices; std::size_t used = 0; };\n\ntemplate<class\
    \ Lookup>\nstd::optional<AdjacentSwapStringDistance> solve(std::size_t n, Lookup\
    \ lookup) {\n    using U = std::uint64_t;\n    constexpr auto max = std::numeric_limits<U>::max();\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits <= 64);\n    if (n\
    \ > 1) {\n        const U a = n % 2 ? n : n / 2, b = n % 2 ? (n - 1) / 2 : n -\
    \ 1;\n        if (a > max / b) throw std::length_error(\"possible adjacent swap\
    \ count exceeds uint64_t\");\n    }\n    std::vector<std::size_t> order;\n   \
    \ order.reserve(n);\n    for (std::size_t i = 0; i < n; ++i) {\n        auto*\
    \ p = lookup(i);\n        if (!p || p->used == p->indices.size()) return std::nullopt;\n\
    \        order.push_back(p->indices[p->used++]);\n    }\n    return AdjacentSwapStringDistance{inversion_count(order),\
    \ std::move(order)};\n}\n} // namespace adjacent_swap_string_detail\n\ninline\
    \ std::optional<AdjacentSwapStringDistance> adjacent_swap_distance(std::string_view\
    \ from,\n                                                                    \
    \     std::string_view to) {\n    if (from.size() != to.size()) return std::nullopt;\n\
    \    std::array<adjacent_swap_string_detail::Positions, 256> positions;\n    for\
    \ (std::size_t i = 0; i < from.size(); ++i)\n        positions[static_cast<unsigned\
    \ char>(from[i])].indices.push_back(i);\n    return adjacent_swap_string_detail::solve(from.size(),\
    \ [&](std::size_t i) {\n        return &positions[static_cast<unsigned char>(to[i])];\n\
    \    });\n}\n\ntemplate<std::integral A, std::integral B, std::size_t E, std::size_t\
    \ F>\n    requires std::same_as<std::remove_cv_t<A>, std::remove_cv_t<B>>\nstd::optional<AdjacentSwapStringDistance>\
    \ adjacent_swap_distance(std::span<A, E> from,\n                             \
    \                                     std::span<B, F> to) {\n    if (from.size()\
    \ != to.size()) return std::nullopt;\n    std::map<std::remove_cv_t<A>, adjacent_swap_string_detail::Positions>\
    \ positions;\n    for (std::size_t i = 0; i < from.size(); ++i) positions[from[i]].indices.push_back(i);\n\
    \    return adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i)\
    \ {\n        const auto p = positions.find(to[i]);\n        return p == positions.end()\
    \ ? nullptr : &p->second;\n    });\n}\n\n} // namespace eez::daily\n#line 2 \"\
    tests/daily_adjacent_swap_string_distance.cpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <climits>\n#line 7 \"tests/daily_adjacent_swap_string_distance.cpp\"\
    \n#include <random>\n#line 9 \"tests/daily_adjacent_swap_string_distance.cpp\"\
    \n#include <string>\n#include <unordered_map>\n#line 13 \"tests/daily_adjacent_swap_string_distance.cpp\"\
    \n\nstatic std::optional<int> oracle(const std::string& a, const std::string&\
    \ b) {\n    if (a.size() != b.size()) return std::nullopt;\n    std::vector<std::string>\
    \ q{a};\n    std::unordered_map<std::string, int> d{{a, 0}};\n    for (std::size_t\
    \ i = 0; i < q.size(); ++i) {\n        auto s = q[i];\n        const auto len\
    \ = d.at(s);\n        if (s == b) return len;\n        for (std::size_t j = 1;\
    \ j < s.size(); ++j) {\n            std::swap(s[j - 1], s[j]);\n            if\
    \ (d.emplace(s, len + 1).second) q.push_back(s);\n            std::swap(s[j -\
    \ 1], s[j]);\n        }\n    }\n    return std::nullopt;\n}\nint main() {\n  \
    \  std::mt19937 g(22167);\n    for (int t = 0; t < 8500; ++t) {\n        const\
    \ unsigned base = t % 2 ? 240 : 0;\n        std::string a(g() % 9, '\\0');\n \
    \       for (auto& x : a) x = char(base + g() % 5);\n        auto b = a;\n   \
    \     if (g() % 2) std::shuffle(b.begin(), b.end(), g);\n        else for (auto&\
    \ x : b) x = char(base + g() % 5);\n        const auto expected = oracle(a, b);\n\
    \        const auto got = eez::daily::adjacent_swap_distance(a, b);\n        assert(got.has_value()\
    \ == expected.has_value());\n        if (got) {\n            assert(got->swaps\
    \ == unsigned(*expected) && got->source_indices.size() == a.size());\n       \
    \     auto order = got->source_indices;\n            for (std::size_t i = 0; i\
    \ < b.size(); ++i) assert(order[i] < a.size() && a[order[i]] == b[i]);\n     \
    \       std::sort(order.begin(), order.end());\n            for (std::size_t i\
    \ = 0; i < b.size(); ++i) assert(order[i] == i);\n        }\n    }\n    {\n  \
    \      long long a[]{LLONG_MIN, LLONG_MAX, LLONG_MIN, -1, -1}, b[]{-1, LLONG_MIN,\
    \ -1, LLONG_MIN, LLONG_MAX};\n        const auto g = eez::daily::adjacent_swap_distance(std::span(a),\
    \ std::span(b));\n        assert(g && g->swaps == 6);\n    }\n    {\n        constexpr\
    \ std::size_t n = 200000;\n        const auto a = std::string(n, 'a') + std::string(n,\
    \ 'b');\n        const auto b = std::string(n, 'b') + std::string(n, 'a');\n \
    \       assert(eez::daily::adjacent_swap_distance(a, b)->swaps == 40000000000ULL);\n\
    \    }\n}\n"
  code: "#include \"../daily/string/AdjacentSwapStringDistance.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <climits>\n#include <cstddef>\n#include <optional>\n\
    #include <random>\n#include <span>\n#include <string>\n#include <unordered_map>\n\
    #include <utility>\n#include <vector>\n\nstatic std::optional<int> oracle(const\
    \ std::string& a, const std::string& b) {\n    if (a.size() != b.size()) return\
    \ std::nullopt;\n    std::vector<std::string> q{a};\n    std::unordered_map<std::string,\
    \ int> d{{a, 0}};\n    for (std::size_t i = 0; i < q.size(); ++i) {\n        auto\
    \ s = q[i];\n        const auto len = d.at(s);\n        if (s == b) return len;\n\
    \        for (std::size_t j = 1; j < s.size(); ++j) {\n            std::swap(s[j\
    \ - 1], s[j]);\n            if (d.emplace(s, len + 1).second) q.push_back(s);\n\
    \            std::swap(s[j - 1], s[j]);\n        }\n    }\n    return std::nullopt;\n\
    }\nint main() {\n    std::mt19937 g(22167);\n    for (int t = 0; t < 8500; ++t)\
    \ {\n        const unsigned base = t % 2 ? 240 : 0;\n        std::string a(g()\
    \ % 9, '\\0');\n        for (auto& x : a) x = char(base + g() % 5);\n        auto\
    \ b = a;\n        if (g() % 2) std::shuffle(b.begin(), b.end(), g);\n        else\
    \ for (auto& x : b) x = char(base + g() % 5);\n        const auto expected = oracle(a,\
    \ b);\n        const auto got = eez::daily::adjacent_swap_distance(a, b);\n  \
    \      assert(got.has_value() == expected.has_value());\n        if (got) {\n\
    \            assert(got->swaps == unsigned(*expected) && got->source_indices.size()\
    \ == a.size());\n            auto order = got->source_indices;\n            for\
    \ (std::size_t i = 0; i < b.size(); ++i) assert(order[i] < a.size() && a[order[i]]\
    \ == b[i]);\n            std::sort(order.begin(), order.end());\n            for\
    \ (std::size_t i = 0; i < b.size(); ++i) assert(order[i] == i);\n        }\n \
    \   }\n    {\n        long long a[]{LLONG_MIN, LLONG_MAX, LLONG_MIN, -1, -1},\
    \ b[]{-1, LLONG_MIN, -1, LLONG_MIN, LLONG_MAX};\n        const auto g = eez::daily::adjacent_swap_distance(std::span(a),\
    \ std::span(b));\n        assert(g && g->swaps == 6);\n    }\n    {\n        constexpr\
    \ std::size_t n = 200000;\n        const auto a = std::string(n, 'a') + std::string(n,\
    \ 'b');\n        const auto b = std::string(n, 'b') + std::string(n, 'a');\n \
    \       assert(eez::daily::adjacent_swap_distance(a, b)->swaps == 40000000000ULL);\n\
    \    }\n}\n"
  dependsOn:
  - daily/string/AdjacentSwapStringDistance.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: tests/daily_adjacent_swap_string_distance.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_adjacent_swap_string_distance.cpp
layout: document
redirect_from:
- /library/tests/daily_adjacent_swap_string_distance.cpp
- /library/tests/daily_adjacent_swap_string_distance.cpp.html
title: tests/daily_adjacent_swap_string_distance.cpp
---
