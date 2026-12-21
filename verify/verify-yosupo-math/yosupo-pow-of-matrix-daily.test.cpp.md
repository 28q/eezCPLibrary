---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/DenseMatrix.hpp
    title: "\u5BC6\u884C\u5217\u306E\u7A4D\u30FB\u7D2F\u4E57"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/pow_of_matrix
    links:
    - https://judge.yosupo.jp/problem/pow_of_matrix
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/pow_of_matrix\"\n#line 2 \"\
    daily/linear-algebra/DenseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass DenseMatrix {\n    std::size_t rows_, cols_;\n    std::vector<T> data_;\n\
    \npublic:\n    DenseMatrix(std::size_t n, std::size_t m, const T& fill = T{})\
    \ : rows_(n), cols_(m) {\n        if (m && n > data_.max_size() / m) throw std::length_error(\"\
    matrix too large\");\n        data_.assign(n * m, fill);\n    }\n    std::size_t\
    \ rows() const { return rows_; }\n    std::size_t cols() const { return cols_;\
    \ }\n    typename std::vector<T>::reference operator()(std::size_t i, std::size_t\
    \ j) {\n        assert(i < rows_ && j < cols_);\n        return data_[i * cols_\
    \ + j];\n    }\n    typename std::vector<T>::const_reference operator()(std::size_t\
    \ i, std::size_t j) const {\n        assert(i < rows_ && j < cols_);\n       \
    \ return data_[i * cols_ + j];\n    }\n};\n\ntemplate<class T, class Add = std::plus<T>,\
    \ class Mul = std::multiplies<T>>\nDenseMatrix<T> matrix_product(const DenseMatrix<T>&\
    \ a, const DenseMatrix<T>& b,\n                              T zero = T{}, Add\
    \ add = {}, Mul mul = {}) {\n    if (a.cols() != b.rows()) throw std::invalid_argument(\"\
    matrix product dimensions\");\n    DenseMatrix<T> c(a.rows(), b.cols(), zero);\n\
    \    for (std::size_t i = 0; i < a.rows(); ++i)\n        for (std::size_t k =\
    \ 0; k < a.cols(); ++k)\n            for (std::size_t j = 0; j < b.cols(); ++j)\n\
    \                c(i, j) = add(c(i, j), mul(a(i, k), b(k, j)));\n    return c;\n\
    }\n\ntemplate<class T, class Add = std::plus<T>, class Mul = std::multiplies<T>>\n\
    DenseMatrix<T> matrix_power(DenseMatrix<T> a, std::uint64_t k, T zero = T{},\n\
    \                            T one = T{1}, Add add = {}, Mul mul = {}) {\n   \
    \ if (a.rows() != a.cols()) throw std::invalid_argument(\"matrix power needs square\
    \ matrix\");\n    DenseMatrix<T> r(a.rows(), a.cols(), zero);\n    for (std::size_t\
    \ i = 0; i < r.rows(); ++i) r(i, i) = one;\n    for (; k; k >>= 1) {\n       \
    \ if (k & 1) r = matrix_product(r, a, zero, add, mul);\n        if (k > 1) a =\
    \ matrix_product(a, a, zero, add, mul);\n    }\n    return r;\n}\n\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 5 \"daily/math/ExtendedGcd.hpp\"\n#include <limits>\n#include <optional>\n\
    #line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp\"\
    \n#include <iostream>\n#include <utility>\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    std::uint64_t k;\n    if (!(std::cin\
    \ >> n >> k)) return 0;\n    using M = eez::daily::ModInt<998244353>;\n    eez::daily::DenseMatrix<M>\
    \ a(n,n);\n    for(int i=0;i<n;++i) for(int j=0;j<n;++j) std::cin >> a(i,j);\n\
    \    auto r=eez::daily::matrix_power(std::move(a),k);\n    for(int i=0;i<n;++i)\
    \ for(int j=0;j<n;++j) std::cout << r(i,j) << (j+1==n ? '\\n' : ' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/pow_of_matrix\"\n#include\
    \ \"../../daily/linear-algebra/DenseMatrix.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <iostream>\n#include <utility>\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    std::uint64_t k;\n    if (!(std::cin\
    \ >> n >> k)) return 0;\n    using M = eez::daily::ModInt<998244353>;\n    eez::daily::DenseMatrix<M>\
    \ a(n,n);\n    for(int i=0;i<n;++i) for(int j=0;j<n;++j) std::cin >> a(i,j);\n\
    \    auto r=eez::daily::matrix_power(std::move(a),k);\n    for(int i=0;i<n;++i)\
    \ for(int j=0;j<n;++j) std::cout << r(i,j) << (j+1==n ? '\\n' : ' ');\n}\n"
  dependsOn:
  - daily/linear-algebra/DenseMatrix.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp.html
title: verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
---
