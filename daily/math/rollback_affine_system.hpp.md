---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/rollback_affine_system.cpp
    title: tests/rollback_affine_system.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/rollback_affine_system.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/rollback_affine_system.hpp
  bundledCode: "#line 2 \"daily/math/rollback_affine_system.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/rollback_affine_system.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Exact field: F(0), F(1), ==, -=,\
    \ *=, *, -, inv() (on nonzero elements).\ntemplate<class F>\nclass RollbackAffineSystem\
    \ {\n    using Size = std::size_t;\n    // A nonempty row i has implicit unit\
    \ coefficient for variable i,\n    // with coefficients for variables 0..i-1 followed\
    \ by the RHS.\n    std::vector<std::vector<F>> pivot_;\n    std::vector<int> history_;\n\
    \    Size conflicts_ = 0;\n    int rank_ = 0;\n    static constexpr int dependent\
    \ = -1, conflict = -2;\n\n    void check(Size size) const {\n        if (size\
    \ != pivot_.size()) throw std::invalid_argument(\"wrong number of coefficients\"\
    );\n    }\n\n    void eliminate(std::vector<F>& a, F& rhs, int i) const {\n  \
    \      const auto& p = pivot_[i];\n        for (int j = 0; j < i; ++j) a[j] -=\
    \ a[i] * p[j];\n        rhs -= a[i] * p.back();\n    }\n\npublic:\n    explicit\
    \ RollbackAffineSystem(int variables) {\n        if (variables < 0) throw std::invalid_argument(\"\
    negative number of variables\");\n        pivot_.resize(variables);\n    }\n\n\
    \    // Add the equality a*x = rhs. O(d^2) field operations for d variables.\n\
    \    void add(std::vector<F> a, F rhs) {\n        check(a.size());\n        for\
    \ (int i = static_cast<int>(a.size()); i-- > 0;) {\n            if (a[i] == F(0))\
    \ continue;\n            if (!pivot_[i].empty()) {\n                eliminate(a,\
    \ rhs, i);\n                continue;\n            }\n            const F inv\
    \ = a[i].inv();\n            for (int j = 0; j < i; ++j) a[j] *= inv;\n      \
    \      rhs *= inv;\n            // Store the i coefficients below the implicit\
    \ unit pivot, plus the right-hand side.\n            std::vector<F> row(a.begin(),\
    \ a.begin() + i);\n            row.push_back(std::move(rhs));\n            history_.push_back(i);\n\
    \            pivot_[i] = std::move(row);\n            ++rank_;\n            return;\n\
    \        }\n        bool bad = !(rhs == F(0));\n        history_.push_back(bad\
    \ ? conflict : dependent);\n        conflicts_ += bad;\n    }\n\n    // Use a\
    \ checkpoint on the current history, not from a discarded branch.\n    Size snapshot()\
    \ const { return history_.size(); }\n\n    void rollback(Size checkpoint) {\n\
    \        if (checkpoint > snapshot()) throw std::invalid_argument(\"invalid checkpoint\"\
    );\n        while (snapshot() > checkpoint) {\n            const int i = history_.back();\n\
    \            history_.pop_back();\n            if (i == conflict) --conflicts_;\n\
    \            if (i >= 0) {\n                pivot_[i] = {};\n                --rank_;\n\
    \            }\n        }\n    }\n\n    int rank() const { return rank_; } //\
    \ coefficient rank, even when inconsistent\n    bool consistent() const { return\
    \ !conflicts_; }\n\n    // On a consistent system, return the common value of\
    \ form*x, or nullopt\n    // if the form is not constant on the solution space.\n\
    \    // An inconsistent system throws std::logic_error.\n    std::optional<F>\
    \ forced(std::vector<F> form) const {\n        check(form.size());\n        if\
    \ (!consistent()) throw std::logic_error(\"inconsistent system\");\n        F\
    \ rhs(0);\n        for (int i = static_cast<int>(form.size()); i-- > 0;) if (!(form[i]\
    \ == F(0))) {\n            if (pivot_[i].empty()) return std::nullopt;\n     \
    \       eliminate(form, rhs, i);\n        }\n        return F(0) - rhs;\n    }\n\
    \n    // Return one solution (free variables set to zero), or nullopt if inconsistent.\n\
    \    std::optional<std::vector<F>> solution() const {\n        if (!consistent())\
    \ return std::nullopt;\n        std::vector<F> x(pivot_.size(), F(0));\n     \
    \   for (Size i = 0; i < x.size(); ++i) if (!pivot_[i].empty()) {\n          \
    \  x[i] = pivot_[i].back();\n            for (Size j = 0; j < i; ++j) x[i] -=\
    \ pivot_[i][j] * x[j];\n        }\n        return x;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/rollback_affine_system.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/rollback_affine_system.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Exact field: F(0), F(1), ==, -=,\
    \ *=, *, -, inv() (on nonzero elements).\ntemplate<class F>\nclass RollbackAffineSystem\
    \ {\n    using Size = std::size_t;\n    // A nonempty row i has implicit unit\
    \ coefficient for variable i,\n    // with coefficients for variables 0..i-1 followed\
    \ by the RHS.\n    std::vector<std::vector<F>> pivot_;\n    std::vector<int> history_;\n\
    \    Size conflicts_ = 0;\n    int rank_ = 0;\n    static constexpr int dependent\
    \ = -1, conflict = -2;\n\n    void check(Size size) const {\n        if (size\
    \ != pivot_.size()) throw std::invalid_argument(\"wrong number of coefficients\"\
    );\n    }\n\n    void eliminate(std::vector<F>& a, F& rhs, int i) const {\n  \
    \      const auto& p = pivot_[i];\n        for (int j = 0; j < i; ++j) a[j] -=\
    \ a[i] * p[j];\n        rhs -= a[i] * p.back();\n    }\n\npublic:\n    explicit\
    \ RollbackAffineSystem(int variables) {\n        if (variables < 0) throw std::invalid_argument(\"\
    negative number of variables\");\n        pivot_.resize(variables);\n    }\n\n\
    \    // Add the equality a*x = rhs. O(d^2) field operations for d variables.\n\
    \    void add(std::vector<F> a, F rhs) {\n        check(a.size());\n        for\
    \ (int i = static_cast<int>(a.size()); i-- > 0;) {\n            if (a[i] == F(0))\
    \ continue;\n            if (!pivot_[i].empty()) {\n                eliminate(a,\
    \ rhs, i);\n                continue;\n            }\n            const F inv\
    \ = a[i].inv();\n            for (int j = 0; j < i; ++j) a[j] *= inv;\n      \
    \      rhs *= inv;\n            // Store the i coefficients below the implicit\
    \ unit pivot, plus the right-hand side.\n            std::vector<F> row(a.begin(),\
    \ a.begin() + i);\n            row.push_back(std::move(rhs));\n            history_.push_back(i);\n\
    \            pivot_[i] = std::move(row);\n            ++rank_;\n            return;\n\
    \        }\n        bool bad = !(rhs == F(0));\n        history_.push_back(bad\
    \ ? conflict : dependent);\n        conflicts_ += bad;\n    }\n\n    // Use a\
    \ checkpoint on the current history, not from a discarded branch.\n    Size snapshot()\
    \ const { return history_.size(); }\n\n    void rollback(Size checkpoint) {\n\
    \        if (checkpoint > snapshot()) throw std::invalid_argument(\"invalid checkpoint\"\
    );\n        while (snapshot() > checkpoint) {\n            const int i = history_.back();\n\
    \            history_.pop_back();\n            if (i == conflict) --conflicts_;\n\
    \            if (i >= 0) {\n                pivot_[i] = {};\n                --rank_;\n\
    \            }\n        }\n    }\n\n    int rank() const { return rank_; } //\
    \ coefficient rank, even when inconsistent\n    bool consistent() const { return\
    \ !conflicts_; }\n\n    // On a consistent system, return the common value of\
    \ form*x, or nullopt\n    // if the form is not constant on the solution space.\n\
    \    // An inconsistent system throws std::logic_error.\n    std::optional<F>\
    \ forced(std::vector<F> form) const {\n        check(form.size());\n        if\
    \ (!consistent()) throw std::logic_error(\"inconsistent system\");\n        F\
    \ rhs(0);\n        for (int i = static_cast<int>(form.size()); i-- > 0;) if (!(form[i]\
    \ == F(0))) {\n            if (pivot_[i].empty()) return std::nullopt;\n     \
    \       eliminate(form, rhs, i);\n        }\n        return F(0) - rhs;\n    }\n\
    \n    // Return one solution (free variables set to zero), or nullopt if inconsistent.\n\
    \    std::optional<std::vector<F>> solution() const {\n        if (!consistent())\
    \ return std::nullopt;\n        std::vector<F> x(pivot_.size(), F(0));\n     \
    \   for (Size i = 0; i < x.size(); ++i) if (!pivot_[i].empty()) {\n          \
    \  x[i] = pivot_[i].back();\n            for (Size j = 0; j < i; ++j) x[i] -=\
    \ pivot_[i][j] * x[j];\n        }\n        return x;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/rollback_affine_system.hpp
  requiredBy:
  - tests/rollback_affine_system.cpp
  timestamp: '2026-12-21 18:42:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/rollback_affine_system.hpp
layout: document
title: "\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u4ED8\u304D\u9023\u7ACB\u4E00\u6B21\u65B9\
  \u7A0B\u5F0F"
---

体上の連立一次方程式に等式を足し、以前の状態へ戻す。
任意の線形形式がすべての解で同じ値を取るかも調べられる。
変数が一意に決まらなくても、変数の和などは決まる場合がある。

## API

- `RollbackAffineSystem<F> s(d)`：変数数 `d`、制約なしの状態を作る。
- `s.add(a, b)`：等式 `a · x = b` を追加する。
- `s.snapshot()`：現在のチェックポイントを返す。
- `s.rollback(t)`：現在の履歴上のチェックポイント `t` まで戻す。
  捨てた分岐で取得した番号は再利用できない。同じ番号でも同じ状態とは限らない。
- `s.rank()`：係数行列の階数。右辺や解の有無によらない。
- `s.consistent()`：解があるかを返す。
- `s.solution()`：自由変数を 0 にした解を返す。解がなければ `std::nullopt`。
- `s.forced(a)`：すべての解での `a · x` の共通値を返す。
  その値が解によって異なれば `std::nullopt`。解がなければ `std::logic_error`。

係数は長さ `d` の `std::vector<F>`。長さ不一致、負の変数数、
現在の履歴長より大きいチェックポイントには `std::invalid_argument`。
`F` は素数 modint などの厳密な体。`F(0)`, `F(1)`, `==`, `-`, `*`,
`-=`, `*=`, 非零元の `.inv()` が使えること。

```cpp
#include "daily/math/rollback_affine_system.hpp"
#include "daily/convolution/ntt998.hpp"

int main() {
    using F = eez::daily::ntt998::mint;
    eez::daily::RollbackAffineSystem<F> s(3);
    s.add({2, 4, 6}, 14);
    const auto t = s.snapshot();
    s.add({1, 2, 3}, 0); // 矛盾
    s.rollback(t);
    return s.consistent() && s.forced({1, 2, 3}) == F(7)
           && !s.forced({1, 0, 0}) ? 0 : 1;
}
```

### 原理と計算量

新しい等式を既存のピボットで消去する。既存行は編集せず、
新しいピボット、従属、矛盾のいずれかを履歴に記録する。
線形形式の係数を同じ方法で消去し、余りが零なら共通値が決まる。

`add`、`solution`、`forced` は高々 $O(d^2)$ 回の体演算。
その他の照会は $O(1)$。ロールバックは戻す追加の件数に線形
（自明に破棄できない `F` では破棄する係数の分もかかる）。
履歴長を $h$ として空間は $O(d^2+h)$。
