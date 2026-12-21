---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Nimber64.hpp
    title: "64\u30D3\u30C3\u30C8 nimber \u306E\u7A4D\u3068\u4F53\u6F14\u7B97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/Nimber64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Nimber64.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\nnamespace nimber64_detail {\nusing U = std::uint64_t;\n\
    \ntemplate<unsigned W>\nconstexpr U small(U a, U b) {\n    if constexpr (W ==\
    \ 1) return a & b;\n    else {\n        constexpr unsigned h = W / 2;\n      \
    \  constexpr U mask = (U(1) << h) - 1;\n        const U a0 = a & mask, a1 = a\
    \ >> h, b0 = b & mask, b1 = b >> h;\n        const U p00 = small<h>(a0, b0), p11\
    \ = small<h>(a1, b1);\n        const U cross = small<h>(a0 ^ a1, b0 ^ b1) ^ p00;\n\
    \        return (p00 ^ small<h>(p11, U(1) << (h - 1))) ^ (cross << h);\n    }\n\
    }\n\nclass Tables {\n    std::array<std::array<std::uint8_t, 256>, 256> product8_{};\n\
    \    std::array<std::array<std::uint16_t, 256>, 2> scale16_{};\n    std::array<std::array<std::uint32_t,\
    \ 256>, 4> scale32_{};\n\n    template<unsigned W>\n    U scale(U a) const {\n\
    \        if constexpr (W == 8) return product8_[a][128];\n        if constexpr\
    \ (W == 16) return scale16_[0][a & 255] ^ scale16_[1][a >> 8];\n        if constexpr\
    \ (W == 32) {\n            U r = 0;\n            for (unsigned i = 0; i < 4; ++i)\
    \ r ^= scale32_[i][(a >> (8 * i)) & 255];\n            return r;\n        }\n\
    \    }\n\npublic:\n    template<unsigned W>\n    U multiply(U a, U b) const {\n\
    \        if constexpr (W == 8) return product8_[a][b];\n        else {\n     \
    \       constexpr unsigned h = W / 2;\n            constexpr U mask = (U(1) <<\
    \ h) - 1;\n            const U a0 = a & mask, a1 = a >> h, b0 = b & mask, b1 =\
    \ b >> h;\n            const U p00 = multiply<h>(a0, b0), p11 = multiply<h>(a1,\
    \ b1);\n            const U cross = multiply<h>(a0 ^ a1, b0 ^ b1) ^ p00;\n   \
    \         return (p00 ^ scale<h>(p11)) ^ (cross << h);\n        }\n    }\n\n \
    \   Tables() {\n        // Both byte dimensions are XOR-linear; only 64 basis\
    \ products need recursion.\n        for (unsigned i = 0; i < 8; ++i)\n       \
    \     for (unsigned j = 0; j < 8; ++j)\n                product8_[1U << i][1U\
    \ << j] = small<8>(1U << i, 1U << j);\n        for (unsigned a = 1; a < 256; ++a)\
    \ {\n            const unsigned lo = a & -a;\n            if (a != lo)\n     \
    \           for (unsigned b = 1; b < 256; b *= 2)\n                    product8_[a][b]\
    \ = product8_[a ^ lo][b] ^ product8_[lo][b];\n            for (unsigned b = 1;\
    \ b < 256; ++b) {\n                const unsigned bit = b & -b;\n            \
    \    if (b != bit) product8_[a][b] = product8_[a][b ^ bit] ^ product8_[a][bit];\n\
    \            }\n        }\n        for (unsigned i = 0; i < 2; ++i)\n        \
    \    for (U x = 0; x < 256; ++x) scale16_[i][x] = multiply<16>(x << (8 * i), U(1)\
    \ << 15);\n        for (unsigned i = 0; i < 4; ++i)\n            for (U x = 0;\
    \ x < 256; ++x) scale32_[i][x] = multiply<32>(x << (8 * i), U(1) << 31);\n   \
    \ }\n};\n} // namespace nimber64_detail\n\ninline std::uint64_t nim_product_64(std::uint64_t\
    \ a, std::uint64_t b) {\n    static const nimber64_detail::Tables table;\n   \
    \ return table.multiply<64>(a, b);\n}\n\nclass Nimber64 {\n    std::uint64_t value_;\n\
    \npublic:\n    constexpr explicit Nimber64(std::uint64_t value = 0) : value_(value)\
    \ {}\n    constexpr std::uint64_t value() const { return value_; }\n    friend\
    \ constexpr bool operator==(Nimber64, Nimber64) = default;\n    friend constexpr\
    \ Nimber64 operator+(Nimber64 a, Nimber64 b) { return Nimber64(a.value_ ^ b.value_);\
    \ }\n    friend constexpr Nimber64 operator-(Nimber64 a, Nimber64 b) { return\
    \ a + b; }\n    friend Nimber64 operator*(Nimber64 a, Nimber64 b) { return Nimber64(nim_product_64(a.value_,\
    \ b.value_)); }\n    Nimber64 pow(std::uint64_t n) const {\n        Nimber64 r(1),\
    \ b = *this;\n        while (n) {\n            if (n & 1) r = r * b;\n       \
    \     n >>= 1;\n            if (n) b = b * b;\n        }\n        return r;\n\
    \    }\n    Nimber64 inv() const {\n        if (!value_) throw std::domain_error(\"\
    cannot invert zero nimber\");\n        return pow(std::numeric_limits<std::uint64_t>::max()\
    \ - 1);\n    }\n    friend Nimber64 operator/(Nimber64 a, Nimber64 b) { return\
    \ a * b.inv(); }\n};\n} // namespace eez::daily\n#line 3 \"tests/nimber64.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/nimber64.cpp\"\n#include <random>\n#line\
    \ 8 \"tests/nimber64.cpp\"\n\nusing U = std::uint64_t;\nusing eez::daily::Nimber64;\n\
    using eez::daily::nim_product_64;\n\n// Independent schoolbook multiplication\
    \ of the degree-one polynomial layers.\ntemplate<unsigned W>\nstatic U slow(U\
    \ a, U b) {\n    if (!a || !b) return 0;\n    if constexpr (W == 1) return a &\
    \ b;\n    else {\n        constexpr unsigned h = W / 2;\n        constexpr U mask\
    \ = (U(1) << h) - 1;\n        const U a0 = a & mask, a1 = a >> h, b0 = b & mask,\
    \ b1 = b >> h;\n        const U c2 = slow<h>(a1, b1);\n        const U low = slow<h>(a0,\
    \ b0) ^ slow<h>(c2, U(1) << (h - 1));\n        const U high = slow<h>(a0, b1)\
    \ ^ slow<h>(a1, b0) ^ c2;\n        return low | (high << h);\n    }\n}\n\nint\
    \ main() {\n    std::array<std::array<U, 32>, 32> mex{};\n    for (unsigned a\
    \ = 0; a < 32; ++a)\n        for (unsigned b = 0; b < 32; ++b) {\n           \
    \ std::array<bool, 1024> seen{};\n            for (unsigned i = 0; i < a; ++i)\n\
    \                for (unsigned j = 0; j < b; ++j)\n                    seen[mex[i][b]\
    \ ^ mex[a][j] ^ mex[i][j]] = true;\n            while (seen[mex[a][b]]) ++mex[a][b];\n\
    \            assert(nim_product_64(a, b) == mex[a][b]);\n        }\n    for (unsigned\
    \ i = 0; i < 64; ++i)\n        for (unsigned j = 0; j < 64; ++j)\n           \
    \ assert(nim_product_64(U(1) << i, U(1) << j) == slow<64>(U(1) << i, U(1) << j));\n\
    \n    constexpr Nimber64 zero, one(1);\n    constexpr U high = std::numeric_limits<U>::max();\n\
    \    std::mt19937_64 rng(141227);\n    assert(zero.pow(0) == one && zero.pow(high)\
    \ == zero && one.pow(high) == one);\n    for (unsigned i = 0; i < 64; ++i) {\n\
    \        const Nimber64 x(U(1) << i);\n        assert(x.pow(high) == one && x\
    \ * x.inv() == one);\n        assert(x + x == zero && x - x == zero);\n    }\n\
    \    for (unsigned i = 0; i < 3200; ++i) {\n        const Nimber64 a(rng()), b(rng()),\
    \ c(rng());\n        assert(a * one == a && a * zero == zero);\n        assert(a\
    \ * b == b * a && (a * b) * c == a * (b * c));\n        assert(a * (b + c) ==\
    \ a * b + a * c);\n        assert(a * b == Nimber64(slow<64>(a.value(), b.value())));\n\
    \        if (b != zero) assert((a * b) / b == a && b * b.inv() == one && b.pow(high)\
    \ == one);\n        Nimber64 x = a;\n        for (int j = 0; j < 64; ++j) x =\
    \ x * x;\n        assert(x == a);\n    }\n    bool bad = false;\n    try { (void)zero.inv();\
    \ } catch (const std::domain_error&) { bad = true; }\n    assert(bad);\n    bad\
    \ = false;\n    try { (void)(one / zero); } catch (const std::domain_error&) {\
    \ bad = true; }\n    assert(bad);\n}\n"
  code: "#include \"../daily/math/Nimber64.hpp\"\n#include <array>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <random>\n#include <stdexcept>\n\
    \nusing U = std::uint64_t;\nusing eez::daily::Nimber64;\nusing eez::daily::nim_product_64;\n\
    \n// Independent schoolbook multiplication of the degree-one polynomial layers.\n\
    template<unsigned W>\nstatic U slow(U a, U b) {\n    if (!a || !b) return 0;\n\
    \    if constexpr (W == 1) return a & b;\n    else {\n        constexpr unsigned\
    \ h = W / 2;\n        constexpr U mask = (U(1) << h) - 1;\n        const U a0\
    \ = a & mask, a1 = a >> h, b0 = b & mask, b1 = b >> h;\n        const U c2 = slow<h>(a1,\
    \ b1);\n        const U low = slow<h>(a0, b0) ^ slow<h>(c2, U(1) << (h - 1));\n\
    \        const U high = slow<h>(a0, b1) ^ slow<h>(a1, b0) ^ c2;\n        return\
    \ low | (high << h);\n    }\n}\n\nint main() {\n    std::array<std::array<U, 32>,\
    \ 32> mex{};\n    for (unsigned a = 0; a < 32; ++a)\n        for (unsigned b =\
    \ 0; b < 32; ++b) {\n            std::array<bool, 1024> seen{};\n            for\
    \ (unsigned i = 0; i < a; ++i)\n                for (unsigned j = 0; j < b; ++j)\n\
    \                    seen[mex[i][b] ^ mex[a][j] ^ mex[i][j]] = true;\n       \
    \     while (seen[mex[a][b]]) ++mex[a][b];\n            assert(nim_product_64(a,\
    \ b) == mex[a][b]);\n        }\n    for (unsigned i = 0; i < 64; ++i)\n      \
    \  for (unsigned j = 0; j < 64; ++j)\n            assert(nim_product_64(U(1) <<\
    \ i, U(1) << j) == slow<64>(U(1) << i, U(1) << j));\n\n    constexpr Nimber64\
    \ zero, one(1);\n    constexpr U high = std::numeric_limits<U>::max();\n    std::mt19937_64\
    \ rng(141227);\n    assert(zero.pow(0) == one && zero.pow(high) == zero && one.pow(high)\
    \ == one);\n    for (unsigned i = 0; i < 64; ++i) {\n        const Nimber64 x(U(1)\
    \ << i);\n        assert(x.pow(high) == one && x * x.inv() == one);\n        assert(x\
    \ + x == zero && x - x == zero);\n    }\n    for (unsigned i = 0; i < 3200; ++i)\
    \ {\n        const Nimber64 a(rng()), b(rng()), c(rng());\n        assert(a *\
    \ one == a && a * zero == zero);\n        assert(a * b == b * a && (a * b) * c\
    \ == a * (b * c));\n        assert(a * (b + c) == a * b + a * c);\n        assert(a\
    \ * b == Nimber64(slow<64>(a.value(), b.value())));\n        if (b != zero) assert((a\
    \ * b) / b == a && b * b.inv() == one && b.pow(high) == one);\n        Nimber64\
    \ x = a;\n        for (int j = 0; j < 64; ++j) x = x * x;\n        assert(x ==\
    \ a);\n    }\n    bool bad = false;\n    try { (void)zero.inv(); } catch (const\
    \ std::domain_error&) { bad = true; }\n    assert(bad);\n    bad = false;\n  \
    \  try { (void)(one / zero); } catch (const std::domain_error&) { bad = true;\
    \ }\n    assert(bad);\n}\n"
  dependsOn:
  - daily/math/Nimber64.hpp
  isVerificationFile: false
  path: tests/nimber64.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/nimber64.cpp
layout: document
redirect_from:
- /library/tests/nimber64.cpp
- /library/tests/nimber64.cpp.html
title: tests/nimber64.cpp
---
