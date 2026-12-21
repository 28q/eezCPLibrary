---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionField.hpp
    title: "\u591A\u9805\u5F0F\u3092\u6CD5\u3068\u3059\u308B\u4F53\u62E1\u5927\u30FB\
      \u5270\u4F59\u74B0\u306E\u56DB\u5247\u6F14\u7B97"
  - icon: ':warning:'
    path: daily/math/PrimeFieldIrreducibility.hpp
    title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u65E2\u7D04\u5224\u5B9A\
      \u3068\u62E1\u5927\u4F53\u306E\u69CB\u7BC9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/PrimeFieldIrreducibility.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html\n\
    #line 2 \"daily/math/PolynomialExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Arithmetic in F[X]/(modulus). F is an exact field; the quotient is a\
    \ field\n// if the supplied monic modulus is irreducible. Coordinates are low\
    \ to high.\ntemplate<class F>\nclass PolynomialExtensionField {\npublic:\n   \
    \ using Scalar = F;\n    using Element = std::vector<F>;\n\nprivate:\n    Element\
    \ mod_;\n\n    void check(const Element& a) const {\n        if (a.size() != degree())\
    \ throw std::invalid_argument(\"extension element length\");\n    }\n\n    static\
    \ void trim(Element& a) {\n        while (!a.empty() && a.back() == F(0)) a.pop_back();\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/prime_field_irreducibility.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/prime_field_irreducibility.cpp\"\n#include\
    \ <iostream>\n#line 7 \"tests/prime_field_irreducibility.cpp\"\n\nusing namespace\
    \ eez::daily;\n\nint ipow(int p, int n) {\n    int r = 1;\n    while (n--) r *=\
    \ p;\n    return r;\n}\n\ntemplate<unsigned P>\nvoid exhaustive(int n, std::size_t&\
    \ tested) {\n    using F = ModInt<P>;\n    const int p = static_cast<int>(P);\n\
    \    auto decode = [](int id, int d) {\n        constexpr int base = static_cast<int>(P);\n\
    \        std::vector<int> a(d + 1, 1);\n        for (int i = 0; i < d; ++i) {\
    \ a[i] = id % base; id /= base; }\n        return a;\n    };\n    // Independent\
    \ tiny-field oracle: mark products of all pairs of nonconstant\n    // monic polynomials\
    \ of total degree n, with ordinary integer convolution.\n    const int total =\
    \ ipow(p, n);\n    std::vector<bool> reducible(total);\n    for (int k = 1; k\
    \ <= n/2; ++k) for (int a = 0; a < ipow(p,k); ++a) {\n        const auto u = decode(a,k);\n\
    \        for (int b = 0; b < ipow(p,n-k); ++b) {\n            const auto v = decode(b,n-k);\n\
    \            std::vector<int> w(n+1);\n            for (int i = 0; i <= k; ++i)\n\
    \                for (int j = 0; j <= n-k; ++j) w[i+j] += u[i]*v[j];\n       \
    \     int id = 0;\n            for (int i = n; i-- > 0;) id = id*p + w[i]%p;\n\
    \            reducible[id] = true;\n        }\n    }\n    for (int i = 0; i <\
    \ total; ++i) {\n        const auto a = decode(i,n);\n        const std::vector<F>\
    \ f(a.begin(),a.end());\n        assert(is_irreducible_prime_field(f) == !reducible[i]);\n\
    \        // Rotation through scalar multiples and extra high zeros must not affect\n\
    \        // algebra creation. A successful construction stores the monic modulus.\n\
    \        auto g = f;\n        const F scale = 1 + i % (p-1);\n        for (auto&\
    \ z : g) z *= scale;\n        g.resize(g.size() + i%3);\n        const auto ext\
    \ = try_make_prime_field_extension(g);\n        assert(ext.has_value() == !reducible[i]);\n\
    \        if (ext) {\n            assert(ext->modulus() == f);\n            assert(ext->evaluate(f,ext->generator())\
    \ == ext->zero());\n        }\n        ++tested;\n    }\n}\n\nint main() {\n \
    \   using M = ModInt<3>;\n    assert(!is_irreducible_prime_field<M>({}));\n  \
    \  assert(!is_irreducible_prime_field<M>({0,0,0}));\n    assert(!is_irreducible_prime_field<M>({2,0}));\n\
    \    assert(is_irreducible_prime_field<M>({0,2,0}));\n    assert(is_irreducible_prime_field<M>({2,0,2,0}));\
    \  // 2(X\xB2+1)\n    std::vector<M> padded{1,0,1};\n    padded.resize(10000);\n\
    \    auto compact = try_make_prime_field_extension(std::move(padded));\n    assert(compact\
    \ && compact->modulus().size() == 3);\n    assert(!try_make_prime_field_extension<M>({1,2,1}));\
    \ // (X+1)\xB2\n    // F2: irreducible quadratic times irreducible cubic, with\
    \ no linear root.\n    assert(!is_irreducible_prime_field<ModInt<2>>({1,0,0,0,1,1}));\n\
    \    // F4294967291: p = 3 (mod 4), so x\xB2+1 is irreducible; x\xB2-1 is not.\n\
    \    using L = ModInt<4294967291u>;\n    assert(is_irreducible_prime_field<L>({1,0,1}));\n\
    \    assert(!is_irreducible_prime_field<L>({-1,0,1}));\n    std::size_t tested\
    \ = 0;\n    for (int n = 1; n <= 12; ++n) exhaustive<2>(n,tested);\n    for (int\
    \ n = 1; n <= 7; ++n) exhaustive<3>(n,tested);\n    for (int n = 1; n <= 5; ++n)\
    \ exhaustive<5>(n,tested);\n    for (int n = 1; n <= 4; ++n) exhaustive<7>(n,tested);\n\
    \    std::cout << tested << \" monic inputs and their rescalings checked\\n\"\
    ;\n}\n"
  code: "#include \"../daily/math/PrimeFieldIrreducibility.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <vector>\n\
    \nusing namespace eez::daily;\n\nint ipow(int p, int n) {\n    int r = 1;\n  \
    \  while (n--) r *= p;\n    return r;\n}\n\ntemplate<unsigned P>\nvoid exhaustive(int\
    \ n, std::size_t& tested) {\n    using F = ModInt<P>;\n    const int p = static_cast<int>(P);\n\
    \    auto decode = [](int id, int d) {\n        constexpr int base = static_cast<int>(P);\n\
    \        std::vector<int> a(d + 1, 1);\n        for (int i = 0; i < d; ++i) {\
    \ a[i] = id % base; id /= base; }\n        return a;\n    };\n    // Independent\
    \ tiny-field oracle: mark products of all pairs of nonconstant\n    // monic polynomials\
    \ of total degree n, with ordinary integer convolution.\n    const int total =\
    \ ipow(p, n);\n    std::vector<bool> reducible(total);\n    for (int k = 1; k\
    \ <= n/2; ++k) for (int a = 0; a < ipow(p,k); ++a) {\n        const auto u = decode(a,k);\n\
    \        for (int b = 0; b < ipow(p,n-k); ++b) {\n            const auto v = decode(b,n-k);\n\
    \            std::vector<int> w(n+1);\n            for (int i = 0; i <= k; ++i)\n\
    \                for (int j = 0; j <= n-k; ++j) w[i+j] += u[i]*v[j];\n       \
    \     int id = 0;\n            for (int i = n; i-- > 0;) id = id*p + w[i]%p;\n\
    \            reducible[id] = true;\n        }\n    }\n    for (int i = 0; i <\
    \ total; ++i) {\n        const auto a = decode(i,n);\n        const std::vector<F>\
    \ f(a.begin(),a.end());\n        assert(is_irreducible_prime_field(f) == !reducible[i]);\n\
    \        // Rotation through scalar multiples and extra high zeros must not affect\n\
    \        // algebra creation. A successful construction stores the monic modulus.\n\
    \        auto g = f;\n        const F scale = 1 + i % (p-1);\n        for (auto&\
    \ z : g) z *= scale;\n        g.resize(g.size() + i%3);\n        const auto ext\
    \ = try_make_prime_field_extension(g);\n        assert(ext.has_value() == !reducible[i]);\n\
    \        if (ext) {\n            assert(ext->modulus() == f);\n            assert(ext->evaluate(f,ext->generator())\
    \ == ext->zero());\n        }\n        ++tested;\n    }\n}\n\nint main() {\n \
    \   using M = ModInt<3>;\n    assert(!is_irreducible_prime_field<M>({}));\n  \
    \  assert(!is_irreducible_prime_field<M>({0,0,0}));\n    assert(!is_irreducible_prime_field<M>({2,0}));\n\
    \    assert(is_irreducible_prime_field<M>({0,2,0}));\n    assert(is_irreducible_prime_field<M>({2,0,2,0}));\
    \  // 2(X\xB2+1)\n    std::vector<M> padded{1,0,1};\n    padded.resize(10000);\n\
    \    auto compact = try_make_prime_field_extension(std::move(padded));\n    assert(compact\
    \ && compact->modulus().size() == 3);\n    assert(!try_make_prime_field_extension<M>({1,2,1}));\
    \ // (X+1)\xB2\n    // F2: irreducible quadratic times irreducible cubic, with\
    \ no linear root.\n    assert(!is_irreducible_prime_field<ModInt<2>>({1,0,0,0,1,1}));\n\
    \    // F4294967291: p = 3 (mod 4), so x\xB2+1 is irreducible; x\xB2-1 is not.\n\
    \    using L = ModInt<4294967291u>;\n    assert(is_irreducible_prime_field<L>({1,0,1}));\n\
    \    assert(!is_irreducible_prime_field<L>({-1,0,1}));\n    std::size_t tested\
    \ = 0;\n    for (int n = 1; n <= 12; ++n) exhaustive<2>(n,tested);\n    for (int\
    \ n = 1; n <= 7; ++n) exhaustive<3>(n,tested);\n    for (int n = 1; n <= 5; ++n)\
    \ exhaustive<5>(n,tested);\n    for (int n = 1; n <= 4; ++n) exhaustive<7>(n,tested);\n\
    \    std::cout << tested << \" monic inputs and their rescalings checked\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/math/PrimeFieldIrreducibility.hpp
  - daily/math/PolynomialExtensionField.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/prime_field_irreducibility.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/prime_field_irreducibility.cpp
layout: document
redirect_from:
- /library/tests/prime_field_irreducibility.cpp
- /library/tests/prime_field_irreducibility.cpp.html
title: tests/prime_field_irreducibility.cpp
---
