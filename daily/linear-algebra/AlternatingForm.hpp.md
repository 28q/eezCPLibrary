---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/alternating_form.cpp
    title: tests/alternating_form.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp
    title: verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/AlternatingForm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AlternatingForm.hpp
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
    \ != n) result.pfaffian = zero;\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AlternatingForm.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/AlternatingForm.hpp.html\n\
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
    \ != n) result.pfaffian = zero;\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/AlternatingForm.hpp
  requiredBy:
  - tests/alternating_form.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp
documentation_of: daily/linear-algebra/AlternatingForm.hpp
layout: document
title: "\u4EA4\u4EE3\u5F62\u5F0F\u306E\u6A19\u6E96\u5F62\u30FB\u30E9\u30F3\u30AF\u30FB\
  \u30D1\u30D5\u30A3\u30A2\u30F3"
---

体上の交代行列を、2次の交代ブロックとゼロ部分に合同変換します。
パフィアンだけでなくランクや根基（radical）の基底も求められます。標数2でも使えます。

## API

`eez::daily::reduce_alternating_form<T>(n, matrix, zero, one, inverse, with_basis=false)` を呼び出します。
`matrix` は n×n の行優先の `std::span<const T>` です。
`zero` と `one` は体の単位元、`inverse(x)` は非ゼロ元 x の逆元を返す関数です。
対角がゼロで、対角線を挟む成分が互いに負であることを検査します。
配列の長さやこの条件が合わない場合は `std::invalid_argument` です。

戻り値は次を持ちます。

- `rank()`：行列のランク。 `pivots.size()*2` に等しくなります。
- `pfaffian`：元の頂点順でのパフィアン。奇数次または特異なら0、0次なら1です。
- `pivots`：標準形の各2次ブロックの右上成分 α。各ブロックは行優先で `[0, α, -α, 0]` です。
- `basis`：`with_basis=true` のときだけ、行優先の n×n 変換行列 Q を返します。
  `Q^T * matrix * Q` は上のブロックを並べたものに一致します。
  0-index で `rank()` 列目以降が根基の基底です。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/linear-algebra/AlternatingForm.hpp"
#include <cassert>
#include <vector>

int main() {
    using eez::daily::ntt998::mint;
    const std::vector<mint> a{0, 3, 0, -3, 0, 0, 0, 0, 0};
    const auto r = eez::daily::reduce_alternating_form<mint>(3, a, 0, 1,
        [](mint x) { return x.inv(); }, true);
    assert(r.rank() == 2 && r.pfaffian == 0 && r.basis.has_value());
}
```

## 計算量

O(n³) 体演算、O(n²) 空間です。基底を要求しない場合は Q の計算・保存を省きます。
非ゼロの対をピボットにして、基底の残りの列からピボットとの相互作用を消します。
同時の行・列交換ではパフィアンの符号が変わり、加算による基底変換では変わりません。
2 で割る処理はなく、逆元計算はピボットごとに1回です。

参考：[Wimmer, Efficient numerical computation of the Pfaffian](https://arxiv.org/abs/1102.3440)。
検証：[Pfaffian of Matrix](https://judge.yosupo.jp/problem/pfaffian_of_matrix)。
