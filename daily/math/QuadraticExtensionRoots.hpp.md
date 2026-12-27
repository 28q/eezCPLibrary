---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionField.hpp
    title: "\u591A\u9805\u5F0F\u3092\u6CD5\u3068\u3059\u308B\u4F53\u62E1\u5927\u30FB\
      \u5270\u4F59\u74B0\u306E\u56DB\u5247\u6F14\u7B97"
  - icon: ':warning:'
    path: daily/math/PrimeFieldIrreducibility.hpp
    title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u65E2\u7D04\u5224\u5B9A\
      \u3068\u62E1\u5927\u4F53\u306E\u69CB\u7BC9"
  - icon: ':warning:'
    path: daily/math/QuadraticExtension.hpp
    title: "\u4E8C\u6B21\u62E1\u5927\u306E\u56DB\u5247\u6F14\u7B97\u30FB\u7D2F\u4E57\
      \u30FB\u30CE\u30EB\u30E0"
  - icon: ':warning:'
    path: daily/math/Rational64.hpp
    title: "64 \u30D3\u30C3\u30C8\u6574\u6570\u3067\u4FDD\u6301\u3059\u308B\u53B3\u5BC6\
      \u306A\u6709\u7406\u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtensionRoots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticExtensionRoots.hpp
  bundledCode: "#line 2 \"daily/math/QuadraticExtensionRoots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtensionRoots.hpp.html\n\
    #line 2 \"daily/math/QuadraticExtension.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html\n\
    \n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\n// a + b*u, with u^2 = D. F is an exact field; integers are embedded via\
    \ F(D).\n// For odd characteristic this is a field iff D is a nonsquare in F.\n\
    template<class F, std::int64_t D>\nstruct QuadraticExtension {\n    F a, b;\n\
    \    constexpr QuadraticExtension(F a = F(0), F b = F(0)) : a(a), b(b) {}\n  \
    \  static constexpr QuadraticExtension generator() { return {F(0), F(1)}; }\n\n\
    \    friend constexpr bool operator==(const QuadraticExtension&, const QuadraticExtension&)\
    \ = default;\n    constexpr QuadraticExtension operator-() const { return {F(0)-a,\
    \ F(0)-b}; }\n    constexpr QuadraticExtension conjugate() const { return {a,\
    \ F(0)-b}; }\n    constexpr F trace() const { return a+a; }\n    constexpr F norm()\
    \ const { return a*a - F(D)*(b*b); }\n    constexpr QuadraticExtension square()\
    \ const { return {a*a + F(D)*(b*b), (a+a)*b}; }\n\n    friend constexpr QuadraticExtension\
    \ operator+(QuadraticExtension x, QuadraticExtension y) {\n        return {x.a+y.a,\
    \ x.b+y.b};\n    }\n    friend constexpr QuadraticExtension operator-(QuadraticExtension\
    \ x, QuadraticExtension y) {\n        return {x.a-y.a, x.b-y.b};\n    }\n    friend\
    \ constexpr QuadraticExtension operator*(QuadraticExtension x, QuadraticExtension\
    \ y) {\n        return {x.a*y.a + F(D)*(x.b*y.b), x.a*y.b + x.b*y.a};\n    }\n\
    \    constexpr QuadraticExtension& operator+=(QuadraticExtension y) { return *this\
    \ = *this+y; }\n    constexpr QuadraticExtension& operator-=(QuadraticExtension\
    \ y) { return *this = *this-y; }\n    constexpr QuadraticExtension& operator*=(QuadraticExtension\
    \ y) { return *this = *this*y; }\n    constexpr QuadraticExtension pow(std::uint64_t\
    \ e) const {\n        QuadraticExtension x=*this, r(F(1));\n        while (e)\
    \ {\n            if (e & 1) r *= x;\n            e >>= 1;\n            if (e)\
    \ x = x.square();\n        }\n        return r;\n    }\n    std::optional<QuadraticExtension>\
    \ try_inverse() const {\n        const F n = norm();\n        if (n == F(0)) return\
    \ std::nullopt;\n        const F t = F(1)/n;\n        return QuadraticExtension{a*t,\
    \ (F(0)-b)*t};\n    }\n    friend QuadraticExtension operator/(QuadraticExtension\
    \ x, QuadraticExtension y) {\n        auto z = y.try_inverse();\n        if (!z)\
    \ throw std::domain_error(\"noninvertible quadratic element\");\n        return\
    \ x * *z;\n    }\n    QuadraticExtension& operator/=(QuadraticExtension y) { return\
    \ *this = *this/y; }\n};\n}  // namespace eez::daily\n#line 2 \"daily/math/ModularSquareRoots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModularSquareRoots.hpp.html\n\
    #line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#line\
    \ 8 \"daily/math/Factor64.hpp\"\n#include <numeric>\n#line 10 \"daily/math/Factor64.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\nnamespace factor64_detail {\n\
    using U = std::uint64_t;\ninline constexpr std::array<U, 12> bases{2, 3, 5, 7,\
    \ 11, 13, 17, 19, 23, 29, 31, 37};\ninline constexpr U default_seed = 0xabcdef9286147339ULL;\n\
    \ninline U mul(U a, U b, U n) { return static_cast<U>(__uint128_t(a) * b % n);\
    \ }\n\ninline U pow(U a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a =\
    \ mul(a, a, n))\n        if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline\
    \ U random(U& s) {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >>\
    \ 30)) * 0xbf58476d1ce4e5b9ULL;\n    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n\
    \    return z ^ (z >> 31);\n}\n\ninline U difference(U a, U b) { return a < b\
    \ ? b - a : a - b; }\n\ninline U split(U n, U& state) {\n    constexpr U batch\
    \ = 128, limit = U(1) << 19;\n    for (;;) {\n        const U c = 1 + random(state)\
    \ % (n - 1);\n        U y = 1 + random(state) % (n - 1);\n        const auto step\
    \ = [&](U x) {\n            const U z = mul(x, x, n);\n            return z <\
    \ n - c ? z + c : z - (n - c);\n        };\n        U g = 1, x = 0, last = 0,\
    \ len = 0;\n        for (U r = 1; r <= limit && g == 1; r *= 2) {\n          \
    \  x = y;\n            for (U i = 0; i < r; ++i) y = step(y);\n            for\
    \ (U i = 0; i < r && g == 1; i += len) {\n                last = y;\n        \
    \        len = std::min(batch, r - i);\n                U product = 1;\n     \
    \           for (U j = 0; j < len; ++j) {\n                    y = step(y);\n\
    \                    product = mul(product, difference(x, y), n);\n          \
    \      }\n                g = std::gcd(product, n);\n            }\n        }\n\
    \        if (g == n) {\n            for (U j = 0; j < len; ++j) {\n          \
    \      last = step(last);\n                g = std::gcd(difference(x, last), n);\n\
    \                if (g > 1 && g < n) return g;\n            }\n        } else\
    \ if (g > 1) return g;\n    }\n}\n\n} // namespace factor64_detail\n\ninline bool\
    \ is_prime_64(std::uint64_t n) {\n    using namespace factor64_detail;\n    if\
    \ (n < 2) return false;\n    for (U p : bases) if (n % p == 0) return n == p;\n\
    \    const int s = std::countr_zero(n - 1);\n    const U d = (n - 1) >> s;\n \
    \   for (U a : bases) {\n        U x = pow(a, d, n);\n        if (x == 1 || x\
    \ == n - 1) continue;\n        for (int k = 1; k < s && x != n - 1; ++k) x = mul(x,\
    \ x, n);\n        if (x != n - 1) return false;\n    }\n    return true;\n}\n\n\
    inline std::vector<std::uint64_t> factorize_64(\n    std::uint64_t n, std::uint64_t\
    \ seed = factor64_detail::default_seed) {\n    using namespace factor64_detail;\n\
    \    if (!n) throw std::invalid_argument(\"zero has no finite prime factorization\"\
    );\n    U state = seed ^ n;\n    std::vector<U> factors;\n    for (U p : bases)\n\
    \        for (; n % p == 0; n /= p) factors.push_back(p);\n    const auto visit\
    \ = [&](const auto& self, U x) -> void {\n        if (x == 1) return;\n      \
    \  if (is_prime_64(x)) { factors.push_back(x); return; }\n        const U d =\
    \ split(x, state);\n        self(self, d);\n        self(self, x / d);\n    };\n\
    \    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n    return\
    \ factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n    std::uint64_t\
    \ n, std::uint64_t seed = factor64_detail::default_seed) {\n    const auto p =\
    \ factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n    for (std::size_t\
    \ l = 0, r; l < p.size(); l = r) {\n        r = l;\n        const std::size_t\
    \ old = result.size();\n        std::uint64_t power = 1;\n        for (; r < p.size()\
    \ && p[r] == p[l]; ++r) {\n            power *= p[l];\n            for (std::size_t\
    \ j = 0; j < old; ++j) {\n                const auto d = result[j] * power; //\
    \ A divisor of n.\n                result.push_back(d);\n            }\n     \
    \   }\n    }\n    std::sort(result.begin(), result.end());\n    return result;\n\
    }\n} // namespace eez::daily\n#line 9 \"daily/math/ModularSquareRoots.hpp\"\n\
    #include <span>\n#line 11 \"daily/math/ModularSquareRoots.hpp\"\n#include <utility>\n\
    #line 13 \"daily/math/ModularSquareRoots.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ square_root_detail {\nusing U = std::uint64_t;\nusing W = __uint128_t;\n\ninline\
    \ U mul(U a, U b, U m) { return static_cast<U>(W(a) * b % m); }\ninline U sub(U\
    \ a, U b, U m) { return a >= b ? a - b : m - (b - a); }\ninline U power(U a, U\
    \ n, U m) {\n    U result = 1;\n    for (; n; n >>= 1, a = mul(a, a, m))\n   \
    \     if (n & 1) result = mul(result, a, m);\n    return result;\n}\n\n// p is\
    \ already known to be prime.\ninline std::optional<U> prime_root(U a, U p) {\n\
    \    if (p == 2 || a == 0) return a;\n    if (power(a, (p - 1) / 2, p) != 1) return\
    \ std::nullopt;\n    const int s = std::countr_zero(p - 1);\n    const U q = (p\
    \ - 1) >> s;\n    U r = power(a, q / 2 + 1, p);\n    if (s == 1) return r;\n \
    \   U z = 2;\n    while (power(z, (p - 1) / 2, p) != p - 1) ++z;\n    U c = power(z,\
    \ q, p), t = power(a, q, p);\n    int m = s;\n    while (t != 1) {\n        U\
    \ tt = mul(t, t, p);\n        int i = 1;\n        while (tt != 1) { tt = mul(tt,\
    \ tt, p); ++i; }\n        U b = c;\n        for (int j = i + 1; j < m; ++j) b\
    \ = mul(b, b, p);\n        c = mul(b, b, p);\n        r = mul(r, b, p);\n    \
    \    t = mul(t, c, p);\n        m = i;\n    }\n    return r;\n}\n\ninline U inverse(U\
    \ a, U m) {\n    U b = m, x = 1, y = 0;\n    while (b) {\n        const U q =\
    \ a / b;\n        const U r = a % b;\n        const U z = sub(x, mul(q, y, m),\
    \ m);\n        a = b; b = r; x = y; y = z;\n    }\n    return x;\n}\n\ninline\
    \ std::pair<U, std::vector<U>> local(U a, U p, U q, unsigned e) {\n    a %= q;\n\
    \    if (!a) {\n        U stride = 1;\n        for (unsigned j = 0; j < (e + 1)\
    \ / 2; ++j) stride *= p;\n        return {stride, {0}};\n    }\n    unsigned v\
    \ = 0;\n    for (; a % p == 0; a /= p) ++v;\n    if (v % 2) return {1, {}};\n\
    \    U scale = 1;\n    for (unsigned j = 0; j < v / 2; ++j) scale *= p;\n    //\
    \ For v=2h, divide out p^(2h) before lifting the unit roots.\n    const U mod\
    \ = q / scale / scale;\n    std::vector<U> roots;\n    if (p == 2) {\n       \
    \ roots.push_back(1);\n        for (U cur = 2; cur < mod; cur *= 2) {\n      \
    \      std::vector<U> next;\n            for (U r : roots)\n                for\
    \ (U x : {r, r + cur})\n                    if (mul(x, x, cur * 2) == a % (cur\
    \ * 2)) next.push_back(x);\n            if (next.empty()) return {1, {}};\n  \
    \          roots = std::move(next);\n        }\n    } else {\n        const auto\
    \ u = prime_root(a % p, p);\n        if (!u) return {1, {}};\n        U r = *u;\n\
    \        if (mod != p) {\n            const U inv = power(mul(2, r, p), p - 2,\
    \ p);\n            for (U cur = p; cur < mod; cur *= p) {\n                const\
    \ U next = cur * p;\n                // The modular difference is divisible by\
    \ the old modulus cur.\n                const U delta = sub(a % next, mul(r, r,\
    \ next), next);\n                r += cur * mul(delta / cur, inv, p);\n      \
    \      }\n        }\n        roots = {r, mod - r};\n    }\n    for (U& r : roots)\
    \ r *= scale;\n    return {q / scale, std::move(roots)};\n}\n} // namespace square_root_detail\n\
    \ninline std::optional<std::uint64_t> modular_sqrt_prime(std::uint64_t a, std::uint64_t\
    \ p) {\n    if (!is_prime_64(p)) throw std::invalid_argument(\"prime square root\
    \ needs a prime modulus\");\n    return square_root_detail::prime_root(a % p,\
    \ p);\n}\n\nclass ModularSquareRoots {\n    using U = std::uint64_t;\n    U modulus_,\
    \ stride_;\n    std::vector<U> residues_;\n    ModularSquareRoots(U modulus, U\
    \ stride, std::vector<U> residues)\n        : modulus_(modulus), stride_(stride),\
    \ residues_(std::move(residues)) {}\n    friend ModularSquareRoots modular_square_roots(U,\
    \ U);\n\npublic:\n    U modulus() const { return modulus_; }\n    U stride() const\
    \ { return stride_; }\n    std::span<const U> residues() const { return residues_;\
    \ }\n    U count() const { return (modulus_ / stride_) * residues_.size(); }\n\
    \    std::optional<U> kth(U k) const {\n        if (k >= count()) return std::nullopt;\n\
    \        return (k / residues_.size()) * stride_ + residues_[k % residues_.size()];\n\
    \    }\n};\n\ninline ModularSquareRoots modular_square_roots(std::uint64_t a,\
    \ std::uint64_t m) {\n    using namespace square_root_detail;\n    if (!m) throw\
    \ std::invalid_argument(\"square root needs a positive modulus\");\n    const\
    \ auto factors = factorize_64(m);\n    std::vector<U> residues{0};\n    U stride\
    \ = 1;\n    for (std::size_t i = 0, j; i < factors.size(); i = j) {\n        const\
    \ U p = factors[i];\n        U q = 1;\n        for (j = i; j < factors.size()\
    \ && factors[j] == p; ++j) q *= p;\n        auto [next_stride, roots] = local(a,\
    \ p, q, static_cast<unsigned>(j - i));\n        if (roots.empty()) return ModularSquareRoots(m,\
    \ 1, {});\n        // Combine modulo the chosen strides, not the full prime powers.\n\
    \        const U inv = inverse(stride % next_stride, next_stride);\n        std::vector<U>\
    \ next;\n        next.reserve(residues.size() * roots.size());\n        for (U\
    \ x : residues)\n            for (U y : roots) {\n                const U k =\
    \ mul(sub(y, x % next_stride, next_stride), inv, next_stride);\n             \
    \   next.push_back(x + stride * k);\n            }\n        stride *= next_stride;\n\
    \        residues = std::move(next);\n    }\n    std::sort(residues.begin(), residues.end());\n\
    \    return ModularSquareRoots(m, stride, std::move(residues));\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/math/PrimeFieldIrreducibility.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html\n\
    #line 2 \"daily/math/PolynomialExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
    #line 10 \"daily/math/PolynomialExtensionField.hpp\"\n\nnamespace eez::daily {\n\
    \n// Arithmetic in F[X]/(modulus). F is an exact field; the quotient is a field\n\
    // if the supplied monic modulus is irreducible. Coordinates are low to high.\n\
    template<class F>\nclass PolynomialExtensionField {\npublic:\n    using Scalar\
    \ = F;\n    using Element = std::vector<F>;\n\nprivate:\n    Element mod_;\n\n\
    \    void check(const Element& a) const {\n        if (a.size() != degree()) throw\
    \ std::invalid_argument(\"extension element length\");\n    }\n\n    static void\
    \ trim(Element& a) {\n        while (!a.empty() && a.back() == F(0)) a.pop_back();\n\
    \    }\n\n    // Subtract q * X^shift * b in place; the caller provides enough\
    \ space.\n    static void sub_shift(Element& a, const Element& b, std::size_t\
    \ count,\n                          std::size_t shift, const F& q) {\n       \
    \ for (std::size_t j = 0; j < count; ++j)\n            a[shift + j] = a[shift\
    \ + j] - q * b[j];\n    }\n\npublic:\n    explicit PolynomialExtensionField(Element\
    \ monic_modulus) : mod_(std::move(monic_modulus)) {\n        if (mod_.size() <\
    \ 2 || !(mod_.back() == F(1)))\n            throw std::invalid_argument(\"expected\
    \ a monic modulus of positive degree\");\n    }\n\n    std::size_t degree() const\
    \ noexcept { return mod_.size() - 1; }\n    const Element& modulus() const noexcept\
    \ { return mod_; }\n    Element zero() const { return Element(degree(), F(0));\
    \ }\n    Element constant(const F& a) const { auto r = zero(); r[0] = a; return\
    \ r; }\n    Element one() const { return constant(F(1)); }\n    Element generator()\
    \ const { return reduce({F(0), F(1)}); }\n\n    // Unlike arithmetic operations,\
    \ reduce accepts any polynomial length.\n    Element reduce(Element a) const {\n\
    \        const auto d = degree();\n        while (a.size() > d) {\n          \
    \  const auto q = a.back();\n            a.pop_back();\n            if (!(q ==\
    \ F(0))) sub_shift(a, mod_, d, a.size() - d, q);\n        }\n        a.resize(d,\
    \ F(0));\n        return a;\n    }\n\n    Element add(Element a, const Element&\
    \ b) const {\n        check(a); check(b);\n        for (std::size_t i = 0; i <\
    \ degree(); ++i) a[i] = a[i] + b[i];\n        return a;\n    }\n    Element sub(Element\
    \ a, const Element& b) const {\n        check(a); check(b);\n        for (std::size_t\
    \ i = 0; i < degree(); ++i) a[i] = a[i] - b[i];\n        return a;\n    }\n  \
    \  Element neg(Element a) const {\n        check(a);\n        for (auto& v : a)\
    \ v = F(0) - v;\n        return a;\n    }\n    Element mul(const Element& a, const\
    \ Element& b) const {\n        check(a); check(b);\n        Element c(degree()\
    \ + (degree() - 1), F(0));\n        for (std::size_t i = 0; i < degree(); ++i)\n\
    \            for (std::size_t j = 0; j < degree(); ++j)\n                c[i+j]\
    \ = c[i+j] + a[i] * b[j];\n        return reduce(std::move(c));\n    }\n\n   \
    \ Element pow(Element a, std::uint64_t e) const {\n        check(a);\n       \
    \ if (e == 0) return one();\n        auto r = a;\n        auto bit = std::uint64_t{1}\
    \ << (std::bit_width(e)-1);\n        while ((bit >>= 1) != 0) {\n            r\
    \ = mul(r, r);\n            if (e & bit) r = mul(r, a);\n        }\n        return\
    \ r;\n    }\n\n    // Extended Euclid: r_i == t_i * a (mod mod_). The final nonzero\
    \ r\n    // is a unit precisely when it is constant. This works for reducible\
    \ mod_ too.\n    std::optional<Element> try_inverse(Element a) const {\n     \
    \   check(a);\n        trim(a);\n        Element r0 = mod_, t0, t1{F(1)};\n  \
    \      while (!a.empty()) {\n            const F inv_lead = F(1) / a.back();\n\
    \            const auto n = r0.size() - a.size() + 1;\n            // Polynomial\
    \ long division; update the Bezout coefficient directly.\n            if (!t1.empty()\
    \ && t0.size() < (n-1) + t1.size())\n                t0.resize((n-1) + t1.size(),\
    \ F(0));\n            while (r0.size() >= a.size()) {\n                const auto\
    \ shift = r0.size() - a.size();\n                const F q = r0.back() * inv_lead;\n\
    \                r0.pop_back();\n                sub_shift(r0, a, a.size()-1,\
    \ shift, q);\n                sub_shift(t0, t1, t1.size(), shift, q);\n      \
    \          trim(r0);\n            }\n            trim(t0);\n            r0.swap(a);\
    \ t0.swap(t1);\n        }\n        if (r0.size() != 1) return std::nullopt;\n\
    \        const F scale = F(1) / r0[0];\n        for (auto& v : t0) v = v * scale;\n\
    \        t0.resize(degree(), F(0));\n        return t0;\n    }\n\n    std::optional<Element>\
    \ try_divide(const Element& a, const Element& b) const {\n        check(a);\n\
    \        if (auto inv = try_inverse(b)) return mul(a, *inv);\n        return std::nullopt;\n\
    \    }\n\n    // Evaluate a polynomial over F at an extension element (Horner).\n\
    \    Element evaluate(const Element& polynomial, const Element& a) const {\n \
    \       check(a);\n        if (polynomial.empty()) return zero();\n        auto\
    \ r = constant(polynomial.back());\n        for (std::size_t i = polynomial.size()-1;\
    \ i > 0; --i) {\n            r = mul(r, a);\n            r[0] = r[0] + polynomial[i-1];\n\
    \        }\n        return r;\n    }\n};\n\n}  // namespace eez::daily\n#line\
    \ 6 \"daily/math/PrimeFieldIrreducibility.hpp\"\n#include <limits>\n#line 10 \"\
    daily/math/PrimeFieldIrreducibility.hpp\"\n\nnamespace eez::daily {\n\nnamespace\
    \ prime_field_irred_detail {\nconstexpr bool prime(std::uint32_t p) {\n    if\
    \ (p < 2 || p % 2 == 0) return p == 2;\n    for (std::uint32_t i = 3; i <= p /\
    \ i; i += 2)\n        if (p % i == 0) return false;\n    return true;\n}\n} //\
    \ namespace prime_field_irred_detail\n\n// Over the prime residue field F, return\
    \ F[X]/f only if f is irreducible.\n// Ascending coefficients; scalar multiples\
    \ and high zero padding are accepted.\ntemplate<class F>\nstd::optional<PolynomialExtensionField<F>>\
    \ try_make_prime_field_extension(std::vector<F> f) {\n    constexpr auto p = F::modulus();\n\
    \    static_assert(p >= 2 && p <= std::numeric_limits<std::uint32_t>::max()\n\
    \                  && prime_field_irred_detail::prime(static_cast<std::uint32_t>(p)),\n\
    \                  \"F must be a static prime residue field with a 32-bit modulus\"\
    );\n    while (!f.empty() && f.back() == F(0)) f.pop_back();\n    if (f.size()\
    \ < 2) return std::nullopt;\n    if (f.back() != F(1)) {\n        const F scale\
    \ = F(1) / f.back();\n        for (F& c : f) c = c * scale;\n    }\n    // Do\
    \ not make the returned field retain arbitrarily long zero padding.\n    if (f.capacity()\
    \ / 2 >= f.size()) std::vector<F>(f.begin(), f.end()).swap(f);\n    PolynomialExtensionField<F>\
    \ algebra(std::move(f));\n    const std::size_t n = algebra.degree();\n    if\
    \ (n == 1) return algebra;\n\n    // Checkpoints n/q for distinct prime divisors\
    \ q of n, largest first.\n    std::vector<std::size_t> checks;\n    std::size_t\
    \ rest = n;\n    for (std::size_t q = 2; q <= rest / q; ++q) {\n        if (rest\
    \ % q != 0) continue;\n        checks.push_back(n / q);\n        do { rest /=\
    \ q; } while (rest % q == 0);\n    }\n    if (rest > 1) checks.push_back(n / rest);\n\
    \n    const auto x = algebra.generator();\n    auto h = x;\n    for (std::size_t\
    \ i = 1; i <= n; ++i) {\n        h = algebra.pow(h, p);  // X^(p^i) mod f; p^i\
    \ itself need not fit.\n        if (!checks.empty() && checks.back() == i) {\n\
    \            // Unit modulo f iff gcd(h-X,f) == 1; do not assume f is irreducible.\n\
    \            if (!algebra.try_inverse(algebra.sub(h, x))) return std::nullopt;\n\
    \            checks.pop_back();\n        }\n    }\n    if (h != x) return std::nullopt;\n\
    \    return algebra;\n}\n\ntemplate<class F>\nbool is_irreducible_prime_field(std::vector<F>\
    \ f) {\n    return try_make_prime_field_extension(std::move(f)).has_value();\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/IntegerKthRoot.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\n#line\
    \ 7 \"daily/math/IntegerKthRoot.hpp\"\n\nnamespace eez::daily {\n\ninline constexpr\
    \ std::uint64_t integer_kth_root(std::uint64_t x, unsigned k) {\n    if (!k) throw\
    \ std::invalid_argument(\"zero root exponent\");\n    if (k == 1 || x <= 1) return\
    \ x;\n    const unsigned bits = std::bit_width(x);\n    if (k >= bits) return\
    \ 1;\n    auto fits = [x, k](std::uint64_t a) {\n        std::uint64_t p = 1;\n\
    \        for (unsigned j = 0; j < k; ++j) {\n            if (p > x / a) return\
    \ false;\n            p *= a;\n        }\n        return true;\n    };\n    std::uint64_t\
    \ lo = 1, hi = std::uint64_t(1) << ((bits - 1) / k + 1);\n    while (hi - lo >\
    \ 1) {\n        const auto m = lo + (hi - lo) / 2;\n        (fits(m) ? lo : hi)\
    \ = m;\n    }\n    return lo;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/math/Rational64.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html\n#include\
    \ <compare>\n#include <concepts>\n#line 10 \"daily/math/Rational64.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass Rational64 {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    struct Wide { U hi,lo; friend auto operator<=>(Wide,Wide)=default; };\n \
    \   static constexpr U sign=U{1}<<63;\n    I n_=0;\n    U d_=1;\n\n    template<std::integral\
    \ T>\n    static constexpr bool neg(T x) {\n        if constexpr (std::signed_integral<T>)\
    \ return x<0;\n        return false;\n    }\n    template<std::integral T>\n \
    \   static constexpr U magnitude(T x) {\n        static_assert(sizeof(T)<=sizeof(U));\n\
    \        const auto u=static_cast<U>(x);\n        return neg(x)?U{0}-u:u;\n  \
    \  }\n\n    static constexpr Wide mult(U x,U y) {\n        const U lo_x=static_cast<std::uint32_t>(x),lo_y=static_cast<std::uint32_t>(y);\n\
    \        const U a=lo_x*lo_y,b=(x>>32)*lo_y+(a>>32);\n        const U c=static_cast<std::uint32_t>(b)+lo_x*(y>>32);\n\
    \        return {(x>>32)*(y>>32)+(b>>32)+(c>>32),(c<<32)|static_cast<std::uint32_t>(a)};\n\
    \    }\n    static constexpr Wide add(Wide x,Wide y) {\n        const U lo=x.lo+y.lo;\n\
    \        return {x.hi+y.hi+(lo<x.lo),lo};\n    }\n    static constexpr Wide sub(Wide\
    \ x,Wide y) {\n        return {x.hi-y.hi-(x.lo<y.lo),x.lo-y.lo};\n    }\n    static\
    \ constexpr std::pair<Wide,U> divmod(Wide x,U d) {\n        if (d==1) return {x,0};\n\
    \        if (!x.hi) return {{0,x.lo/d},x.lo%d};\n        Wide q{};\n        U\
    \ rem=0;\n        for (unsigned bit=128;bit-->0;) {\n            const auto edge=bit>=64?(x.hi>>(bit-64))&1:(x.lo>>bit)&1;\n\
    \            const bool carry=rem>=sign;\n            rem=(rem<<1)|edge;\n   \
    \         if (carry||rem>=d) {\n                rem-=d;\n                if (bit>=64)\
    \ q.hi|=U{1}<<(bit-64);\n                else q.lo|=U{1}<<bit;\n            }\n\
    \        }\n        return {q,rem};\n    }\n\n    static constexpr Rational64\
    \ pack(Wide n,Wide d,bool negative) {\n        if (!n.hi&&!n.lo) return {};\n\
    \        if (n.hi||d.hi||n.lo>sign||(!negative&&n.lo==sign))\n            throw\
    \ std::overflow_error(\"reduced rational out of range\");\n        Rational64\
    \ out;\n        out.n_=negative?(n.lo==sign?std::numeric_limits<I>::min():-static_cast<I>(n.lo)):\n\
    \                        static_cast<I>(n.lo);\n        out.d_=d.lo;\n       \
    \ return out;\n    }\n\n    static constexpr Rational64 plus_minus(Rational64\
    \ a,Rational64 b,bool subtract) {\n        const U g=std::gcd(a.d_,b.d_);\n  \
    \      const auto p=mult(magnitude(a.n_),b.d_/g),q=mult(magnitude(b.n_),a.d_/g);\n\
    \        const bool neg_a=neg(a.n_),neg_b=neg(b.n_)!=subtract;\n        const\
    \ bool negative=neg_a==neg_b||p>=q?neg_a:neg_b;\n        const Wide n=neg_a==neg_b?add(p,q):p>=q?sub(p,q):sub(q,p);\n\
    \        if (!n.hi&&!n.lo) return {};\n        // Any remaining common factor\
    \ must divide gcd(a.denominator,b.denominator).\n        const U common=std::gcd(divmod(n,g).second,g);\n\
    \        return pack(divmod(n,common).first,mult(a.d_/g,b.d_/common),negative);\n\
    \    }\n\npublic:\n    constexpr Rational64()=default;\n\n    template<std::integral\
    \ A,std::integral B=U>\n    constexpr Rational64(A numerator,B denominator=B{1})\
    \ {\n        const U n=magnitude(numerator),d=magnitude(denominator);\n      \
    \  if (!d) throw std::invalid_argument(\"zero rational denominator\");\n     \
    \   const U g=std::gcd(n,d);\n        *this=pack({0,n/g},{0,d/g},neg(numerator)!=neg(denominator));\n\
    \    }\n\n    constexpr I numerator() const noexcept { return n_; }\n    constexpr\
    \ U denominator() const noexcept { return d_; }\n    friend constexpr bool operator==(Rational64,Rational64)=default;\n\
    \    friend constexpr std::strong_ordering operator<=>(Rational64 a,Rational64\
    \ b) {\n        if (neg(a.n_)!=neg(b.n_)) return a.n_<=>b.n_;\n        const auto\
    \ p=mult(magnitude(a.n_),b.d_),q=mult(magnitude(b.n_),a.d_);\n        return neg(a.n_)?q<=>p:p<=>q;\n\
    \    }\n\n    constexpr Rational64 operator-() const { return pack({0,magnitude(n_)},{0,d_},!neg(n_));\
    \ }\n    friend constexpr Rational64 operator+(Rational64 a,Rational64 b) { return\
    \ plus_minus(a,b,false); }\n    friend constexpr Rational64 operator-(Rational64\
    \ a,Rational64 b) { return plus_minus(a,b,true); }\n\n    friend constexpr Rational64\
    \ operator*(Rational64 a,Rational64 b) {\n        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,b.d_),h=std::gcd(y,a.d_);\n\
    \        return pack(mult(x/g,y/h),mult(a.d_/h,b.d_/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    friend constexpr Rational64 operator/(Rational64 a,Rational64 b) {\n\
    \        if (!b.n_) throw std::domain_error(\"rational division by zero\");\n\
    \        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,y),h=std::gcd(a.d_,b.d_);\n\
    \        return pack(mult(x/g,b.d_/h),mult(a.d_/h,y/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    constexpr Rational64& operator+=(Rational64 other) { return *this=*this+other;\
    \ }\n    constexpr Rational64& operator-=(Rational64 other) { return *this=*this-other;\
    \ }\n    constexpr Rational64& operator*=(Rational64 other) { return *this=*this*other;\
    \ }\n    constexpr Rational64& operator/=(Rational64 other) { return *this=*this/other;\
    \ }\n};\n\n} // namespace eez::daily\n#line 8 \"daily/math/QuadraticExtensionRoots.hpp\"\
    \n#include <type_traits>\n#line 10 \"daily/math/QuadraticExtensionRoots.hpp\"\n\
    \nnamespace eez::daily {\n\n// sqrt_f(x) -> optional<F>. Exact field, char !=\
    \ 2, D != 0.\n// A base element has either a scalar or a purely radical square\
    \ root, if any.\ntemplate<class F, std::int64_t D, class Sqrt>\nstd::optional<QuadraticExtension<F,D>>\
    \ try_sqrt_extension(const F& x, Sqrt sqrt_f) {\n    using Q = QuadraticExtension<F,D>;\n\
    \    if (F(D) == F(0) || F(2) == F(0)) throw std::invalid_argument(\"degenerate\
    \ quadratic\");\n    if (auto t = sqrt_f(x)) return Q(*t);\n    if (auto t = sqrt_f(x\
    \ / F(D))) return Q(F(0), *t);\n    return std::nullopt;\n}\n\n// For b != 0,\
    \ (r+s*u)^2=a+b*u implies 2r^2=a +/- sqrt(norm(x)).\ntemplate<class F, std::int64_t\
    \ D, class Sqrt>\nstd::optional<QuadraticExtension<F,D>> quadratic_sqrt(QuadraticExtension<F,D>\
    \ x, Sqrt sqrt_f) {\n    using Q = QuadraticExtension<F,D>;\n    if (x.b == F(0))\
    \ return try_sqrt_extension<F,D>(x.a, sqrt_f);\n    if (F(D) == F(0) || F(2) ==\
    \ F(0)) throw std::invalid_argument(\"degenerate quadratic\");\n    auto t = sqrt_f(x.norm());\n\
    \    if (!t) return std::nullopt;\n    for (int i = 0; i != 2; ++i) {\n      \
    \  auto r = sqrt_f((x.a + *t) / F(2));\n        if (r && *r != F(0)) {\n     \
    \       Q y(*r, x.b / (*r + *r));\n            if (y.square() == x) return y;\n\
    \        }\n        *t = F(0) - *t;\n    }\n    return std::nullopt;\n}\n\ntemplate<class\
    \ F>\nstd::optional<F> prime_scalar_sqrt(F x) {\n    if (auto r = modular_sqrt_prime(x.value(),\
    \ F::modulus())) return F(*r);\n    return std::nullopt;\n}\n\n// A reduced fraction\
    \ has a rational k-th root iff both magnitudes are\n// perfect k-th powers and\
    \ a negative sign is compatible with k.\ninline std::optional<Rational64> rational_kth_root(Rational64\
    \ x, std::uint64_t k) {\n    using U = std::uint64_t;\n    if (!k) throw std::invalid_argument(\"\
    zero root exponent\");\n    if (k == 1) return x;\n    const bool negative = x.numerator()\
    \ < 0;\n    if (negative && !(k & 1)) return std::nullopt;\n    const U n = negative\
    \ ? U(0) - U(x.numerator()) : U(x.numerator());\n    auto exact = [k](U a) ->\
    \ std::optional<U> {\n        if (a <= 1) return a;\n        if (k >= 64) return\
    \ std::nullopt;\n        U t = integer_kth_root(a, static_cast<unsigned>(k));\n\
    \        U v = 1;\n        for (U i = 0; i < k; ++i) v *= t; // t^k <= a\n   \
    \     if (v == a) return t;\n        return std::nullopt;\n    };\n    const auto\
    \ a = exact(n), b = exact(x.denominator());\n    if (!a || !b) return std::nullopt;\n\
    \    Rational64 y(*a, *b);\n    return negative ? -y : y;\n}\n\ntemplate<class\
    \ F, std::int64_t D>\nstd::optional<QuadraticExtension<F,D>> quadratic_sqrt(QuadraticExtension<F,D>\
    \ x) {\n    return quadratic_sqrt(x, [](F y) -> std::optional<F> {\n        if\
    \ constexpr (std::is_same_v<F,Rational64>) return rational_kth_root(y, 2);\n \
    \       else if constexpr (requires { F::modulus(); y.value(); }) return prime_scalar_sqrt(y);\n\
    \        else return quadratic_sqrt(y);\n    });\n}\n\n// Over F_p, a single nonsquare\
    \ D works for every input, with no tables.\ntemplate<std::int64_t D, class F>\n\
    QuadraticExtension<F,D> sqrt_ext(F x) {\n    constexpr auto p = F::modulus();\n\
    \    static_assert(p > 2 && prime_field_irred_detail::prime(p));\n    static const\
    \ bool valid = F(D).pow((p - 1) / 2) == F(-1);\n    if (!valid) throw std::invalid_argument(\"\
    D must be a nonsquare\");\n    return try_sqrt_extension<F,D>(x, prime_scalar_sqrt<F>).value();\n\
    }\n\ntemplate<class F, std::int64_t D>\nstd::optional<QuadraticExtension<F,D>>\
    \ sqrt(QuadraticExtension<F,D> x) {\n    return quadratic_sqrt(x);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticExtensionRoots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtensionRoots.hpp.html\n\
    #include \"QuadraticExtension.hpp\"\n#include \"ModularSquareRoots.hpp\"\n#include\
    \ \"PrimeFieldIrreducibility.hpp\"\n#include \"IntegerKthRoot.hpp\"\n#include\
    \ \"Rational64.hpp\"\n#include <type_traits>\n#include <utility>\n\nnamespace\
    \ eez::daily {\n\n// sqrt_f(x) -> optional<F>. Exact field, char != 2, D != 0.\n\
    // A base element has either a scalar or a purely radical square root, if any.\n\
    template<class F, std::int64_t D, class Sqrt>\nstd::optional<QuadraticExtension<F,D>>\
    \ try_sqrt_extension(const F& x, Sqrt sqrt_f) {\n    using Q = QuadraticExtension<F,D>;\n\
    \    if (F(D) == F(0) || F(2) == F(0)) throw std::invalid_argument(\"degenerate\
    \ quadratic\");\n    if (auto t = sqrt_f(x)) return Q(*t);\n    if (auto t = sqrt_f(x\
    \ / F(D))) return Q(F(0), *t);\n    return std::nullopt;\n}\n\n// For b != 0,\
    \ (r+s*u)^2=a+b*u implies 2r^2=a +/- sqrt(norm(x)).\ntemplate<class F, std::int64_t\
    \ D, class Sqrt>\nstd::optional<QuadraticExtension<F,D>> quadratic_sqrt(QuadraticExtension<F,D>\
    \ x, Sqrt sqrt_f) {\n    using Q = QuadraticExtension<F,D>;\n    if (x.b == F(0))\
    \ return try_sqrt_extension<F,D>(x.a, sqrt_f);\n    if (F(D) == F(0) || F(2) ==\
    \ F(0)) throw std::invalid_argument(\"degenerate quadratic\");\n    auto t = sqrt_f(x.norm());\n\
    \    if (!t) return std::nullopt;\n    for (int i = 0; i != 2; ++i) {\n      \
    \  auto r = sqrt_f((x.a + *t) / F(2));\n        if (r && *r != F(0)) {\n     \
    \       Q y(*r, x.b / (*r + *r));\n            if (y.square() == x) return y;\n\
    \        }\n        *t = F(0) - *t;\n    }\n    return std::nullopt;\n}\n\ntemplate<class\
    \ F>\nstd::optional<F> prime_scalar_sqrt(F x) {\n    if (auto r = modular_sqrt_prime(x.value(),\
    \ F::modulus())) return F(*r);\n    return std::nullopt;\n}\n\n// A reduced fraction\
    \ has a rational k-th root iff both magnitudes are\n// perfect k-th powers and\
    \ a negative sign is compatible with k.\ninline std::optional<Rational64> rational_kth_root(Rational64\
    \ x, std::uint64_t k) {\n    using U = std::uint64_t;\n    if (!k) throw std::invalid_argument(\"\
    zero root exponent\");\n    if (k == 1) return x;\n    const bool negative = x.numerator()\
    \ < 0;\n    if (negative && !(k & 1)) return std::nullopt;\n    const U n = negative\
    \ ? U(0) - U(x.numerator()) : U(x.numerator());\n    auto exact = [k](U a) ->\
    \ std::optional<U> {\n        if (a <= 1) return a;\n        if (k >= 64) return\
    \ std::nullopt;\n        U t = integer_kth_root(a, static_cast<unsigned>(k));\n\
    \        U v = 1;\n        for (U i = 0; i < k; ++i) v *= t; // t^k <= a\n   \
    \     if (v == a) return t;\n        return std::nullopt;\n    };\n    const auto\
    \ a = exact(n), b = exact(x.denominator());\n    if (!a || !b) return std::nullopt;\n\
    \    Rational64 y(*a, *b);\n    return negative ? -y : y;\n}\n\ntemplate<class\
    \ F, std::int64_t D>\nstd::optional<QuadraticExtension<F,D>> quadratic_sqrt(QuadraticExtension<F,D>\
    \ x) {\n    return quadratic_sqrt(x, [](F y) -> std::optional<F> {\n        if\
    \ constexpr (std::is_same_v<F,Rational64>) return rational_kth_root(y, 2);\n \
    \       else if constexpr (requires { F::modulus(); y.value(); }) return prime_scalar_sqrt(y);\n\
    \        else return quadratic_sqrt(y);\n    });\n}\n\n// Over F_p, a single nonsquare\
    \ D works for every input, with no tables.\ntemplate<std::int64_t D, class F>\n\
    QuadraticExtension<F,D> sqrt_ext(F x) {\n    constexpr auto p = F::modulus();\n\
    \    static_assert(p > 2 && prime_field_irred_detail::prime(p));\n    static const\
    \ bool valid = F(D).pow((p - 1) / 2) == F(-1);\n    if (!valid) throw std::invalid_argument(\"\
    D must be a nonsquare\");\n    return try_sqrt_extension<F,D>(x, prime_scalar_sqrt<F>).value();\n\
    }\n\ntemplate<class F, std::int64_t D>\nstd::optional<QuadraticExtension<F,D>>\
    \ sqrt(QuadraticExtension<F,D> x) {\n    return quadratic_sqrt(x);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/math/QuadraticExtension.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/math/PrimeFieldIrreducibility.hpp
  - daily/math/PolynomialExtensionField.hpp
  - daily/math/IntegerKthRoot.hpp
  - daily/math/Rational64.hpp
  isVerificationFile: false
  path: daily/math/QuadraticExtensionRoots.hpp
  requiredBy:
  - tests/unified_field_extension.cpp
  - daily/math/FieldExtension.hpp
  timestamp: '2026-12-22 11:10:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/QuadraticExtensionRoots.hpp
layout: document
title: "\u6709\u7406\u6570\u306E k \u4E57\u6839\u3068\u4E8C\u6B21\u62E1\u5927\u306E\
  \u5E73\u65B9\u6839"
---

<!-- eez:problem-statement -->

## 問題

有理数と正の指数 $$k$$ が与えられる。その $$k$$ 乗根を有理数で表せるか判定し、表せる場合に一つ求める。
二次拡大の元に対しては、同じ拡大の中で表される平方根を求める。

## 制約（適用条件）

有理数版で負数を扱えるのは奇数指数の場合。二次拡大版では係数体の標数が 2 の場合や、係数体で $$D=0$$ となる場合は扱わない。

## API

- `rational_kth_root(x,k)`：`Rational64` の厳密な $$k$$ 乗根を一つ返す。なければ `nullopt`。
  $$k=0$$ は `invalid_argument`。
- `quadratic_sqrt(z,sqrt_f)`：係数の平方根を返す `sqrt_f(x)` を使い、
  `QuadraticExtension<F,D>` の平方根を `optional` で返す。

型の表し方は [QuadraticExtension](https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html)、
表現を選ぶときは [FieldExtension](https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html) を参照。

## 計算量

二次拡大の照会は、定数回の係数の根の照会と係数演算で行う。
有理数版では分子と分母に対する [整数 k 乗根](https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html)
を調べる。

~~~cpp
#include "daily/math/QuadraticExtensionRoots.hpp"
#include <cassert>

int main() {
    using R = eez::daily::Rational64;
    using Q = eez::daily::QuadraticExtension<R,2>;
    assert(eez::daily::rational_kth_root(R(-8,27),3) == R(-2,3));
    const auto x = Q(R(1),R(1)).square();
    const auto root = eez::daily::quadratic_sqrt(x);
    assert(root && root->square() == x);
}
~~~
