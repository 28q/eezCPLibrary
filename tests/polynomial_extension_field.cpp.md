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
    path: daily/math/Rational64.hpp
    title: "64 \u30D3\u30C3\u30C8\u6574\u6570\u3067\u4FDD\u6301\u3059\u308B\u53B3\u5BC6\
      \u306A\u6709\u7406\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/PolynomialExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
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
    \ 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 5 \"daily/math/ExtendedGcd.hpp\"\n#include <limits>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\n\
    inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I =\
    \ std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n    if\
    \ (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/Rational64.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html\n#include\
    \ <compare>\n#line 7 \"daily/math/Rational64.hpp\"\n#include <numeric>\n#line\
    \ 10 \"daily/math/Rational64.hpp\"\n\nnamespace eez::daily {\n\nclass Rational64\
    \ {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    struct Wide {\
    \ U hi,lo; friend auto operator<=>(Wide,Wide)=default; };\n    static constexpr\
    \ U sign=U{1}<<63;\n    I n_=0;\n    U d_=1;\n\n    template<std::integral T>\n\
    \    static constexpr bool neg(T x) {\n        if constexpr (std::signed_integral<T>)\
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
    \ }\n};\n\n} // namespace eez::daily\n#line 4 \"tests/polynomial_extension_field.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 7 \"tests/polynomial_extension_field.cpp\"\
    \n#include <random>\n#line 10 \"tests/polynomial_extension_field.cpp\"\n\nusing\
    \ eez::daily::ModInt;\nusing eez::daily::PolynomialExtensionField;\nusing eez::daily::Rational64;\n\
    \ntemplate<int p>\nstd::vector<ModInt<p>> digits(int code, int d) {\n    std::vector<ModInt<p>>\
    \ a(d);\n    for (auto& x : a) { x = code%p; code /= p; }\n    return a;\n}\n\n\
    // Independent arithmetic: a companion map shifts by X; Horner combines these\n\
    // shifts. No polynomial long division, field exponentiation, or Euclidean gcd.\n\
    template<class F>\nstd::vector<F> companion(std::vector<F> a, const std::vector<F>&\
    \ f) {\n    const F top = a.back();\n    for (std::size_t i = a.size()-1; i >\
    \ 0; --i) a[i] = a[i-1] - top*f[i];\n    a[0] = F(0) - top*f[0];\n    return a;\n\
    }\n\ntemplate<class F>\nstd::vector<F> ref_mul(const std::vector<F>& a, const\
    \ std::vector<F>& b, const std::vector<F>& f) {\n    std::vector<F> r(a.size(),\
    \ F(0));\n    for (auto it = b.rbegin(); it != b.rend(); ++it) {\n        r =\
    \ companion(r,f);\n        for (std::size_t i = 0; i < a.size(); ++i) r[i] +=\
    \ *it * a[i];\n    }\n    return r;\n}\n\ntemplate<int p>\nvoid exhaustive(int\
    \ max_d) {\n    using F = ModInt<p>;\n    for (int d=1, q=1; d<=max_d; ++d) {\n\
    \        q *= p;\n        for (int code=0; code<q; ++code) {\n            auto\
    \ f = digits<p>(code,d);\n            f.emplace_back(1);\n            const PolynomialExtensionField<F>\
    \ K(f);\n            assert(K.modulus() == f && K.degree() == static_cast<std::size_t>(d));\n\
    \            assert(K.generator() == companion(K.one(),f));\n            assert(K.reduce(f)\
    \ == K.zero());\n            for (int i=0; i<q; ++i) {\n                auto a=digits<p>(i,d);\n\
    \                std::optional<decltype(a)> brute_inv;\n                for (int\
    \ j=0; j<q; ++j) {\n                    auto b=digits<p>(j,d);\n             \
    \       const auto prod = ref_mul(a,b,f);\n                    assert(K.mul(a,b)\
    \ == prod);\n                    if (prod == K.one()) { assert(!brute_inv); brute_inv\
    \ = b; }\n                    const auto sum = K.add(a,b);\n                 \
    \   for (int k=0; k<d; ++k) assert(sum[k] == a[k]+b[k]);\n                   \
    \ assert(K.sub(sum,a)==b);\n                }\n                assert(K.try_inverse(a)\
    \ == brute_inv);\n                if (brute_inv) assert(K.try_divide(K.one(),a)\
    \ == brute_inv);\n                else assert(!K.try_divide(K.zero(),a));  //\
    \ No division by nonunits.\n                assert(K.add(a,K.neg(a))==K.zero());\n\
    \                auto iter = K.one();\n                for (unsigned n=0;n<8;++n)\
    \ {\n                    assert(K.pow(a,n)==iter);\n                    iter=ref_mul(iter,a,f);\n\
    \                }\n                assert(K.evaluate(f,a).size()==static_cast<std::size_t>(d));\n\
    \            }\n        }\n    }\n}\n\ntemplate<class G>\nvoid invalid(G action)\
    \ {\n    try { action(); } catch (const std::invalid_argument&) { return; }\n\
    \    assert(false);\n}\n\nint main() {\n    exhaustive<2>(4); exhaustive<3>(3);\
    \ exhaustive<5>(2);\n    using F = ModInt<101>;\n    using E = PolynomialExtensionField<F>;\n\
    \    invalid([]{ (void)E({}); });\n    invalid([]{ (void)E({1}); });\n    invalid([]{\
    \ (void)E({1,0}); });\n    invalid([]{ (void)E({0,2}); });\n\n    std::mt19937\
    \ gen(18063);\n    for (int d : {1,2,8,31,67}) {\n        E::Element f(d+1);\n\
    \        for (auto& t : f) t=F(gen());\n        f.back()=1;\n        E K(f);\n\
    \        assert(K.evaluate(f,K.generator())==K.zero());\n        assert(K.evaluate({},K.generator())==K.zero());\n\
    \        assert(K.reduce({})==K.zero());\n        for (int rep=0;rep<16;++rep)\
    \ {\n            E::Element a(d),b(d*3);\n            for (auto& t:a) t=F(gen());\n\
    \            for (auto& t:b) t=F(gen());\n            auto red=K.zero();\n   \
    \         for (auto it=b.rbegin();it!=b.rend();++it) { red=companion(red,f); red[0]+=*it;\
    \ }\n            assert(K.reduce(b)==red);\n            auto eval=K.zero();\n\
    \            for (auto it=b.rbegin();it!=b.rend();++it) { eval=ref_mul(eval,a,f);\
    \ eval[0]+=*it; }\n            assert(K.evaluate(b,a)==eval);\n            const\
    \ auto inv=K.try_inverse(a);\n            if (inv) { assert(ref_mul(*inv,a,f)==K.one());\
    \ assert(K.try_divide(red,a)==K.mul(red,*inv)); }\n        }\n        const auto\
    \ x=K.generator();\n        invalid([&]{ (void)K.add({},x); }); invalid([&]{ (void)K.sub(x,{});\
    \ });\n        invalid([&]{ (void)K.mul(x,{}); }); invalid([&]{ (void)K.neg({});\
    \ });\n        invalid([&]{ (void)K.pow({},0); }); invalid([&]{ (void)K.try_inverse({});\
    \ });\n        invalid([&]{ (void)K.try_divide({},K.zero()); }); invalid([&]{\
    \ (void)K.try_divide(x,{}); });\n        invalid([&]{ (void)K.evaluate({},{});\
    \ });\n    }\n    PolynomialExtensionField<Rational64> Q({-2,0,1});\n    const\
    \ auto r=Q.try_inverse({1,1});\n    assert(r && *r==std::vector<Rational64>({-1,1}));\n\
    \    assert(Q.evaluate({-2,0,1},Q.generator())==Q.zero());\n\n    // Degree-one\
    \ field and the characteristic-two square-zero algebra.\n    PolynomialExtensionField<F>\
    \ linear({-9,1});\n    assert(linear.generator()==linear.constant(9));\n    assert(linear.pow(linear.one(),UINT64_MAX)==linear.one());\n\
    \    PolynomialExtensionField<ModInt<2>> local({1,0,1});\n    assert(!local.try_inverse({1,1})\
    \ && local.mul({1,1},{1,1})==local.zero());\n}\n"
  code: "#include \"../daily/math/PolynomialExtensionField.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include \"../daily/math/Rational64.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <cstdint>\n#include <random>\n#include <stdexcept>\n#include <vector>\n\
    \nusing eez::daily::ModInt;\nusing eez::daily::PolynomialExtensionField;\nusing\
    \ eez::daily::Rational64;\n\ntemplate<int p>\nstd::vector<ModInt<p>> digits(int\
    \ code, int d) {\n    std::vector<ModInt<p>> a(d);\n    for (auto& x : a) { x\
    \ = code%p; code /= p; }\n    return a;\n}\n\n// Independent arithmetic: a companion\
    \ map shifts by X; Horner combines these\n// shifts. No polynomial long division,\
    \ field exponentiation, or Euclidean gcd.\ntemplate<class F>\nstd::vector<F> companion(std::vector<F>\
    \ a, const std::vector<F>& f) {\n    const F top = a.back();\n    for (std::size_t\
    \ i = a.size()-1; i > 0; --i) a[i] = a[i-1] - top*f[i];\n    a[0] = F(0) - top*f[0];\n\
    \    return a;\n}\n\ntemplate<class F>\nstd::vector<F> ref_mul(const std::vector<F>&\
    \ a, const std::vector<F>& b, const std::vector<F>& f) {\n    std::vector<F> r(a.size(),\
    \ F(0));\n    for (auto it = b.rbegin(); it != b.rend(); ++it) {\n        r =\
    \ companion(r,f);\n        for (std::size_t i = 0; i < a.size(); ++i) r[i] +=\
    \ *it * a[i];\n    }\n    return r;\n}\n\ntemplate<int p>\nvoid exhaustive(int\
    \ max_d) {\n    using F = ModInt<p>;\n    for (int d=1, q=1; d<=max_d; ++d) {\n\
    \        q *= p;\n        for (int code=0; code<q; ++code) {\n            auto\
    \ f = digits<p>(code,d);\n            f.emplace_back(1);\n            const PolynomialExtensionField<F>\
    \ K(f);\n            assert(K.modulus() == f && K.degree() == static_cast<std::size_t>(d));\n\
    \            assert(K.generator() == companion(K.one(),f));\n            assert(K.reduce(f)\
    \ == K.zero());\n            for (int i=0; i<q; ++i) {\n                auto a=digits<p>(i,d);\n\
    \                std::optional<decltype(a)> brute_inv;\n                for (int\
    \ j=0; j<q; ++j) {\n                    auto b=digits<p>(j,d);\n             \
    \       const auto prod = ref_mul(a,b,f);\n                    assert(K.mul(a,b)\
    \ == prod);\n                    if (prod == K.one()) { assert(!brute_inv); brute_inv\
    \ = b; }\n                    const auto sum = K.add(a,b);\n                 \
    \   for (int k=0; k<d; ++k) assert(sum[k] == a[k]+b[k]);\n                   \
    \ assert(K.sub(sum,a)==b);\n                }\n                assert(K.try_inverse(a)\
    \ == brute_inv);\n                if (brute_inv) assert(K.try_divide(K.one(),a)\
    \ == brute_inv);\n                else assert(!K.try_divide(K.zero(),a));  //\
    \ No division by nonunits.\n                assert(K.add(a,K.neg(a))==K.zero());\n\
    \                auto iter = K.one();\n                for (unsigned n=0;n<8;++n)\
    \ {\n                    assert(K.pow(a,n)==iter);\n                    iter=ref_mul(iter,a,f);\n\
    \                }\n                assert(K.evaluate(f,a).size()==static_cast<std::size_t>(d));\n\
    \            }\n        }\n    }\n}\n\ntemplate<class G>\nvoid invalid(G action)\
    \ {\n    try { action(); } catch (const std::invalid_argument&) { return; }\n\
    \    assert(false);\n}\n\nint main() {\n    exhaustive<2>(4); exhaustive<3>(3);\
    \ exhaustive<5>(2);\n    using F = ModInt<101>;\n    using E = PolynomialExtensionField<F>;\n\
    \    invalid([]{ (void)E({}); });\n    invalid([]{ (void)E({1}); });\n    invalid([]{\
    \ (void)E({1,0}); });\n    invalid([]{ (void)E({0,2}); });\n\n    std::mt19937\
    \ gen(18063);\n    for (int d : {1,2,8,31,67}) {\n        E::Element f(d+1);\n\
    \        for (auto& t : f) t=F(gen());\n        f.back()=1;\n        E K(f);\n\
    \        assert(K.evaluate(f,K.generator())==K.zero());\n        assert(K.evaluate({},K.generator())==K.zero());\n\
    \        assert(K.reduce({})==K.zero());\n        for (int rep=0;rep<16;++rep)\
    \ {\n            E::Element a(d),b(d*3);\n            for (auto& t:a) t=F(gen());\n\
    \            for (auto& t:b) t=F(gen());\n            auto red=K.zero();\n   \
    \         for (auto it=b.rbegin();it!=b.rend();++it) { red=companion(red,f); red[0]+=*it;\
    \ }\n            assert(K.reduce(b)==red);\n            auto eval=K.zero();\n\
    \            for (auto it=b.rbegin();it!=b.rend();++it) { eval=ref_mul(eval,a,f);\
    \ eval[0]+=*it; }\n            assert(K.evaluate(b,a)==eval);\n            const\
    \ auto inv=K.try_inverse(a);\n            if (inv) { assert(ref_mul(*inv,a,f)==K.one());\
    \ assert(K.try_divide(red,a)==K.mul(red,*inv)); }\n        }\n        const auto\
    \ x=K.generator();\n        invalid([&]{ (void)K.add({},x); }); invalid([&]{ (void)K.sub(x,{});\
    \ });\n        invalid([&]{ (void)K.mul(x,{}); }); invalid([&]{ (void)K.neg({});\
    \ });\n        invalid([&]{ (void)K.pow({},0); }); invalid([&]{ (void)K.try_inverse({});\
    \ });\n        invalid([&]{ (void)K.try_divide({},K.zero()); }); invalid([&]{\
    \ (void)K.try_divide(x,{}); });\n        invalid([&]{ (void)K.evaluate({},{});\
    \ });\n    }\n    PolynomialExtensionField<Rational64> Q({-2,0,1});\n    const\
    \ auto r=Q.try_inverse({1,1});\n    assert(r && *r==std::vector<Rational64>({-1,1}));\n\
    \    assert(Q.evaluate({-2,0,1},Q.generator())==Q.zero());\n\n    // Degree-one\
    \ field and the characteristic-two square-zero algebra.\n    PolynomialExtensionField<F>\
    \ linear({-9,1});\n    assert(linear.generator()==linear.constant(9));\n    assert(linear.pow(linear.one(),UINT64_MAX)==linear.one());\n\
    \    PolynomialExtensionField<ModInt<2>> local({1,0,1});\n    assert(!local.try_inverse({1,1})\
    \ && local.mul({1,1},{1,1})==local.zero());\n}\n"
  dependsOn:
  - daily/math/PolynomialExtensionField.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/Rational64.hpp
  isVerificationFile: false
  path: tests/polynomial_extension_field.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/polynomial_extension_field.cpp
layout: document
redirect_from:
- /library/tests/polynomial_extension_field.cpp
- /library/tests/polynomial_extension_field.cpp.html
title: tests/polynomial_extension_field.cpp
---
