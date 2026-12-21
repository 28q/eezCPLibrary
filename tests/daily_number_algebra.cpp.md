---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/DenseMatrix.hpp
    title: "\u5BC6\u884C\u5217\u306E\u7A4D\u30FB\u7D2F\u4E57"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/FieldLinearSystem.hpp
    title: "\u4F53\u4E0A\u306E\u9023\u7ACB\u4E00\u6B21\u65B9\u7A0B\u5F0F\u30FB\u968E\
      \u6570"
  - icon: ':warning:'
    path: daily/math/ChineseRemainder.hpp
    title: "\u4E2D\u56FD\u5270\u4F59\u5B9A\u7406\u30FB\u4E00\u6B21\u5408\u540C\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \n}  // namespace eez::daily\n#line 2 \"daily/math/ChineseRemainder.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/ChineseRemainder.hpp.html\n\n\
    #line 7 \"daily/math/ChineseRemainder.hpp\"\n#include <span>\n#line 9 \"daily/math/ChineseRemainder.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Congruence64 {\n    std::int64_t residue,\
    \ modulus;\n};\nstruct CRT64Result {\n    enum class Status { ok, inconsistent,\
    \ overflow };\n    Status status;\n    Congruence64 value{};\n};\n\nnamespace\
    \ crt64_detail {\ninline std::int64_t norm(std::int64_t x, std::int64_t m) {\n\
    \    x %= m;\n    return x < 0 ? x + m : x;\n}\ninline std::int64_t mul(std::int64_t\
    \ a, std::int64_t b, std::int64_t m) {\n    auto add = [m](std::int64_t x, std::int64_t\
    \ y) {\n        return x < m - y ? x + y : x - (m - y);\n    };\n    std::int64_t\
    \ r = 0;\n    for (; b; b >>= 1, a = add(a, a)) if (b & 1) r = add(r, a);\n  \
    \  return r;\n}\n}  // namespace crt64_detail\n\ninline CRT64Result chinese_remainder(Congruence64\
    \ a, Congruence64 b) {\n    using S = CRT64Result::Status;\n    using crt64_detail::norm;\n\
    \    if (a.modulus <= 0 || b.modulus <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a.residue = norm(a.residue, a.modulus);\n    b.residue = norm(b.residue,\
    \ b.modulus);\n    const auto [g, u, v] = extended_gcd(a.modulus, b.modulus);\n\
    \    const auto d = b.residue - a.residue;\n    if (d % g) return {S::inconsistent};\n\
    \    const auto q = b.modulus / g;\n    if (a.modulus > std::numeric_limits<std::int64_t>::max()\
    \ / q) return {S::overflow};\n    const auto k = crt64_detail::mul(norm(u, q),\
    \ norm(d / g, q), q);\n    return {S::ok, {a.residue + a.modulus * k, a.modulus\
    \ * q}};\n}\n\ninline CRT64Result chinese_remainder(std::span<const Congruence64>\
    \ constraints) {\n    CRT64Result r{CRT64Result::Status::ok, {0, 1}};\n    for\
    \ (auto c : constraints) {\n        r = chinese_remainder(r.value, c);\n     \
    \   if (r.status != CRT64Result::Status::ok) break;\n    }\n    return r;\n}\n\
    \ninline CRT64Result linear_congruence(std::int64_t a, std::int64_t b, std::int64_t\
    \ m) {\n    using S = CRT64Result::Status;\n    using crt64_detail::norm;\n  \
    \  if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n    a =\
    \ norm(a, m);\n    b = norm(b, m);\n    const auto [g, u, v] = extended_gcd(a,\
    \ m);\n    if (b % g) return {S::inconsistent};\n    m /= g;\n    return {S::ok,\
    \ {crt64_detail::mul(norm(u, m), b / g, m), m}};\n}\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 5 \"daily/math/ModInt.hpp\"\n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\
    \n#include <istream>\n#include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P\
    \ >= 2);\n    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n\
    \    template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/IntegerKthRoot.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\n\
    #include <bit>\n#line 7 \"daily/math/IntegerKthRoot.hpp\"\n\nnamespace eez::daily\
    \ {\n\ninline constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned\
    \ k) {\n    if (!k) throw std::invalid_argument(\"zero root exponent\");\n   \
    \ if (k == 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n\
    \    if (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n   \
    \     std::uint64_t p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n     \
    \       if (p > x / a) return false;\n            p *= a;\n        }\n       \
    \ return true;\n    };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits\
    \ - 1) / k + 1);\n    while (hi - lo > 1) {\n        const auto m = lo + (hi -\
    \ lo) / 2;\n        (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/linear-algebra/DenseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#line 7 \"daily/linear-algebra/DenseMatrix.hpp\"\
    \n#include <functional>\n#line 9 \"daily/linear-algebra/DenseMatrix.hpp\"\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass DenseMatrix {\n\
    \    std::size_t rows_, cols_;\n    std::vector<T> data_;\n\npublic:\n    DenseMatrix(std::size_t\
    \ n, std::size_t m, const T& fill = T{}) : rows_(n), cols_(m) {\n        if (m\
    \ && n > data_.max_size() / m) throw std::length_error(\"matrix too large\");\n\
    \        data_.assign(n * m, fill);\n    }\n    std::size_t rows() const { return\
    \ rows_; }\n    std::size_t cols() const { return cols_; }\n    typename std::vector<T>::reference\
    \ operator()(std::size_t i, std::size_t j) {\n        assert(i < rows_ && j <\
    \ cols_);\n        return data_[i * cols_ + j];\n    }\n    typename std::vector<T>::const_reference\
    \ operator()(std::size_t i, std::size_t j) const {\n        assert(i < rows_ &&\
    \ j < cols_);\n        return data_[i * cols_ + j];\n    }\n};\n\ntemplate<class\
    \ T, class Add = std::plus<T>, class Mul = std::multiplies<T>>\nDenseMatrix<T>\
    \ matrix_product(const DenseMatrix<T>& a, const DenseMatrix<T>& b,\n         \
    \                     T zero = T{}, Add add = {}, Mul mul = {}) {\n    if (a.cols()\
    \ != b.rows()) throw std::invalid_argument(\"matrix product dimensions\");\n \
    \   DenseMatrix<T> c(a.rows(), b.cols(), zero);\n    for (std::size_t i = 0; i\
    \ < a.rows(); ++i)\n        for (std::size_t k = 0; k < a.cols(); ++k)\n     \
    \       for (std::size_t j = 0; j < b.cols(); ++j)\n                c(i, j) =\
    \ add(c(i, j), mul(a(i, k), b(k, j)));\n    return c;\n}\n\ntemplate<class T,\
    \ class Add = std::plus<T>, class Mul = std::multiplies<T>>\nDenseMatrix<T> matrix_power(DenseMatrix<T>\
    \ a, std::uint64_t k, T zero = T{},\n                            T one = T{1},\
    \ Add add = {}, Mul mul = {}) {\n    if (a.rows() != a.cols()) throw std::invalid_argument(\"\
    matrix power needs square matrix\");\n    DenseMatrix<T> r(a.rows(), a.cols(),\
    \ zero);\n    for (std::size_t i = 0; i < r.rows(); ++i) r(i, i) = one;\n    for\
    \ (; k; k >>= 1) {\n        if (k & 1) r = matrix_product(r, a, zero, add, mul);\n\
    \        if (k > 1) a = matrix_product(a, a, zero, add, mul);\n    }\n    return\
    \ r;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/linear-algebra/FieldLinearSystem.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FieldLinearSystem.hpp.html\n\
    \n#line 5 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n#include <algorithm>\n\
    #line 10 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n#include <utility>\n\
    #line 12 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct FieldReduction {\n    DenseMatrix<T> matrix;\n\
    \    std::vector<std::size_t> pivots;\n    std::optional<T> determinant;  // Present\
    \ iff the coefficient block is square.\n};\n\ntemplate<class T>\nFieldReduction<T>\
    \ field_rref(DenseMatrix<T> a, std::size_t variables) {\n    if (variables > a.cols())\
    \ throw std::invalid_argument(\"invalid coefficient width\");\n    std::vector<std::size_t>\
    \ pivots;\n    T det{1};\n    for (std::size_t c = 0; c < variables && pivots.size()\
    \ < a.rows(); ++c) {\n        const auto r = pivots.size();\n        auto p =\
    \ r;\n        while (p < a.rows() && a(p, c) == T{}) ++p;\n        if (p == a.rows())\
    \ continue;\n        if (p != r) {\n            for (std::size_t j = c; j < a.cols();\
    \ ++j) std::swap(a(p, j), a(r, j));\n            det = T{} - det;\n        }\n\
    \        const T d = a(r, c), inv = T{1} / d;\n        det = det * d;\n      \
    \  for (std::size_t j = c; j < a.cols(); ++j) a(r, j) = a(r, j) * inv;\n     \
    \   for (std::size_t i = 0; i < a.rows(); ++i) {\n            if (i == r || a(i,\
    \ c) == T{}) continue;\n            const T f = a(i, c);\n            for (std::size_t\
    \ j = c; j < a.cols(); ++j) a(i, j) = a(i, j) - f * a(r, j);\n        }\n    \
    \    pivots.push_back(c);\n    }\n    std::optional<T> determinant;\n    if (a.rows()\
    \ == variables) determinant = pivots.size() == variables ? det : T{};\n    return\
    \ {std::move(a), std::move(pivots), determinant};\n}\n\ntemplate<class T>\nFieldReduction<T>\
    \ field_rref(DenseMatrix<T> a) {\n    auto cols = a.cols();\n    return field_rref(std::move(a),\
    \ cols);\n}\n\ntemplate<class T>\nstruct FieldSolutions {\n    std::vector<T>\
    \ particular;\n    std::vector<std::vector<T>> nullspace;\n};\n\ntemplate<class\
    \ T>\nstd::optional<FieldSolutions<T>> field_solve(const DenseMatrix<T>& a, const\
    \ std::vector<T>& b) {\n    if (b.size() != a.rows()) throw std::invalid_argument(\"\
    right-hand side size\");\n    const auto m = a.cols();\n    if (m == std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"matrix too wide\");\n    DenseMatrix<T> aug(a.rows(),\
    \ m + 1);\n    for (std::size_t i = 0; i < a.rows(); ++i) {\n        for (std::size_t\
    \ j = 0; j < m; ++j) aug(i, j) = a(i, j);\n        aug(i, m) = b[i];\n    }\n\
    \    auto r = field_rref(std::move(aug), m);\n    const auto rank = r.pivots.size();\n\
    \    for (std::size_t i = rank; i < a.rows(); ++i)\n        if (r.matrix(i, m)\
    \ != T{}) return std::nullopt;\n    FieldSolutions<T> s;\n    s.particular.resize(m);\n\
    \    for (std::size_t i = 0; i < rank; ++i) s.particular[r.pivots[i]] = r.matrix(i,\
    \ m);\n    for (std::size_t j = 0, i = 0; j < m; ++j) {\n        if (i < rank\
    \ && r.pivots[i] == j) { ++i; continue; }\n        auto& v = s.nullspace.emplace_back(m);\n\
    \        v[j] = T{1};\n        for (std::size_t p = 0; p < rank; ++p) v[r.pivots[p]]\
    \ = T{} - r.matrix(p, j);\n    }\n    return s;\n}\n\ntemplate<class T>\nstd::optional<DenseMatrix<T>>\
    \ field_inverse(const DenseMatrix<T>& a) {\n    const auto n = a.rows();\n   \
    \ if (n != a.cols()) throw std::invalid_argument(\"inverse needs square matrix\"\
    );\n    if (n > std::numeric_limits<std::size_t>::max() / 2) throw std::length_error(\"\
    matrix too wide\");\n    DenseMatrix<T> aug(n, n * 2);\n    for (std::size_t i\
    \ = 0; i < n; ++i) {\n        for (std::size_t j = 0; j < n; ++j) aug(i, j) =\
    \ a(i, j);\n        aug(i, i + n) = T{1};\n    }\n    auto r = field_rref(std::move(aug),\
    \ n);\n    if (r.pivots.size() != n) return std::nullopt;\n    DenseMatrix<T>\
    \ inv(n, n);\n    for (std::size_t i = 0; i < n; ++i)\n        for (std::size_t\
    \ j = 0; j < n; ++j) inv(i, j) = r.matrix(i, j + n);\n    return inv;\n}\n\n}\
    \  // namespace eez::daily\n#line 7 \"tests/daily_number_algebra.cpp\"\n\n#line\
    \ 11 \"tests/daily_number_algebra.cpp\"\n#include <numeric>\n#include <random>\n\
    #line 14 \"tests/daily_number_algebra.cpp\"\n\nusing namespace eez::daily;\nusing\
    \ I = std::int64_t;\nusing U = std::uint64_t;\n// Independent wide oracle for\
    \ the GCC/Clang test runners only.\nusing W = __int128_t;\nusing S = CRT64Result::Status;\n\
    \nstatic void check_congruences() {\n    auto rem = [](I x, I m) { return (x %\
    \ m + m) % m; };\n    for (I a = -12; a <= 12; ++a) for (I b = -12; b <= 12; ++b)\
    \ {\n        const auto [g,x,y] = extended_gcd(a,b);\n        assert(a*x+b*y ==\
    \ g && g == std::gcd(a,b));\n        for (I m=1; m<=12; ++m) {\n            std::vector<I>\
    \ expected;\n            for (I z=0; z<m; ++z) if (rem(a*z-b,m)==0) expected.push_back(z);\n\
    \            auto r = linear_congruence(a,b,m);\n            if (expected.empty())\
    \ assert(r.status == S::inconsistent);\n            else {\n                assert(r.status\
    \ == S::ok && r.value.residue == expected[0]);\n                assert(r.value.modulus\
    \ == m / static_cast<I>(expected.size()));\n            }\n            if (b ==\
    \ 1) assert(modular_inverse(a,m) == (expected.empty() ? std::nullopt : std::optional<I>(expected[0])));\n\
    \        }\n        for (I m=1; m<=9; ++m) for (I n=1; n<=9; ++n) {\n        \
    \    const I mod=std::lcm(m,n);\n            I want=0;\n            while (want\
    \ < mod && (rem(want-a,m) || rem(want-b,n))) ++want;\n            auto r=chinese_remainder({a,m},{b,n});\n\
    \            if (want == mod) assert(r.status == S::inconsistent);\n         \
    \   else assert(r.status == S::ok && r.value.residue == want && r.value.modulus\
    \ == mod);\n        }\n    }\n    const I max=std::numeric_limits<I>::max(), min=std::numeric_limits<I>::min();\n\
    \    assert(chinese_remainder({1,max},{1,max-1}).status == S::overflow);\n   \
    \ assert(chinese_remainder({1,max-1},{0,max-3}).status == S::inconsistent);\n\
    \    auto r=chinese_remainder({min,max},{max-1,max});\n    assert(r.status ==\
    \ S::ok && r.value.residue == max-1 && r.value.modulus == max);\n    r=chinese_remainder({-1,max/2},{-1,2});\n\
    \    assert(r.status == S::ok && r.value.modulus == max-1 && r.value.residue ==\
    \ max-2);\n    std::mt19937_64 rng(171);\n    for (int i=0;i<12000;++i) {\n  \
    \      const I a = static_cast<I>(rng() >> 1) * (i&1 ? -1 : 1);\n        const\
    \ I b = static_cast<I>(rng() >> 1) * (i&2 ? -1 : 1);\n        const auto [g,x,y]\
    \ = extended_gcd(a,b);\n        assert(g == std::gcd(a,b) && W(a)*x + W(b)*y ==\
    \ g);\n        const I m = static_cast<I>(rng() >> 1) | 1;\n        auto sol=linear_congruence(a,b,m);\n\
    \        const I d=std::gcd(a,m);\n        if (b % d) assert(sol.status == S::inconsistent);\n\
    \        else {\n            assert(sol.status == S::ok && sol.value.modulus ==\
    \ m/d);\n            assert(0 <= sol.value.residue && sol.value.residue < m/d);\n\
    \            assert((W(a)*sol.value.residue-b)%m == 0);\n        }\n    }\n}\n\
    \nstatic void check_modint_and_root() {\n    using M = ModInt<4294967291U>;\n\
    \    constexpr U p=M::modulus();\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    constexpr I min=std::numeric_limits<I>::min();\n    static_assert((M(p-1)*M(p-2)).value()\
    \ == 2);\n    static_assert((M(p-1)+M(p-2)).value() == p-3);\n    static_assert(M(max).value()\
    \ == max%p);\n    static_assert(integer_kth_root(max,2) == 4294967295U);\n   \
    \ static_assert(integer_kth_root(max,64) == 1);\n    assert((W(M(min).value())-min)%p\
    \ == 0);\n    assert(M(0).pow(0)==1 && M(17).pow(123)==M(17).pow(120)*M(17).pow(3));\n\
    \    assert((ModInt<12>(7)/5).value() == 11);\n    bool rejected=false;\n    try\
    \ { (void)ModInt<12>(6).inv(); } catch(const std::domain_error&) { rejected=true;\
    \ }\n    assert(rejected);\n    std::mt19937_64 rng(213);\n    auto pow = [](U\
    \ a,unsigned k) {\n        __uint128_t r=1;\n        for (unsigned j=0;j<k;++j)\
    \ {\n            r*=a;\n            if (r > std::numeric_limits<U>::max()) break;\n\
    \        }\n        return r;\n    };\n    for (unsigned k=1;k<=66;++k) for (int\
    \ j=0;j<400;++j) {\n        const U n=j==0 ? 0 : j==1 ? 1 : j==2 ? max : j==3\
    \ ? max-1 : j<=170 ? j-4 : rng();\n        const U a=integer_kth_root(n,k);\n\
    \        assert(pow(a,k)<=n && (a==max || pow(a+1,k)>n));\n    }\n}\n\nstatic\
    \ void check_matrix() {\n    DenseMatrix<int> u(2,0), v(0,4);\n    auto prod=matrix_product(u,v);\n\
    \    assert(prod.rows()==2 && prod.cols()==4 && prod(1,3)==0);\n    DenseMatrix<int>\
    \ g(3,3,1000);\n    g(0,1)=3;g(1,2)=4;g(0,2)=20;\n    auto minplus=matrix_power(g,2,1000,0,[](int\
    \ a,int b){return std::min(a,b);},std::plus<int>{});\n    assert(minplus(0,2)==7);\n\
    \    DenseMatrix<bool> t(2,2);\n    t(0,1)=t(1,0)=true;\n    auto r=matrix_power(t,2,false,true,std::logical_or<bool>{},std::logical_and<bool>{});\n\
    \    assert(r(0,0) && r(1,1) && !r(0,1) && !r(1,0));\n    using F=ModInt<101>;\n\
    \    DenseMatrix<F> fib(2,2);\n    fib(0,0)=fib(0,1)=fib(1,0)=1;\n    F a=0,b=1;\n\
    \    for (U i=0;i<200;++i) {\n        assert(matrix_power(fib,i)(1,0)==a);\n \
    \       F c=a+b;a=b;b=c;\n    }\n}\n\nstatic void check_field() {\n    using F=ModInt<3>;\n\
    \    for (int mat=0;mat<729;++mat) {\n        int code=mat;\n        DenseMatrix<F>\
    \ a(2,3);\n        int h[2][3]{};\n        for (int i=0;i<2;++i) for (int j=0;j<3;++j)\
    \ {\n            h[i][j]=code%3; code/=3;a(i,j)=h[i][j];\n        }\n        int\
    \ buckets[3][3]{};\n        for (int x=0;x<3;++x) for(int y=0;y<3;++y) for (int\
    \ z=0;z<3;++z)\n            ++buckets[(h[0][0]*x+h[0][1]*y+h[0][2]*z)%3][(h[1][0]*x+h[1][1]*y+h[1][2]*z)%3];\n\
    \        auto image = [&](const auto& x, int i) {return a(i,0)*x[0]+a(i,1)*x[1]+a(i,2)*x[2];\
    \ };\n        for(int u=0;u<3;++u) for(int v=0;v<3;++v) {\n            auto sol=field_solve(a,std::vector<F>{u,v});\n\
    \            assert(bool(sol)==(buckets[u][v]!=0));\n            if(!sol) continue;\n\
    \            assert(image(sol->particular,0)==u && image(sol->particular,1)==v);\n\
    \            int count=1;\n            for(auto& x:sol->nullspace) {\n       \
    \         assert(image(x,0)==0 && image(x,1)==0);\n                count*=3;\n\
    \            }\n            assert(count==buckets[u][v]);\n        }\n    }\n\
    \    for (int i=0;i<81;++i) {\n        DenseMatrix<F> a(2,2);\n        for (int\
    \ j=0,p=i;j<4;++j,p/=3) a(j/2,j%2)=p%3;\n        const F d=a(0,0)*a(1,1)-a(1,0)*a(0,1);\n\
    \        assert(field_rref(a).determinant == d);\n        auto inv=field_inverse(a);\n\
    \        assert(bool(inv)==(d != 0));\n        if (inv) {\n            auto prod=matrix_product(a,*inv);\n\
    \            for (int j=0;j<4;++j) assert(prod(j/2,j%2) == (j%3==0));\n      \
    \  }\n    }\n    assert(field_rref(DenseMatrix<F>(0,0)).determinant==1);\n   \
    \ assert(field_solve(DenseMatrix<F>(0,3),{})->nullspace.size()==3);\n    assert(!field_solve(DenseMatrix<F>(1,0),{1}));\n\
    }\n\nint main() {\n    check_congruences();\n    check_modint_and_root();\n  \
    \  check_matrix();\n    check_field();\n}\n"
  code: "#include \"../daily/math/ExtendedGcd.hpp\"\n#include \"../daily/math/ChineseRemainder.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/math/IntegerKthRoot.hpp\"\
    \n#include \"../daily/linear-algebra/DenseMatrix.hpp\"\n#include \"../daily/linear-algebra/FieldLinearSystem.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <vector>\n\nusing namespace eez::daily;\nusing I =\
    \ std::int64_t;\nusing U = std::uint64_t;\n// Independent wide oracle for the\
    \ GCC/Clang test runners only.\nusing W = __int128_t;\nusing S = CRT64Result::Status;\n\
    \nstatic void check_congruences() {\n    auto rem = [](I x, I m) { return (x %\
    \ m + m) % m; };\n    for (I a = -12; a <= 12; ++a) for (I b = -12; b <= 12; ++b)\
    \ {\n        const auto [g,x,y] = extended_gcd(a,b);\n        assert(a*x+b*y ==\
    \ g && g == std::gcd(a,b));\n        for (I m=1; m<=12; ++m) {\n            std::vector<I>\
    \ expected;\n            for (I z=0; z<m; ++z) if (rem(a*z-b,m)==0) expected.push_back(z);\n\
    \            auto r = linear_congruence(a,b,m);\n            if (expected.empty())\
    \ assert(r.status == S::inconsistent);\n            else {\n                assert(r.status\
    \ == S::ok && r.value.residue == expected[0]);\n                assert(r.value.modulus\
    \ == m / static_cast<I>(expected.size()));\n            }\n            if (b ==\
    \ 1) assert(modular_inverse(a,m) == (expected.empty() ? std::nullopt : std::optional<I>(expected[0])));\n\
    \        }\n        for (I m=1; m<=9; ++m) for (I n=1; n<=9; ++n) {\n        \
    \    const I mod=std::lcm(m,n);\n            I want=0;\n            while (want\
    \ < mod && (rem(want-a,m) || rem(want-b,n))) ++want;\n            auto r=chinese_remainder({a,m},{b,n});\n\
    \            if (want == mod) assert(r.status == S::inconsistent);\n         \
    \   else assert(r.status == S::ok && r.value.residue == want && r.value.modulus\
    \ == mod);\n        }\n    }\n    const I max=std::numeric_limits<I>::max(), min=std::numeric_limits<I>::min();\n\
    \    assert(chinese_remainder({1,max},{1,max-1}).status == S::overflow);\n   \
    \ assert(chinese_remainder({1,max-1},{0,max-3}).status == S::inconsistent);\n\
    \    auto r=chinese_remainder({min,max},{max-1,max});\n    assert(r.status ==\
    \ S::ok && r.value.residue == max-1 && r.value.modulus == max);\n    r=chinese_remainder({-1,max/2},{-1,2});\n\
    \    assert(r.status == S::ok && r.value.modulus == max-1 && r.value.residue ==\
    \ max-2);\n    std::mt19937_64 rng(171);\n    for (int i=0;i<12000;++i) {\n  \
    \      const I a = static_cast<I>(rng() >> 1) * (i&1 ? -1 : 1);\n        const\
    \ I b = static_cast<I>(rng() >> 1) * (i&2 ? -1 : 1);\n        const auto [g,x,y]\
    \ = extended_gcd(a,b);\n        assert(g == std::gcd(a,b) && W(a)*x + W(b)*y ==\
    \ g);\n        const I m = static_cast<I>(rng() >> 1) | 1;\n        auto sol=linear_congruence(a,b,m);\n\
    \        const I d=std::gcd(a,m);\n        if (b % d) assert(sol.status == S::inconsistent);\n\
    \        else {\n            assert(sol.status == S::ok && sol.value.modulus ==\
    \ m/d);\n            assert(0 <= sol.value.residue && sol.value.residue < m/d);\n\
    \            assert((W(a)*sol.value.residue-b)%m == 0);\n        }\n    }\n}\n\
    \nstatic void check_modint_and_root() {\n    using M = ModInt<4294967291U>;\n\
    \    constexpr U p=M::modulus();\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    constexpr I min=std::numeric_limits<I>::min();\n    static_assert((M(p-1)*M(p-2)).value()\
    \ == 2);\n    static_assert((M(p-1)+M(p-2)).value() == p-3);\n    static_assert(M(max).value()\
    \ == max%p);\n    static_assert(integer_kth_root(max,2) == 4294967295U);\n   \
    \ static_assert(integer_kth_root(max,64) == 1);\n    assert((W(M(min).value())-min)%p\
    \ == 0);\n    assert(M(0).pow(0)==1 && M(17).pow(123)==M(17).pow(120)*M(17).pow(3));\n\
    \    assert((ModInt<12>(7)/5).value() == 11);\n    bool rejected=false;\n    try\
    \ { (void)ModInt<12>(6).inv(); } catch(const std::domain_error&) { rejected=true;\
    \ }\n    assert(rejected);\n    std::mt19937_64 rng(213);\n    auto pow = [](U\
    \ a,unsigned k) {\n        __uint128_t r=1;\n        for (unsigned j=0;j<k;++j)\
    \ {\n            r*=a;\n            if (r > std::numeric_limits<U>::max()) break;\n\
    \        }\n        return r;\n    };\n    for (unsigned k=1;k<=66;++k) for (int\
    \ j=0;j<400;++j) {\n        const U n=j==0 ? 0 : j==1 ? 1 : j==2 ? max : j==3\
    \ ? max-1 : j<=170 ? j-4 : rng();\n        const U a=integer_kth_root(n,k);\n\
    \        assert(pow(a,k)<=n && (a==max || pow(a+1,k)>n));\n    }\n}\n\nstatic\
    \ void check_matrix() {\n    DenseMatrix<int> u(2,0), v(0,4);\n    auto prod=matrix_product(u,v);\n\
    \    assert(prod.rows()==2 && prod.cols()==4 && prod(1,3)==0);\n    DenseMatrix<int>\
    \ g(3,3,1000);\n    g(0,1)=3;g(1,2)=4;g(0,2)=20;\n    auto minplus=matrix_power(g,2,1000,0,[](int\
    \ a,int b){return std::min(a,b);},std::plus<int>{});\n    assert(minplus(0,2)==7);\n\
    \    DenseMatrix<bool> t(2,2);\n    t(0,1)=t(1,0)=true;\n    auto r=matrix_power(t,2,false,true,std::logical_or<bool>{},std::logical_and<bool>{});\n\
    \    assert(r(0,0) && r(1,1) && !r(0,1) && !r(1,0));\n    using F=ModInt<101>;\n\
    \    DenseMatrix<F> fib(2,2);\n    fib(0,0)=fib(0,1)=fib(1,0)=1;\n    F a=0,b=1;\n\
    \    for (U i=0;i<200;++i) {\n        assert(matrix_power(fib,i)(1,0)==a);\n \
    \       F c=a+b;a=b;b=c;\n    }\n}\n\nstatic void check_field() {\n    using F=ModInt<3>;\n\
    \    for (int mat=0;mat<729;++mat) {\n        int code=mat;\n        DenseMatrix<F>\
    \ a(2,3);\n        int h[2][3]{};\n        for (int i=0;i<2;++i) for (int j=0;j<3;++j)\
    \ {\n            h[i][j]=code%3; code/=3;a(i,j)=h[i][j];\n        }\n        int\
    \ buckets[3][3]{};\n        for (int x=0;x<3;++x) for(int y=0;y<3;++y) for (int\
    \ z=0;z<3;++z)\n            ++buckets[(h[0][0]*x+h[0][1]*y+h[0][2]*z)%3][(h[1][0]*x+h[1][1]*y+h[1][2]*z)%3];\n\
    \        auto image = [&](const auto& x, int i) {return a(i,0)*x[0]+a(i,1)*x[1]+a(i,2)*x[2];\
    \ };\n        for(int u=0;u<3;++u) for(int v=0;v<3;++v) {\n            auto sol=field_solve(a,std::vector<F>{u,v});\n\
    \            assert(bool(sol)==(buckets[u][v]!=0));\n            if(!sol) continue;\n\
    \            assert(image(sol->particular,0)==u && image(sol->particular,1)==v);\n\
    \            int count=1;\n            for(auto& x:sol->nullspace) {\n       \
    \         assert(image(x,0)==0 && image(x,1)==0);\n                count*=3;\n\
    \            }\n            assert(count==buckets[u][v]);\n        }\n    }\n\
    \    for (int i=0;i<81;++i) {\n        DenseMatrix<F> a(2,2);\n        for (int\
    \ j=0,p=i;j<4;++j,p/=3) a(j/2,j%2)=p%3;\n        const F d=a(0,0)*a(1,1)-a(1,0)*a(0,1);\n\
    \        assert(field_rref(a).determinant == d);\n        auto inv=field_inverse(a);\n\
    \        assert(bool(inv)==(d != 0));\n        if (inv) {\n            auto prod=matrix_product(a,*inv);\n\
    \            for (int j=0;j<4;++j) assert(prod(j/2,j%2) == (j%3==0));\n      \
    \  }\n    }\n    assert(field_rref(DenseMatrix<F>(0,0)).determinant==1);\n   \
    \ assert(field_solve(DenseMatrix<F>(0,3),{})->nullspace.size()==3);\n    assert(!field_solve(DenseMatrix<F>(1,0),{1}));\n\
    }\n\nint main() {\n    check_congruences();\n    check_modint_and_root();\n  \
    \  check_matrix();\n    check_field();\n}\n"
  dependsOn:
  - daily/math/ExtendedGcd.hpp
  - daily/math/ChineseRemainder.hpp
  - daily/math/ModInt.hpp
  - daily/math/IntegerKthRoot.hpp
  - daily/linear-algebra/DenseMatrix.hpp
  - daily/linear-algebra/FieldLinearSystem.hpp
  isVerificationFile: false
  path: tests/daily_number_algebra.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_number_algebra.cpp
layout: document
redirect_from:
- /library/tests/daily_number_algebra.cpp
- /library/tests/daily_number_algebra.cpp.html
title: tests/daily_number_algebra.cpp
---
