---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/rollback_affine_system.hpp
    title: "\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u4ED8\u304D\u9023\u7ACB\u4E00\u6B21\
      \u65B9\u7A0B\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ eez::daily\n#line 2 \"tests/rollback_affine_system.cpp\"\n#include <cassert>\n\
    #include <random>\n\ntemplate<int P>\nstruct F {\n    int x;\n    F(int v) : x((v\
    \ % P + P) % P) {}\n    F& operator-=(F b) { return *this = x - b.x; }\n    F&\
    \ operator*=(F b) { return *this = x * b.x; }\n    friend F operator-(F a, F b)\
    \ { return a -= b; }\n    friend F operator*(F a, F b) { return a *= b; }\n  \
    \  friend bool operator==(F, F) = default;\n    F inv() const { assert(x); return\
    \ x; }\n};\n\ntemplate<int P>\nvoid run() {\n    using V = std::vector<F<P>>;\n\
    \    using Sys = eez::daily::RollbackAffineSystem<F<P>>;\n    std::mt19937 rng(20261130\
    \ + P);\n    for (int d = 0; d <= 5; ++d) {\n        std::vector<V> all(1, V{});\n\
    \        for (int i = 0; i < d; ++i) {\n            std::vector<V> next;\n   \
    \         for (auto x : all) for (int v = 0; v < P; ++v) {\n                x.emplace_back(v);\n\
    \                next.push_back(x);\n                x.pop_back();\n         \
    \   }\n            all.swap(next);\n        }\n        auto dot = [](const V&\
    \ x, const V& y) {\n            int sum = 0;\n            for (std::size_t i =\
    \ 0; i < x.size(); ++i) sum += x[i].x * y[i].x;\n            return F<P>(sum);\n\
    \        };\n        Sys s(d);\n        std::vector<std::pair<V, F<P>>> rows;\n\
    \        auto verify = [&](bool all_forms) {\n            std::vector<V> sol;\n\
    \            int homogeneous = 0;\n            for (const auto& x : all) {\n \
    \               bool matches = true, kernel = true;\n                for (const\
    \ auto& [a, b] : rows) {\n                    const auto y = dot(a, x);\n    \
    \                matches &= y == b;\n                    kernel &= y == F<P>(0);\n\
    \                }\n                if (matches) sol.push_back(x);\n         \
    \       homogeneous += kernel;\n            }\n            int rank = d;\n   \
    \         while (homogeneous > 1) {\n                assert(homogeneous % P ==\
    \ 0);\n                homogeneous /= P;\n                --rank;\n          \
    \  }\n            assert(s.rank() == rank);\n            assert(s.consistent()\
    \ == !sol.empty());\n            auto got = s.solution();\n            assert(got.has_value()\
    \ == !sol.empty());\n            if (got) {\n                for (const auto&\
    \ [a, b] : rows) assert(dot(a, *got) == b);\n                auto check = [&](const\
    \ V& form) {\n                    const auto value = dot(form, sol[0]);\n    \
    \                const auto actual = s.forced(form);\n                    for\
    \ (const auto& x : sol) if (dot(form, x) != value) {\n                       \
    \ assert(!actual);\n                        return;\n                    }\n \
    \                   assert(actual && *actual == value);\n                };\n\
    \                if (all_forms) for (const auto& form : all) check(form);\n  \
    \              else for (int i = 0; i < 10; ++i) check(all[rng() % all.size()]);\n\
    \            } else {\n                try { s.forced(all[0]); assert(false);\
    \ }\n                catch (const std::logic_error&) {}\n            }\n     \
    \   };\n        verify(true);\n        const auto start = s.snapshot();\n    \
    \    s.add(V(d, 0), 1);\n        const auto once = s.snapshot();\n        s.add(V(d,\
    \ 0), 1);\n        rows = {{V(d, 0), 1}, {V(d, 0), 1}};\n        verify(true);\n\
    \        s.rollback(once);\n        rows.pop_back();\n        verify(true);\n\
    \        s.rollback(start);\n        rows.clear();\n        verify(true);\n  \
    \      for (int t = 0; t < 400; ++t) {\n            if (!rows.empty() && (rows.size()\
    \ > 12 || rng() % 3 == 0)) {\n                const auto k = rng() % (rows.size()\
    \ + 1);\n                s.rollback(k);\n                rows.erase(rows.begin()\
    \ + k, rows.end());\n            } else {\n                const auto& a = all[rng()\
    \ % all.size()];\n                const F<P> b = int(rng() % P);\n           \
    \     s.add(a, b);\n                rows.emplace_back(a, b);\n            }\n\
    \            assert(s.snapshot() == rows.size());\n            verify(t % 17 ==\
    \ 0);\n        }\n        try { s.rollback(s.snapshot() + 1); assert(false); }\n\
    \        catch (const std::invalid_argument&) {}\n        try { s.add(V(d + 1,\
    \ 0), 0); assert(false); }\n        catch (const std::invalid_argument&) {}\n\
    \        try { s.forced(V(d + 1, 0)); assert(false); }\n        catch (const std::invalid_argument&)\
    \ {}\n    }\n}\n\nint main() {\n    run<2>();\n    run<3>();\n}\n"
  code: "#include \"../daily/math/rollback_affine_system.hpp\"\n#include <cassert>\n\
    #include <random>\n\ntemplate<int P>\nstruct F {\n    int x;\n    F(int v) : x((v\
    \ % P + P) % P) {}\n    F& operator-=(F b) { return *this = x - b.x; }\n    F&\
    \ operator*=(F b) { return *this = x * b.x; }\n    friend F operator-(F a, F b)\
    \ { return a -= b; }\n    friend F operator*(F a, F b) { return a *= b; }\n  \
    \  friend bool operator==(F, F) = default;\n    F inv() const { assert(x); return\
    \ x; }\n};\n\ntemplate<int P>\nvoid run() {\n    using V = std::vector<F<P>>;\n\
    \    using Sys = eez::daily::RollbackAffineSystem<F<P>>;\n    std::mt19937 rng(20261130\
    \ + P);\n    for (int d = 0; d <= 5; ++d) {\n        std::vector<V> all(1, V{});\n\
    \        for (int i = 0; i < d; ++i) {\n            std::vector<V> next;\n   \
    \         for (auto x : all) for (int v = 0; v < P; ++v) {\n                x.emplace_back(v);\n\
    \                next.push_back(x);\n                x.pop_back();\n         \
    \   }\n            all.swap(next);\n        }\n        auto dot = [](const V&\
    \ x, const V& y) {\n            int sum = 0;\n            for (std::size_t i =\
    \ 0; i < x.size(); ++i) sum += x[i].x * y[i].x;\n            return F<P>(sum);\n\
    \        };\n        Sys s(d);\n        std::vector<std::pair<V, F<P>>> rows;\n\
    \        auto verify = [&](bool all_forms) {\n            std::vector<V> sol;\n\
    \            int homogeneous = 0;\n            for (const auto& x : all) {\n \
    \               bool matches = true, kernel = true;\n                for (const\
    \ auto& [a, b] : rows) {\n                    const auto y = dot(a, x);\n    \
    \                matches &= y == b;\n                    kernel &= y == F<P>(0);\n\
    \                }\n                if (matches) sol.push_back(x);\n         \
    \       homogeneous += kernel;\n            }\n            int rank = d;\n   \
    \         while (homogeneous > 1) {\n                assert(homogeneous % P ==\
    \ 0);\n                homogeneous /= P;\n                --rank;\n          \
    \  }\n            assert(s.rank() == rank);\n            assert(s.consistent()\
    \ == !sol.empty());\n            auto got = s.solution();\n            assert(got.has_value()\
    \ == !sol.empty());\n            if (got) {\n                for (const auto&\
    \ [a, b] : rows) assert(dot(a, *got) == b);\n                auto check = [&](const\
    \ V& form) {\n                    const auto value = dot(form, sol[0]);\n    \
    \                const auto actual = s.forced(form);\n                    for\
    \ (const auto& x : sol) if (dot(form, x) != value) {\n                       \
    \ assert(!actual);\n                        return;\n                    }\n \
    \                   assert(actual && *actual == value);\n                };\n\
    \                if (all_forms) for (const auto& form : all) check(form);\n  \
    \              else for (int i = 0; i < 10; ++i) check(all[rng() % all.size()]);\n\
    \            } else {\n                try { s.forced(all[0]); assert(false);\
    \ }\n                catch (const std::logic_error&) {}\n            }\n     \
    \   };\n        verify(true);\n        const auto start = s.snapshot();\n    \
    \    s.add(V(d, 0), 1);\n        const auto once = s.snapshot();\n        s.add(V(d,\
    \ 0), 1);\n        rows = {{V(d, 0), 1}, {V(d, 0), 1}};\n        verify(true);\n\
    \        s.rollback(once);\n        rows.pop_back();\n        verify(true);\n\
    \        s.rollback(start);\n        rows.clear();\n        verify(true);\n  \
    \      for (int t = 0; t < 400; ++t) {\n            if (!rows.empty() && (rows.size()\
    \ > 12 || rng() % 3 == 0)) {\n                const auto k = rng() % (rows.size()\
    \ + 1);\n                s.rollback(k);\n                rows.erase(rows.begin()\
    \ + k, rows.end());\n            } else {\n                const auto& a = all[rng()\
    \ % all.size()];\n                const F<P> b = int(rng() % P);\n           \
    \     s.add(a, b);\n                rows.emplace_back(a, b);\n            }\n\
    \            assert(s.snapshot() == rows.size());\n            verify(t % 17 ==\
    \ 0);\n        }\n        try { s.rollback(s.snapshot() + 1); assert(false); }\n\
    \        catch (const std::invalid_argument&) {}\n        try { s.add(V(d + 1,\
    \ 0), 0); assert(false); }\n        catch (const std::invalid_argument&) {}\n\
    \        try { s.forced(V(d + 1, 0)); assert(false); }\n        catch (const std::invalid_argument&)\
    \ {}\n    }\n}\n\nint main() {\n    run<2>();\n    run<3>();\n}\n"
  dependsOn:
  - daily/math/rollback_affine_system.hpp
  isVerificationFile: false
  path: tests/rollback_affine_system.cpp
  requiredBy: []
  timestamp: '2026-12-21 18:42:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/rollback_affine_system.cpp
layout: document
redirect_from:
- /library/tests/rollback_affine_system.cpp
- /library/tests/rollback_affine_system.cpp.html
title: tests/rollback_affine_system.cpp
---
