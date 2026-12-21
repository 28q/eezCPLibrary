---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/LyndonFactorization.hpp
    title: "Lyndon \u5206\u89E3\u3068\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u5DE1\u56DE\
      \u30B7\u30D5\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/lyndon_factorization
    links:
    - https://judge.yosupo.jp/problem/lyndon_factorization
  bundledCode: "#line 1 \"verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/lyndon_factorization\"\n#line\
    \ 2 \"daily/string/LyndonFactorization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LyndonFactorization.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq, class Less = std::less<>>\nstd::vector<std::size_t>\
    \ lyndon_factor_boundaries(const Seq& s, Less less = {}) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> cuts{0};\n    for (std::size_t i\
    \ = 0; i < n;) {\n        auto j = i + 1, k = i;\n        while (j < n && !less(s[j],\
    \ s[k])) {\n            k = less(s[k], s[j]) ? i : k + 1;\n            ++j;\n\
    \        }\n        const auto len = j - k;\n        while (i <= k) {\n      \
    \      i += len;\n            cuts.push_back(i);\n        }\n    }\n    return\
    \ cuts;\n}\n\nstruct CyclicRotation {\n    std::size_t start = 0;\n    std::size_t\
    \ period = 0;\n};\n\ntemplate<class Seq, class Less = std::less<>>\nCyclicRotation\
    \ minimal_cyclic_rotation(const Seq& s, Less less = {}) {\n    const std::size_t\
    \ n = s.size();\n    const auto at = [&](std::size_t i) -> decltype(auto) { return\
    \ s[i < n ? i : i - n]; };\n    CyclicRotation out;\n    // Duval's algorithm\
    \ on the virtual concatenation S + S.\n    for (std::size_t i = 0; i < n;) {\n\
    \        out.start = i;\n        auto j = i + 1, k = i;\n        while (j < n\
    \ + n && !less(at(j), at(k))) {\n            k = less(at(k), at(j)) ? i : k +\
    \ 1;\n            ++j;\n        }\n        out.period = j - k;\n        while\
    \ (i <= k) i += out.period;\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 3 \"verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp\"\n\
    #include <iostream>\n#include <string>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::string s;\n    if (!(std::cin >> s)) return\
    \ 0;\n    const auto cuts = eez::daily::lyndon_factor_boundaries(s);\n    for\
    \ (std::size_t i = 0; i < cuts.size(); ++i)\n        std::cout << cuts[i] << (i\
    \ + 1 == cuts.size() ? '\\n' : ' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/lyndon_factorization\"\n\
    #include \"../../daily/string/LyndonFactorization.hpp\"\n#include <iostream>\n\
    #include <string>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    std::string s;\n    if (!(std::cin >> s)) return\
    \ 0;\n    const auto cuts = eez::daily::lyndon_factor_boundaries(s);\n    for\
    \ (std::size_t i = 0; i < cuts.size(); ++i)\n        std::cout << cuts[i] << (i\
    \ + 1 == cuts.size() ? '\\n' : ' ');\n}\n"
  dependsOn:
  - daily/string/LyndonFactorization.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp
- /verify/verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp.html
title: verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp
---
