---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/kth_root_integer
    links:
    - https://judge.yosupo.jp/problem/kth_root_integer
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/kth_root_integer\"\n#line\
    \ 2 \"daily/math/IntegerKthRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\
    \n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\ninline constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned\
    \ k) {\n    if (!k) throw std::invalid_argument(\"zero root exponent\");\n   \
    \ if (k == 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n\
    \    if (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n   \
    \     std::uint64_t p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n     \
    \       if (p > x / a) return false;\n            p *= a;\n        }\n       \
    \ return true;\n    };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits\
    \ - 1) / k + 1);\n    while (hi - lo > 1) {\n        const auto m = lo + (hi -\
    \ lo) / 2;\n        (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  //\
    \ namespace eez::daily\n#line 3 \"verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp\"\
    \n#include <iostream>\nint main() {\n    std::ios::sync_with_stdio(false);\n \
    \   std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin >> t)) return 0;\n\
    \    while (t--) {\n        std::uint64_t a;\n        unsigned k;\n        std::cin\
    \ >> a >> k;\n        std::cout << eez::daily::integer_kth_root(a, k) << '\\n';\n\
    \    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/kth_root_integer\"\n#include\
    \ \"../../daily/math/IntegerKthRoot.hpp\"\n#include <iostream>\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int t;\n\
    \    if (!(std::cin >> t)) return 0;\n    while (t--) {\n        std::uint64_t\
    \ a;\n        unsigned k;\n        std::cin >> a >> k;\n        std::cout << eez::daily::integer_kth_root(a,\
    \ k) << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/math/IntegerKthRoot.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp.html
title: verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
---
