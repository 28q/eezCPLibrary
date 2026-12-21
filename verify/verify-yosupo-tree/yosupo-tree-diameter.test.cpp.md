---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/tree_diameter
    links:
    - https://judge.yosupo.jp/problem/tree_diameter
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/tree_diameter\"\n#include\
    \ <iostream>\n#line 2 \"daily/tree/TreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter\
    \ {\n    std::int64_t length = 0, radius = 0;\n    std::vector<int> path, centers;\n\
    \    std::vector<std::int64_t> eccentricity;\n};\n\n// Nonnegative lengths. A\
    \ zero-edge path is allowed; centers are vertices.\ninline TreeDiameter tree_diameter(int\
    \ n, std::span<const TreeLengthEdge> edges) {\n    if (n < 0 || edges.size() !=\
    \ (n ? std::size_t(n - 1) : 0))\n        throw std::invalid_argument(\"expected\
    \ a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n\
    \    int n; std::cin >> n;\n    std::vector<eez::daily::TreeLengthEdge> e(n -\
    \ 1);\n    for (auto& [u, v, w] : e) std::cin >> u >> v >> w;\n    auto ans =\
    \ eez::daily::tree_diameter(n, e);\n    std::cout << ans.length << ' ' << ans.path.size()\
    \ << '\\n';\n    for (int v : ans.path) std::cout << v << ' ';\n    std::cout\
    \ << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/tree_diameter\"\n#include\
    \ <iostream>\n#include \"../../daily/tree/TreeDiameter.hpp\"\nint main() {\n \
    \   std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n    int n; std::cin\
    \ >> n;\n    std::vector<eez::daily::TreeLengthEdge> e(n - 1);\n    for (auto&\
    \ [u, v, w] : e) std::cin >> u >> v >> w;\n    auto ans = eez::daily::tree_diameter(n,\
    \ e);\n    std::cout << ans.length << ' ' << ans.path.size() << '\\n';\n    for\
    \ (int v : ans.path) std::cout << v << ' ';\n    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp
---
