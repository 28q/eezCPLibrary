---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/BoundedLinearProgram2.hpp
    title: "\u5909\u6570\u306E\u4E0A\u4E0B\u9650\u5236\u7D04\u30FB\u534A\u5E73\u9762\
      \u5236\u7D04\u4ED8\u304D 2 \u5909\u6570\u7DDA\u5F62\u8A08\u753B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/BoundedLinearProgram2.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/BoundedLinearProgram2.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LinearInequality2 { std::int64_t a, b, h; }; // a*x+b*y <= h\nstruct\
    \ LinearBox2 { std::int64_t xl, xr, yl, yr; };\nstruct LinearPoint2 { __int128_t\
    \ x, y, denominator; };\nstruct LinearProgram2Result {\n    std::optional<LinearPoint2>\
    \ point;\n    std::vector<std::size_t> certificate;\n};\n\ninline LinearProgram2Result\
    \ bounded_linear_program_2(\n    LinearBox2 box, std::span<const LinearInequality2>\
    \ inequalities,\n    std::int64_t cx, std::int64_t cy, std::uint64_t seed = 0x943099577dfac16aULL)\
    \ {\n    using I = __int128_t;\n    using Size = std::size_t;\n    constexpr Size\
    \ fixed = std::numeric_limits<Size>::max();\n    const auto validate = [](std::int64_t\
    \ value) {\n        constexpr std::int64_t bound = std::int64_t(1) << 30;\n  \
    \      if (value < -bound || value > bound)\n            throw std::out_of_range(\"\
    linear program coefficient exceeds 2^30\");\n    };\n    for (auto x : {box.xl,\
    \ box.xr, box.yl, box.yr, cx, cy}) validate(x);\n    if (box.xl > box.xr || box.yl\
    \ > box.yr) throw std::invalid_argument(\"reversed linear program box\");\n  \
    \  for (const auto& h : inequalities) { validate(h.a); validate(h.b); validate(h.h);\
    \ }\n    const std::array<LinearInequality2, 4> box_constraints{\n        LinearInequality2{1,\
    \ 0, box.xr}, {-1, 0, -box.xl},\n        {0, 1, box.yr}, {0, -1, -box.yl}};\n\
    \    LinearPoint2 best{cx > 0 ? box.xr : box.xl, cy > 0 ? box.yr : box.yl, 1};\n\
    \    LinearProgram2Result result{best, {}};\n    result.certificate.reserve(3);\n\
    \    std::vector<Size> order(inequalities.size());\n    std::iota(order.begin(),\
    \ order.end(), Size(0));\n    std::mt19937_64 rng(seed);\n    std::shuffle(order.begin(),\
    \ order.end(), rng);\n\n    struct Fraction { I num, den; Size id; };\n    const\
    \ auto less = [](Fraction a, Fraction b) { return a.num * b.den < b.num * a.den;\
    \ };\n    for (Size i = 0; i < order.size(); ++i) {\n        const Size id = order[i];\n\
    \        const auto [a, b, h] = inequalities[id];\n        if (a * best.x + b\
    \ * best.y <= h * best.denominator) continue;\n        result.certificate.clear();\n\
    \        result.certificate.push_back(id);\n        if (a == 0 && b == 0) { result.point.reset();\
    \ return result; }\n\n        // On this line, t is x for a nonvertical line,\
    \ y otherwise.\n        I x = b ? 0 : h, y = b ? h : 0, dx = b, dy = b ? -I(a)\
    \ : I(a), den = b ? b : a;\n        if (den < 0) { x = -x; y = -y; dx = -dx; dy\
    \ = -dy; den = -den; }\n        std::optional<Fraction> lower, upper;\n      \
    \  const auto apply = [&](LinearInequality2 c, Size source) {\n            const\
    \ I coeff = c.a * dx + c.b * dy;\n            const I bound = c.h * den - c.a\
    \ * x - c.b * y;\n            if (!coeff) {\n                if (bound >= 0) return\
    \ true;\n                if (source != fixed) result.certificate.push_back(source);\n\
    \                return false;\n            }\n            if (coeff < 0) {\n\
    \                const Fraction f{-bound, -coeff, source};\n                if\
    \ (!lower || less(*lower, f)) lower = f;\n            } else {\n             \
    \   const Fraction f{bound, coeff, source};\n                if (!upper || less(f,\
    \ *upper)) upper = f;\n            }\n            return true;\n        };\n \
    \       for (const auto& c : box_constraints)\n            if (!apply(c, fixed))\
    \ { result.point.reset(); return result; }\n        for (Size j = 0; j < i; ++j)\n\
    \            if (!apply(inequalities[order[j]], order[j])) { result.point.reset();\
    \ return result; }\n        // The box contributes finite bounds in both directions.\n\
    \        if (less(*upper, *lower)) {\n            if (lower->id != fixed) result.certificate.push_back(lower->id);\n\
    \            if (upper->id != fixed) result.certificate.push_back(upper->id);\n\
    \            result.point.reset();\n            return result;\n        }\n  \
    \      // At zero slope the lower parameter is also lexicographically smaller.\n\
    \        const auto t = cx * dx + cy * dy > 0 ? *upper : *lower;\n        best\
    \ = {x * t.den + dx * t.num, y * t.den + dy * t.num, den * t.den};\n        if\
    \ (t.id != fixed) result.certificate.push_back(t.id);\n        result.point =\
    \ best;\n    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 3 \"\
    verify/custom/bounded_linear_program_2.cpp\"\n#include <iostream>\n#line 5 \"\
    verify/custom/bounded_linear_program_2.cpp\"\n\nstatic void print(__int128_t n)\
    \ {\n    if (n < 0) { std::cout << '-'; n = -n; }\n    char digits[40];\n    int\
    \ size = 0;\n    do { digits[size++] = '0' + n % 10; n /= 10; } while (n);\n \
    \   while (size) std::cout << digits[--size];\n}\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    using namespace eez::daily;\n    int count;\n\
    \    if (!(std::cin >> count)) return 0;\n    while (count--) {\n        int n;\n\
    \        LinearBox2 box;\n        std::int64_t cx, cy;\n        std::uint64_t\
    \ seed;\n        std::cin >> n >> box.xl >> box.xr >> box.yl >> box.yr >> cx >>\
    \ cy >> seed;\n        std::vector<LinearInequality2> constraints(n);\n      \
    \  for (auto& c : constraints) std::cin >> c.a >> c.b >> c.h;\n        try {\n\
    \            const auto result = bounded_linear_program_2(box, constraints, cx,\
    \ cy, seed);\n            if (result.point) {\n                std::cout << \"\
    yes \";\n                print(result.point->x); std::cout << ' ';\n         \
    \       print(result.point->y); std::cout << ' ';\n                print(result.point->denominator);\
    \ std::cout << ' ';\n            } else std::cout << \"no \";\n            std::cout\
    \ << result.certificate.size();\n            for (auto id : result.certificate)\
    \ std::cout << ' ' << id;\n            std::cout << '\\n';\n        } catch (const\
    \ std::invalid_argument&) {\n            std::cout << \"invalid\\n\";\n      \
    \  } catch (const std::out_of_range&) {\n            std::cout << \"invalid\\\
    n\";\n        }\n    }\n}\n"
  code: "#include \"../../daily/geometry/BoundedLinearProgram2.hpp\"\n#include <cstdint>\n\
    #include <iostream>\n#include <vector>\n\nstatic void print(__int128_t n) {\n\
    \    if (n < 0) { std::cout << '-'; n = -n; }\n    char digits[40];\n    int size\
    \ = 0;\n    do { digits[size++] = '0' + n % 10; n /= 10; } while (n);\n    while\
    \ (size) std::cout << digits[--size];\n}\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    using namespace eez::daily;\n    int count;\n\
    \    if (!(std::cin >> count)) return 0;\n    while (count--) {\n        int n;\n\
    \        LinearBox2 box;\n        std::int64_t cx, cy;\n        std::uint64_t\
    \ seed;\n        std::cin >> n >> box.xl >> box.xr >> box.yl >> box.yr >> cx >>\
    \ cy >> seed;\n        std::vector<LinearInequality2> constraints(n);\n      \
    \  for (auto& c : constraints) std::cin >> c.a >> c.b >> c.h;\n        try {\n\
    \            const auto result = bounded_linear_program_2(box, constraints, cx,\
    \ cy, seed);\n            if (result.point) {\n                std::cout << \"\
    yes \";\n                print(result.point->x); std::cout << ' ';\n         \
    \       print(result.point->y); std::cout << ' ';\n                print(result.point->denominator);\
    \ std::cout << ' ';\n            } else std::cout << \"no \";\n            std::cout\
    \ << result.certificate.size();\n            for (auto id : result.certificate)\
    \ std::cout << ' ' << id;\n            std::cout << '\\n';\n        } catch (const\
    \ std::invalid_argument&) {\n            std::cout << \"invalid\\n\";\n      \
    \  } catch (const std::out_of_range&) {\n            std::cout << \"invalid\\\
    n\";\n        }\n    }\n}\n"
  dependsOn:
  - daily/geometry/BoundedLinearProgram2.hpp
  isVerificationFile: false
  path: verify/custom/bounded_linear_program_2.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/bounded_linear_program_2.cpp
layout: document
redirect_from:
- /library/verify/custom/bounded_linear_program_2.cpp
- /library/verify/custom/bounded_linear_program_2.cpp.html
title: verify/custom/bounded_linear_program_2.cpp
---
