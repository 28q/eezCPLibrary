---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/cut_forest_fold.hpp
    title: "\u6307\u5B9A\u8FBA\u3092\u5207\u3063\u305F\u6728\u306E\u6210\u5206\u96C6\
      \u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/cut_forest_fold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/cut_forest_fold.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n// Nonempty undirected\
    \ tree. Fold order is DFS preorder from root, visiting\n// adjacency in input\
    \ edge order. op must be associative with identity e.\ntemplate<class T, class\
    \ Op>\nclass CutForestFold {\n    int n_, root_;\n    T e_;\n    Op op_;\n   \
    \ std::vector<int> tin_, tout_, child_;\n    std::vector<T> seg_;\n\n    T fold(int\
    \ first, int last) const {\n        auto l = std::size_t(n_) + first, r = std::size_t(n_)\
    \ + last;\n        T left = e_, right = e_;\n        for (; l < r; l /= 2, r /=\
    \ 2) {\n            if (l & 1) left = op_(left, seg_[l++]);\n            if (r\
    \ & 1) right = op_(seg_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n\npublic:\n    CutForestFold(const std::vector<std::pair<int, int>>& edges,\n\
    \                  const std::vector<T>& values, T e, Op op, int root = 0)\n \
    \       : root_(root), e_(std::move(e)), op_(std::move(op)) {\n        if (values.empty()\
    \ || values.size() > std::size_t(std::numeric_limits<int>::max()) ||\n       \
    \     edges.size() != values.size() - 1)\n            throw std::invalid_argument(\"\
    expected nonempty tree with n-1 edges\");\n        n_ = static_cast<int>(values.size());\n\
    \        if (root < 0 || root >= n_) throw std::out_of_range(\"root vertex\");\n\
    \        std::vector<std::vector<std::pair<int, int>>> adj(n_);\n        for (int\
    \ id = 0; id < n_ - 1; ++id) {\n            auto [u, v] = edges[id];\n       \
    \     if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range(\"edge\
    \ endpoint\");\n            adj[u].emplace_back(v, id);\n            adj[v].emplace_back(u,\
    \ id);\n        }\n        tin_.assign(n_, -1);\n        tout_.resize(n_);\n \
    \       child_.resize(n_ - 1);\n        seg_.assign(std::size_t(n_) * 2, e_);\n\
    \        struct Frame { int v, edge; std::size_t next; };\n        std::vector<Frame>\
    \ dfs{{root, -1, 0}};\n        int clock = 1;\n        tin_[root] = 0;\n     \
    \   seg_[n_] = values[root];\n        while (!dfs.empty()) {\n            auto&\
    \ f = dfs.back();\n            if (f.next == adj[f.v].size()) {\n            \
    \    tout_[f.v] = clock;\n                dfs.pop_back();\n                continue;\n\
    \            }\n            const auto [v, id] = adj[f.v][f.next++];\n       \
    \     if (id == f.edge) continue;\n            if (tin_[v] >= 0) throw std::invalid_argument(\"\
    cycle in tree\");\n            child_[id] = v;\n            tin_[v] = clock++;\n\
    \            seg_[std::size_t(n_) + tin_[v]] = values[v];\n            dfs.push_back({v,\
    \ id, 0});\n        }\n        if (clock != n_) throw std::invalid_argument(\"\
    disconnected tree\");\n        for (int i = n_; --i > 0;)\n            seg_[i]\
    \ = op_(seg_[std::size_t(i) * 2], seg_[std::size_t(i) * 2 + 1]);\n    }\n\n  \
    \  void set(int v, T value) {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"\
    vertex index\");\n        auto i = std::size_t(n_) + tin_[v];\n        seg_[i]\
    \ = std::move(value);\n        while ((i /= 2) != 0) seg_[i] = op_(seg_[2*i],\
    \ seg_[2*i+1]);\n    }\n\n    // Return (rootmost vertex, preorder fold) for each\
    \ component, in preorder\n    // of those vertices. Cut IDs refer to the original\
    \ input order.\n    std::vector<std::pair<int, T>> fold_components(const std::vector<int>&\
    \ cut_edges) const {\n        std::vector<int> cuts;\n        cuts.reserve(cut_edges.size());\n\
    \        for (int id : cut_edges) {\n            if (id < 0 || id >= n_ - 1) throw\
    \ std::out_of_range(\"cut edge index\");\n            cuts.push_back(child_[id]);\n\
    \        }\n        std::sort(cuts.begin(), cuts.end(), [&](int x, int y) { return\
    \ tin_[x] < tin_[y]; });\n        cuts.erase(std::unique(cuts.begin(), cuts.end()),\
    \ cuts.end());\n\n        std::vector<std::pair<int, T>> answer;\n        answer.reserve(cuts.size()\
    \ + 1);\n        struct Frame { std::size_t component; int next; };\n        std::vector<Frame>\
    \ stack;\n        auto push = [&](int v) {\n            stack.push_back({answer.size(),\
    \ tin_[v]});\n            answer.emplace_back(v, e_);\n        };\n        auto\
    \ append_gap = [&](const Frame& f, int last) {\n            auto& value = answer[f.component].second;\n\
    \            if (f.next < last) value = op_(value, fold(f.next, last));\n    \
    \    };\n        auto finish = [&] {\n            const auto& f = stack.back();\n\
    \            append_gap(f, tout_[answer[f.component].first]);\n            stack.pop_back();\n\
    \        };\n\n        push(root_);\n        for (int v : cuts) {\n          \
    \  while (tout_[answer[stack.back().component].first] <= tin_[v]) finish();\n\
    \            auto& parent = stack.back();\n            append_gap(parent, tin_[v]);\n\
    \            parent.next = tout_[v];\n            push(v);\n        }\n      \
    \  while (!stack.empty()) finish();\n        return answer;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"tests/cut_forest_fold.cpp\"\n#include <cassert>\n#include\
    \ <functional>\n#include <numeric>\n#include <random>\n#include <string>\n\nusing\
    \ eez::daily::CutForestFold;\nusing Edges = std::vector<std::pair<int, int>>;\n\
    const auto concat = [](const std::string& a, const std::string& b) { return a\
    \ + b; };\n\nvoid check(\n    const Edges& edges, int root, std::mt19937& rng,\
    \ int rounds\n) {\n    const int n = edges.size() + 1;\n    std::vector<std::string>\
    \ val(n);\n    for (int i = 0; i < n; ++i) val[i] = std::to_string(i) + \";\"\
    ;\n    CutForestFold fold(edges, val, std::string(), concat, root);\n\n    std::vector<std::vector<std::pair<int,\
    \ int>>> adj(n);\n    for (int i = 0; i < n - 1; ++i) {\n        auto [a, b] =\
    \ edges[i];\n        adj[a].emplace_back(b, i);\n        adj[b].emplace_back(a,\
    \ i);\n    }\n    std::vector<int> preorder;\n    auto dfs = [&](auto&& self,\
    \ int v, int parent) -> void {\n        preorder.push_back(v);\n        for (auto\
    \ [u, id] : adj[v]) if (u != parent) self(self, u, v);\n    };\n    dfs(dfs, root,\
    \ -1);\n    for (int q = 0; q < rounds; ++q) {\n        const int p = rng() %\
    \ n;\n        val[p] = (q % 4 ? std::string(\"(\") + std::to_string(p) + \",\"\
    \ + std::to_string(q) + \")\" : \"\");\n        fold.set(p, val[p]);\n       \
    \ std::vector<int> cuts;\n        if (q == 1) {\n            cuts.resize(n - 1);\n\
    \            std::iota(cuts.begin(), cuts.end(), 0);\n        } else if (q > 1\
    \ && n > 1) {\n            for (int i = rng() % (n * 2); i > 0; --i) cuts.push_back(rng()\
    \ % (n - 1));\n        }\n        std::shuffle(cuts.begin(), cuts.end(), rng);\n\
    \        std::vector<bool> removed(edges.size());\n        for (int id : cuts)\
    \ removed[id] = true;\n        std::vector<int> belong(n, -1);\n        std::vector<std::pair<int,\
    \ std::string>> want;\n        for (int v : preorder) {\n            if (belong[v]\
    \ < 0) {\n                const int group = want.size();\n                want.emplace_back(v,\
    \ \"\");\n                std::vector<int> queue{v};\n                belong[v]\
    \ = group;\n                for (std::size_t i = 0; i < queue.size(); ++i)\n \
    \                   for (auto [u, id] : adj[queue[i]]) if (!removed[id] && belong[u]\
    \ == -1) {\n                        belong[u] = group;\n                     \
    \   queue.push_back(u);\n                    }\n            }\n            want[belong[v]].second\
    \ += val[v];\n        }\n        assert(fold.fold_components(cuts) == want);\n\
    \        std::string all;\n        for (int v : preorder) all += val[v];\n   \
    \     const auto uncut = fold.fold_components({});\n        assert(uncut.size()\
    \ == 1 && uncut[0].first == root && uncut[0].second == all);\n    }\n}\n\nint\
    \ main() {\n    std::mt19937 rng(2284);\n    check({}, 0, rng, 20);\n    for (int\
    \ t = 0; t < 1000; ++t) {\n        const int n = 1 + rng() % 36;\n        Edges\
    \ edges;\n        for (int v = 1; v < n; ++v) {\n            int p = rng() % v;\n\
    \            if (t % 4 == 0) p = v - 1;\n            if (t % 4 == 1) p = 0;\n\
    \            if (rng() % 2) edges.emplace_back(p, v);\n            else edges.emplace_back(v,\
    \ p);\n        }\n        std::shuffle(edges.begin(), edges.end(), rng);\n   \
    \     check(edges, rng() % n, rng, 40);\n    }\n\n    const int n = 150000;\n\
    \    Edges chain;\n    for (int i = 1; i < n; ++i) chain.emplace_back(i - 1, i);\n\
    \    CutForestFold large(chain, std::vector<int>(n, 1), 0, std::plus<int>());\n\
    \    large.set(n / 2, 4);\n    const auto two = large.fold_components({n / 2 -\
    \ 1, n / 2 - 1});\n    assert(two.size() == 2 && two[0].second == n / 2 && two[1].second\
    \ == n / 2 + 3);\n\n    auto rejects = [](auto f) {\n        try { f(); } catch\
    \ (const std::logic_error&) { return; }\n        assert(false);\n    };\n    rejects([]\
    \ { CutForestFold f(Edges{}, std::vector<int>{}, 0, std::plus<int>()); });\n \
    \   rejects([] { CutForestFold f(Edges{}, std::vector<int>(2), 0, std::plus<int>());\
    \ });\n    rejects([] { CutForestFold f(Edges{{0, 1}, {0, 1}}, std::vector<int>(3),\
    \ 0, std::plus<int>()); });\n    rejects([] { CutForestFold f(Edges{{1, 2}, {1,\
    \ 2}}, std::vector<int>(3), 0, std::plus<int>()); });\n    rejects([] { CutForestFold\
    \ f(Edges{{0, 2}}, std::vector<int>(2), 0, std::plus<int>()); });\n    rejects([]\
    \ { CutForestFold f(Edges{}, std::vector<int>(1), 0, std::plus<int>(), 1); });\n\
    \    rejects([&] { large.set(-1, 0); });\n    rejects([&] { large.fold_components({n\
    \ - 1}); });\n}\n"
  code: "#include \"../daily/tree/cut_forest_fold.hpp\"\n#include <cassert>\n#include\
    \ <functional>\n#include <numeric>\n#include <random>\n#include <string>\n\nusing\
    \ eez::daily::CutForestFold;\nusing Edges = std::vector<std::pair<int, int>>;\n\
    const auto concat = [](const std::string& a, const std::string& b) { return a\
    \ + b; };\n\nvoid check(\n    const Edges& edges, int root, std::mt19937& rng,\
    \ int rounds\n) {\n    const int n = edges.size() + 1;\n    std::vector<std::string>\
    \ val(n);\n    for (int i = 0; i < n; ++i) val[i] = std::to_string(i) + \";\"\
    ;\n    CutForestFold fold(edges, val, std::string(), concat, root);\n\n    std::vector<std::vector<std::pair<int,\
    \ int>>> adj(n);\n    for (int i = 0; i < n - 1; ++i) {\n        auto [a, b] =\
    \ edges[i];\n        adj[a].emplace_back(b, i);\n        adj[b].emplace_back(a,\
    \ i);\n    }\n    std::vector<int> preorder;\n    auto dfs = [&](auto&& self,\
    \ int v, int parent) -> void {\n        preorder.push_back(v);\n        for (auto\
    \ [u, id] : adj[v]) if (u != parent) self(self, u, v);\n    };\n    dfs(dfs, root,\
    \ -1);\n    for (int q = 0; q < rounds; ++q) {\n        const int p = rng() %\
    \ n;\n        val[p] = (q % 4 ? std::string(\"(\") + std::to_string(p) + \",\"\
    \ + std::to_string(q) + \")\" : \"\");\n        fold.set(p, val[p]);\n       \
    \ std::vector<int> cuts;\n        if (q == 1) {\n            cuts.resize(n - 1);\n\
    \            std::iota(cuts.begin(), cuts.end(), 0);\n        } else if (q > 1\
    \ && n > 1) {\n            for (int i = rng() % (n * 2); i > 0; --i) cuts.push_back(rng()\
    \ % (n - 1));\n        }\n        std::shuffle(cuts.begin(), cuts.end(), rng);\n\
    \        std::vector<bool> removed(edges.size());\n        for (int id : cuts)\
    \ removed[id] = true;\n        std::vector<int> belong(n, -1);\n        std::vector<std::pair<int,\
    \ std::string>> want;\n        for (int v : preorder) {\n            if (belong[v]\
    \ < 0) {\n                const int group = want.size();\n                want.emplace_back(v,\
    \ \"\");\n                std::vector<int> queue{v};\n                belong[v]\
    \ = group;\n                for (std::size_t i = 0; i < queue.size(); ++i)\n \
    \                   for (auto [u, id] : adj[queue[i]]) if (!removed[id] && belong[u]\
    \ == -1) {\n                        belong[u] = group;\n                     \
    \   queue.push_back(u);\n                    }\n            }\n            want[belong[v]].second\
    \ += val[v];\n        }\n        assert(fold.fold_components(cuts) == want);\n\
    \        std::string all;\n        for (int v : preorder) all += val[v];\n   \
    \     const auto uncut = fold.fold_components({});\n        assert(uncut.size()\
    \ == 1 && uncut[0].first == root && uncut[0].second == all);\n    }\n}\n\nint\
    \ main() {\n    std::mt19937 rng(2284);\n    check({}, 0, rng, 20);\n    for (int\
    \ t = 0; t < 1000; ++t) {\n        const int n = 1 + rng() % 36;\n        Edges\
    \ edges;\n        for (int v = 1; v < n; ++v) {\n            int p = rng() % v;\n\
    \            if (t % 4 == 0) p = v - 1;\n            if (t % 4 == 1) p = 0;\n\
    \            if (rng() % 2) edges.emplace_back(p, v);\n            else edges.emplace_back(v,\
    \ p);\n        }\n        std::shuffle(edges.begin(), edges.end(), rng);\n   \
    \     check(edges, rng() % n, rng, 40);\n    }\n\n    const int n = 150000;\n\
    \    Edges chain;\n    for (int i = 1; i < n; ++i) chain.emplace_back(i - 1, i);\n\
    \    CutForestFold large(chain, std::vector<int>(n, 1), 0, std::plus<int>());\n\
    \    large.set(n / 2, 4);\n    const auto two = large.fold_components({n / 2 -\
    \ 1, n / 2 - 1});\n    assert(two.size() == 2 && two[0].second == n / 2 && two[1].second\
    \ == n / 2 + 3);\n\n    auto rejects = [](auto f) {\n        try { f(); } catch\
    \ (const std::logic_error&) { return; }\n        assert(false);\n    };\n    rejects([]\
    \ { CutForestFold f(Edges{}, std::vector<int>{}, 0, std::plus<int>()); });\n \
    \   rejects([] { CutForestFold f(Edges{}, std::vector<int>(2), 0, std::plus<int>());\
    \ });\n    rejects([] { CutForestFold f(Edges{{0, 1}, {0, 1}}, std::vector<int>(3),\
    \ 0, std::plus<int>()); });\n    rejects([] { CutForestFold f(Edges{{1, 2}, {1,\
    \ 2}}, std::vector<int>(3), 0, std::plus<int>()); });\n    rejects([] { CutForestFold\
    \ f(Edges{{0, 2}}, std::vector<int>(2), 0, std::plus<int>()); });\n    rejects([]\
    \ { CutForestFold f(Edges{}, std::vector<int>(1), 0, std::plus<int>(), 1); });\n\
    \    rejects([&] { large.set(-1, 0); });\n    rejects([&] { large.fold_components({n\
    \ - 1}); });\n}\n"
  dependsOn:
  - daily/tree/cut_forest_fold.hpp
  isVerificationFile: false
  path: tests/cut_forest_fold.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/cut_forest_fold.cpp
layout: document
redirect_from:
- /library/tests/cut_forest_fold.cpp
- /library/tests/cut_forest_fold.cpp.html
title: tests/cut_forest_fold.cpp
---
