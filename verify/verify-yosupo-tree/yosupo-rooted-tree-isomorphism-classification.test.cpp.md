---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/tree/ForestTypes.hpp
    title: "\u8272\u4ED8\u304D\u68EE\u306E\u540C\u578B\u5206\u985E\u30FB\u81EA\u5DF1\
      \u540C\u578B\u6570\u3068\u5BFE\u5FDC\u5199\u50CF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification
    links:
    - https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification\"\
    \n#line 2 \"fast/tree/ForestTypes.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/ForestTypes.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <map>\n\
    #include <optional>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Compare type IDs only for one\
    \ method on the same instance.\n// Counts are automorphism group sizes modulo\
    \ mod (including composite mod).\nclass ForestTypes {\npublic:\n    struct Info\
    \ { int type; std::uint32_t count; };\nprivate:\n    using U = std::uint32_t;\n\
    \    using Label = std::pair<int,int>;\n    using List = std::vector<int>;\n \
    \   int n_, types_;\n    U mod_;\n    List parent_;\n    std::vector<List> children_;\n\
    \    std::vector<Info> sub_, pinned_, free_;\n\n    U mul(U x, U y) const { return\
    \ std::uint64_t(x) * y % mod_; }\n    void check(int x) const {\n        if (x\
    \ < 0 || x >= n_) throw std::out_of_range(\"ForestTypes: vertex\");\n    }\n\n\
    \    List orient() {\n        int m = int(parent_.size());\n        List order;\n\
    \        order.reserve(m);\n        children_.clear();\n        children_.resize(m);\n\
    \        for (int i = 0; i < m; ++i) {\n            if (parent_[i] < 0) order.push_back(i);\n\
    \            else children_[parent_[i]].push_back(i);\n        }\n        for\
    \ (int i = 0; i < int(order.size()); ++i)\n            for (int u : children_[order[i]])\
    \ order.push_back(u);\n        if (int(order.size()) != m) throw std::invalid_argument(\"\
    ForestTypes: cycle\");\n        return order;\n    }\n\n    // For two centroids\
    \ the virtual root records the original edge color.\n    int classify(const List&\
    \ order, const List& color, const List& edge,\n                 std::vector<Info>&\
    \ info) {\n        using Key = std::tuple<bool,int,std::vector<Label>>;\n    \
    \    std::map<Key,int> classes;\n        info.resize(order.size());\n        auto\
    \ label = [&](int x) { return Label{edge[x], info[x].type}; };\n        for (auto\
    \ it = order.rbegin(); it != order.rend(); ++it) {\n            int v = *it;\n\
    \            List& c = children_[v];\n            std::sort(c.begin(), c.end(),\
    \ [&](int a, int b) {\n                return std::pair{label(a), a} < std::pair{label(b),\
    \ b};\n            });\n            std::vector<Label> parts;\n            parts.reserve(c.size());\n\
    \            U ways = 1 % mod_, same = 0;\n            for (int u : c) {\n   \
    \             if (parts.empty() || parts.back() != label(u)) same = 0;\n     \
    \           ways = mul(ways, mul(++same, info[u].count));\n                parts.push_back(label(u));\n\
    \            }\n            auto pos = classes.try_emplace(Key{v >= n_, color[v],\
    \ std::move(parts)},\n                                           int(classes.size())).first;\n\
    \            info[v] = {pos->second, ways};\n        }\n        return int(classes.size());\n\
    \    }\n\n    void center(const List& order, List& color, List& edge) {\n    \
    \    List size(n_, 1), roots;\n        for (auto i = order.rbegin(); i != order.rend();\
    \ ++i) {\n            if (parent_[*i] >= 0) size[parent_[*i]] += size[*i];\n \
    \           else roots.push_back(*i);\n        }\n        // Walk down the unique\
    \ strictly-heavy side from each given root.\n        for (int root : roots) {\n\
    \            int v = root, twin = -1;\n            for (;;) {\n              \
    \  int next = -1;\n                for (int x : children_[v]) {\n            \
    \        if (2 * size[x] > size[root]) next = x;\n                    if (2 *\
    \ size[x] == size[root]) twin = x;\n                }\n                if (next\
    \ < 0) break;\n                v = next;\n            }\n            int p = -1,\
    \ w = 0, x = v;\n            while (x >= 0) {\n                int y = parent_[x];\n\
    \                std::swap(w, edge[x]);\n                parent_[x] = p;\n   \
    \             p = x;\n                x = y;\n            }\n            if (twin\
    \ >= 0) {\n                parent_[v] = parent_[twin] = int(parent_.size());\n\
    \                color.push_back(edge[twin]);\n                edge[twin] = 0;\n\
    \                parent_.push_back(-1);\n                edge.push_back(0);\n\
    \            }\n        }\n    }\n\n    // Pinned types follow the unique path\
    \ from a centroid root. Compute\n    // stabilizers without dividing by the possibly\
    \ nonunit orbit size.\n    void pin(const List& order, const List& edge, const\
    \ std::vector<Info>& shape) {\n        std::map<std::tuple<int,int,int>,int> orbit;\n\
    \        pinned_.resize(order.size());\n        free_.resize(order.size());\n\
    \        U one = 1 % mod_;\n        std::vector<U> outside(order.size(), one),\
    \ prefix;\n        for (int v : order) {\n            int p = parent_[v];\n  \
    \          free_[v] = p < 0 ? shape[v] : free_[p];\n            auto key = std::tuple{p\
    \ < 0 ? -1 : pinned_[p].type, edge[v], shape[v].type};\n            int id = orbit.try_emplace(key,\
    \ int(orbit.size())).first->second;\n            pinned_[v] = {id, mul(outside[v],\
    \ shape[v].count)};\n            const List& c = children_[v];\n            auto\
    \ same = [&](int a, int b) {\n                return edge[a] == edge[b] && shape[a].type\
    \ == shape[b].type;\n            };\n            int d = int(c.size());\n    \
    \        prefix.resize(d + 1);\n            prefix[0] = outside[v];\n        \
    \    U rank = 0;\n            for (int i = 0; i < d; ++i) {\n                if\
    \ (i == 0 || !same(c[i - 1], c[i])) rank = 0;\n                prefix[i + 1] =\
    \ mul(prefix[i], mul(++rank, shape[c[i]].count));\n            }\n           \
    \ // Omitting the last factor of a group of k leaves (k-1)!.\n            U suffix\
    \ = one;\n            for (int r = d; r > 0;) {\n                int l = r - 1;\n\
    \                while (l && same(c[l - 1], c[r - 1])) --l;\n                U\
    \ out = mul(prefix[r - 1], suffix);\n                for (int i = l; i < r; ++i)\
    \ {\n                    outside[c[i]] = out;\n                    suffix = mul(suffix,\
    \ mul(U(i - l + 1), shape[c[i]].count));\n                }\n                r\
    \ = l;\n            }\n        }\n    }\n\npublic:\n    // parent[v] = -1 at roots;\
    \ their incoming edge colors are ignored.\n    ForestTypes(List parent, List color,\
    \ List edge, U mod)\n        : mod_(mod), parent_(std::move(parent)) {\n     \
    \   if (parent_.size() != color.size() || color.size() != edge.size() || !mod)\n\
    \            throw std::invalid_argument(\"ForestTypes: shape or modulus\");\n\
    \        if (color.size() > INT_MAX / 2) throw std::length_error(\"ForestTypes:\
    \ size\");\n        n_ = int(color.size());\n        for (int p : parent_) if\
    \ (p != -1) check(p);\n        List order = orient();\n        types_ = classify(order,\
    \ color, edge, sub_);\n        center(order, color, edge);\n        order = orient();\n\
    \        std::vector<Info> shape;\n        classify(order, color, edge, shape);\n\
    \        pin(order, edge, shape);\n    }\n\n    int subtree_types() const { return\
    \ types_; }\n    Info subtree(int v) const { check(v); return sub_[v]; }\n   \
    \ Info rooted(int v) const { check(v); return pinned_[v]; }\n    Info component(int\
    \ v) const { check(v); return free_[v]; }\n\n    // Witness for isomorphism of\
    \ entire components, mapping u to v.\n    // All positions outside the source\
    \ component are -1.\n    std::optional<List> mapping(int u, int v) const {\n \
    \       if (rooted(u).type != rooted(v).type) return std::nullopt;\n        List\
    \ ans(n_, -1), a(parent_.size(), -1), b(parent_.size(), -1);\n        auto mark\
    \ = [&](int x, List& next) {\n            while (parent_[x] >= 0) {\n        \
    \        next[parent_[x]] = x;\n                x = parent_[x];\n            }\n\
    \            return x;\n        };\n        std::vector<Label> jobs;\n       \
    \ jobs.emplace_back(mark(u, a), mark(v, b));\n        while (!jobs.empty()) {\n\
    \            auto [x,y] = jobs.back();\n            jobs.pop_back();\n       \
    \     if (x < n_) ans[x] = y;\n            const List& l = children_[x];\n   \
    \         const List& r = children_[y];\n            int d = int(l.size()), s\
    \ = -1, t = -1;\n            if (a[x] >= 0) {\n                for (int i = 0;\
    \ i < d; ++i) {\n                    if (l[i] == a[x]) s = i;\n              \
    \      if (r[i] == b[y]) t = i;\n                }\n            }\n          \
    \  for (int i = 0; i < d; ++i)\n                jobs.emplace_back(l[i], r[i ==\
    \ s ? t : i == t ? s : i]);\n        }\n        return ans;\n    }\n};\n} // namespace\
    \ eez::fast\n#line 3 \"verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp\"\
    \nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n int\
    \ n;std::cin>>n;std::vector<int> p(n,-1),c(n),e(n);\n for(int i=1;i<n;++i)std::cin>>p[i];\n\
    \ eez::fast::ForestTypes d(p,c,e,998244353);\n std::cout<<d.subtree_types()<<'\\\
    n';std::map<int,int> ids;\n for(int i=0;i<n;++i){auto id=ids.try_emplace(d.subtree(i).type,ids.size()).first->second;std::cout<<id<<(i+1==n?'\\\
    n':' ');}\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification\"\
    \n#include \"../../fast/tree/ForestTypes.hpp\"\n#include <iostream>\n#include\
    \ <map>\n#include <vector>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ int n;std::cin>>n;std::vector<int> p(n,-1),c(n),e(n);\n for(int i=1;i<n;++i)std::cin>>p[i];\n\
    \ eez::fast::ForestTypes d(p,c,e,998244353);\n std::cout<<d.subtree_types()<<'\\\
    n';std::map<int,int> ids;\n for(int i=0;i<n;++i){auto id=ids.try_emplace(d.subtree(i).type,ids.size()).first->second;std::cout<<id<<(i+1==n?'\\\
    n':' ');}\n}\n"
  dependsOn:
  - fast/tree/ForestTypes.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-rooted-tree-isomorphism-classification.test.cpp
---
