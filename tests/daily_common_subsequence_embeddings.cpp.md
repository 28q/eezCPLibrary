---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/CommonSubsequenceEmbeddings.hpp
    title: "\u5171\u901A\u90E8\u5206\u5217\u3092\u4F5C\u308B\u6DFB\u5B57\u306E\u9078\
      \u3073\u65B9\u306E\u6570\u3048\u4E0A\u3052"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/CommonSubsequenceEmbeddings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/CommonSubsequenceEmbeddings.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstruct CommonSubsequenceEmbeddingFold {\n    T total;                  \
    \     // Includes the empty embedding pair.\n    std::vector<T> ending_at;   \
    \   // Nonempty pairs by their last index in the right sequence.\n};\n\n// add\
    \ is a commutative monoid with identity zero; each extend(_,i,j) is additive\n\
    // and preserves zero. empty is the contribution of the empty embedding pair.\n\
    template<class T, class Add, class Extend>\nCommonSubsequenceEmbeddingFold<T>\n\
    fold_common_subsequence_embeddings(std::size_t n, std::size_t m, T zero, T empty,\n\
    \                                   Add add, Extend extend) {\n    std::vector<T>\
    \ ending(m, zero);\n    if (m != 0) for (std::size_t i = 0; i < n; ++i) {\n  \
    \      T before = empty;\n        for (std::size_t j = 0; j < m; ++j) {\n    \
    \        const T old = ending[j];\n            ending[j] = add(old, extend(std::as_const(before),\
    \ i, j));\n            before = add(before, old);\n        }\n    }\n    T total\
    \ = empty;\n    for (std::size_t j = 0; j < m; ++j) {\n        const T value =\
    \ ending[j];\n        total = add(total, value);\n    }\n    return {std::move(total),\
    \ std::move(ending)};\n}\n\ntemplate<class A, class B, class Equal = std::equal_to<>>\n\
    CommonSubsequenceEmbeddingFold<std::uint64_t>\ncommon_subsequence_embedding_counts(const\
    \ A& a, const B& b, std::uint64_t mod,\n                                    Equal\
    \ eq = {}) {\n    using U = std::uint64_t;\n    if (!mod) throw std::invalid_argument(\"\
    common subsequence modulus must be nonzero\");\n    return fold_common_subsequence_embeddings(\n\
    \        a.size(), b.size(), U(0), U(1) % mod,\n        [mod](U x, U y) { return\
    \ x >= mod - y ? x - (mod - y) : x + y; },\n        [&](U prefix, std::size_t\
    \ i, std::size_t j) { return eq(a[i], b[j]) ? prefix : U(0); });\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_common_subsequence_embeddings.cpp\"\n#include\
    \ <array>\n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\n\
    using U = std::uint64_t;\nusing Word = std::vector<int>;\n\nstatic auto all_indices(std::size_t\
    \ n) {\n    std::vector<std::vector<std::size_t>> sets(1U << n);\n    for (std::size_t\
    \ mask = 0; mask < sets.size(); ++mask)\n        for (std::size_t i = 0; i < n;\
    \ ++i)\n            if ((mask >> i) & 1) sets[mask].push_back(i);\n    return\
    \ sets;\n}\n\ntemplate<class Equal>\nstatic void verify(const Word& a, const Word&\
    \ b, U mod, Equal eq) {\n    const auto got = common_subsequence_embedding_counts(a,b,mod,eq);\n\
    \    std::vector<U> endings(b.size());\n    U total = 1;\n    const auto right\
    \ = all_indices(b.size());\n    for (const auto& i : all_indices(a.size())) {\n\
    \        if (i.empty()) continue;\n        for (const auto& j : right) {\n   \
    \         if (i.size() != j.size()) continue;\n            bool match = true;\n\
    \            for (std::size_t k = 0; k < i.size(); ++k)\n                match\
    \ &= eq(a[i[k]], b[j[k]]);\n            if (match) { ++endings[j.back()]; ++total;\
    \ }\n        }\n    }\n    for (auto& c : endings) c %= mod;\n    assert(got.total\
    \ == total % mod && got.ending_at == endings);\n}\n\nusing Mat = std::array<int,4>;\n\
    \nstatic Mat add(Mat a, Mat b) {\n    for (int i = 0; i < 4; ++i) a[i] = (a[i]+b[i])\
    \ % 97;\n    return a;\n}\nstatic Mat mul(Mat a, Mat b) {\n    return { (a[0]*b[0]+a[1]*b[2])%97,\
    \ (a[0]*b[1]+a[1]*b[3])%97,\n             (a[2]*b[0]+a[3]*b[2])%97, (a[2]*b[1]+a[3]*b[3])%97\
    \ };\n}\n\nint main() {\n    constexpr U mod = 1000000007, max = ~U(0);\n    const\
    \ auto count = [&](Word a, Word b) { return common_subsequence_embedding_counts(a,b,mod).total;\
    \ };\n    assert(count({1,3},{3,1}) == 3);\n    assert(count({1,1},{1,1}) == 6);\n\
    \    assert(count({3,4,5,6},{3,4,5,6}) == 16);\n    assert(count({9,6,5,7,5,9,8,5,6,7},\
    \ {8,6,8,5,5,7,9,9,7}) == 191);\n    assert(count(Word(20,1), Word(20,1)) == 846527861);\n\
    \    constexpr auto expected = 5771031160256665240ULL;\n    const auto large =\
    \ common_subsequence_embedding_counts(Word(90), Word(90), max);\n    assert(large.total\
    \ == expected);\n    assert(large.ending_at[89] == 2885515580128332620ULL);\n\
    \    assert(large.ending_at[74] == 17356393677524622300ULL);\n    assert(count(Word(2100,1),\
    \ Word(1900,2)) == 1);\n\n    bool caught = false;\n    try { (void) common_subsequence_embedding_counts(Word{},\
    \ Word{}, 0); }\n    catch (const std::invalid_argument&) { caught = true; }\n\
    \    assert(caught);\n    const auto structural = fold_common_subsequence_embeddings(3,3,false,true,\n\
    \        [](bool x,bool y){return x || y;}, [](bool x,std::size_t i,std::size_t\
    \ j){return x && i == j;});\n    assert(structural.total && structural.ending_at[0]\
    \ && structural.ending_at[1]);\n\n    std::mt19937 rng(49130);\n    for (int t\
    \ = 0; t < 3900; ++t) {\n        Word a(rng()%8), b(rng()%8);\n        for (auto&\
    \ x : a) x = rng()%5;\n        for (auto& x : b) x = rng()%5;\n        verify(a,b,t%3==0\
    \ ? max : U(1+rng()%37), std::equal_to<>{});\n        verify(a,b,t%2==0 ? max\
    \ : U(1+rng()%79), [](int x,int y){return x%2 == y%2;});\n    }\n    const Mat\
    \ zero{}, one{1,0,0,1};\n    for (int t = 0; t < 1050; ++t) {\n        const unsigned\
    \ n = rng()%7, m = rng()%7;\n        std::vector<Mat> w(n*m);\n        for (auto&\
    \ a : w) {\n            if (rng()%4 == 0) continue;\n            for (auto& x\
    \ : a) x = rng()%97;\n        }\n        const auto got = fold_common_subsequence_embeddings(n,m,zero,one,add,\n\
    \            [&](Mat prefix,std::size_t i,std::size_t j){return mul(prefix,w[i*m+j]);});\n\
    \        std::vector<Mat> endings(m);\n        Mat total = one;\n        const\
    \ auto right = all_indices(m);\n        for (const auto& a : all_indices(n)) {\n\
    \            if (a.empty()) continue;\n            for (const auto& b : right)\
    \ {\n                if (a.size() != b.size()) continue;\n                Mat\
    \ product = one;\n                for (std::size_t k = 0; k < a.size(); ++k)\n\
    \                    product = mul(product,w[a[k]*m+b[k]]);\n                endings[b.back()]\
    \ = add(endings[b.back()],product);\n                total = add(total,product);\n\
    \            }\n        }\n        assert(got.ending_at == endings && got.total\
    \ == total);\n    }\n}\n"
  code: "#include \"../daily/string/CommonSubsequenceEmbeddings.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing U\
    \ = std::uint64_t;\nusing Word = std::vector<int>;\n\nstatic auto all_indices(std::size_t\
    \ n) {\n    std::vector<std::vector<std::size_t>> sets(1U << n);\n    for (std::size_t\
    \ mask = 0; mask < sets.size(); ++mask)\n        for (std::size_t i = 0; i < n;\
    \ ++i)\n            if ((mask >> i) & 1) sets[mask].push_back(i);\n    return\
    \ sets;\n}\n\ntemplate<class Equal>\nstatic void verify(const Word& a, const Word&\
    \ b, U mod, Equal eq) {\n    const auto got = common_subsequence_embedding_counts(a,b,mod,eq);\n\
    \    std::vector<U> endings(b.size());\n    U total = 1;\n    const auto right\
    \ = all_indices(b.size());\n    for (const auto& i : all_indices(a.size())) {\n\
    \        if (i.empty()) continue;\n        for (const auto& j : right) {\n   \
    \         if (i.size() != j.size()) continue;\n            bool match = true;\n\
    \            for (std::size_t k = 0; k < i.size(); ++k)\n                match\
    \ &= eq(a[i[k]], b[j[k]]);\n            if (match) { ++endings[j.back()]; ++total;\
    \ }\n        }\n    }\n    for (auto& c : endings) c %= mod;\n    assert(got.total\
    \ == total % mod && got.ending_at == endings);\n}\n\nusing Mat = std::array<int,4>;\n\
    \nstatic Mat add(Mat a, Mat b) {\n    for (int i = 0; i < 4; ++i) a[i] = (a[i]+b[i])\
    \ % 97;\n    return a;\n}\nstatic Mat mul(Mat a, Mat b) {\n    return { (a[0]*b[0]+a[1]*b[2])%97,\
    \ (a[0]*b[1]+a[1]*b[3])%97,\n             (a[2]*b[0]+a[3]*b[2])%97, (a[2]*b[1]+a[3]*b[3])%97\
    \ };\n}\n\nint main() {\n    constexpr U mod = 1000000007, max = ~U(0);\n    const\
    \ auto count = [&](Word a, Word b) { return common_subsequence_embedding_counts(a,b,mod).total;\
    \ };\n    assert(count({1,3},{3,1}) == 3);\n    assert(count({1,1},{1,1}) == 6);\n\
    \    assert(count({3,4,5,6},{3,4,5,6}) == 16);\n    assert(count({9,6,5,7,5,9,8,5,6,7},\
    \ {8,6,8,5,5,7,9,9,7}) == 191);\n    assert(count(Word(20,1), Word(20,1)) == 846527861);\n\
    \    constexpr auto expected = 5771031160256665240ULL;\n    const auto large =\
    \ common_subsequence_embedding_counts(Word(90), Word(90), max);\n    assert(large.total\
    \ == expected);\n    assert(large.ending_at[89] == 2885515580128332620ULL);\n\
    \    assert(large.ending_at[74] == 17356393677524622300ULL);\n    assert(count(Word(2100,1),\
    \ Word(1900,2)) == 1);\n\n    bool caught = false;\n    try { (void) common_subsequence_embedding_counts(Word{},\
    \ Word{}, 0); }\n    catch (const std::invalid_argument&) { caught = true; }\n\
    \    assert(caught);\n    const auto structural = fold_common_subsequence_embeddings(3,3,false,true,\n\
    \        [](bool x,bool y){return x || y;}, [](bool x,std::size_t i,std::size_t\
    \ j){return x && i == j;});\n    assert(structural.total && structural.ending_at[0]\
    \ && structural.ending_at[1]);\n\n    std::mt19937 rng(49130);\n    for (int t\
    \ = 0; t < 3900; ++t) {\n        Word a(rng()%8), b(rng()%8);\n        for (auto&\
    \ x : a) x = rng()%5;\n        for (auto& x : b) x = rng()%5;\n        verify(a,b,t%3==0\
    \ ? max : U(1+rng()%37), std::equal_to<>{});\n        verify(a,b,t%2==0 ? max\
    \ : U(1+rng()%79), [](int x,int y){return x%2 == y%2;});\n    }\n    const Mat\
    \ zero{}, one{1,0,0,1};\n    for (int t = 0; t < 1050; ++t) {\n        const unsigned\
    \ n = rng()%7, m = rng()%7;\n        std::vector<Mat> w(n*m);\n        for (auto&\
    \ a : w) {\n            if (rng()%4 == 0) continue;\n            for (auto& x\
    \ : a) x = rng()%97;\n        }\n        const auto got = fold_common_subsequence_embeddings(n,m,zero,one,add,\n\
    \            [&](Mat prefix,std::size_t i,std::size_t j){return mul(prefix,w[i*m+j]);});\n\
    \        std::vector<Mat> endings(m);\n        Mat total = one;\n        const\
    \ auto right = all_indices(m);\n        for (const auto& a : all_indices(n)) {\n\
    \            if (a.empty()) continue;\n            for (const auto& b : right)\
    \ {\n                if (a.size() != b.size()) continue;\n                Mat\
    \ product = one;\n                for (std::size_t k = 0; k < a.size(); ++k)\n\
    \                    product = mul(product,w[a[k]*m+b[k]]);\n                endings[b.back()]\
    \ = add(endings[b.back()],product);\n                total = add(total,product);\n\
    \            }\n        }\n        assert(got.ending_at == endings && got.total\
    \ == total);\n    }\n}\n"
  dependsOn:
  - daily/string/CommonSubsequenceEmbeddings.hpp
  isVerificationFile: false
  path: tests/daily_common_subsequence_embeddings.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_common_subsequence_embeddings.cpp
layout: document
redirect_from:
- /library/tests/daily_common_subsequence_embeddings.cpp
- /library/tests/daily_common_subsequence_embeddings.cpp.html
title: tests/daily_common_subsequence_embeddings.cpp
---
