---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicAntichain.hpp
    title: "\u6839\u4ED8\u304D\u68EE\u306E\u52D5\u7684\u6700\u5927\u91CD\u307F\u53CD\
      \u9396 (DynamicMaximumWeightAntichain)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicAntichain.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicAntichain.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Maximum-weight\
    \ antichain in a rooted forest (the empty set is allowed).\nclass DynamicMaximumWeightAntichain\
    \ {\n    using Weight = long long;\n    struct Map { Weight a = 0, b = 0; };\n\
    \    static Map compose(Map f, Map g) {\n        return {std::max(f.a, f.b + g.a),\
    \ f.b + g.b};\n    }\n    std::vector<int> parent, head, pos, end;\n    std::vector<Weight>\
    \ weight, light;\n    std::size_t size = 1;\n    std::vector<Map> tree;\n    std::vector<int>\
    \ chain;\n    Weight total = 0;\n\n    Map node(int v) const {\n        return\
    \ {std::max(weight[v], light[v]), light[v]};\n    }\n    Weight query(std::size_t\
    \ l, std::size_t r) const {\n        Map left, right;\n        for (l += size,\
    \ r += size; l < r; l /= 2, r /= 2) {\n            if (l % 2) left = compose(left,\
    \ tree[l++]);\n            if (r % 2) right = compose(tree[--r], right);\n   \
    \     }\n        return compose(left, right).a;\n    }\n    void pull(std::size_t\
    \ i) {\n        // Maps of different chains can represent overlapping subtrees.\n\
    \        // Never compose them; no chain query uses a mixed segment.\n       \
    \ if (chain[2*i] == chain[2*i+1] && chain[2*i] >= 0) {\n            chain[i] =\
    \ chain[2*i];\n            tree[i] = compose(tree[2*i], tree[2*i+1]);\n      \
    \  }\n    }\n    void write(int v) {\n        std::size_t i = size + pos[v];\n\
    \        tree[i] = node(v);\n        for (i /= 2; i; i /= 2)\n            pull(i);\n\
    \    }\npublic:\n    // parent[v] == -1 for roots. Sum of positive weights must\
    \ fit in Weight.\n    DynamicMaximumWeightAntichain(const std::vector<int>& parents,\n\
    \                                  const std::vector<Weight>& weights)\n     \
    \   : parent(parents), head(parent.size()), pos(parent.size()),\n          end(parent.size()),\
    \ weight(weights), light(parent.size()) {\n        if (parent.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many vertices\");\n        const int\
    \ n = int(parent.size());\n        if (weight.size() != parent.size())\n     \
    \       throw std::invalid_argument(\"parent and weight sizes differ\");\n   \
    \     std::vector<std::vector<int>> children(n);\n        std::vector<int> order;\n\
    \        for (int v = 0; v < n; ++v) {\n            int p = parent[v];\n     \
    \       if (p == -1) order.push_back(v);\n            else if (0 <= p && p < n)\
    \ children[p].push_back(v);\n            else throw std::invalid_argument(\"invalid\
    \ parent\");\n        }\n        int roots = int(order.size());\n        for (int\
    \ i = 0; i < int(order.size()); ++i)\n            for (int c : children[order[i]])\
    \ order.push_back(c);\n        if (int(order.size()) != n)\n            throw\
    \ std::invalid_argument(\"parent cycle\");\n        std::vector<int> sub(n, 1),\
    \ heavy(n, -1);\n        std::vector<Weight> dp(n);\n        for (int i = n; i--\
    \ > 0;) {\n            int v = order[i];\n            for (int c : children[v])\
    \ {\n                sub[v] += sub[c];\n                light[v] += dp[c];\n \
    \               if (heavy[v] == -1 || sub[heavy[v]] < sub[c])\n              \
    \      heavy[v] = c;\n            }\n            dp[v] = std::max(weight[v], light[v]);\n\
    \            if (heavy[v] != -1) light[v] -= dp[heavy[v]];\n        }\n      \
    \  for (int i = 0; i < roots; ++i) total += dp[order[i]];\n        int cur = 0;\n\
    \        for (int v : order) {\n            if (parent[v] != -1 && heavy[parent[v]]\
    \ == v) continue;\n            for (int x = v; x != -1; x = heavy[x]) {\n    \
    \            head[x] = v;\n                pos[x] = cur++;\n            }\n  \
    \          end[v] = cur;\n        }\n        while (size < parent.size()) size\
    \ *= 2;\n        tree.resize(2 * size);\n        chain.assign(2 * size, -1);\n\
    \        for (int v = 0; v < n; ++v) {\n            tree[size + pos[v]] = node(v);\n\
    \            chain[size + pos[v]] = head[v];\n        }\n        for (std::size_t\
    \ i = size - 1; i; --i) pull(i);\n    }\n\n    void set_weight(int v, Weight w)\
    \ {\n        assert(0 <= v && v < int(parent.size()));\n        weight[v] = w;\n\
    \        while (v != -1) {\n            int h = head[v];\n            Weight old\
    \ = best_subtree(h);\n            write(v);\n            Weight delta = best_subtree(h)\
    \ - old;\n            if (delta == 0) break;\n            v = parent[h];\n   \
    \         if (v == -1) total += delta;\n            else light[v] += delta;\n\
    \        }\n    }\n    Weight best_subtree(int v) const {\n        assert(0 <=\
    \ v && v < int(parent.size()));\n        return query(pos[v], end[head[v]]);\n\
    \    }\n    Weight best_all() const { return total; }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/dynamic_antichain.cpp\"\n\n#line 4 \"tests/dynamic_antichain.cpp\"\
    \n#include <climits>\n#include <numeric>\n#include <random>\n\nusing eez::daily::DynamicMaximumWeightAntichain;\n\
    \nstatic bool ancestor(const std::vector<int>& p, int a, int b) {\n    for (;\
    \ b != -1; b = p[b]) if (a == b) return true;\n    return a == -1;\n}\nstatic\
    \ long long exhaustive(const std::vector<int>& p,\n    const std::vector<long\
    \ long>& w, int root) {\n    long long best = 0;\n    for (unsigned mask = 1;\
    \ mask < (1u << p.size()); ++mask) {\n        bool good = true;\n        long\
    \ long sum = 0;\n        for (int v = 0; v < int(p.size()); ++v) if ((mask >>\
    \ v) & 1u) {\n            good &= ancestor(p, root, v);\n            for (int\
    \ u = p[v]; u != -1; u = p[u])\n                good &= !((mask >> u) & 1u);\n\
    \            sum += w[v];\n        }\n        if (good) best = std::max(best,\
    \ sum);\n    }\n    return best;\n}\n// Recompute from scratch by recursive traversal\
    \ on the small oracle forests.\nstatic long long rec(const std::vector<int>& p,\n\
    \    const std::vector<long long>& w, int root) {\n    long long sum = 0;\n  \
    \  for (int v = 0; v < int(p.size()); ++v)\n        if (p[v] == root) sum += rec(p,\
    \ w, v);\n    return root == -1 ? sum : std::max(w[root], sum);\n}\nint main()\
    \ {\n    std::mt19937 rng(371984);\n    for (int n : {0, 1, 2, 5, 8, 17, 84, 229})\
    \ {\n        for (int t = 0; t < 28; ++t) {\n            std::vector<int> order(n),\
    \ p(n);\n            std::iota(order.begin(), order.end(), 0);\n            std::shuffle(order.begin(),\
    \ order.end(), rng);\n            for (int i = 0; i < n; ++i) {\n            \
    \    int k = int(rng() % (i + 1));\n                p[order[i]] = k == i ? -1\
    \ : order[k];\n            }\n            std::vector<long long> w(n);\n     \
    \       DynamicMaximumWeightAntichain d(p, w);\n            for (int q = 0; q\
    \ < 90; ++q) {\n                if (n) {\n                    int v = int(rng()\
    \ % n);\n                    d.set_weight(v, w[v] = int(rng() % 201) - 100);\n\
    \                }\n                auto expected = [&](int v) {\n           \
    \         return n <= 8 ? exhaustive(p, w, v) : rec(p, w, v);\n              \
    \  };\n                assert(d.best_all() == expected(-1));\n               \
    \ for (int i = 0; i < std::min(3, n); ++i) {\n                    int v = int(rng()\
    \ % n);\n                    assert(d.best_subtree(v) == expected(v));\n     \
    \           }\n            }\n        }\n    }\n    DynamicMaximumWeightAntichain\
    \ bounds({-1, 0, 0, 2, 2},\n                                          {0, 0, 0,\
    \ 0, LLONG_MAX});\n    assert(bounds.best_all() == LLONG_MAX);\n    bounds.set_weight(4,\
    \ LLONG_MIN);\n    assert(bounds.best_all() == 0);\n    bounds.set_weight(3, LLONG_MAX);\n\
    \    assert(bounds.best_all() == LLONG_MAX);\n    for (const std::vector<int>&\
    \ p : {std::vector<int>{1, 0}, {0}, {3}, {-2}}) {\n        bool rejected = false;\n\
    \        try {\n            DynamicMaximumWeightAntichain d(p, std::vector<long\
    \ long>(p.size()));\n        } catch (const std::invalid_argument&) { rejected\
    \ = true; }\n        assert(rejected);\n    }\n    std::vector<int> path(100000);\n\
    \    std::iota(path.begin(), path.end(), -1);\n    DynamicMaximumWeightAntichain\
    \ deep(path, std::vector<long long>(path.size(), -5));\n    deep.set_weight(99999,\
    \ 7);\n    deep.set_weight(42, 18);\n    assert(deep.best_all() == 18 && deep.best_subtree(43)\
    \ == 7);\n}\n"
  code: "#include \"../daily/data-structure/DynamicAntichain.hpp\"\n\n#include <cassert>\n\
    #include <climits>\n#include <numeric>\n#include <random>\n\nusing eez::daily::DynamicMaximumWeightAntichain;\n\
    \nstatic bool ancestor(const std::vector<int>& p, int a, int b) {\n    for (;\
    \ b != -1; b = p[b]) if (a == b) return true;\n    return a == -1;\n}\nstatic\
    \ long long exhaustive(const std::vector<int>& p,\n    const std::vector<long\
    \ long>& w, int root) {\n    long long best = 0;\n    for (unsigned mask = 1;\
    \ mask < (1u << p.size()); ++mask) {\n        bool good = true;\n        long\
    \ long sum = 0;\n        for (int v = 0; v < int(p.size()); ++v) if ((mask >>\
    \ v) & 1u) {\n            good &= ancestor(p, root, v);\n            for (int\
    \ u = p[v]; u != -1; u = p[u])\n                good &= !((mask >> u) & 1u);\n\
    \            sum += w[v];\n        }\n        if (good) best = std::max(best,\
    \ sum);\n    }\n    return best;\n}\n// Recompute from scratch by recursive traversal\
    \ on the small oracle forests.\nstatic long long rec(const std::vector<int>& p,\n\
    \    const std::vector<long long>& w, int root) {\n    long long sum = 0;\n  \
    \  for (int v = 0; v < int(p.size()); ++v)\n        if (p[v] == root) sum += rec(p,\
    \ w, v);\n    return root == -1 ? sum : std::max(w[root], sum);\n}\nint main()\
    \ {\n    std::mt19937 rng(371984);\n    for (int n : {0, 1, 2, 5, 8, 17, 84, 229})\
    \ {\n        for (int t = 0; t < 28; ++t) {\n            std::vector<int> order(n),\
    \ p(n);\n            std::iota(order.begin(), order.end(), 0);\n            std::shuffle(order.begin(),\
    \ order.end(), rng);\n            for (int i = 0; i < n; ++i) {\n            \
    \    int k = int(rng() % (i + 1));\n                p[order[i]] = k == i ? -1\
    \ : order[k];\n            }\n            std::vector<long long> w(n);\n     \
    \       DynamicMaximumWeightAntichain d(p, w);\n            for (int q = 0; q\
    \ < 90; ++q) {\n                if (n) {\n                    int v = int(rng()\
    \ % n);\n                    d.set_weight(v, w[v] = int(rng() % 201) - 100);\n\
    \                }\n                auto expected = [&](int v) {\n           \
    \         return n <= 8 ? exhaustive(p, w, v) : rec(p, w, v);\n              \
    \  };\n                assert(d.best_all() == expected(-1));\n               \
    \ for (int i = 0; i < std::min(3, n); ++i) {\n                    int v = int(rng()\
    \ % n);\n                    assert(d.best_subtree(v) == expected(v));\n     \
    \           }\n            }\n        }\n    }\n    DynamicMaximumWeightAntichain\
    \ bounds({-1, 0, 0, 2, 2},\n                                          {0, 0, 0,\
    \ 0, LLONG_MAX});\n    assert(bounds.best_all() == LLONG_MAX);\n    bounds.set_weight(4,\
    \ LLONG_MIN);\n    assert(bounds.best_all() == 0);\n    bounds.set_weight(3, LLONG_MAX);\n\
    \    assert(bounds.best_all() == LLONG_MAX);\n    for (const std::vector<int>&\
    \ p : {std::vector<int>{1, 0}, {0}, {3}, {-2}}) {\n        bool rejected = false;\n\
    \        try {\n            DynamicMaximumWeightAntichain d(p, std::vector<long\
    \ long>(p.size()));\n        } catch (const std::invalid_argument&) { rejected\
    \ = true; }\n        assert(rejected);\n    }\n    std::vector<int> path(100000);\n\
    \    std::iota(path.begin(), path.end(), -1);\n    DynamicMaximumWeightAntichain\
    \ deep(path, std::vector<long long>(path.size(), -5));\n    deep.set_weight(99999,\
    \ 7);\n    deep.set_weight(42, 18);\n    assert(deep.best_all() == 18 && deep.best_subtree(43)\
    \ == 7);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicAntichain.hpp
  isVerificationFile: false
  path: tests/dynamic_antichain.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_antichain.cpp
layout: document
redirect_from:
- /library/tests/dynamic_antichain.cpp
- /library/tests/dynamic_antichain.cpp.html
title: tests/dynamic_antichain.cpp
---
