---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/zalgorithm
    links:
    - https://judge.yosupo.jp/problem/zalgorithm
  bundledCode: "#line 1 \"verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/zalgorithm\"\n#line 2 \"daily/string/ZAlgorithm.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n\
    \    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n   \
    \ if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0;\
    \ i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n      \
    \  while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i]\
    \ > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n  \
    \  return z;\n}\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp\"\
    \n#include <iostream>\n#include <string>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::string s;\n    if (!(std::cin >> s)) return\
    \ 0;\n    const auto z = eez::daily::z_algorithm(s);\n    for (std::size_t i =\
    \ 0; i < z.size(); ++i) std::cout << z[i] << (i + 1 == z.size() ? '\\n' : ' ');\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/zalgorithm\"\n#include\
    \ \"../../daily/string/ZAlgorithm.hpp\"\n#include <iostream>\n#include <string>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::string s;\n    if (!(std::cin >> s)) return 0;\n    const auto z = eez::daily::z_algorithm(s);\n\
    \    for (std::size_t i = 0; i < z.size(); ++i) std::cout << z[i] << (i + 1 ==\
    \ z.size() ? '\\n' : ' ');\n}\n"
  dependsOn:
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
- /verify/verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp.html
title: verify/verify-yosupo-string/yosupo-zalgorithm.test.cpp
---
