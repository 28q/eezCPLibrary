---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/AffineXorIntersection.hpp
    title: "XOR \u30A2\u30D5\u30A3\u30F3\u7A7A\u9593\u306E\u5171\u901A\u90E8\u5206\
      \u3068\u5206\u96E2\u8A3C\u660E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/AffineXorIntersection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorIntersection.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <type_traits>\n#include <variant>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class Word = std::uint64_t>\n\
    class AffineXorIntersection {\n    static_assert(std::is_integral_v<Word> && std::is_unsigned_v<Word>\
    \ && !std::is_same_v<Word, bool>);\n    static constexpr int width = std::numeric_limits<Word>::digits;\n\
    \    static_assert(width == 8 || width == 16 || width == 32 || width == 64);\n\
    \n    struct Row { Word value = 0, left = 0; };\n    std::array<Row, width> pivots_{};\n\
    \    std::vector<Word> directions_;\n\n    static Word bit(int i) { return Word(Word(1)\
    \ << i); }\n    static int head(Word x) { return std::bit_width(x) - 1; }\n\n\
    public:\n    struct Hit { Word origin; };\n    struct Disjoint { Word parity_mask;\
    \ };\n    using Answer = std::variant<Hit, Disjoint>;\n\n    AffineXorIntersection(std::span<const\
    \ Word> u, std::span<const Word> v) {\n        std::array<Word, width> intersection{};\n\
    \        const auto insert = [&](Row row) {\n            while (row.value) {\n\
    \                const int h = head(row.value);\n                if (!pivots_[h].value)\
    \ { pivots_[h] = row; return; }\n                row.value ^= pivots_[h].value;\n\
    \                row.left ^= pivots_[h].left;\n            }\n            // A\
    \ kernel relation of the combined generators yields a common direction.\n    \
    \        while (row.left) {\n                const int h = head(row.left);\n \
    \               if (!intersection[h]) { intersection[h] = row.left; return; }\n\
    \                row.left ^= intersection[h];\n            }\n        };\n   \
    \     for (Word x : u) insert({x, x});\n        for (Word x : v) insert({x, 0});\n\
    \        for (Word x : intersection) if (x) directions_.push_back(x);\n    }\n\
    \n    std::span<const Word> directions() const { return directions_; }\n\n   \
    \ Answer query(Word a, Word b) const {\n        Word residual = a ^ b, left =\
    \ 0;\n        for (int h = width; h-- > 0;) {\n            const auto& pivot =\
    \ pivots_[h];\n            if ((residual & bit(h)) && pivot.value) {\n       \
    \         residual ^= pivot.value;\n                left ^= pivot.left;\n    \
    \        }\n        }\n        if (!residual) return Hit{Word(a ^ left)};\n\n\
    \        // Pick a nonpivot residual bit, then satisfy pivot equations bottom-up.\n\
    \        const int r = std::countr_zero(residual);\n        Word mask = bit(r);\n\
    \        for (int h = r + 1; h < width; ++h)\n            if (std::popcount(Word(mask\
    \ & pivots_[h].value)) % 2) mask |= bit(h);\n        return Disjoint{mask};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/affine_xor_intersection.cpp\"\
    \n#include <algorithm>\n#line 4 \"tests/affine_xor_intersection.cpp\"\n#include\
    \ <cassert>\n#line 6 \"tests/affine_xor_intersection.cpp\"\n#include <iostream>\n\
    #include <iterator>\n#include <map>\n#include <random>\n#line 13 \"tests/affine_xor_intersection.cpp\"\
    \n\nusing eez::daily::AffineXorIntersection;\n\ntemplate<class W>\nstatic std::vector<W>\
    \ span_values(std::span<const W> basis) {\n    std::vector<W> values{0};\n   \
    \ for (W x : basis) {\n        const std::size_t n = values.size();\n        for\
    \ (std::size_t j = 0; j < n; ++j) values.push_back(W(values[j] ^ x));\n    }\n\
    \    std::sort(values.begin(), values.end());\n    values.erase(std::unique(values.begin(),\
    \ values.end()), values.end());\n    return values;\n}\n\nstatic std::size_t count,\
    \ hits, disjoint;\ntemplate<class W>\nstatic void query(const AffineXorIntersection<W>&\
    \ index, const std::vector<W>& us, const std::vector<W>& vs,\n               \
    \   const std::vector<W>& direction, W a, W b) {\n    using Type = AffineXorIntersection<W>;\n\
    \    std::vector<W> expected;\n    for (W x : us) {\n        const W y = x ^ a;\n\
    \        if (std::binary_search(vs.begin(), vs.end(), W(y ^ b))) expected.push_back(y);\n\
    \    }\n    std::sort(expected.begin(), expected.end());\n    const auto got =\
    \ index.query(a,b);\n    ++count;\n    if (expected.empty()) {\n        ++disjoint;\n\
    \        const auto* p = std::get_if<typename Type::Disjoint>(&got);\n       \
    \ assert(p && p->parity_mask && std::popcount(W(p->parity_mask & (a ^ b))) % 2);\n\
    \        for (W x : us) assert(std::popcount(W(p->parity_mask & x)) % 2 == 0);\n\
    \        for (W x : vs) assert(std::popcount(W(p->parity_mask & x)) % 2 == 0);\n\
    \    } else {\n        ++hits;\n        const auto* p = std::get_if<typename Type::Hit>(&got);\n\
    \        assert(p && std::binary_search(expected.begin(), expected.end(), p->origin));\n\
    \        std::vector<W> expanded;\n        for (W x : direction) expanded.push_back(W(x\
    \ ^ p->origin));\n        std::sort(expanded.begin(), expanded.end());\n     \
    \   assert(expanded == expected);\n    }\n}\n\ntemplate<class W>\nstatic std::vector<W>\
    \ verify_directions(\n    const AffineXorIntersection<W>& index, const std::vector<W>&\
    \ us, const std::vector<W>& vs) {\n    std::vector<W> expected;\n    std::set_intersection(us.begin(),\
    \ us.end(), vs.begin(), vs.end(), std::back_inserter(expected));\n    assert(span_values<W>(index.directions())\
    \ == expected);\n    assert(expected.size() == (std::size_t(1) << index.directions().size()));\n\
    \    return expected;\n}\n\nstatic void all_small() {\n    using W = std::uint8_t;\n\
    \    std::map<std::vector<W>, std::vector<W>> spaces;\n    for (unsigned s = 0;\
    \ s < 256; ++s) {\n        std::vector<W> basis;\n        for (unsigned i=0;i<8;++i)\
    \ if ((s >> i) & 1) basis.push_back(static_cast<W>(i));\n        spaces.emplace(span_values<W>(basis),\
    \ basis);\n    }\n    assert(spaces.size() == 16);\n    for (const auto& [us,\
    \ u] : spaces)\n        for (const auto& [vs, v] : spaces) {\n            const\
    \ AffineXorIntersection<W> index(u,v);\n            const auto d = verify_directions(index,us,vs);\n\
    \            for (W a = 0; a < 8; ++a)\n                for (W b = 0; b < 8; ++b)\
    \ query(index,us,vs,d,a,b);\n        }\n}\n\ntemplate<class W>\nstatic void random_cases(std::mt19937_64&\
    \ rng) {\n    for (int i = 0; i < 400; ++i) {\n        std::vector<W> u, v;\n\
    \        const auto n = rng() % 8, m = rng() % 8;\n        for (unsigned j = 0;\
    \ j < n; ++j) u.push_back(W(rng()));\n        for (unsigned j = 0; j < m; ++j)\n\
    \            v.push_back(j < n && rng() % 2 ? u[j] : W(rng()));\n        if (i\
    \ % 7 == 0) { u.push_back(0); v.push_back(0); }\n        if (u.size() && i % 11\
    \ == 0) u.push_back(u.front());\n        const auto us = span_values<W>(u), vs\
    \ = span_values<W>(v);\n        const AffineXorIntersection<W> orig(u,v);\n  \
    \      const auto index = orig; // The built index owns no input storage.\n  \
    \      const auto d = verify_directions(index,us,vs);\n        for (int j=0;j<45;++j)\
    \ {\n            const W a = W(rng());\n            const W b = j % 2 ? W(a ^\
    \ us[rng() % us.size()] ^ vs[rng() % vs.size()]) : W(rng());\n            query(index,us,vs,d,a,b);\n\
    \        }\n    }\n}\n\nint main() {\n    all_small();\n    std::mt19937_64 rng(983103);\n\
    \    random_cases<std::uint8_t>(rng); random_cases<std::uint16_t>(rng);\n    random_cases<std::uint32_t>(rng);\
    \ random_cases<std::uint64_t>(rng);\n    using W = std::uint64_t;\n    using Index\
    \ = AffineXorIntersection<W>;\n    std::vector<W> all;\n    for (unsigned i=0;i<64;++i)\
    \ all.push_back(W(1)<<i);\n    const Index full(all,all);\n    assert(full.directions().size()\
    \ == 64 && std::holds_alternative<Index::Hit>(full.query(0,~W(0))));\n    const\
    \ Index none({}, {});\n    const auto no = std::get<Index::Disjoint>(none.query(0,\
    \ W(1)<<63));\n    assert(no.parity_mask == (W(1)<<63) && std::get<Index::Hit>(none.query(7,7)).origin\
    \ == 7);\n    std::cout << count << \" exhaustive-span queries, \" << hits <<\
    \ \" intersections, \"\n              << disjoint << \" parity certificates\\\
    n\";\n}\n"
  code: "#include \"../daily/linear-algebra/AffineXorIntersection.hpp\"\n#include\
    \ <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <iostream>\n#include <iterator>\n#include <map>\n#include <random>\n#include\
    \ <span>\n#include <variant>\n#include <vector>\n\nusing eez::daily::AffineXorIntersection;\n\
    \ntemplate<class W>\nstatic std::vector<W> span_values(std::span<const W> basis)\
    \ {\n    std::vector<W> values{0};\n    for (W x : basis) {\n        const std::size_t\
    \ n = values.size();\n        for (std::size_t j = 0; j < n; ++j) values.push_back(W(values[j]\
    \ ^ x));\n    }\n    std::sort(values.begin(), values.end());\n    values.erase(std::unique(values.begin(),\
    \ values.end()), values.end());\n    return values;\n}\n\nstatic std::size_t count,\
    \ hits, disjoint;\ntemplate<class W>\nstatic void query(const AffineXorIntersection<W>&\
    \ index, const std::vector<W>& us, const std::vector<W>& vs,\n               \
    \   const std::vector<W>& direction, W a, W b) {\n    using Type = AffineXorIntersection<W>;\n\
    \    std::vector<W> expected;\n    for (W x : us) {\n        const W y = x ^ a;\n\
    \        if (std::binary_search(vs.begin(), vs.end(), W(y ^ b))) expected.push_back(y);\n\
    \    }\n    std::sort(expected.begin(), expected.end());\n    const auto got =\
    \ index.query(a,b);\n    ++count;\n    if (expected.empty()) {\n        ++disjoint;\n\
    \        const auto* p = std::get_if<typename Type::Disjoint>(&got);\n       \
    \ assert(p && p->parity_mask && std::popcount(W(p->parity_mask & (a ^ b))) % 2);\n\
    \        for (W x : us) assert(std::popcount(W(p->parity_mask & x)) % 2 == 0);\n\
    \        for (W x : vs) assert(std::popcount(W(p->parity_mask & x)) % 2 == 0);\n\
    \    } else {\n        ++hits;\n        const auto* p = std::get_if<typename Type::Hit>(&got);\n\
    \        assert(p && std::binary_search(expected.begin(), expected.end(), p->origin));\n\
    \        std::vector<W> expanded;\n        for (W x : direction) expanded.push_back(W(x\
    \ ^ p->origin));\n        std::sort(expanded.begin(), expanded.end());\n     \
    \   assert(expanded == expected);\n    }\n}\n\ntemplate<class W>\nstatic std::vector<W>\
    \ verify_directions(\n    const AffineXorIntersection<W>& index, const std::vector<W>&\
    \ us, const std::vector<W>& vs) {\n    std::vector<W> expected;\n    std::set_intersection(us.begin(),\
    \ us.end(), vs.begin(), vs.end(), std::back_inserter(expected));\n    assert(span_values<W>(index.directions())\
    \ == expected);\n    assert(expected.size() == (std::size_t(1) << index.directions().size()));\n\
    \    return expected;\n}\n\nstatic void all_small() {\n    using W = std::uint8_t;\n\
    \    std::map<std::vector<W>, std::vector<W>> spaces;\n    for (unsigned s = 0;\
    \ s < 256; ++s) {\n        std::vector<W> basis;\n        for (unsigned i=0;i<8;++i)\
    \ if ((s >> i) & 1) basis.push_back(static_cast<W>(i));\n        spaces.emplace(span_values<W>(basis),\
    \ basis);\n    }\n    assert(spaces.size() == 16);\n    for (const auto& [us,\
    \ u] : spaces)\n        for (const auto& [vs, v] : spaces) {\n            const\
    \ AffineXorIntersection<W> index(u,v);\n            const auto d = verify_directions(index,us,vs);\n\
    \            for (W a = 0; a < 8; ++a)\n                for (W b = 0; b < 8; ++b)\
    \ query(index,us,vs,d,a,b);\n        }\n}\n\ntemplate<class W>\nstatic void random_cases(std::mt19937_64&\
    \ rng) {\n    for (int i = 0; i < 400; ++i) {\n        std::vector<W> u, v;\n\
    \        const auto n = rng() % 8, m = rng() % 8;\n        for (unsigned j = 0;\
    \ j < n; ++j) u.push_back(W(rng()));\n        for (unsigned j = 0; j < m; ++j)\n\
    \            v.push_back(j < n && rng() % 2 ? u[j] : W(rng()));\n        if (i\
    \ % 7 == 0) { u.push_back(0); v.push_back(0); }\n        if (u.size() && i % 11\
    \ == 0) u.push_back(u.front());\n        const auto us = span_values<W>(u), vs\
    \ = span_values<W>(v);\n        const AffineXorIntersection<W> orig(u,v);\n  \
    \      const auto index = orig; // The built index owns no input storage.\n  \
    \      const auto d = verify_directions(index,us,vs);\n        for (int j=0;j<45;++j)\
    \ {\n            const W a = W(rng());\n            const W b = j % 2 ? W(a ^\
    \ us[rng() % us.size()] ^ vs[rng() % vs.size()]) : W(rng());\n            query(index,us,vs,d,a,b);\n\
    \        }\n    }\n}\n\nint main() {\n    all_small();\n    std::mt19937_64 rng(983103);\n\
    \    random_cases<std::uint8_t>(rng); random_cases<std::uint16_t>(rng);\n    random_cases<std::uint32_t>(rng);\
    \ random_cases<std::uint64_t>(rng);\n    using W = std::uint64_t;\n    using Index\
    \ = AffineXorIntersection<W>;\n    std::vector<W> all;\n    for (unsigned i=0;i<64;++i)\
    \ all.push_back(W(1)<<i);\n    const Index full(all,all);\n    assert(full.directions().size()\
    \ == 64 && std::holds_alternative<Index::Hit>(full.query(0,~W(0))));\n    const\
    \ Index none({}, {});\n    const auto no = std::get<Index::Disjoint>(none.query(0,\
    \ W(1)<<63));\n    assert(no.parity_mask == (W(1)<<63) && std::get<Index::Hit>(none.query(7,7)).origin\
    \ == 7);\n    std::cout << count << \" exhaustive-span queries, \" << hits <<\
    \ \" intersections, \"\n              << disjoint << \" parity certificates\\\
    n\";\n}\n"
  dependsOn:
  - daily/linear-algebra/AffineXorIntersection.hpp
  isVerificationFile: false
  path: tests/affine_xor_intersection.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/affine_xor_intersection.cpp
layout: document
redirect_from:
- /library/tests/affine_xor_intersection.cpp
- /library/tests/affine_xor_intersection.cpp.html
title: tests/affine_xor_intersection.cpp
---
