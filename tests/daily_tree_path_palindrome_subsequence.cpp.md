---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/TreePathPalindromeSubsequence.hpp
    title: "\u6728\u30D1\u30B9\u4E0A\u306E\u6700\u9577\u56DE\u6587\u90E8\u5206\u5217\
      \ (TreePathPalindromeSubsequence)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/TreePathPalindromeSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathPalindromeSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass TreePathPalindromeSubsequence {\n    using Cell\
    \ = std::uint16_t;\n    static constexpr Cell missing = std::numeric_limits<Cell>::max();\n\
    \    int n = 0, best = 0;\n    std::vector<Cell> hop, dp;\n\n    void check(int\
    \ u) const {\n        if (u < 0 || u >= n) throw std::out_of_range(\"tree palindrome\
    \ endpoint\");\n    }\n    int step(int u,int v) const { return hop[static_cast<std::size_t>(v)*n+u];\
    \ }\n    Cell& get(int u,int v) { return dp[index(u,v)]; }\n    Cell get(int u,int\
    \ v) const { return dp[index(u,v)]; }\n    static std::size_t index(int u,int\
    \ v) {\n        if (u > v) std::swap(u,v);\n        return static_cast<std::size_t>(v)*(v+1)/2+u;\n\
    \    }\n\npublic:\n    template<class Labels>\n    TreePathPalindromeSubsequence(const\
    \ Labels& labels,std::span<const std::pair<int,int>> edges) {\n        if (labels.size()\
    \ > missing) throw std::length_error(\"tree palindrome too many vertices\");\n\
    \        n = static_cast<int>(labels.size());\n        if (edges.size() != static_cast<std::size_t>(n\
    \ ? n-1 : 0))\n            throw std::invalid_argument(\"expected a tree\");\n\
    \        if (!n) return;\n        const std::size_t vn = n;\n        if (vn >\
    \ hop.max_size()/vn || vn+1 > dp.max_size()/vn)\n            throw std::length_error(\"\
    tree palindrome table\");\n        std::vector<std::vector<int>> g(n);\n     \
    \   for (auto [u,v] : edges) {\n            check(u); check(v);\n            g[u].push_back(v);\
    \ g[v].push_back(u);\n        }\n        hop.assign(vn*vn,missing);\n        std::vector<int>\
    \ visit;\n        visit.reserve(n);\n        for (int r = 0; r < n; ++r) {\n \
    \           auto* row = hop.data()+static_cast<std::size_t>(r)*vn;\n         \
    \   visit.clear(); visit.push_back(r); row[r] = static_cast<Cell>(r);\n      \
    \      for (std::size_t i = 0; i < visit.size(); ++i) {\n                const\
    \ int u = visit[i];\n                for (int v : g[u]) if (row[v] == missing)\
    \ { row[v] = static_cast<Cell>(u); visit.push_back(v); }\n            }\n    \
    \        if (visit.size() != vn) throw std::invalid_argument(\"expected a connected\
    \ tree\");\n        }\n\n        dp.assign(vn*(vn+1)/2,0);\n        best = 1;\n\
    \        for (int u = 0; u < n; ++u) get(u,u) = 1;\n        std::vector<std::pair<int,int>>\
    \ pending;\n        for (int u = 0; u < n; ++u) for (int v = u+1; v < n; ++v)\
    \ {\n            if (get(u,v)) continue;\n            pending.emplace_back(u,v);\n\
    \            while (!pending.empty()) {\n                const auto [a,b] = pending.back();\n\
    \                const int c = step(a,b), d = step(b,a);\n                if (!get(c,b))\
    \ { pending.emplace_back(c,b); continue; }\n                if (!get(a,d)) { pending.emplace_back(a,d);\
    \ continue; }\n                int j = std::max(get(c,b),get(a,d));\n        \
    \        if (labels[a] == labels[b]) {\n                    if (c == b) j = 2;\n\
    \                    else {\n                        if (!get(c,d)) { pending.emplace_back(c,d);\
    \ continue; }\n                        j = std::max(j,2+get(c,d));\n         \
    \           }\n                }\n                get(a,b) = static_cast<Cell>(j);\n\
    \                best = std::max(best,j);\n                pending.pop_back();\n\
    \            }\n        }\n    }\n\n    int size() const { return n; }\n    int\
    \ maximum_length() const { return best; }\n    int length(int u,int v) const {\
    \ check(u); check(v); return get(u,v); }\n    std::vector<int> subsequence(int\
    \ u,int v) const {\n        check(u); check(v);\n        std::vector<int> left,right;\n\
    \        left.reserve(get(u,v));\n        for (;;) {\n            if (u == v)\
    \ { left.push_back(u); break; }\n            const int a = step(u,v), b = step(v,u),\
    \ target = get(u,v);\n            if (get(a,v) == target) { u = a; continue; }\n\
    \            if (get(u,b) == target) { v = b; continue; }\n            left.push_back(u);\
    \ right.push_back(v);\n            if (a == v) break;\n            u = a; v =\
    \ b;\n        }\n        left.insert(left.end(),right.rbegin(),right.rend());\n\
    \        return left;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_tree_path_palindrome_subsequence.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n\nusing namespace\
    \ eez::daily;\nint main() {\n    using E=std::pair<int,int>;\n    std::mt19937\
    \ rng(420985);\n    assert(TreePathPalindromeSubsequence(std::vector<int>{},{}).maximum_length()==0);\n\
    \    for (int trial=0;trial<2200;++trial) {\n        int n=1+rng()%12;\n     \
    \   std::vector<int> labels(n);\n        std::vector<E> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int v=0;v<n;++v) {\n            labels[v]=rng()%5;\n   \
    \         if (v) {\n                int p=trial%5==0?v-1:static_cast<int>(rng()%v);\n\
    \                edges.emplace_back(p,v);\n                g[p].push_back(v);\
    \ g[v].push_back(p);\n            }\n        }\n        TreePathPalindromeSubsequence\
    \ x(labels,edges);\n        int maximum=0;\n        for (int s=0;s<n;++s) {\n\
    \            std::vector<int> q{s}, prev(n,-1); prev[s]=s;\n            for (std::size_t\
    \ i=0;i<q.size();++i) for (int v:g[q[i]]) if (prev[v]<0) {\n                prev[v]=q[i];\
    \ q.push_back(v);\n            }\n            for (int t=0;t<n;++t) {\n      \
    \          std::vector<int> path{t};\n                while (path.back()!=s) path.push_back(prev[path.back()]);\n\
    \                std::reverse(path.begin(),path.end());\n                std::vector<int>\
    \ sub;\n                int best=0;\n                for (int mask=1;mask<(1<<path.size());++mask)\
    \ {\n                    sub.clear();\n                    for (std::size_t i=0;i<path.size();++i)\
    \ if (mask>>i&1) sub.push_back(labels[path[i]]);\n                    if (static_cast<int>(sub.size())>best\
    \ && std::equal(sub.begin(),sub.end(),sub.rbegin()))\n                       \
    \ best=static_cast<int>(sub.size());\n                }\n                maximum=std::max(maximum,best);\n\
    \                assert(x.length(s,t)==best);\n                const auto got=x.subsequence(s,t);\n\
    \                assert(static_cast<int>(got.size())==best);\n               \
    \ auto path_it=path.begin();\n                for (int i=0;i<best;++i) {\n   \
    \                 const int v=got[i];\n                    path_it=std::find(path_it,path.end(),v);\n\
    \                    assert(path_it!=path.end() && labels[v]==labels[got[best-1-i]]);\n\
    \                    ++path_it;\n                }\n            }\n        }\n\
    \        assert(x.maximum_length()==maximum);\n    }\n    assert(TreePathPalindromeSubsequence(std::string(\"\
    abaca\"),std::vector<E>{ {0,1},{0,2},{2,3},{3,4} }).maximum_length()==3);\n  \
    \  assert(TreePathPalindromeSubsequence(std::string(\"caabadedb\"),\n        std::vector<E>{\
    \ {0,1},{1,2},{1,3},{0,4},{4,5},{4,6},{4,7},{7,8} }).maximum_length()==5);\n \
    \   constexpr int n=2000;\n    std::vector<E> line;\n    for(int v=1;v<n;++v)\
    \ line.emplace_back(v-1,v);\n    const TreePathPalindromeSubsequence chain(std::vector<int>(n,7),line);\n\
    \    assert(chain.maximum_length()==n && chain.subsequence(n-1,0).size()==n);\n\
    \    try {\n        TreePathPalindromeSubsequence bad(std::vector<int>(3),std::vector<E>{\
    \ {0,1},{1,0} });\n        assert(false);\n    } catch (const std::invalid_argument&)\
    \ {}\n}\n"
  code: "#include \"../daily/tree/TreePathPalindromeSubsequence.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    using E=std::pair<int,int>;\n    std::mt19937 rng(420985);\n    assert(TreePathPalindromeSubsequence(std::vector<int>{},{}).maximum_length()==0);\n\
    \    for (int trial=0;trial<2200;++trial) {\n        int n=1+rng()%12;\n     \
    \   std::vector<int> labels(n);\n        std::vector<E> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int v=0;v<n;++v) {\n            labels[v]=rng()%5;\n   \
    \         if (v) {\n                int p=trial%5==0?v-1:static_cast<int>(rng()%v);\n\
    \                edges.emplace_back(p,v);\n                g[p].push_back(v);\
    \ g[v].push_back(p);\n            }\n        }\n        TreePathPalindromeSubsequence\
    \ x(labels,edges);\n        int maximum=0;\n        for (int s=0;s<n;++s) {\n\
    \            std::vector<int> q{s}, prev(n,-1); prev[s]=s;\n            for (std::size_t\
    \ i=0;i<q.size();++i) for (int v:g[q[i]]) if (prev[v]<0) {\n                prev[v]=q[i];\
    \ q.push_back(v);\n            }\n            for (int t=0;t<n;++t) {\n      \
    \          std::vector<int> path{t};\n                while (path.back()!=s) path.push_back(prev[path.back()]);\n\
    \                std::reverse(path.begin(),path.end());\n                std::vector<int>\
    \ sub;\n                int best=0;\n                for (int mask=1;mask<(1<<path.size());++mask)\
    \ {\n                    sub.clear();\n                    for (std::size_t i=0;i<path.size();++i)\
    \ if (mask>>i&1) sub.push_back(labels[path[i]]);\n                    if (static_cast<int>(sub.size())>best\
    \ && std::equal(sub.begin(),sub.end(),sub.rbegin()))\n                       \
    \ best=static_cast<int>(sub.size());\n                }\n                maximum=std::max(maximum,best);\n\
    \                assert(x.length(s,t)==best);\n                const auto got=x.subsequence(s,t);\n\
    \                assert(static_cast<int>(got.size())==best);\n               \
    \ auto path_it=path.begin();\n                for (int i=0;i<best;++i) {\n   \
    \                 const int v=got[i];\n                    path_it=std::find(path_it,path.end(),v);\n\
    \                    assert(path_it!=path.end() && labels[v]==labels[got[best-1-i]]);\n\
    \                    ++path_it;\n                }\n            }\n        }\n\
    \        assert(x.maximum_length()==maximum);\n    }\n    assert(TreePathPalindromeSubsequence(std::string(\"\
    abaca\"),std::vector<E>{ {0,1},{0,2},{2,3},{3,4} }).maximum_length()==3);\n  \
    \  assert(TreePathPalindromeSubsequence(std::string(\"caabadedb\"),\n        std::vector<E>{\
    \ {0,1},{1,2},{1,3},{0,4},{4,5},{4,6},{4,7},{7,8} }).maximum_length()==5);\n \
    \   constexpr int n=2000;\n    std::vector<E> line;\n    for(int v=1;v<n;++v)\
    \ line.emplace_back(v-1,v);\n    const TreePathPalindromeSubsequence chain(std::vector<int>(n,7),line);\n\
    \    assert(chain.maximum_length()==n && chain.subsequence(n-1,0).size()==n);\n\
    \    try {\n        TreePathPalindromeSubsequence bad(std::vector<int>(3),std::vector<E>{\
    \ {0,1},{1,0} });\n        assert(false);\n    } catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/tree/TreePathPalindromeSubsequence.hpp
  isVerificationFile: false
  path: tests/daily_tree_path_palindrome_subsequence.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_tree_path_palindrome_subsequence.cpp
layout: document
redirect_from:
- /library/tests/daily_tree_path_palindrome_subsequence.cpp
- /library/tests/daily_tree_path_palindrome_subsequence.cpp.html
title: tests/daily_tree_path_palindrome_subsequence.cpp
---
