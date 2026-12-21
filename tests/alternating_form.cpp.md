---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/AlternatingForm.hpp
    title: "\u4EA4\u4EE3\u5F62\u5F0F\u306E\u6A19\u6E96\u5F62\u30FB\u30E9\u30F3\u30AF\
      \u30FB\u30D1\u30D5\u30A3\u30A2\u30F3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/AlternatingForm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AlternatingForm.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct AlternatingForm {\n    T pfaffian;\n    std::vector<T>\
    \ pivots;\n    std::optional<std::vector<T>> basis; // Row-major Q, columns are\
    \ the new basis.\n    std::size_t rank() const { return 2 * pivots.size(); }\n\
    };\n\ntemplate<class T, class Inverse>\nAlternatingForm<T> reduce_alternating_form(\n\
    \    std::size_t n, std::span<const T> matrix, const T& zero, const T& one,\n\
    \    Inverse inverse, bool with_basis = false) {\n    using Size = std::size_t;\n\
    \    if ((n && n > std::numeric_limits<Size>::max() / n) || matrix.size() != n\
    \ * n)\n        throw std::invalid_argument(\"alternating form needs a square\
    \ row-major matrix\");\n    for (Size i = 0; i < n; ++i) {\n        if (!(matrix[i\
    \ * n + i] == zero)) throw std::invalid_argument(\"nonzero alternating diagonal\"\
    );\n        for (Size j = i + 1; j < n; ++j)\n            if (!(matrix[j * n +\
    \ i] == zero - matrix[i * n + j]))\n                throw std::invalid_argument(\"\
    alternating entries are not negatives across the diagonal\");\n    }\n    AlternatingForm<T>\
    \ result{one, {}, std::nullopt};\n    if (with_basis) {\n        result.basis.emplace(n\
    \ * n, zero);\n        for (Size i = 0; i < n; ++i) (*result.basis)[i * n + i]\
    \ = one;\n    }\n    std::vector<T> a(matrix.begin(), matrix.end()), u(n, zero),\
    \ v(n, zero);\n    if (n % 2) result.pfaffian = zero;\n    const auto permute\
    \ = [&](Size x, Size y) {\n        if (x == y) return;\n        for (Size j =\
    \ 0; j < n; ++j) std::swap(a[x * n + j], a[y * n + j]);\n        for (Size i =\
    \ 0; i < n; ++i) std::swap(a[i * n + x], a[i * n + y]);\n        if (result.basis)\n\
    \            for (Size i = 0; i < n; ++i)\n                std::swap((*result.basis)[i\
    \ * n + x], (*result.basis)[i * n + y]);\n        result.pfaffian = zero - result.pfaffian;\n\
    \    };\n    for (Size k = 0; k + 1 < n; k += 2) {\n        Size x = k, y = n;\n\
    \        for (; x + 1 < n; ++x) {\n            y = x + 1;\n            while (y\
    \ < n && a[x * n + y] == zero) ++y;\n            if (y < n) break;\n        }\n\
    \        if (y == n) break;\n        permute(k, x);\n        permute(k + 1, y);\n\
    \        const T pivot = a[k * n + k + 1], inv = inverse(pivot);\n        result.pivots.push_back(pivot);\n\
    \        result.pfaffian = result.pfaffian * pivot;\n        for (Size j = k +\
    \ 2; j < n; ++j) {\n            u[j] = a[k * n + j] * inv;\n            v[j] =\
    \ a[(k + 1) * n + j] * inv;\n        }\n        if (result.basis) {\n        \
    \    auto& q = *result.basis;\n            for (Size i = 0; i < n; ++i)\n    \
    \            for (Size j = k + 2; j < n; ++j)\n                    q[i * n + j]\
    \ = q[i * n + j] + q[i * n + k] * v[j] - q[i * n + k + 1] * u[j];\n        }\n\
    \        for (Size i = k + 2; i < n; ++i)\n            for (Size j = i + 1; j\
    \ < n; ++j) {\n                const T value = a[i * n + j] + v[i] * a[k * n +\
    \ j] - u[i] * a[(k + 1) * n + j];\n                a[i * n + j] = value;\n   \
    \             a[j * n + i] = zero - value;\n            }\n        // Earlier\
    \ rows are never read again by a pivot or Schur update.\n    }\n    if (result.rank()\
    \ != n) result.pfaffian = zero;\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"tests/alternating_form.cpp\"\n#include <algorithm>\n#include <cassert>\n\
    #line 5 \"tests/alternating_form.cpp\"\n#include <iostream>\n#line 7 \"tests/alternating_form.cpp\"\
    \n#include <random>\n#line 10 \"tests/alternating_form.cpp\"\n\nusing eez::daily::reduce_alternating_form;\n\
    \ntemplate<int P>\nstruct F {\n    int x;\n    explicit F(int v) : x((v % P +\
    \ P) % P) {}\n    friend F operator+(F a, F b) { return F(a.x + b.x); }\n    friend\
    \ F operator-(F a, F b) { return F(a.x - b.x); }\n    friend F operator*(F a,\
    \ F b) { return F(a.x * b.x); }\n    friend bool operator==(F, F) = default;\n\
    \    F inv() const {\n        for (int j = 1; j < P; ++j) if (x * j % P == 1)\
    \ return F(j);\n        throw std::domain_error(\"not a nonzero field element\"\
    );\n    }\n};\n\ntemplate<class M>\nstatic std::size_t gaussian(std::size_t n,\
    \ std::vector<M> a) {\n    std::size_t rank = 0;\n    for (std::size_t k = 0;\
    \ k < n; ++k) {\n        std::size_t j = rank;\n        while (j < n && a[j*n+k]\
    \ == M(0)) ++j;\n        if (j == n) continue;\n        for (std::size_t x = k;\
    \ x < n; ++x) std::swap(a[j*n+x], a[rank*n+x]);\n        const M inv = a[rank*n+k].inv();\n\
    \        for (std::size_t i = rank + 1; i < n; ++i) {\n            const M f =\
    \ a[i*n+k]*inv;\n            for (std::size_t x = k; x < n; ++x) a[i*n+x] = a[i*n+x]\
    \ - f*a[rank*n+x];\n        }\n        ++rank;\n    }\n    return rank;\n}\n\n\
    template<class M>\nstatic M expand(std::size_t n, const std::vector<M>& a) {\n\
    \    if (n % 2) return M(0);\n    const auto f = [&](const auto& self, const std::vector<std::size_t>&\
    \ left) -> M {\n        if (left.empty()) return M(1);\n        M result(0);\n\
    \        for (std::size_t j = 1; j < left.size(); ++j) {\n            if (a[left[0]*n+left[j]]\
    \ == M(0)) continue;\n            std::vector<std::size_t> next;\n           \
    \ for (std::size_t i = 1; i < left.size(); ++i) if (i != j) next.push_back(left[i]);\n\
    \            const M c = a[left[0]*n+left[j]]*self(self, next);\n            result\
    \ = j % 2 ? result + c : result - c;\n        }\n        return result;\n    };\n\
    \    std::vector<std::size_t> indices(n);\n    for (std::size_t i = 0; i < n;\
    \ ++i) indices[i] = i;\n    return f(f, indices);\n}\n\nstatic std::size_t cases,\
    \ congruence;\ntemplate<int P>\nstatic void test(std::mt19937& rng) {\n    using\
    \ M = F<P>;\n    for (int t = 0; t < 1200; ++t) {\n        const std::size_t n\
    \ = rng() % 11;\n        std::vector<M> a(n*n, M(0));\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            for (std::size_t j = i+1; j < n; ++j) {\n  \
    \              if (t % 4 == 0 && (rng() % 2 || i == 0 || j == n - 1)) continue;\n\
    \                a[i*n+j] = M(rng() % P);\n                a[j*n+i] = M(0) - a[i*n+j];\n\
    \            }\n        int calls = 0;\n        const auto got = reduce_alternating_form<M>(n,\
    \ a, M(0), M(1),\n            [&](M x) { ++calls; return x.inv(); }, true);\n\
    \        assert(got.basis && got.basis->size() == n*n);\n        assert(got.rank()\
    \ == gaussian(n, a) && static_cast<std::size_t>(calls) == got.pivots.size());\n\
    \        assert(got.pfaffian == expand(n, a));\n        const auto& q = *got.basis;\n\
    \        assert(gaussian(n, q) == n);\n        std::vector<M> aq(n*n, M(0));\n\
    \        for (std::size_t i = 0; i < n; ++i)\n            for (std::size_t j =\
    \ 0; j < n; ++j)\n                for (std::size_t k = 0; k < n; ++k) aq[i*n+j]\
    \ = aq[i*n+j] + a[i*n+k]*q[k*n+j];\n        for (std::size_t i = 0; i < n; ++i)\n\
    \            for (std::size_t j = 0; j < n; ++j) {\n                M val(0),\
    \ expected(0);\n                for (std::size_t k = 0; k < n; ++k) val = val\
    \ + q[k*n+i]*aq[k*n+j];\n                if (i < got.rank() && (i ^ 1U) == j)\n\
    \                    expected = i % 2 ? M(0) - got.pivots[i/2] : got.pivots[i/2];\n\
    \                assert(val == expected);\n                if (j >= got.rank())\
    \ assert(aq[i*n+j] == M(0));\n                ++congruence;\n            }\n \
    \       if (t % 5 == 0) {\n            const auto light = reduce_alternating_form<M>(n,\
    \ a, M(0), M(1), [](M x) { return x.inv(); });\n            assert(!light.basis\
    \ && light.pivots == got.pivots && light.pfaffian == got.pfaffian);\n        }\n\
    \        ++cases;\n    }\n}\n\nint main() {\n    std::mt19937 rng(180331);\n \
    \   test<2>(rng); test<3>(rng); test<5>(rng); test<101>(rng);\n    using M = F<2>;\n\
    \    const auto inv = [](M x) { return x.inv(); };\n    for (const auto& a : {std::vector<M>{M(1),\
    \ M(0), M(0), M(0)}, std::vector<M>{M(0), M(1), M(0), M(0)},\n               \
    \          std::vector<M>{M(0), M(0)}}) {\n        bool bad = false;\n       \
    \ try { (void)reduce_alternating_form<M>(2, a, M(0), M(1), inv); }\n        catch\
    \ (const std::invalid_argument&) { bad = true; }\n        assert(bad);\n    }\n\
    \    bool bad = false;\n    try { (void)reduce_alternating_form<M>(std::numeric_limits<std::size_t>::max(),\
    \ {}, M(0), M(1), inv); }\n    catch (const std::invalid_argument&) { bad = true;\
    \ }\n    assert(bad);\n    std::cout << cases << \" rank/Pfaffian forms and \"\
    \ << congruence << \" congruence entries\\n\";\n}\n"
  code: "#include \"../daily/linear-algebra/AlternatingForm.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <iostream>\n#include <limits>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\n\nusing eez::daily::reduce_alternating_form;\n\
    \ntemplate<int P>\nstruct F {\n    int x;\n    explicit F(int v) : x((v % P +\
    \ P) % P) {}\n    friend F operator+(F a, F b) { return F(a.x + b.x); }\n    friend\
    \ F operator-(F a, F b) { return F(a.x - b.x); }\n    friend F operator*(F a,\
    \ F b) { return F(a.x * b.x); }\n    friend bool operator==(F, F) = default;\n\
    \    F inv() const {\n        for (int j = 1; j < P; ++j) if (x * j % P == 1)\
    \ return F(j);\n        throw std::domain_error(\"not a nonzero field element\"\
    );\n    }\n};\n\ntemplate<class M>\nstatic std::size_t gaussian(std::size_t n,\
    \ std::vector<M> a) {\n    std::size_t rank = 0;\n    for (std::size_t k = 0;\
    \ k < n; ++k) {\n        std::size_t j = rank;\n        while (j < n && a[j*n+k]\
    \ == M(0)) ++j;\n        if (j == n) continue;\n        for (std::size_t x = k;\
    \ x < n; ++x) std::swap(a[j*n+x], a[rank*n+x]);\n        const M inv = a[rank*n+k].inv();\n\
    \        for (std::size_t i = rank + 1; i < n; ++i) {\n            const M f =\
    \ a[i*n+k]*inv;\n            for (std::size_t x = k; x < n; ++x) a[i*n+x] = a[i*n+x]\
    \ - f*a[rank*n+x];\n        }\n        ++rank;\n    }\n    return rank;\n}\n\n\
    template<class M>\nstatic M expand(std::size_t n, const std::vector<M>& a) {\n\
    \    if (n % 2) return M(0);\n    const auto f = [&](const auto& self, const std::vector<std::size_t>&\
    \ left) -> M {\n        if (left.empty()) return M(1);\n        M result(0);\n\
    \        for (std::size_t j = 1; j < left.size(); ++j) {\n            if (a[left[0]*n+left[j]]\
    \ == M(0)) continue;\n            std::vector<std::size_t> next;\n           \
    \ for (std::size_t i = 1; i < left.size(); ++i) if (i != j) next.push_back(left[i]);\n\
    \            const M c = a[left[0]*n+left[j]]*self(self, next);\n            result\
    \ = j % 2 ? result + c : result - c;\n        }\n        return result;\n    };\n\
    \    std::vector<std::size_t> indices(n);\n    for (std::size_t i = 0; i < n;\
    \ ++i) indices[i] = i;\n    return f(f, indices);\n}\n\nstatic std::size_t cases,\
    \ congruence;\ntemplate<int P>\nstatic void test(std::mt19937& rng) {\n    using\
    \ M = F<P>;\n    for (int t = 0; t < 1200; ++t) {\n        const std::size_t n\
    \ = rng() % 11;\n        std::vector<M> a(n*n, M(0));\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            for (std::size_t j = i+1; j < n; ++j) {\n  \
    \              if (t % 4 == 0 && (rng() % 2 || i == 0 || j == n - 1)) continue;\n\
    \                a[i*n+j] = M(rng() % P);\n                a[j*n+i] = M(0) - a[i*n+j];\n\
    \            }\n        int calls = 0;\n        const auto got = reduce_alternating_form<M>(n,\
    \ a, M(0), M(1),\n            [&](M x) { ++calls; return x.inv(); }, true);\n\
    \        assert(got.basis && got.basis->size() == n*n);\n        assert(got.rank()\
    \ == gaussian(n, a) && static_cast<std::size_t>(calls) == got.pivots.size());\n\
    \        assert(got.pfaffian == expand(n, a));\n        const auto& q = *got.basis;\n\
    \        assert(gaussian(n, q) == n);\n        std::vector<M> aq(n*n, M(0));\n\
    \        for (std::size_t i = 0; i < n; ++i)\n            for (std::size_t j =\
    \ 0; j < n; ++j)\n                for (std::size_t k = 0; k < n; ++k) aq[i*n+j]\
    \ = aq[i*n+j] + a[i*n+k]*q[k*n+j];\n        for (std::size_t i = 0; i < n; ++i)\n\
    \            for (std::size_t j = 0; j < n; ++j) {\n                M val(0),\
    \ expected(0);\n                for (std::size_t k = 0; k < n; ++k) val = val\
    \ + q[k*n+i]*aq[k*n+j];\n                if (i < got.rank() && (i ^ 1U) == j)\n\
    \                    expected = i % 2 ? M(0) - got.pivots[i/2] : got.pivots[i/2];\n\
    \                assert(val == expected);\n                if (j >= got.rank())\
    \ assert(aq[i*n+j] == M(0));\n                ++congruence;\n            }\n \
    \       if (t % 5 == 0) {\n            const auto light = reduce_alternating_form<M>(n,\
    \ a, M(0), M(1), [](M x) { return x.inv(); });\n            assert(!light.basis\
    \ && light.pivots == got.pivots && light.pfaffian == got.pfaffian);\n        }\n\
    \        ++cases;\n    }\n}\n\nint main() {\n    std::mt19937 rng(180331);\n \
    \   test<2>(rng); test<3>(rng); test<5>(rng); test<101>(rng);\n    using M = F<2>;\n\
    \    const auto inv = [](M x) { return x.inv(); };\n    for (const auto& a : {std::vector<M>{M(1),\
    \ M(0), M(0), M(0)}, std::vector<M>{M(0), M(1), M(0), M(0)},\n               \
    \          std::vector<M>{M(0), M(0)}}) {\n        bool bad = false;\n       \
    \ try { (void)reduce_alternating_form<M>(2, a, M(0), M(1), inv); }\n        catch\
    \ (const std::invalid_argument&) { bad = true; }\n        assert(bad);\n    }\n\
    \    bool bad = false;\n    try { (void)reduce_alternating_form<M>(std::numeric_limits<std::size_t>::max(),\
    \ {}, M(0), M(1), inv); }\n    catch (const std::invalid_argument&) { bad = true;\
    \ }\n    assert(bad);\n    std::cout << cases << \" rank/Pfaffian forms and \"\
    \ << congruence << \" congruence entries\\n\";\n}\n"
  dependsOn:
  - daily/linear-algebra/AlternatingForm.hpp
  isVerificationFile: false
  path: tests/alternating_form.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/alternating_form.cpp
layout: document
redirect_from:
- /library/tests/alternating_form.cpp
- /library/tests/alternating_form.cpp.html
title: tests/alternating_form.cpp
---
