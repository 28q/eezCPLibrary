---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentUnionFind.hpp
    title: "\u5B8C\u5168\u6C38\u7D9A Union-Find\uFF08\u5206\u5C90\u3067\u304D\u308B\
      \u9023\u7D50\u6027\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/persistent_unionfind
    links:
    - https://judge.yosupo.jp/problem/persistent_unionfind
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/persistent_unionfind\"\n#line\
    \ 2 \"daily/data-structure/PersistentUnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentUnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass PersistentUnionFind\
    \ {\n    using Index = std::uint32_t;\n    struct Node { Index child[2]{}; int\
    \ value = -1; };\n    std::vector<Node> nodes_{Node{}};\n    std::vector<Index>\
    \ roots_{0};\n    int n_;\n\n    void vertex(int x) const {\n        if (x < 0\
    \ || x >= n_) throw std::out_of_range(\"PersistentUnionFind vertex\");\n    }\n\
    \    int read(Index p, int x) const {\n        int l = 0, r = n_;\n        while\
    \ (p && r - l > 1) {\n            int m = l + (r - l) / 2;\n            if (x\
    \ < m) { p = nodes_[p].child[0]; r = m; }\n            else { p = nodes_[p].child[1];\
    \ l = m; }\n        }\n        return nodes_[p].value;\n    }\n    Index write(Index\
    \ p, int l, int r, int x, int value) {\n        if (nodes_.size() > std::numeric_limits<Index>::max())\n\
    \            throw std::length_error(\"PersistentUnionFind node index\");\n  \
    \      Node next = nodes_[p];\n        if (r - l == 1) next.value = value;\n \
    \       else {\n            int m = l + (r - l) / 2;\n            if (x < m) next.child[0]\
    \ = write(next.child[0], l, m, x, value);\n            else next.child[1] = write(next.child[1],\
    \ m, r, x, value);\n        }\n        if (nodes_.size() > std::numeric_limits<Index>::max())\n\
    \            throw std::length_error(\"PersistentUnionFind node index\");\n  \
    \      nodes_.push_back(next);\n        return static_cast<Index>(nodes_.size()\
    \ - 1);\n    }\n    int root_in(Index p, int x) const {\n        int a;\n    \
    \    while ((a = read(p, x)) >= 0) x = a;\n        return x;\n    }\n\npublic:\n\
    \    using Version = std::size_t;\n    explicit PersistentUnionFind(int n) : n_(n)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"PersistentUnionFind size\"\
    );\n    }\n    int size() const { return n_; }\n    Version versions() const {\
    \ return roots_.size(); }\n    int leader(Version v, int x) const {\n        vertex(x);\n\
    \        return root_in(roots_.at(v), x);\n    }\n    bool same(Version v, int\
    \ x, int y) const { return leader(v, x) == leader(v, y); }\n    int component_size(Version\
    \ v, int x) const {\n        vertex(x);\n        auto p = roots_.at(v);\n    \
    \    return -read(p, root_in(p, x));\n    }\n    Version unite(Version v, int\
    \ x, int y) {\n        vertex(x); vertex(y);\n        auto p = roots_.at(v);\n\
    \        x = root_in(p, x); y = root_in(p, y);\n        if (x != y) {\n      \
    \      int sx = read(p, x), sy = read(p, y);\n            if (sx > sy) std::swap(x,\
    \ y);\n            p = write(p, 0, n_, x, sx + sy);\n            p = write(p,\
    \ 0, n_, y, x);\n        }\n        roots_.push_back(p);\n        return roots_.size()\
    \ - 1;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    eez::daily::PersistentUnionFind\
    \ dsu(n);\n    std::vector<std::size_t> version(q + 1);\n    for (int i = 0; i\
    \ < q; ++i) {\n        int t, k, u, v;\n        std::cin >> t >> k >> u >> v;\n\
    \        if (!t) version[i + 1] = dsu.unite(version[k + 1], u, v);\n        else\
    \ std::cout << int(dsu.same(version[k + 1], u, v)) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/persistent_unionfind\"\n\
    #include \"../../daily/data-structure/PersistentUnionFind.hpp\"\n#include <iostream>\n\
    #include <vector>\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    eez::daily::PersistentUnionFind\
    \ dsu(n);\n    std::vector<std::size_t> version(q + 1);\n    for (int i = 0; i\
    \ < q; ++i) {\n        int t, k, u, v;\n        std::cin >> t >> k >> u >> v;\n\
    \        if (!t) version[i + 1] = dsu.unite(version[k + 1], u, v);\n        else\
    \ std::cout << int(dsu.same(version[k + 1], u, v)) << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/PersistentUnionFind.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-persistent-unionfind.test.cpp
---
