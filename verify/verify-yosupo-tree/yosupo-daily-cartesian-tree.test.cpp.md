---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/CartesianTree.hpp
    title: "Cartesian \u6728\uFF08\u6DFB\u5B57\u9806\u3068\u6700\u5C0F\u5024\u306E\
      \u30D2\u30FC\u30D7\u9806\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/cartesian_tree
    links:
    - https://judge.yosupo.jp/problem/cartesian_tree
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/cartesian_tree\"\n#line 2\
    \ \"daily/data-structure/CartesianTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/CartesianTree.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct CartesianTree {\n    // The index n represents an absent node, including\
    \ root for an empty input.\n    std::size_t root;\n    std::vector<std::size_t>\
    \ parent, left, right;\n};\n\ntemplate<class Seq, class Less = std::less<>>\n\
    CartesianTree cartesian_tree(const Seq& a, Less less = {}) {\n    const std::size_t\
    \ n = a.size();\n    CartesianTree out{n, std::vector<std::size_t>(n, n),\n  \
    \                       std::vector<std::size_t>(n, n), std::vector<std::size_t>(n,\
    \ n)};\n    std::vector<std::size_t> spine;\n    for (std::size_t i = 0; i < n;\
    \ ++i) {\n        auto last = n;\n        while (!spine.empty() && less(a[i],\
    \ a[spine.back()])) {\n            last = spine.back();\n            spine.pop_back();\n\
    \        }\n        if (!spine.empty()) {\n            out.parent[i] = spine.back();\n\
    \            out.right[spine.back()] = i;\n        } else out.root = i;\n    \
    \    if (last != n) {\n            out.left[i] = last;\n            out.parent[last]\
    \ = i;\n        }\n        spine.push_back(i);\n    }\n    return out;\n}\n\n\
    } // namespace eez::daily\n#line 3 \"verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if (!(std::cin >> n)) return 0;\n    std::vector<long\
    \ long> a(n);\n    for (auto& x : a) std::cin >> x;\n    auto tree = eez::daily::cartesian_tree(a);\n\
    \    for (std::size_t i = 0; i < n; ++i)\n        std::cout << (i == tree.root\
    \ ? i : tree.parent[i]) << (i + 1 == n ? '\\n' : ' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/cartesian_tree\"\n#include\
    \ \"../../daily/data-structure/CartesianTree.hpp\"\n#include <iostream>\n#include\
    \ <vector>\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if (!(std::cin >> n)) return 0;\n    std::vector<long\
    \ long> a(n);\n    for (auto& x : a) std::cin >> x;\n    auto tree = eez::daily::cartesian_tree(a);\n\
    \    for (std::size_t i = 0; i < n; ++i)\n        std::cout << (i == tree.root\
    \ ? i : tree.parent[i]) << (i + 1 == n ? '\\n' : ' ');\n}\n"
  dependsOn:
  - daily/data-structure/CartesianTree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-daily-cartesian-tree.test.cpp
---
