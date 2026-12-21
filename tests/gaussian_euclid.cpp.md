---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/GaussianEuclid.hpp
    title: "\u30AC\u30A6\u30B9\u6574\u6570\u306E\u9664\u7B97\u30FB\u6700\u5927\u516C\
      \u7D04\u6570\u30FBB\xE9zout \u4FC2\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/GaussianEuclid.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GaussianEuclid.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nstruct GaussianInteger {\n    std::int64_t real, imag;\n    friend constexpr\
    \ bool operator==(GaussianInteger, GaussianInteger) = default;\n};\n\nstruct GaussianBezout\
    \ {\n    GaussianInteger gcd, u, v;\n};\n\nnamespace gaussian_euclid_detail {\n\
    using G = GaussianInteger;\nusing W = __int128_t;\nusing I = std::int64_t;\ninline\
    \ constexpr G zero{0, 0}, one{1, 0};\n\ninline void validate(G a) {\n    constexpr\
    \ I bound = I(1) << 61;\n    if (a.real < -bound || a.real > bound || a.imag <\
    \ -bound || a.imag > bound)\n        throw std::out_of_range(\"Gaussian component\
    \ exceeds 2^61\");\n}\n\ninline W norm(G a) { return W(a.real) * a.real + W(a.imag)\
    \ * a.imag; }\n\ninline I nearest(W x, W den) {\n    W q = x / den;\n    const\
    \ W rem = x % den;\n    if (rem > den / 2) ++q;\n    if (rem < -(den / 2)) --q;\n\
    \    return static_cast<I>(q);\n}\n\n// a - b*c, with the range guaranteed by\
    \ nearest division or the Bezout bound.\ninline G subtract_product(G a, G b, G\
    \ c) {\n    return {static_cast<I>(W(a.real) - W(b.real) * c.real + W(b.imag)\
    \ * c.imag),\n            static_cast<I>(W(a.imag) - W(b.real) * c.imag - W(b.imag)\
    \ * c.real)};\n}\n\ninline std::pair<G, G> divmod(G a, G b) {\n    const W den\
    \ = norm(b);\n    const G q{nearest(W(a.real) * b.real + W(a.imag) * b.imag, den),\n\
    \              nearest(W(a.imag) * b.real - W(a.real) * b.imag, den)};\n    return\
    \ {q, subtract_product(a, q, b)};\n}\n\n// Quarter-turns counterclockwise to reach\
    \ real>0, imag>=0, or leave zero unchanged.\ninline int turns(G a) {\n    if (a.imag\
    \ < 0) return a.real >= 0 ? 1 : 2;\n    if (a.real < 0 && a.imag == 0) return\
    \ 2;\n    return a.real <= 0 && a.imag > 0 ? 3 : 0;\n}\ninline G rotate(G a, int\
    \ t) {\n    if (t == 1) return {-a.imag, a.real};\n    if (t == 2) return {-a.real,\
    \ -a.imag};\n    if (t == 3) return {a.imag, -a.real};\n    return a;\n}\n} //\
    \ namespace gaussian_euclid_detail\n\ninline std::pair<GaussianInteger, GaussianInteger>\
    \ gaussian_divmod(\n    GaussianInteger a, GaussianInteger b) {\n    using namespace\
    \ gaussian_euclid_detail;\n    validate(a); validate(b);\n    if (b == zero) throw\
    \ std::domain_error(\"Gaussian division by zero\");\n    return divmod(a, b);\n\
    }\n\ninline GaussianInteger gaussian_gcd(GaussianInteger a, GaussianInteger b)\
    \ {\n    using namespace gaussian_euclid_detail;\n    validate(a); validate(b);\n\
    \    while (b != zero) {\n        const auto r = divmod(a, b).second;\n      \
    \  a = b; b = r;\n    }\n    return rotate(a, turns(a));\n}\n\ninline GaussianBezout\
    \ gaussian_extended_gcd(GaussianInteger a, GaussianInteger b) {\n    using namespace\
    \ gaussian_euclid_detail;\n    validate(a); validate(b);\n    G u = one, v = zero,\
    \ s = zero, t = one;\n    if (norm(a) < norm(b)) { std::swap(a, b); std::swap(u,\
    \ s); std::swap(v, t); }\n    while (b != zero) {\n        const auto [q, r] =\
    \ divmod(a, b);\n        if (r == zero) { a = b; u = s; v = t; break; }\n    \
    \    const G next_u = subtract_product(u, q, s), next_v = subtract_product(v,\
    \ q, t);\n        a = b; b = r;\n        u = s; s = next_u;\n        v = t; t\
    \ = next_v;\n    }\n    const int k = turns(a);\n    return {rotate(a, k), rotate(u,\
    \ k), rotate(v, k)};\n}\n} // namespace eez::daily\n#line 2 \"tests/gaussian_euclid.cpp\"\
    \n#include <cassert>\n#line 4 \"tests/gaussian_euclid.cpp\"\n#include <limits>\n\
    #include <random>\n#line 8 \"tests/gaussian_euclid.cpp\"\n#include <vector>\n\n\
    using namespace eez::daily;\nusing G = GaussianInteger;\nusing I = std::int64_t;\n\
    using W = __int128_t;\nusing GW = std::pair<W, W>;\nconstexpr G zero{0, 0};\n\n\
    static GW multiply(G a, G b) {\n    return {W(a.real)*b.real - W(a.imag)*b.imag,\
    \ W(a.imag)*b.real + W(a.real)*b.imag};\n}\nstatic W norm(GW a) { return a.first*a.first\
    \ + a.second*a.second; }\nstatic bool divides(G x, G divisor) {\n    if (divisor\
    \ == zero) return x == zero;\n    const auto y = multiply(x, {divisor.real, -divisor.imag});\n\
    \    const W d = norm({divisor.real, divisor.imag});\n    return y.first % d ==\
    \ 0 && y.second % d == 0;\n}\n\nstatic void check(G a, G b, bool tiny) {\n   \
    \ const auto result = gaussian_extended_gcd(a, b);\n    const auto g = gaussian_gcd(a,\
    \ b);\n    assert(result.gcd == g);\n    assert((a == zero && b == zero) ? g ==\
    \ zero : (g.real > 0 && g.imag >= 0));\n    const auto p = multiply(a, result.u),\
    \ q = multiply(b, result.v);\n    assert(p.first + q.first == g.real && p.second\
    \ + q.second == g.imag);\n    assert(divides(a, g) && divides(b, g));\n    if\
    \ (tiny)\n        for (I i = -6; i <= 6; ++i)\n            for (I j = -6; j <=\
    \ 6; ++j) {\n                const G d{i,j};\n                if (divides(a, d)\
    \ && divides(b, d)) assert(divides(g, d));\n            }\n    if (b == zero)\
    \ return;\n    const auto [quotient, remainder] = gaussian_divmod(a, b);\n   \
    \ const auto prod = multiply(quotient, b);\n    assert(prod.first + remainder.real\
    \ == a.real && prod.second + remainder.imag == a.imag);\n    const W r = norm({remainder.real,\
    \ remainder.imag});\n    assert(r * 2 <= norm({b.real, b.imag}));\n    for (I\
    \ dx = -1; dx <= 1; ++dx)\n        for (I dy = -1; dy <= 1; ++dy) {\n        \
    \    const G candidate{quotient.real + dx, quotient.imag + dy};\n            const\
    \ auto p2 = multiply(candidate, b);\n            const W distance = norm({W(a.real)\
    \ - p2.first, W(a.imag) - p2.second});\n            assert(distance >= r);\n \
    \           if (distance == r)\n                assert(norm({quotient.real, quotient.imag})\
    \ <= norm({candidate.real, candidate.imag}));\n        }\n}\n\nint main() {\n\
    \    for (I a = -4; a <= 4; ++a)\n        for (I b = -4; b <= 4; ++b)\n      \
    \      for (I c = -4; c <= 4; ++c)\n                for (I d = -4; d <= 4; ++d)\n\
    \                    check({a,b}, {c,d}, true);\n    constexpr I H = I(1) << 61;\n\
    \    const std::vector<G> extremes{{H,H}, {H,-H}, {-H,H}, {-H,-H}, {0,0}, {1,0},\
    \ {0,-1},\n                                  {H,H-1}, {-H,-H+1}, {H-1,-H}, {1,1},\
    \ {0,H}};\n    for (G a : extremes) for (G b : extremes) check(a, b, false);\n\
    \    std::mt19937_64 rng(701128);\n    const auto coord = [&]() { return static_cast<I>(rng()\
    \ % (2*H+1)) - H; };\n    for (int i = 0; i < 4600; ++i) check({coord(),coord()},\
    \ {coord(),coord()}, false);\n    assert((gaussian_divmod({3, -3}, {2, 0}).first\
    \ == G{1,-1}));\n    assert((gaussian_divmod({1, -1}, {2, 0}).first == G{0,0}));\n\
    \    bool bad = false;\n    try { (void)gaussian_divmod({1,2}, zero); } catch\
    \ (const std::domain_error&) { bad = true; }\n    assert(bad);\n    for (I p :\
    \ {std::numeric_limits<I>::min(), -H-1, H+1, std::numeric_limits<I>::max()}) {\n\
    \        bad = false;\n        try { (void)gaussian_extended_gcd({p,0}, zero);\
    \ } catch (const std::out_of_range&) { bad = true; }\n        assert(bad);\n \
    \   }\n}\n"
  code: "#include \"../daily/math/GaussianEuclid.hpp\"\n#include <cassert>\n#include\
    \ <cstdint>\n#include <limits>\n#include <random>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nusing namespace eez::daily;\nusing G = GaussianInteger;\n\
    using I = std::int64_t;\nusing W = __int128_t;\nusing GW = std::pair<W, W>;\n\
    constexpr G zero{0, 0};\n\nstatic GW multiply(G a, G b) {\n    return {W(a.real)*b.real\
    \ - W(a.imag)*b.imag, W(a.imag)*b.real + W(a.real)*b.imag};\n}\nstatic W norm(GW\
    \ a) { return a.first*a.first + a.second*a.second; }\nstatic bool divides(G x,\
    \ G divisor) {\n    if (divisor == zero) return x == zero;\n    const auto y =\
    \ multiply(x, {divisor.real, -divisor.imag});\n    const W d = norm({divisor.real,\
    \ divisor.imag});\n    return y.first % d == 0 && y.second % d == 0;\n}\n\nstatic\
    \ void check(G a, G b, bool tiny) {\n    const auto result = gaussian_extended_gcd(a,\
    \ b);\n    const auto g = gaussian_gcd(a, b);\n    assert(result.gcd == g);\n\
    \    assert((a == zero && b == zero) ? g == zero : (g.real > 0 && g.imag >= 0));\n\
    \    const auto p = multiply(a, result.u), q = multiply(b, result.v);\n    assert(p.first\
    \ + q.first == g.real && p.second + q.second == g.imag);\n    assert(divides(a,\
    \ g) && divides(b, g));\n    if (tiny)\n        for (I i = -6; i <= 6; ++i)\n\
    \            for (I j = -6; j <= 6; ++j) {\n                const G d{i,j};\n\
    \                if (divides(a, d) && divides(b, d)) assert(divides(g, d));\n\
    \            }\n    if (b == zero) return;\n    const auto [quotient, remainder]\
    \ = gaussian_divmod(a, b);\n    const auto prod = multiply(quotient, b);\n   \
    \ assert(prod.first + remainder.real == a.real && prod.second + remainder.imag\
    \ == a.imag);\n    const W r = norm({remainder.real, remainder.imag});\n    assert(r\
    \ * 2 <= norm({b.real, b.imag}));\n    for (I dx = -1; dx <= 1; ++dx)\n      \
    \  for (I dy = -1; dy <= 1; ++dy) {\n            const G candidate{quotient.real\
    \ + dx, quotient.imag + dy};\n            const auto p2 = multiply(candidate,\
    \ b);\n            const W distance = norm({W(a.real) - p2.first, W(a.imag) -\
    \ p2.second});\n            assert(distance >= r);\n            if (distance ==\
    \ r)\n                assert(norm({quotient.real, quotient.imag}) <= norm({candidate.real,\
    \ candidate.imag}));\n        }\n}\n\nint main() {\n    for (I a = -4; a <= 4;\
    \ ++a)\n        for (I b = -4; b <= 4; ++b)\n            for (I c = -4; c <= 4;\
    \ ++c)\n                for (I d = -4; d <= 4; ++d)\n                    check({a,b},\
    \ {c,d}, true);\n    constexpr I H = I(1) << 61;\n    const std::vector<G> extremes{{H,H},\
    \ {H,-H}, {-H,H}, {-H,-H}, {0,0}, {1,0}, {0,-1},\n                           \
    \       {H,H-1}, {-H,-H+1}, {H-1,-H}, {1,1}, {0,H}};\n    for (G a : extremes)\
    \ for (G b : extremes) check(a, b, false);\n    std::mt19937_64 rng(701128);\n\
    \    const auto coord = [&]() { return static_cast<I>(rng() % (2*H+1)) - H; };\n\
    \    for (int i = 0; i < 4600; ++i) check({coord(),coord()}, {coord(),coord()},\
    \ false);\n    assert((gaussian_divmod({3, -3}, {2, 0}).first == G{1,-1}));\n\
    \    assert((gaussian_divmod({1, -1}, {2, 0}).first == G{0,0}));\n    bool bad\
    \ = false;\n    try { (void)gaussian_divmod({1,2}, zero); } catch (const std::domain_error&)\
    \ { bad = true; }\n    assert(bad);\n    for (I p : {std::numeric_limits<I>::min(),\
    \ -H-1, H+1, std::numeric_limits<I>::max()}) {\n        bad = false;\n       \
    \ try { (void)gaussian_extended_gcd({p,0}, zero); } catch (const std::out_of_range&)\
    \ { bad = true; }\n        assert(bad);\n    }\n}\n"
  dependsOn:
  - daily/math/GaussianEuclid.hpp
  isVerificationFile: false
  path: tests/gaussian_euclid.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/gaussian_euclid.cpp
layout: document
redirect_from:
- /library/tests/gaussian_euclid.cpp
- /library/tests/gaussian_euclid.cpp.html
title: tests/gaussian_euclid.cpp
---
