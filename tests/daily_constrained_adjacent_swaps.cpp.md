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
  - icon: ':warning:'
    path: daily/string/ConstrainedAdjacentSwaps.hpp
    title: "\u7981\u6B62\u7D44\u304C\u3042\u308B\u96A3\u63A5\u4EA4\u63DB\u306E\u6700\
      \u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/ConstrainedAdjacentSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAdjacentSwaps.hpp.html\n\
    #line 2 \"daily/string/AdjacentSwapStringDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html\n\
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
    \ ? nullptr : &p->second;\n    });\n}\n\n} // namespace eez::daily\n#line 4 \"\
    daily/string/ConstrainedAdjacentSwaps.hpp\"\n#include <algorithm>\n#line 11 \"\
    daily/string/ConstrainedAdjacentSwaps.hpp\"\n\nnamespace eez::daily {\n\n// Each\
    \ listed pair is forbidden in both directions. Other distinct values may cross.\n\
    inline std::optional<AdjacentSwapStringDistance> constrained_adjacent_swaps(\n\
    \    std::span<const std::int64_t> source,std::span<const std::int64_t> target,\n\
    \    std::span<const std::pair<std::int64_t,std::int64_t>> forbidden) {\n    const\
    \ auto n=source.size();\n    auto plan=adjacent_swap_distance(source,target);\n\
    \    if (!plan || !n || forbidden.empty()) return plan;\n    std::vector<std::int64_t>\
    \ keys(source.begin(),source.end());\n    std::sort(keys.begin(),keys.end());\n\
    \    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n    auto id=[&](std::int64_t\
    \ value) {\n        const auto it=std::lower_bound(keys.begin(),keys.end(),value);\n\
    \        return it==keys.end() || *it!=value?keys.size():std::size_t(it-keys.begin());\n\
    \    };\n    std::vector<std::vector<std::size_t>> blocked(keys.size());\n   \
    \ for (auto [x,y]:forbidden) {\n        const auto a=id(x),b=id(y);\n        if\
    \ (a==b || a==keys.size() || b==keys.size()) continue;\n        blocked[a].push_back(b);\
    \ blocked[b].push_back(a);\n    }\n    for (auto& a:blocked) {\n        std::sort(a.begin(),a.end());\n\
    \        a.erase(std::unique(a.begin(),a.end()),a.end());\n    }\n    std::vector<std::size_t>\
    \ target_position(n),largest(keys.size());\n    for (std::size_t i=0;i<n;++i)\
    \ target_position[plan->source_indices[i]]=i+1;\n    for (std::size_t i=0;i<n;++i)\
    \ {\n        const auto a=id(source[i]),p=target_position[i];\n        for (auto\
    \ b:blocked[a]) if (largest[b]>p) return std::nullopt;\n        largest[a]=std::max(largest[a],p);\n\
    \    }\n    return plan;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/daily_constrained_adjacent_swaps.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_constrained_adjacent_swaps.cpp\"\n\
    #include <queue>\n#include <random>\n#include <set>\n#line 9 \"tests/daily_constrained_adjacent_swaps.cpp\"\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    using Edge=std::pair<I,I>;\nusing Word=std::vector<I>;\n\nstd::optional<U> oracle(const\
    \ Word& from,const Word& to,std::span<const Edge> forbidden) {\n    std::set<Word>\
    \ seen{from};\n    std::queue<std::pair<Word,U>> q;\n    q.emplace(from,0);\n\
    \    while (!q.empty()) {\n        auto [w,d]=q.front();\n        q.pop();\n \
    \       if (w==to) return d;\n        for (std::size_t i=1;i<w.size();++i) {\n\
    \            if (w[i]==w[i-1]) continue;\n            bool ok=true;\n        \
    \    for (auto [a,b]:forbidden)\n                if (std::min(a,b)==std::min(w[i],w[i-1])\
    \ && std::max(a,b)==std::max(w[i],w[i-1]))\n                    {ok=false;break;}\n\
    \            if (!ok) continue;\n            std::swap(w[i],w[i-1]);\n       \
    \     if (seen.insert(w).second) q.emplace(w,d+1);\n            std::swap(w[i],w[i-1]);\n\
    \        }\n    }\n    return std::nullopt;\n}\nint main() {\n    std::mt19937\
    \ rng(4093);\n    for (int t=0;t<4550;++t) {\n        const std::array<I,4> values={std::numeric_limits<I>::min(),-3,0,std::numeric_limits<I>::max()};\n\
    \        Word source(rng()%9);\n        for (auto& v:source) v=values[rng()%4];\n\
    \        auto target=source;\n        std::shuffle(target.begin(),target.end(),rng);\n\
    \        if (!target.empty() && rng()%7==0) target[0]=1;\n        std::vector<Edge>\
    \ forbidden;\n        for (int i=0;i<9;++i) if (rng()%2) forbidden.emplace_back(values[rng()%4],values[rng()%4]);\n\
    \        const auto got=constrained_adjacent_swaps(source,target,forbidden);\n\
    \        const auto expected=oracle(source,target,forbidden);\n        assert(bool(got)==bool(expected));\n\
    \        if (!got) continue;\n        assert(got->swaps==*expected && got->source_indices.size()==source.size());\n\
    \        std::vector<std::size_t> dest(source.size());\n        std::set<std::size_t>\
    \ used;\n        for (std::size_t i=0;i<source.size();++i) {\n            const\
    \ auto j=got->source_indices[i];\n            assert(j<source.size() && used.insert(j).second\
    \ && source[j]==target[i]);\n            dest[j]=i;\n        }\n        U swaps=0;\n\
    \        for (std::size_t i=0;i<source.size();++i) for (auto j=i+1;j<source.size();++j)\
    \ if (dest[i]>dest[j]) {\n            ++swaps;\n            for (auto [a,b]:forbidden)\n\
    \                assert(std::min(a,b)!=std::min(source[i],source[j]) ||\n    \
    \                   std::max(a,b)!=std::max(source[i],source[j]));\n        }\n\
    \        assert(swaps==*expected);\n    }\n    Word a(400000,0),b(400000,1);\n\
    \    std::fill(a.begin()+200000,a.end(),1);\n    std::fill(b.begin()+200000,b.end(),0);\n\
    \    const Edge unrelated[]={{0,0},{0,-1}};\n    assert(constrained_adjacent_swaps(a,b,unrelated)->swaps==40000000000ULL);\n\
    \    const Edge forbidden[]={{1,0}};\n    assert(!constrained_adjacent_swaps(a,b,forbidden));\n\
    }\n"
  code: "#include \"../daily/string/ConstrainedAdjacentSwaps.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <limits>\n#include <queue>\n#include <random>\n#include\
    \ <set>\n#include <vector>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\nusing Edge=std::pair<I,I>;\nusing Word=std::vector<I>;\n\
    \nstd::optional<U> oracle(const Word& from,const Word& to,std::span<const Edge>\
    \ forbidden) {\n    std::set<Word> seen{from};\n    std::queue<std::pair<Word,U>>\
    \ q;\n    q.emplace(from,0);\n    while (!q.empty()) {\n        auto [w,d]=q.front();\n\
    \        q.pop();\n        if (w==to) return d;\n        for (std::size_t i=1;i<w.size();++i)\
    \ {\n            if (w[i]==w[i-1]) continue;\n            bool ok=true;\n    \
    \        for (auto [a,b]:forbidden)\n                if (std::min(a,b)==std::min(w[i],w[i-1])\
    \ && std::max(a,b)==std::max(w[i],w[i-1]))\n                    {ok=false;break;}\n\
    \            if (!ok) continue;\n            std::swap(w[i],w[i-1]);\n       \
    \     if (seen.insert(w).second) q.emplace(w,d+1);\n            std::swap(w[i],w[i-1]);\n\
    \        }\n    }\n    return std::nullopt;\n}\nint main() {\n    std::mt19937\
    \ rng(4093);\n    for (int t=0;t<4550;++t) {\n        const std::array<I,4> values={std::numeric_limits<I>::min(),-3,0,std::numeric_limits<I>::max()};\n\
    \        Word source(rng()%9);\n        for (auto& v:source) v=values[rng()%4];\n\
    \        auto target=source;\n        std::shuffle(target.begin(),target.end(),rng);\n\
    \        if (!target.empty() && rng()%7==0) target[0]=1;\n        std::vector<Edge>\
    \ forbidden;\n        for (int i=0;i<9;++i) if (rng()%2) forbidden.emplace_back(values[rng()%4],values[rng()%4]);\n\
    \        const auto got=constrained_adjacent_swaps(source,target,forbidden);\n\
    \        const auto expected=oracle(source,target,forbidden);\n        assert(bool(got)==bool(expected));\n\
    \        if (!got) continue;\n        assert(got->swaps==*expected && got->source_indices.size()==source.size());\n\
    \        std::vector<std::size_t> dest(source.size());\n        std::set<std::size_t>\
    \ used;\n        for (std::size_t i=0;i<source.size();++i) {\n            const\
    \ auto j=got->source_indices[i];\n            assert(j<source.size() && used.insert(j).second\
    \ && source[j]==target[i]);\n            dest[j]=i;\n        }\n        U swaps=0;\n\
    \        for (std::size_t i=0;i<source.size();++i) for (auto j=i+1;j<source.size();++j)\
    \ if (dest[i]>dest[j]) {\n            ++swaps;\n            for (auto [a,b]:forbidden)\n\
    \                assert(std::min(a,b)!=std::min(source[i],source[j]) ||\n    \
    \                   std::max(a,b)!=std::max(source[i],source[j]));\n        }\n\
    \        assert(swaps==*expected);\n    }\n    Word a(400000,0),b(400000,1);\n\
    \    std::fill(a.begin()+200000,a.end(),1);\n    std::fill(b.begin()+200000,b.end(),0);\n\
    \    const Edge unrelated[]={{0,0},{0,-1}};\n    assert(constrained_adjacent_swaps(a,b,unrelated)->swaps==40000000000ULL);\n\
    \    const Edge forbidden[]={{1,0}};\n    assert(!constrained_adjacent_swaps(a,b,forbidden));\n\
    }\n"
  dependsOn:
  - daily/string/ConstrainedAdjacentSwaps.hpp
  - daily/string/AdjacentSwapStringDistance.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: tests/daily_constrained_adjacent_swaps.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_constrained_adjacent_swaps.cpp
layout: document
redirect_from:
- /library/tests/daily_constrained_adjacent_swaps.cpp
- /library/tests/daily_constrained_adjacent_swaps.cpp.html
title: tests/daily_constrained_adjacent_swaps.cpp
---
