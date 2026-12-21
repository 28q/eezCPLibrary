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
    PROBLEM: https://judge.yosupo.jp/problem/system_of_linear_equations
    links:
    - https://judge.yosupo.jp/problem/system_of_linear_equations
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/system_of_linear_equations\"\
    \n#line 2 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FieldLinearSystem.hpp.html\n\
    \n#line 2 \"daily/linear-algebra/DenseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html\n\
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
    \ eez::daily\n#line 5 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n#include\
    \ <algorithm>\n#line 7 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n#include\
    \ <limits>\n#include <optional>\n#line 10 \"daily/linear-algebra/FieldLinearSystem.hpp\"\
    \n#include <utility>\n#line 12 \"daily/linear-algebra/FieldLinearSystem.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct FieldReduction {\n    DenseMatrix<T>\
    \ matrix;\n    std::vector<std::size_t> pivots;\n    std::optional<T> determinant;\
    \  // Present iff the coefficient block is square.\n};\n\ntemplate<class T>\n\
    FieldReduction<T> field_rref(DenseMatrix<T> a, std::size_t variables) {\n    if\
    \ (variables > a.cols()) throw std::invalid_argument(\"invalid coefficient width\"\
    );\n    std::vector<std::size_t> pivots;\n    T det{1};\n    for (std::size_t\
    \ c = 0; c < variables && pivots.size() < a.rows(); ++c) {\n        const auto\
    \ r = pivots.size();\n        auto p = r;\n        while (p < a.rows() && a(p,\
    \ c) == T{}) ++p;\n        if (p == a.rows()) continue;\n        if (p != r) {\n\
    \            for (std::size_t j = c; j < a.cols(); ++j) std::swap(a(p, j), a(r,\
    \ j));\n            det = T{} - det;\n        }\n        const T d = a(r, c),\
    \ inv = T{1} / d;\n        det = det * d;\n        for (std::size_t j = c; j <\
    \ a.cols(); ++j) a(r, j) = a(r, j) * inv;\n        for (std::size_t i = 0; i <\
    \ a.rows(); ++i) {\n            if (i == r || a(i, c) == T{}) continue;\n    \
    \        const T f = a(i, c);\n            for (std::size_t j = c; j < a.cols();\
    \ ++j) a(i, j) = a(i, j) - f * a(r, j);\n        }\n        pivots.push_back(c);\n\
    \    }\n    std::optional<T> determinant;\n    if (a.rows() == variables) determinant\
    \ = pivots.size() == variables ? det : T{};\n    return {std::move(a), std::move(pivots),\
    \ determinant};\n}\n\ntemplate<class T>\nFieldReduction<T> field_rref(DenseMatrix<T>\
    \ a) {\n    auto cols = a.cols();\n    return field_rref(std::move(a), cols);\n\
    }\n\ntemplate<class T>\nstruct FieldSolutions {\n    std::vector<T> particular;\n\
    \    std::vector<std::vector<T>> nullspace;\n};\n\ntemplate<class T>\nstd::optional<FieldSolutions<T>>\
    \ field_solve(const DenseMatrix<T>& a, const std::vector<T>& b) {\n    if (b.size()\
    \ != a.rows()) throw std::invalid_argument(\"right-hand side size\");\n    const\
    \ auto m = a.cols();\n    if (m == std::numeric_limits<std::size_t>::max()) throw\
    \ std::length_error(\"matrix too wide\");\n    DenseMatrix<T> aug(a.rows(), m\
    \ + 1);\n    for (std::size_t i = 0; i < a.rows(); ++i) {\n        for (std::size_t\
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
    \  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp\"\
    \n#include <iostream>\nint main() {\n    std::ios::sync_with_stdio(false);\n \
    \   std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin >> n >> m)) return\
    \ 0;\n    using M = eez::daily::ModInt<998244353>;\n    eez::daily::DenseMatrix<M>\
    \ a(n,m);\n    std::vector<M> b(n);\n    for(int i=0;i<n;++i) for(int j=0;j<m;++j)\
    \ std::cin >> a(i,j);\n    for(auto& x:b) std::cin >> x;\n    auto s=eez::daily::field_solve(a,b);\n\
    \    if(!s) { std::cout << \"-1\\n\";return 0; }\n    std::cout << s->nullspace.size()\
    \ << '\\n';\n    auto print=[](const std::vector<M>& w) {\n        for(std::size_t\
    \ j=0;j<w.size();++j) std::cout << (j ? \" \" : \"\") << w[j];\n        std::cout\
    \ << '\\n';\n    };\n    print(s->particular);\n    for(const auto& v:s->nullspace)\
    \ print(v);\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/system_of_linear_equations\"\
    \n#include \"../../daily/linear-algebra/FieldLinearSystem.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <iostream>\nint main() {\n    std::ios::sync_with_stdio(false);\n \
    \   std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin >> n >> m)) return\
    \ 0;\n    using M = eez::daily::ModInt<998244353>;\n    eez::daily::DenseMatrix<M>\
    \ a(n,m);\n    std::vector<M> b(n);\n    for(int i=0;i<n;++i) for(int j=0;j<m;++j)\
    \ std::cin >> a(i,j);\n    for(auto& x:b) std::cin >> x;\n    auto s=eez::daily::field_solve(a,b);\n\
    \    if(!s) { std::cout << \"-1\\n\";return 0; }\n    std::cout << s->nullspace.size()\
    \ << '\\n';\n    auto print=[](const std::vector<M>& w) {\n        for(std::size_t\
    \ j=0;j<w.size();++j) std::cout << (j ? \" \" : \"\") << w[j];\n        std::cout\
    \ << '\\n';\n    };\n    print(s->particular);\n    for(const auto& v:s->nullspace)\
    \ print(v);\n}\n"
  dependsOn:
  - daily/linear-algebra/FieldLinearSystem.hpp
  - daily/linear-algebra/DenseMatrix.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp.html
title: verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
---
