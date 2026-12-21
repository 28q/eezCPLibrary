---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  - icon: ':heavy_check_mark:'
    path: daily/logic/TwoSat.hpp
    title: "2-SAT \u306E\u5145\u8DB3\u5224\u5B9A\u3068\u5272\u308A\u5F53\u3066\u306E\
      \u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/two_sat
    links:
    - https://judge.yosupo.jp/problem/two_sat
  bundledCode: "#line 1 \"verify/verify-yosupo-other/yosupo-two-sat.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/two_sat\"\n#line 2 \"daily/logic/TwoSat.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/logic/TwoSat.hpp.html\n#line 2 \"\
    daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 4 \"daily/logic/TwoSat.hpp\"\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#line 8 \"daily/logic/TwoSat.hpp\"\n\
    \nnamespace eez::daily {\n// Literal 2*i is !x[i], 2*i+1 is x[i]. Negation toggles\
    \ the low bit.\nclass TwoSat {\n    std::vector<std::vector<int>> g_;\n    void\
    \ check(int a) const {\n        if (a < 0 || static_cast<std::size_t>(a) >= g_.size())\
    \ throw std::out_of_range(\"literal\");\n    }\npublic:\n    explicit TwoSat(int\
    \ n) {\n        if (n < 0 || n > std::numeric_limits<int>::max()/2) throw std::invalid_argument(\"\
    variables\");\n        g_.resize(2*n);\n    }\n    static int literal(int i, bool\
    \ positive = true) {\n        if (i < 0 || i > std::numeric_limits<int>::max()/2)\
    \ throw std::out_of_range(\"variable\");\n        return 2*i + positive;\n   \
    \ }\n    void either(int a, int b) {\n        check(a); check(b);\n        g_[a^1].push_back(b);\
    \ g_[b^1].push_back(a);\n    }\n    void force(int a) { either(a,a); }\n    void\
    \ implies(int a, int b) { either(a^1,b); }\n    void exclusive_or(int a, int b)\
    \ { either(a,b); either(a^1,b^1); }\n    std::optional<std::vector<bool>> solve()\
    \ const {\n        auto ids = scc_ids(g_);\n        std::vector<bool> result(g_.size()/2);\n\
    \        for (int i = 0; i < static_cast<int>(result.size()); ++i) {\n       \
    \     if (ids.id[2*i] == ids.id[2*i+1]) return std::nullopt;\n            result[i]\
    \ = ids.id[2*i] < ids.id[2*i+1];\n        }\n        return result;\n    }\n};\n\
    } // namespace eez::daily\n#line 3 \"verify/verify-yosupo-other/yosupo-two-sat.test.cpp\"\
    \n#include <cstdlib>\n#include <iostream>\n#include <string>\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n    std::string\
    \ p,cnf; int n,m; std::cin>>p>>cnf>>n>>m;\n    eez::daily::TwoSat sat(n);\n  \
    \  auto lit=[](int x){return eez::daily::TwoSat::literal(std::abs(x)-1,x>0);};\n\
    \    while (m--) { int a,b,z; std::cin>>a>>b>>z; sat.either(lit(a),lit(b)); }\n\
    \    auto model=sat.solve();\n    if (!model) { std::cout<<\"s UNSATISFIABLE\\\
    n\"; return 0; }\n    std::cout<<\"s SATISFIABLE\\nv\";\n    for (int i=0;i<n;++i)\
    \ std::cout<<' '<<((*model)[i]?i+1:-i-1);\n    std::cout<<\" 0\\n\";\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/two_sat\"\n#include \"\
    ../../daily/logic/TwoSat.hpp\"\n#include <cstdlib>\n#include <iostream>\n#include\
    \ <string>\n\nint main() {\n    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n\
    \    std::string p,cnf; int n,m; std::cin>>p>>cnf>>n>>m;\n    eez::daily::TwoSat\
    \ sat(n);\n    auto lit=[](int x){return eez::daily::TwoSat::literal(std::abs(x)-1,x>0);};\n\
    \    while (m--) { int a,b,z; std::cin>>a>>b>>z; sat.either(lit(a),lit(b)); }\n\
    \    auto model=sat.solve();\n    if (!model) { std::cout<<\"s UNSATISFIABLE\\\
    n\"; return 0; }\n    std::cout<<\"s SATISFIABLE\\nv\";\n    for (int i=0;i<n;++i)\
    \ std::cout<<' '<<((*model)[i]?i+1:-i-1);\n    std::cout<<\" 0\\n\";\n}\n"
  dependsOn:
  - daily/logic/TwoSat.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-other/yosupo-two-sat.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-other/yosupo-two-sat.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-other/yosupo-two-sat.test.cpp
- /verify/verify/verify-yosupo-other/yosupo-two-sat.test.cpp.html
title: verify/verify-yosupo-other/yosupo-two-sat.test.cpp
---
