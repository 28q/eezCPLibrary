---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/XorBasis.hpp
    title: "\u9806\u4F4D\u691C\u7D22\u3068\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u304C\
      \u3067\u304D\u308B XOR \u57FA\u5E95 (XorBasis)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/XorBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/XorBasis.hpp.html\n\
    \n#include <array>\n#include <cassert>\n#include <concepts>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <type_traits>\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::unsigned_integral Word = std::uint64_t>\n    requires (!std::same_as<Word,\
    \ bool> && std::same_as<Word, std::remove_cv_t<Word>>)\nclass XorBasis {\n   \
    \ static constexpr int bits = std::numeric_limits<Word>::digits;\n    std::array<Word,\
    \ bits> pivot{};\n    std::array<int, bits> inserted{};\n    int count = 0;\n\n\
    \    static bool bit(Word x, int k) { return (x >> k) & Word(1); }\n\npublic:\n\
    \    int rank() const { return count; }\n\n    bool insert(Word x) {\n       \
    \ for (int i = bits; i-- > 0;) if (bit(x, i)) {\n            if (pivot[i]) x ^=\
    \ pivot[i];\n            else {\n                pivot[i] = x;\n             \
    \   inserted[count++] = i;\n                return true;\n            }\n    \
    \    }\n        return false;\n    }\n    Word minimum(Word offset = 0) const\
    \ {\n        for (int i = bits; i-- > 0;)\n            if (bit(offset, i)) offset\
    \ ^= pivot[i];\n        return offset;\n    }\n    Word maximum(Word offset =\
    \ 0) const {\n        for (int i = bits; i-- > 0;)\n            if (!bit(offset,\
    \ i)) offset ^= pivot[i];\n        return offset;\n    }\n    bool contains(Word\
    \ x) const { return minimum(x) == 0; }\n\n    // k is the zero-based index of\
    \ a distinct value in offset XOR span.\n    std::optional<Word> kth(Word offset,\
    \ Word k) const {\n        if (count < bits && (k >> count) != 0) return std::nullopt;\n\
    \        int r = count;\n        for (int i = bits; i-- > 0;) if (pivot[i]) {\n\
    \            // After assigning higher pivots, this pivot splits the remaining\n\
    \            // values equally into the 0-bit and 1-bit halves.\n            if\
    \ (bit(offset, i) != bit(k, --r)) offset ^= pivot[i];\n        }\n        return\
    \ offset;\n    }\n\n    // Tokens denote depths on the current history (not discarded\
    \ branches).\n    int snapshot() const { return count; }\n    void rollback(int\
    \ token) {\n        assert(0 <= token && token <= count);\n        while (count\
    \ > token) pivot[inserted[--count]] = 0;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/xor_basis.cpp\"\n\n#include <algorithm>\n#line 5 \"tests/xor_basis.cpp\"\
    \n#include <random>\n#include <vector>\n\nusing eez::daily::XorBasis;\n\nstatic\
    \ void check(const XorBasis<std::uint8_t>& b, const std::vector<int>& xs) {\n\
    \    std::vector<int> space{0};\n    for (int x : xs) {\n        int n = int(space.size());\n\
    \        for (int j = 0; j < n; ++j) space.push_back(space[j]^x);\n    }\n   \
    \ std::sort(space.begin(),space.end());\n    space.erase(std::unique(space.begin(),space.end()),space.end());\n\
    \    assert((1u << b.rank()) == space.size());\n    for (int x = 0; x < 16; ++x)\
    \ {\n        assert(b.contains(x) == std::binary_search(space.begin(),space.end(),x));\n\
    \        std::vector<int> shift;\n        for (int y : space) shift.push_back(x^y);\n\
    \        std::sort(shift.begin(),shift.end());\n        assert(b.minimum(x) ==\
    \ shift.front() && b.maximum(x) == shift.back());\n        for (std::size_t k=0;\
    \ k<shift.size(); ++k) assert(b.kth(x,k) == shift[k]);\n        assert(!b.kth(x,shift.size()));\n\
    \    }\n}\nint main() {\n    for (int mask=0; mask<4096; ++mask) {\n        XorBasis<std::uint8_t>\
    \ b;\n        std::vector<int> selected;\n        for (int i=0; i<12; ++i) if\
    \ ((mask>>i)&1) {\n            auto old = b.rank();\n            bool fresh =\
    \ b.insert(i+1);\n            assert(b.rank() == old+fresh);\n            assert(!b.insert(i+1));\n\
    \            selected.push_back(i+1);\n        }\n        check(b,selected);\n\
    \    }\n    std::mt19937 rng(235768);\n    for (int t=0;t<300;++t) {\n       \
    \ XorBasis<std::uint8_t> b;\n        std::vector<int> selected;\n        int prefix=rng()%6;\n\
    \        for (int i=0;i<10;++i) {\n            if (i==prefix) {\n            \
    \    int token=b.snapshot();\n                b.insert(201);\n               \
    \ b.insert(223);\n                b.rollback(token);\n                check(b,selected);\n\
    \            }\n            selected.push_back(rng()%16);\n            b.insert(selected.back());\n\
    \        }\n        check(b,selected);\n    }\n    XorBasis<> b;\n    using U\
    \ = std::uint64_t;\n    const U top=U(1)<<63, max=~U(0);\n    assert(b.kth(max,0)==max\
    \ && !b.kth(max,1));\n    assert(b.insert(top|7) && !b.insert(top|7));\n    assert(b.minimum(max)==(max^(top|7))\
    \ && b.kth(0,1)==(top|7));\n    for (int i=0;i<63;++i) assert(b.insert(U(1)<<i));\n\
    \    assert(b.rank()==64 && b.kth(top,max)==max && b.kth(max,top)==top);\n   \
    \ b.rollback(0);\n    assert(b.rank()==0 && !b.contains(top));\n}\n"
  code: "#include \"../daily/linear-algebra/XorBasis.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n#include <vector>\n\nusing eez::daily::XorBasis;\n\
    \nstatic void check(const XorBasis<std::uint8_t>& b, const std::vector<int>& xs)\
    \ {\n    std::vector<int> space{0};\n    for (int x : xs) {\n        int n = int(space.size());\n\
    \        for (int j = 0; j < n; ++j) space.push_back(space[j]^x);\n    }\n   \
    \ std::sort(space.begin(),space.end());\n    space.erase(std::unique(space.begin(),space.end()),space.end());\n\
    \    assert((1u << b.rank()) == space.size());\n    for (int x = 0; x < 16; ++x)\
    \ {\n        assert(b.contains(x) == std::binary_search(space.begin(),space.end(),x));\n\
    \        std::vector<int> shift;\n        for (int y : space) shift.push_back(x^y);\n\
    \        std::sort(shift.begin(),shift.end());\n        assert(b.minimum(x) ==\
    \ shift.front() && b.maximum(x) == shift.back());\n        for (std::size_t k=0;\
    \ k<shift.size(); ++k) assert(b.kth(x,k) == shift[k]);\n        assert(!b.kth(x,shift.size()));\n\
    \    }\n}\nint main() {\n    for (int mask=0; mask<4096; ++mask) {\n        XorBasis<std::uint8_t>\
    \ b;\n        std::vector<int> selected;\n        for (int i=0; i<12; ++i) if\
    \ ((mask>>i)&1) {\n            auto old = b.rank();\n            bool fresh =\
    \ b.insert(i+1);\n            assert(b.rank() == old+fresh);\n            assert(!b.insert(i+1));\n\
    \            selected.push_back(i+1);\n        }\n        check(b,selected);\n\
    \    }\n    std::mt19937 rng(235768);\n    for (int t=0;t<300;++t) {\n       \
    \ XorBasis<std::uint8_t> b;\n        std::vector<int> selected;\n        int prefix=rng()%6;\n\
    \        for (int i=0;i<10;++i) {\n            if (i==prefix) {\n            \
    \    int token=b.snapshot();\n                b.insert(201);\n               \
    \ b.insert(223);\n                b.rollback(token);\n                check(b,selected);\n\
    \            }\n            selected.push_back(rng()%16);\n            b.insert(selected.back());\n\
    \        }\n        check(b,selected);\n    }\n    XorBasis<> b;\n    using U\
    \ = std::uint64_t;\n    const U top=U(1)<<63, max=~U(0);\n    assert(b.kth(max,0)==max\
    \ && !b.kth(max,1));\n    assert(b.insert(top|7) && !b.insert(top|7));\n    assert(b.minimum(max)==(max^(top|7))\
    \ && b.kth(0,1)==(top|7));\n    for (int i=0;i<63;++i) assert(b.insert(U(1)<<i));\n\
    \    assert(b.rank()==64 && b.kth(top,max)==max && b.kth(max,top)==top);\n   \
    \ b.rollback(0);\n    assert(b.rank()==0 && !b.contains(top));\n}\n"
  dependsOn:
  - daily/linear-algebra/XorBasis.hpp
  isVerificationFile: false
  path: tests/xor_basis.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/xor_basis.cpp
layout: document
redirect_from:
- /library/tests/xor_basis.cpp
- /library/tests/xor_basis.cpp.html
title: tests/xor_basis.cpp
---
