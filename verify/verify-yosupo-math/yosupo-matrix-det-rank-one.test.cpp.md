---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/RankOneMatrix.hpp
    title: "\u30E9\u30F3\u30AF 1 \u66F4\u65B0\u4ED8\u304D\u884C\u5217\u306E\u968E\u6570\
      \u30FB\u884C\u5217\u5F0F\u30FB\u9023\u7ACB\u65B9\u7A0B\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/matrix_det
    links:
    - https://judge.yosupo.jp/problem/matrix_det
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/matrix_det\"\n\n#line 2 \"\
    daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 2 \"fast/linear-algebra/RankOneMatrix.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/linear-algebra/RankOneMatrix.hpp.html\n\
    #line 4 \"fast/linear-algebra/RankOneMatrix.hpp\"\n#include <limits>\n#include\
    \ <optional>\n#line 7 \"fast/linear-algebra/RankOneMatrix.hpp\"\n#include <type_traits>\n\
    #include <utility>\n#line 10 \"fast/linear-algebra/RankOneMatrix.hpp\"\n\nnamespace\
    \ eez::fast {\n// Over a commutative field F. The characteristic may be two.\n\
    // Invariants: L A R^T = diag(I_rank, 0), factor = 1 / (det L det R).\ntemplate<class\
    \ F>\nclass RankOneMatrix {\n    static_assert(!std::is_same_v<F, bool>, \"use\
    \ an exact field type, not bool\");\npublic:\n    using Row = std::vector<F>;\n\
    \    using Matrix = std::vector<Row>;\n\nprivate:\n    int n, r = 0;\n    Matrix\
    \ L, R;\n    F factor = F(1);\n\n    static int checked(std::size_t z) {\n   \
    \     if (z > std::size_t(std::numeric_limits<int>::max()))\n            throw\
    \ std::length_error(\"matrix dimension too large\");\n        return static_cast<int>(z);\n\
    \    }\n    void check(int i) const {\n        if (i < 0 || i >= n) throw std::out_of_range(\"\
    matrix index\");\n    }\n    void check(const Row& v) const {\n        if (v.size()\
    \ != std::size_t(n)) throw std::invalid_argument(\"matrix dimension mismatch\"\
    );\n    }\n    static void scale(Row& a, F c) {\n        for (auto& v : a) v =\
    \ v*c;\n    }\n    void subtract(Row& a, const Row& b, F c) const {\n        if\
    \ (c == F(0)) return;\n        for (int i = 0; i < n; ++i) a[i] = a[i]-c*b[i];\n\
    \    }\n    Row times(const Matrix& a, const Row& b) const {\n        Row x(n,F(0));\n\
    \        for (int i = 0; i < n; ++i)\n            for (int j = 0; j < n; ++j)\
    \ x[i] = x[i]+a[i][j]*b[j];\n        return x;\n    }\n    int nonzero(const Row&\
    \ a, int i) const {\n        while (i < n && a[i] == F(0)) ++i;\n        return\
    \ i;\n    }\n    void swap_pivot(Matrix& A, int t) {\n        if (t == r) return;\n\
    \        std::swap(A[r],A[t]);\n        factor = F(0)-factor;\n    }\n    // Given\
    \ x[t] != 0 in the zero tail, isolate x*y^T on row t.\n    void isolate(Matrix&\
    \ A, const Row& x, int t, int start) {\n        factor = factor*x[t];\n      \
    \  scale(A[t],x[t].inv());\n        for (int i = start; i < n; ++i) if (i != t)\
    \ subtract(A[i],A[t],x[i]);\n    }\n    void update(const Row& x, const Row& y)\
    \ {\n        const int a = nonzero(x,r), b = nonzero(y,r);\n        if (a < n)\
    \ {\n            isolate(L,x,a,0);\n            for (int i = 0; i < r; ++i) subtract(L[a],L[i],y[i]);\n\
    \            if (b < n) {\n                isolate(R,y,b,r);\n               \
    \ swap_pivot(L,a);\n                swap_pivot(R,b);\n                ++r;\n \
    \           }\n            return;\n        }\n        if (b < n) {\n        \
    \    isolate(R,y,b,0);\n            for (int i = 0; i < r; ++i) subtract(R[b],R[i],x[i]);\n\
    \            return;\n        }\n        // Both vectors are supported on the\
    \ leading identity block.\n        const int h = nonzero(x,0);\n        if (h\
    \ == n) return;\n        F d(1);\n        for (int i = 0; i < r; ++i) d = d+y[i]*x[i];\n\
    \        if (!(d == F(0))) {\n            // Left multiplication by I - x*y^T\
    \ / d restores the identity.\n            Row z(n,F(0));\n            for (int\
    \ i = 0; i < r; ++i) subtract(z,L[i],F(0)-y[i]);\n            const F inv = d.inv();\n\
    \            for (int i = 0; i < r; ++i) subtract(L[i],z,x[i]*inv);\n        \
    \    factor = factor*d;\n            return;\n        }\n        // Singular transition.\
    \ Conjugate the head so x becomes e_h.\n        // The modified diagonal entry\
    \ is then 1 + y^T*x = 0.\n        scale(L[h],x[h].inv());\n        scale(R[h],x[h]);\n\
    \        for (int i = 0; i < r; ++i) if (i != h) {\n            subtract(L[i],L[h],x[i]);\n\
    \            subtract(R[h],R[i],F(0)-x[i]);\n        }\n        for (int i = 0;\
    \ i < r; ++i) if (i != h) subtract(L[h],L[i],y[i]);\n        --r;\n        swap_pivot(L,h);\n\
    \        swap_pivot(R,h);\n    }\n\npublic:\n    explicit RankOneMatrix(int size)\
    \ : n(size) {\n        if (n < 0) throw std::invalid_argument(\"negative dimension\"\
    );\n        L.assign(n,Row(n,F(0)));\n        for (int i = 0; i < n; ++i) L[i][i]\
    \ = F(1);\n        R = L;\n    }\n    explicit RankOneMatrix(const Matrix& A)\
    \ : RankOneMatrix(checked(A.size())) {\n        for (const auto& row : A) check(row);\n\
    \        for (int i = 0; i < n; ++i) {\n            Row x(n,F(0));\n         \
    \   for (int t = 0; t < n; ++t) x[t] = L[t][i];\n            update(x,times(R,A[i]));\n\
    \        }\n    }\n    int rank() const { return r; }\n    F determinant() const\
    \ { return r == n ? factor : F(0); }\n    void add(int i, int j, F delta) {\n\
    \        check(i);\n        check(j);\n        if (delta == F(0)) return;\n  \
    \      Row x(n,F(0)), y(n,F(0));\n        for (int t = 0; t < n; ++t) {\n    \
    \        x[t] = L[t][i]*delta;\n            y[t] = R[t][j];\n        }\n     \
    \   update(x,y);\n    }\n    void add_outer(const Row& u, const Row& v) {\n  \
    \      check(u);\n        check(v);\n        update(times(L,u),times(R,v));\n\
    \    }\n    std::optional<Row> solve(const Row& b) const {\n        check(b);\n\
    \        const auto y = times(L,b);\n        if (nonzero(y,r) != n) return std::nullopt;\n\
    \        Row x(n,F(0));\n        for (int i = 0; i < r; ++i) subtract(x,R[i],F(0)-y[i]);\n\
    \        return x;\n    }\n    std::optional<Row> kernel_vector() const {\n  \
    \      if (r == n) return std::nullopt;\n        return R[r];\n    }\n    std::optional<F>\
    \ inverse_entry(int i, int j) const {\n        check(i);\n        check(j);\n\
    \        if (r != n) return std::nullopt;\n        F value(0);\n        for (int\
    \ t = 0; t < n; ++t) value = value+R[t][i]*L[t][j];\n        return value;\n \
    \   }\n};\n} // namespace eez::fast\n#line 5 \"verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin >> n)) return 0;\n\
    \    using F = eez::daily::ntt998::mint;\n    using A = eez::fast::RankOneMatrix<F>;\n\
    \    A::Matrix matrix(n, A::Row(n));\n    for (auto& row : matrix) for (auto&\
    \ entry : row) {\n        int value;\n        std::cin >> value;\n        entry\
    \ = value;\n    }\n    std::cout << A(matrix).determinant().val() << '\\n';\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/matrix_det\"\n\n#include\
    \ \"../../daily/convolution/ntt998.hpp\"\n#include \"../../fast/linear-algebra/RankOneMatrix.hpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin >> n)) return 0;\n\
    \    using F = eez::daily::ntt998::mint;\n    using A = eez::fast::RankOneMatrix<F>;\n\
    \    A::Matrix matrix(n, A::Row(n));\n    for (auto& row : matrix) for (auto&\
    \ entry : row) {\n        int value;\n        std::cin >> value;\n        entry\
    \ = value;\n    }\n    std::cout << A(matrix).determinant().val() << '\\n';\n\
    }\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - fast/linear-algebra/RankOneMatrix.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp.html
title: verify/verify-yosupo-math/yosupo-matrix-det-rank-one.test.cpp
---
