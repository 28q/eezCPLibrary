---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/LinearConsistencyPlan.hpp
    title: "\u53F3\u8FBA\u3092\u53D6\u308A\u66FF\u3048\u308B\u9023\u7ACB\u4E00\u6B21\
      \u65B9\u7A0B\u5F0F\u3068\u77DB\u76FE\u8A3C\u660E"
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
    path: daily/math/PolynomialExtensionMap.hpp
    title: "\u751F\u6210\u5143\u306E\u50CF\u3092\u6307\u5B9A\u3059\u308B\u62E1\u5927\
      \u4F53\u306E\u5199\u50CF\u30FB\u57FA\u5E95\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline\
    \ Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I = std::int64_t;\n\
    \    constexpr I min = std::numeric_limits<I>::min();\n    if (a == min || b ==\
    \ min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\");\n    I r =\
    \ a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0, v = 1;\n   \
    \ while (s) {\n        const I q = r / s, rem = r % s;\n        const I nx = x\
    \ - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u = nx;\n\
    \        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ? -y : y};\n\
    }\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t a, std::int64_t\
    \ m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n\
    \    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] = extended_gcd(a,\
    \ m);\n    if (g != 1) return std::nullopt;\n    return x < 0 ? x + m : x;\n}\n\
    \n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\n#include <concepts>\n\
    #line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n#include <ostream>\n#line\
    \ 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily {\n\ntemplate<std::uint32_t\
    \ P>\nclass ModInt {\n    static_assert(P >= 2);\n    std::uint32_t v_ = 0;\n\n\
    public:\n    constexpr ModInt() = default;\n    template<std::integral I>\n  \
    \  constexpr ModInt(I x) {\n        if constexpr (std::signed_integral<I>) {\n\
    \            auto r = static_cast<std::int64_t>(x) % static_cast<std::int64_t>(P);\n\
    \            v_ = static_cast<std::uint32_t>(r < 0 ? r + P : r);\n        } else\
    \ {\n            v_ = static_cast<std::uint64_t>(x) % P;\n        }\n    }\n \
    \   static constexpr std::uint32_t modulus() { return P; }\n    constexpr std::uint32_t\
    \ value() const { return v_; }\n    constexpr ModInt& operator+=(ModInt b) {\n\
    \        const auto s = std::uint64_t(v_) + b.v_;\n        v_ = static_cast<std::uint32_t>(s\
    \ < P ? s : s - P);\n        return *this;\n    }\n    constexpr ModInt& operator-=(ModInt\
    \ b) {\n        v_ = v_ >= b.v_ ? v_ - b.v_ : P - (b.v_ - v_);\n        return\
    \ *this;\n    }\n    constexpr ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PolynomialExtensionMap.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionMap.hpp.html\n\
    \n#line 2 \"daily/math/PolynomialExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#line 8 \"daily/math/PolynomialExtensionField.hpp\"\
    \n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Arithmetic\
    \ in F[X]/(modulus). F is an exact field; the quotient is a field\n// if the supplied\
    \ monic modulus is irreducible. Coordinates are low to high.\ntemplate<class F>\n\
    class PolynomialExtensionField {\npublic:\n    using Scalar = F;\n    using Element\
    \ = std::vector<F>;\n\nprivate:\n    Element mod_;\n\n    void check(const Element&\
    \ a) const {\n        if (a.size() != degree()) throw std::invalid_argument(\"\
    extension element length\");\n    }\n\n    static void trim(Element& a) {\n  \
    \      while (!a.empty() && a.back() == F(0)) a.pop_back();\n    }\n\n    // Subtract\
    \ q * X^shift * b in place; the caller provides enough space.\n    static void\
    \ sub_shift(Element& a, const Element& b, std::size_t count,\n               \
    \           std::size_t shift, const F& q) {\n        for (std::size_t j = 0;\
    \ j < count; ++j)\n            a[shift + j] = a[shift + j] - q * b[j];\n    }\n\
    \npublic:\n    explicit PolynomialExtensionField(Element monic_modulus) : mod_(std::move(monic_modulus))\
    \ {\n        if (mod_.size() < 2 || !(mod_.back() == F(1)))\n            throw\
    \ std::invalid_argument(\"expected a monic modulus of positive degree\");\n  \
    \  }\n\n    std::size_t degree() const noexcept { return mod_.size() - 1; }\n\
    \    const Element& modulus() const noexcept { return mod_; }\n    Element zero()\
    \ const { return Element(degree(), F(0)); }\n    Element constant(const F& a)\
    \ const { auto r = zero(); r[0] = a; return r; }\n    Element one() const { return\
    \ constant(F(1)); }\n    Element generator() const { return reduce({F(0), F(1)});\
    \ }\n\n    // Unlike arithmetic operations, reduce accepts any polynomial length.\n\
    \    Element reduce(Element a) const {\n        const auto d = degree();\n   \
    \     while (a.size() > d) {\n            const auto q = a.back();\n         \
    \   a.pop_back();\n            if (!(q == F(0))) sub_shift(a, mod_, d, a.size()\
    \ - d, q);\n        }\n        a.resize(d, F(0));\n        return a;\n    }\n\n\
    \    Element add(Element a, const Element& b) const {\n        check(a); check(b);\n\
    \        for (std::size_t i = 0; i < degree(); ++i) a[i] = a[i] + b[i];\n    \
    \    return a;\n    }\n    Element sub(Element a, const Element& b) const {\n\
    \        check(a); check(b);\n        for (std::size_t i = 0; i < degree(); ++i)\
    \ a[i] = a[i] - b[i];\n        return a;\n    }\n    Element neg(Element a) const\
    \ {\n        check(a);\n        for (auto& v : a) v = F(0) - v;\n        return\
    \ a;\n    }\n    Element mul(const Element& a, const Element& b) const {\n   \
    \     check(a); check(b);\n        Element c(degree() + (degree() - 1), F(0));\n\
    \        for (std::size_t i = 0; i < degree(); ++i)\n            for (std::size_t\
    \ j = 0; j < degree(); ++j)\n                c[i+j] = c[i+j] + a[i] * b[j];\n\
    \        return reduce(std::move(c));\n    }\n\n    Element pow(Element a, std::uint64_t\
    \ e) const {\n        check(a);\n        if (e == 0) return one();\n        auto\
    \ r = a;\n        auto bit = std::uint64_t{1} << (std::bit_width(e)-1);\n    \
    \    while ((bit >>= 1) != 0) {\n            r = mul(r, r);\n            if (e\
    \ & bit) r = mul(r, a);\n        }\n        return r;\n    }\n\n    // Extended\
    \ Euclid: r_i == t_i * a (mod mod_). The final nonzero r\n    // is a unit precisely\
    \ when it is constant. This works for reducible mod_ too.\n    std::optional<Element>\
    \ try_inverse(Element a) const {\n        check(a);\n        trim(a);\n      \
    \  Element r0 = mod_, t0, t1{F(1)};\n        while (!a.empty()) {\n          \
    \  const F inv_lead = F(1) / a.back();\n            const auto n = r0.size() -\
    \ a.size() + 1;\n            // Polynomial long division; update the Bezout coefficient\
    \ directly.\n            if (!t1.empty() && t0.size() < (n-1) + t1.size())\n \
    \               t0.resize((n-1) + t1.size(), F(0));\n            while (r0.size()\
    \ >= a.size()) {\n                const auto shift = r0.size() - a.size();\n \
    \               const F q = r0.back() * inv_lead;\n                r0.pop_back();\n\
    \                sub_shift(r0, a, a.size()-1, shift, q);\n                sub_shift(t0,\
    \ t1, t1.size(), shift, q);\n                trim(r0);\n            }\n      \
    \      trim(t0);\n            r0.swap(a); t0.swap(t1);\n        }\n        if\
    \ (r0.size() != 1) return std::nullopt;\n        const F scale = F(1) / r0[0];\n\
    \        for (auto& v : t0) v = v * scale;\n        t0.resize(degree(), F(0));\n\
    \        return t0;\n    }\n\n    std::optional<Element> try_divide(const Element&\
    \ a, const Element& b) const {\n        check(a);\n        if (auto inv = try_inverse(b))\
    \ return mul(a, *inv);\n        return std::nullopt;\n    }\n\n    // Evaluate\
    \ a polynomial over F at an extension element (Horner).\n    Element evaluate(const\
    \ Element& polynomial, const Element& a) const {\n        check(a);\n        if\
    \ (polynomial.empty()) return zero();\n        auto r = constant(polynomial.back());\n\
    \        for (std::size_t i = polynomial.size()-1; i > 0; --i) {\n           \
    \ r = mul(r, a);\n            r[0] = r[0] + polynomial[i-1];\n        }\n    \
    \    return r;\n    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LinearConsistencyPlan.hpp.html\n\
    #line 4 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n#include <span>\n\
    #line 8 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class F>\nstruct LinearConsistencyResult {\n    bool consistent;\n\
    \    std::vector<F> particular,contradiction;\n};\n\n// Exact field. Reuses the\
    \ same row operations for many right-hand sides.\ntemplate<class F>\nclass LinearConsistencyPlan\
    \ {\n    using I=std::size_t;\n    using Row=std::vector<F>;\n    I cols_;\n \
    \   std::vector<Row> rref_, transform_;\n    std::vector<I> pivots_;\n\n    static\
    \ F invert(F x) {\n        if constexpr(requires { x.inv(); }) return x.inv();\n\
    \        else return F{1}/x;\n    }\n\npublic:\n    LinearConsistencyPlan(I cols,std::vector<Row>\
    \ a)\n        : cols_(cols),rref_(std::move(a)),transform_(rref_.size(),Row(rref_.size(),F{0}))\
    \ {\n        const auto m=rref_.size();\n        for(I i=0;i<m;++i) {\n      \
    \      if(rref_[i].size()!=cols_) throw std::invalid_argument(\"ragged linear\
    \ consistency matrix\");\n            transform_[i][i]=F{1};\n        }\n    \
    \    for(I j=0;j<cols_ && pivots_.size()<m;++j) {\n            const auto r=pivots_.size();\n\
    \            auto p=r;\n            while(p<m && rref_[p][j]==F{0}) ++p;\n   \
    \         if(p==m) continue;\n            rref_[r].swap(rref_[p]);transform_[r].swap(transform_[p]);\n\
    \            const auto inv=invert(rref_[r][j]);\n            for(I q=j;q<cols_;++q)\
    \ rref_[r][q]=rref_[r][q]*inv;\n            for(auto& x:transform_[r]) x=x*inv;\n\
    \            for(I i=0;i<m;++i) if(i!=r && !(rref_[i][j]==F{0})) {\n         \
    \       const auto x=rref_[i][j];\n                for(I q=j;q<cols_;++q) rref_[i][q]=rref_[i][q]-x*rref_[r][q];\n\
    \                for(I q=0;q<m;++q) transform_[i][q]=transform_[i][q]-x*transform_[r][q];\n\
    \            }\n            pivots_.push_back(j);\n        }\n    }\n\n    I rank()\
    \ const { return pivots_.size(); }\n\n    // Inconsistent: y^T*A=0 and y^T*b=1,\
    \ where y=contradiction.\n    LinearConsistencyResult<F> solve(std::span<const\
    \ F> b) const {\n        const auto m=rref_.size(),r=rank();\n        if(b.size()!=m)\
    \ throw std::invalid_argument(\"linear consistency right-hand side size\");\n\
    \        Row x(cols_,F{0});\n        for(I i=0;i<m;++i) {\n            F z{0};\n\
    \            for(I j=0;j<m;++j) z=z+transform_[i][j]*b[j];\n            if(i<r)\
    \ x[pivots_[i]]=z;\n            else if(!(z==F{0})) {\n                auto y=transform_[i];\n\
    \                const auto f=invert(z);\n                for(auto& t:y) t=t*f;\n\
    \                return {false,{},std::move(y)};\n            }\n        }\n \
    \       return {true,std::move(x),{}};\n    }\n\n    std::vector<Row> right_kernel()\
    \ const {\n        std::vector<Row> basis;\n        for(I i=0,p=0;i<cols_;++i)\n\
    \            if(p<rank() && pivots_[p]==i) ++p;\n            else {\n        \
    \        auto& v=basis.emplace_back(cols_,F{0});\n                v[i]=F{1};\n\
    \                for(I j=0;j<rank();++j) v[pivots_[j]]=F{0}-rref_[j][i];\n   \
    \         }\n        return basis;\n    }\n\n    std::vector<Row> left_kernel()\
    \ const {\n        return {transform_.begin()+rank(),transform_.end()};\n    }\n\
    };\n}  // namespace eez::daily\n#line 11 \"daily/math/PolynomialExtensionMap.hpp\"\
    \n\nnamespace eez::daily {\n\n// F[x]/(f) -> F[y]/(g), specified by a supplied\
    \ image of x. F is an exact field.\n// Does not require f or g to be irreducible.\
    \ Owns the computed map, not the contexts.\ntemplate<class F>\nclass PolynomialExtensionMap\
    \ {\npublic:\n    using Context = PolynomialExtensionField<F>;\n    using Element\
    \ = typename Context::Element;\n\nprivate:\n    std::size_t target_degree_;\n\
    \    std::vector<Element> columns_;  // 1, image, ..., image^(deg(f)-1)\n\n  \
    \  static void add_scaled(Element& a, const Element& b, const F& c) {\n      \
    \  if (!(c == F(0)))\n            for (std::size_t i = 0; i < a.size(); ++i) a[i]\
    \ = a[i] + b[i] * c;\n    }\n\n    std::vector<Element> rows() const {\n     \
    \   std::vector<Element> matrix(target_degree_, Element(source_degree(), F(0)));\n\
    \        for (std::size_t j = 0; j < source_degree(); ++j)\n            for (std::size_t\
    \ i = 0; i < target_degree_; ++i)\n                matrix[i][j] = columns_[j][i];\n\
    \        return matrix;\n    }\n\npublic:\n    PolynomialExtensionMap(const Context&\
    \ source, const Context& target, const Element& image)\n        : target_degree_(target.degree())\
    \ {\n        if (image.size() != target_degree_)\n            throw std::invalid_argument(\"\
    extension map: wrong generator image size\");\n        columns_.reserve(source.degree());\n\
    \        auto power = target.one(), value = target.zero();\n        const auto&\
    \ f = source.modulus();\n        for (std::size_t j = 0; j < source.degree();\
    \ ++j) {\n            add_scaled(value, power, f[j]);\n            columns_.push_back(std::move(power));\n\
    \            power = target.mul(columns_.back(), image);\n        }\n        //\
    \ f is monic: the only remaining term is image^deg(f).\n        if (!(target.add(value,\
    \ power) == target.zero()))\n            throw std::invalid_argument(\"extension\
    \ map: generator image does not satisfy source modulus\");\n    }\n\n    std::size_t\
    \ source_degree() const { return columns_.size(); }\n    std::size_t target_degree()\
    \ const { return target_degree_; }\n\n    Element apply(const Element& a) const\
    \ {\n        if (a.size() != source_degree())\n            throw std::invalid_argument(\"\
    extension map: wrong source element size\");\n        Element y(target_degree_,\
    \ F(0));\n        for (std::size_t j = 0; j < source_degree(); ++j) add_scaled(y,\
    \ columns_[j], a[j]);\n        return y;\n    }\n\n    class PreimagePlan {\n\
    \        friend class PolynomialExtensionMap;\n        std::size_t s_, t_;\n \
    \       LinearConsistencyPlan<F> solver_;\n        explicit PreimagePlan(const\
    \ PolynomialExtensionMap& map)\n            : s_(map.source_degree()), t_(map.target_degree()),\
    \ solver_(s_, map.rows()) {}\n\n    public:\n        std::size_t rank() const\
    \ { return solver_.rank(); }\n        bool is_injective() const { return rank()\
    \ == s_; }\n        bool is_surjective() const { return rank() == t_; }\n\n  \
    \      // One preimage with free coordinates zero, or nullopt if outside the image.\n\
    \        std::optional<Element> preimage(const Element& y) const {\n         \
    \   auto answer = solver_.solve(y);\n            if (!answer.consistent) return\
    \ std::nullopt;\n            return std::move(answer.particular);\n        }\n\
    \        std::vector<Element> kernel_basis() const { return solver_.right_kernel();\
    \ }\n    };\n\n    // Optional: no matrix elimination is performed for forward-only\
    \ usage.\n    PreimagePlan preimage_plan() const { return PreimagePlan(*this);\
    \ }\n};\n\n}  // namespace eez::daily\n#line 4 \"tests/polynomial_extension_map.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/polynomial_extension_map.cpp\"\n#include\
    \ <iostream>\n#line 9 \"tests/polynomial_extension_map.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing B = ModInt<2>;\nusing K = PolynomialExtensionField<B>;\n\
    using Map = PolynomialExtensionMap<B>;\n\ntemplate<class Fn> void expect_invalid(Fn\
    \ fn) {\n    try { fn(); } catch (const std::invalid_argument&) { return; }\n\
    \    assert(false);\n}\n\n// Oracle: packed binary polynomials, carry-free school\
    \ multiplication, XOR division.\nunsigned times(unsigned a, unsigned b, unsigned\
    \ monic) {\n    unsigned z = 0;\n    for (; b; a <<= 1, b >>= 1) if (b & 1) z\
    \ ^= a;\n    while (std::bit_width(z) >= std::bit_width(monic))\n        z ^=\
    \ monic << (std::bit_width(z) - std::bit_width(monic));\n    return z;\n}\nunsigned\
    \ evaluate(unsigned f, unsigned b, unsigned monic) {\n    unsigned z = 0;\n  \
    \  for (unsigned i = std::bit_width(f); i; --i)\n        z = times(z, b, monic)\
    \ ^ ((f >> (i-1)) & 1U);\n    return z;\n}\nK::Element unpack(unsigned a, unsigned\
    \ k) {\n    K::Element v(k);\n    for (unsigned j = 0; j < k; ++j) v[j] = (a >>\
    \ j) & 1U;\n    return v;\n}\nunsigned pack(const K::Element& v) {\n    unsigned\
    \ a = 0;\n    for (unsigned j = 0; j < v.size(); ++j) a |= v[j].value() << j;\n\
    \    return a;\n}\n\nint main() {\n    // All monic moduli of degrees 1..3, including\
    \ repeated and split ones.\n    unsigned plans = 0, rejected = 0, forward = 0,\
    \ inverse = 0;\n    for (unsigned f = 2; f < 16; ++f) for (unsigned g = 2; g <\
    \ 16; ++g) {\n        unsigned s = std::bit_width(f)-1, t = std::bit_width(g)-1;\n\
    \        unsigned N = 1U << s, M = 1U << t;\n        K source(unpack(f, s+1)),\
    \ target(unpack(g, t+1));\n        for (unsigned b = 0; b < M; ++b) {\n      \
    \      if (evaluate(f, b, g)) {\n                expect_invalid([&] { Map m(source,\
    \ target, unpack(b, t)); });\n                ++rejected;\n                continue;\n\
    \            }\n            ++plans;\n            Map m(source, target, unpack(b,\
    \ t));\n            assert(m.source_degree() == s && m.target_degree() == t);\n\
    \            const auto p = m.preimage_plan();\n            std::vector<unsigned>\
    \ count(M);\n            for (unsigned a = 0; a < N; ++a) {\n                unsigned\
    \ y = evaluate(a, b, g);\n                assert(pack(m.apply(unpack(a, s))) ==\
    \ y);\n                ++count[y]; ++forward;\n                // The packed arithmetic\
    \ is independent of the extension helper.\n                for (unsigned c = 0;\
    \ c < N; ++c) {\n                    auto product = m.apply(unpack(times(a, c,\
    \ f), s));\n                    assert(pack(product) == times(y, evaluate(c, b,\
    \ g), g));\n                }\n            }\n            unsigned image_size\
    \ = 0;\n            for (unsigned y = 0; y < M; ++y) {\n                image_size\
    \ += count[y] != 0;\n                auto a = p.preimage(unpack(y, t));\n    \
    \            assert(a.has_value() == (count[y] != 0));\n                if (a)\
    \ assert(evaluate(pack(*a), b, g) == y);\n                ++inverse;\n       \
    \     }\n            assert((1U << p.rank()) == image_size);\n            assert(p.is_injective()\
    \ == (image_size == N));\n            assert(p.is_surjective() == (image_size\
    \ == M));\n            auto kernel = p.kernel_basis();\n            assert(kernel.size()\
    \ == s - p.rank());\n            std::vector<int> seen(N);\n            for (unsigned\
    \ mask = 0; mask < (1U << kernel.size()); ++mask) {\n                unsigned\
    \ v = 0;\n                for (unsigned j = 0; j < kernel.size(); ++j)\n     \
    \               if ((mask >> j) & 1U) v ^= pack(kernel[j]);\n                assert(!seen[v]\
    \ && evaluate(v, b, g) == 0);\n                seen[v] = 1;\n            }\n \
    \       }\n    }\n\n    // F4 -> F16, x -> y^2+y; y itself is not in the image.\n\
    \    K src({1,1,1}), dst({1,1,0,0,1});\n    Map e(src, dst, {0,1,1,0});\n    auto\
    \ p = e.preimage_plan();\n    assert(p.rank() == 2 && !p.is_surjective());\n \
    \   assert(!p.preimage(dst.generator()) && p.preimage(e.apply(src.generator()))\
    \ == src.generator());\n    expect_invalid([&] { Map m(src, dst, {}); });\n  \
    \  expect_invalid([&] { (void)e.apply({1}); });\n    expect_invalid([&] { (void)p.preimage({1});\
    \ });\n\n    // Odd characteristic, a nontrivial basis change; map and plan own\
    \ their data.\n    using F = ModInt<3>;\n    using T = PolynomialExtensionField<F>;\n\
    \    using M = PolynomialExtensionMap<F>;\n    auto m = [] { return M(T({2,1,1}),\
    \ T({1,0,1}), {1,1}); }();\n    auto q = M(T({2,1,1}), T({1,0,1}), {1,1}).preimage_plan();\n\
    \    for (unsigned a = 0; a < 3; ++a) for (unsigned c = 0; c < 3; ++c) {\n   \
    \     T::Element v{F(a), F(c)}, w{F(a+c), F(c)};\n        assert(m.apply(v) ==\
    \ w && q.preimage(w) == v);\n    }\n    std::cout << plans << \" valid, \" <<\
    \ rejected << \" invalid maps; \"\n              << forward << \" forward, \"\
    \ << inverse << \" preimage queries\\n\";\n}\n"
  code: "#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/math/PolynomialExtensionMap.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <cstddef>\n#include <iostream>\n\
    #include <stdexcept>\n#include <vector>\n\nusing namespace eez::daily;\nusing\
    \ B = ModInt<2>;\nusing K = PolynomialExtensionField<B>;\nusing Map = PolynomialExtensionMap<B>;\n\
    \ntemplate<class Fn> void expect_invalid(Fn fn) {\n    try { fn(); } catch (const\
    \ std::invalid_argument&) { return; }\n    assert(false);\n}\n\n// Oracle: packed\
    \ binary polynomials, carry-free school multiplication, XOR division.\nunsigned\
    \ times(unsigned a, unsigned b, unsigned monic) {\n    unsigned z = 0;\n    for\
    \ (; b; a <<= 1, b >>= 1) if (b & 1) z ^= a;\n    while (std::bit_width(z) >=\
    \ std::bit_width(monic))\n        z ^= monic << (std::bit_width(z) - std::bit_width(monic));\n\
    \    return z;\n}\nunsigned evaluate(unsigned f, unsigned b, unsigned monic) {\n\
    \    unsigned z = 0;\n    for (unsigned i = std::bit_width(f); i; --i)\n     \
    \   z = times(z, b, monic) ^ ((f >> (i-1)) & 1U);\n    return z;\n}\nK::Element\
    \ unpack(unsigned a, unsigned k) {\n    K::Element v(k);\n    for (unsigned j\
    \ = 0; j < k; ++j) v[j] = (a >> j) & 1U;\n    return v;\n}\nunsigned pack(const\
    \ K::Element& v) {\n    unsigned a = 0;\n    for (unsigned j = 0; j < v.size();\
    \ ++j) a |= v[j].value() << j;\n    return a;\n}\n\nint main() {\n    // All monic\
    \ moduli of degrees 1..3, including repeated and split ones.\n    unsigned plans\
    \ = 0, rejected = 0, forward = 0, inverse = 0;\n    for (unsigned f = 2; f < 16;\
    \ ++f) for (unsigned g = 2; g < 16; ++g) {\n        unsigned s = std::bit_width(f)-1,\
    \ t = std::bit_width(g)-1;\n        unsigned N = 1U << s, M = 1U << t;\n     \
    \   K source(unpack(f, s+1)), target(unpack(g, t+1));\n        for (unsigned b\
    \ = 0; b < M; ++b) {\n            if (evaluate(f, b, g)) {\n                expect_invalid([&]\
    \ { Map m(source, target, unpack(b, t)); });\n                ++rejected;\n  \
    \              continue;\n            }\n            ++plans;\n            Map\
    \ m(source, target, unpack(b, t));\n            assert(m.source_degree() == s\
    \ && m.target_degree() == t);\n            const auto p = m.preimage_plan();\n\
    \            std::vector<unsigned> count(M);\n            for (unsigned a = 0;\
    \ a < N; ++a) {\n                unsigned y = evaluate(a, b, g);\n           \
    \     assert(pack(m.apply(unpack(a, s))) == y);\n                ++count[y]; ++forward;\n\
    \                // The packed arithmetic is independent of the extension helper.\n\
    \                for (unsigned c = 0; c < N; ++c) {\n                    auto\
    \ product = m.apply(unpack(times(a, c, f), s));\n                    assert(pack(product)\
    \ == times(y, evaluate(c, b, g), g));\n                }\n            }\n    \
    \        unsigned image_size = 0;\n            for (unsigned y = 0; y < M; ++y)\
    \ {\n                image_size += count[y] != 0;\n                auto a = p.preimage(unpack(y,\
    \ t));\n                assert(a.has_value() == (count[y] != 0));\n          \
    \      if (a) assert(evaluate(pack(*a), b, g) == y);\n                ++inverse;\n\
    \            }\n            assert((1U << p.rank()) == image_size);\n        \
    \    assert(p.is_injective() == (image_size == N));\n            assert(p.is_surjective()\
    \ == (image_size == M));\n            auto kernel = p.kernel_basis();\n      \
    \      assert(kernel.size() == s - p.rank());\n            std::vector<int> seen(N);\n\
    \            for (unsigned mask = 0; mask < (1U << kernel.size()); ++mask) {\n\
    \                unsigned v = 0;\n                for (unsigned j = 0; j < kernel.size();\
    \ ++j)\n                    if ((mask >> j) & 1U) v ^= pack(kernel[j]);\n    \
    \            assert(!seen[v] && evaluate(v, b, g) == 0);\n                seen[v]\
    \ = 1;\n            }\n        }\n    }\n\n    // F4 -> F16, x -> y^2+y; y itself\
    \ is not in the image.\n    K src({1,1,1}), dst({1,1,0,0,1});\n    Map e(src,\
    \ dst, {0,1,1,0});\n    auto p = e.preimage_plan();\n    assert(p.rank() == 2\
    \ && !p.is_surjective());\n    assert(!p.preimage(dst.generator()) && p.preimage(e.apply(src.generator()))\
    \ == src.generator());\n    expect_invalid([&] { Map m(src, dst, {}); });\n  \
    \  expect_invalid([&] { (void)e.apply({1}); });\n    expect_invalid([&] { (void)p.preimage({1});\
    \ });\n\n    // Odd characteristic, a nontrivial basis change; map and plan own\
    \ their data.\n    using F = ModInt<3>;\n    using T = PolynomialExtensionField<F>;\n\
    \    using M = PolynomialExtensionMap<F>;\n    auto m = [] { return M(T({2,1,1}),\
    \ T({1,0,1}), {1,1}); }();\n    auto q = M(T({2,1,1}), T({1,0,1}), {1,1}).preimage_plan();\n\
    \    for (unsigned a = 0; a < 3; ++a) for (unsigned c = 0; c < 3; ++c) {\n   \
    \     T::Element v{F(a), F(c)}, w{F(a+c), F(c)};\n        assert(m.apply(v) ==\
    \ w && q.preimage(w) == v);\n    }\n    std::cout << plans << \" valid, \" <<\
    \ rejected << \" invalid maps; \"\n              << forward << \" forward, \"\
    \ << inverse << \" preimage queries\\n\";\n}\n"
  dependsOn:
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/PolynomialExtensionMap.hpp
  - daily/math/PolynomialExtensionField.hpp
  - daily/linear-algebra/LinearConsistencyPlan.hpp
  isVerificationFile: false
  path: tests/polynomial_extension_map.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/polynomial_extension_map.cpp
layout: document
redirect_from:
- /library/tests/polynomial_extension_map.cpp
- /library/tests/polynomial_extension_map.cpp.html
title: tests/polynomial_extension_map.cpp
---
