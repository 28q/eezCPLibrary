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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/gcd_of_gaussian_integers
    links:
    - https://judge.yosupo.jp/problem/gcd_of_gaussian_integers
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/gcd_of_gaussian_integers\"\
    \n#line 2 \"daily/math/GaussianEuclid.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GaussianEuclid.hpp.html\n\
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
    \ k), rotate(v, k)};\n}\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int q;\n    if (!(std::cin >> q)) return 0;\n\
    \    while (q--) {\n        eez::daily::GaussianInteger a, b;\n        std::cin\
    \ >> a.real >> a.imag >> b.real >> b.imag;\n        const auto g = eez::daily::gaussian_gcd(a,\
    \ b);\n        std::cout << g.real << ' ' << g.imag << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/gcd_of_gaussian_integers\"\
    \n#include \"../../daily/math/GaussianEuclid.hpp\"\n#include <iostream>\n\nint\
    \ main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int q;\n    if (!(std::cin >> q)) return 0;\n    while (q--) {\n        eez::daily::GaussianInteger\
    \ a, b;\n        std::cin >> a.real >> a.imag >> b.real >> b.imag;\n        const\
    \ auto g = eez::daily::gaussian_gcd(a, b);\n        std::cout << g.real << ' '\
    \ << g.imag << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/math/GaussianEuclid.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp.html
title: verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp
---
