---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/common_interval_index.cpp
    title: tests/common_interval_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp
    title: verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/tree/CommonIntervalIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/tree/CommonIntervalIndex.hpp
  bundledCode: "#line 2 \"fast/tree/CommonIntervalIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/CommonIntervalIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Half-open\
    \ position intervals whose values are consecutive in every row.\n// The rows need\
    \ not include the identity permutation.\nclass CommonIntervalIndex {\npublic:\n\
    \    struct Node {\n        int l,r,parent;\n        bool linear;\n        std::vector<int>\
    \ children;\n    };\nprivate:\n    int n_ = 0;\n    std::vector<Node> nodes_;\n\
    \    std::vector<long long> starts_, ends_, above_;\n    std::vector<int> boundary_;\n\
    \n    // At a fixed right endpoint, store sum(max - min - length + 1)\n    //\
    \ over rows for each possible left endpoint. Zero means common.\n    struct Gaps\
    \ {\n        int n;\n        std::vector<long long> mn, tag;\n        explicit\
    \ Gaps(int n_): n(n_),mn(4*n),tag(4*n) {}\n        void add(int a,int b,long long\
    \ x,int p,int l,int r) {\n            if (a <= l && r <= b) {\n              \
    \  mn[p] += x;\n                tag[p] += x;\n                return;\n      \
    \      }\n            int mid = (l+r)/2;\n            if (a < mid) add(a,b,x,2*p,l,mid);\n\
    \            if (b > mid) add(a,b,x,2*p+1,mid,r);\n            mn[p] = tag[p]+std::min(mn[2*p],mn[2*p+1]);\n\
    \        }\n        void add(int a,int b,long long x) {\n            if (a < b)\
    \ add(a,b,x,1,0,n);\n        }\n        int last(int stop,int p,int l,int r,long\
    \ long shift) const {\n            if (l >= stop || mn[p]+shift > 0) return -1;\n\
    \            if (r-l == 1) return l;\n            int mid = (l+r)/2;\n       \
    \     shift += tag[p];\n            int z = last(stop,2*p+1,mid,r,shift);\n  \
    \          return z == -1 ? last(stop,2*p,l,mid,shift) : z;\n        }\n     \
    \   int last(int stop) const { return last(stop,1,0,n,0); }\n    };\n\n    void\
    \ decompose(const std::vector<std::vector<int>>& rows) {\n        Gaps gaps(n_);\n\
    \        const int k = int(rows.size());\n        std::vector<std::vector<int>>\
    \ low(k),high(k);\n        std::vector<int> roots;\n        // roots are the maximal\
    \ common intervals of the processed prefix.\n        for (int i = 0; i < n_; ++i)\
    \ {\n            gaps.add(0,i,-k);\n            for (int j = 0; j < k; ++j) {\n\
    \                auto extend = [&](std::vector<int>& s,bool max) {\n         \
    \           const auto& a = rows[j];\n                    while (!s.empty() &&\
    \ (max ? a[s.back()] < a[i] : a[s.back()] > a[i])) {\n                       \
    \ int q = s.back();\n                        s.pop_back();\n                 \
    \       gaps.add(s.empty() ? 0 : s.back()+1,q+1,max ? a[i]-a[q] : a[q]-a[i]);\n\
    \                    }\n                    s.push_back(i);\n                };\n\
    \                extend(low[j],false);\n                extend(high[j],true);\n\
    \            }\n            int v = int(nodes_.size());\n            nodes_.push_back({i,i+1,-1,true,{}});\n\
    \            while (!roots.empty()) {\n                int l = gaps.last(nodes_[v].l);\n\
    \                if (l < 0) break;\n                int u = roots.back();\n  \
    \              if (l > nodes_[u].l) {\n                    // The new suffix overlaps\
    \ the previous root: its last\n                    // child and v continue the\
    \ same linear run in each row.\n                    roots.pop_back();\n      \
    \              nodes_[u].r = i+1;\n                    nodes_[u].children.push_back(v);\n\
    \                    v = u;\n                } else {\n                    //\
    \ Exactly two blocks always make a linear node. A\n                    // larger\
    \ minimal suffix has no proper nonsingleton run.\n                    int first\
    \ = int(roots.size())-1;\n                    while (nodes_[roots[first]].l >\
    \ l) --first;\n                    std::vector<int> children(roots.begin()+first,roots.end());\n\
    \                    children.push_back(v);\n                    roots.resize(first);\n\
    \                    v = int(nodes_.size());\n                    nodes_.push_back({l,i+1,-1,children.size()==2,std::move(children)});\n\
    \                }\n            }\n            roots.push_back(v);\n        }\n\
    \        // Renumber in breadth-first order, even for trees of linear depth.\n\
    \        std::vector<int> order{roots[0]};\n        for (std::size_t i = 0; i\
    \ < order.size(); ++i) {\n            auto& x = nodes_[order[i]];\n          \
    \  for (int& c : x.children) {\n                nodes_[c].parent = int(i);\n \
    \               order.push_back(c);\n                c = int(order.size())-1;\n\
    \            }\n        }\n        std::vector<Node> out;\n        out.reserve(order.size());\n\
    \        for (int id : order) out.push_back(std::move(nodes_[id]));\n        nodes_.swap(out);\n\
    \    }\n\n    void index() {\n        starts_.assign(n_+1,0);\n        ends_.assign(n_+1,0);\n\
    \        above_.assign(nodes_.size(),0);\n        boundary_.assign(2*n_,int(nodes_.size()));\n\
    \        for (int v = 0; v < int(nodes_.size()); ++v) {\n            const auto&\
    \ x = nodes_[v];\n            int k = int(x.children.size());\n            //\
    \ A leaf or prime contributes only itself; each internal linear\n            //\
    \ node contributes every consecutive run of >= 2 children.\n            if (!x.linear\
    \ || !k) {\n                ++starts_[x.l+1];\n                ++ends_[x.r];\n\
    \            }\n            for (int i = 0; i < k; ++i) {\n                int\
    \ c = x.children[i];\n                const auto& y = nodes_[c];\n           \
    \     if (i) boundary_[n_+y.l] = v;\n                above_[c] = above_[v]+(x.linear\
    \ ? 1LL*(i+1)*(k-i)-1 : 1);\n                if (x.linear) {\n               \
    \     starts_[y.l+1] += k-1-i;\n                    ends_[y.r] += i;\n       \
    \         }\n            }\n        }\n        for (int i = 1; i <= n_; ++i) {\n\
    \            starts_[i] += starts_[i-1];\n            ends_[i] += ends_[i-1];\n\
    \        }\n        for (int i = n_-1; i > 0; --i)\n            boundary_[i] =\
    \ std::min(boundary_[2*i],boundary_[2*i+1]);\n    }\n\n    struct Span { int node,\
    \ left, right; };\n    Span span(int l,int r) const {\n        // [l,r) has >=2\
    \ positions. The smallest parent-before-child ID\n        // of an internal boundary\
    \ is the LCA of l and r-1.\n        int v = int(nodes_.size());\n        for (int\
    \ a = n_+l+1,b = n_+r; a < b; a /= 2,b /= 2) {\n            if (a&1) v = std::min(v,boundary_[a++]);\n\
    \            if (b&1) v = std::min(v,boundary_[--b]);\n        }\n        const\
    \ auto& ch = nodes_[v].children;\n        auto child = [&](int pos) {\n      \
    \      return int(std::lower_bound(ch.begin(),ch.end(),pos,\n                [&](int\
    \ c,int p) { return nodes_[c].r <= p; })-ch.begin());\n        };\n        return\
    \ {v,child(l),child(r-1)};\n    }\n    void check(int l,int r) const {\n     \
    \   if (l < 0 || l > r || r > n_) throw std::out_of_range(\"position interval\"\
    );\n    }\n\npublic:\n    explicit CommonIntervalIndex(const std::vector<std::vector<int>>&\
    \ rows) {\n        if (rows.empty()) throw std::invalid_argument(\"no permutations\"\
    );\n        constexpr auto lim = std::size_t(std::numeric_limits<int>::max());\n\
    \        if (rows.size() > lim || rows[0].size() > lim/4)\n            throw std::length_error(\"\
    permutations too large\");\n        n_ = int(rows[0].size());\n        std::vector<int>\
    \ seen(n_,-1);\n        for (int i = 0; i < int(rows.size()); ++i) {\n       \
    \     if (rows[i].size() != std::size_t(n_)) throw std::invalid_argument(\"row\
    \ length\");\n            for (int x : rows[i]) {\n                if (x < 0 ||\
    \ x >= n_ || seen[x] == i)\n                    throw std::invalid_argument(\"\
    not a permutation\");\n                seen[x] = i;\n            }\n        }\n\
    \        if (n_) decompose(rows);\n        index();\n    }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    long long total() const { return ends_[n_];\
    \ }\n    std::pair<int,int> closure(int l,int r) const {\n        check(l,r);\n\
    \        if (l == r) throw std::invalid_argument(\"empty interval\");\n      \
    \  if (l+1 == r) return {l,r};\n        auto [v,i,j] = span(l,r);\n        const\
    \ auto& x = nodes_[v];\n        if (!x.linear) return {x.l,x.r};\n        return\
    \ {nodes_[x.children[i]].l,nodes_[x.children[j]].r};\n    }\n    bool is_common(int\
    \ l,int r) const {\n        check(l,r);\n        return l < r && closure(l,r)\
    \ == std::pair{l,r};\n    }\n    long long count_inside(int l,int r) const {\n\
    \        check(l,r);\n        if (l == r) return 0;\n        long long ans = ends_[r]-starts_[l];\n\
    \        if (l && r < n_) {\n            // Restore intervals with start < l AND\
    \ end > r, i.e. those\n            // containing [l-1,r+1). At the LCA choose\
    \ both outer endpoints.\n            auto [v,i,j] = span(l-1,r+1);\n         \
    \   const auto& x = nodes_[v];\n            ans += above_[v]+(x.linear ? 1LL*(i+1)*(int(x.children.size())-j)\
    \ : 1);\n        }\n        return ans;\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/CommonIntervalIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/tree/CommonIntervalIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Half-open\
    \ position intervals whose values are consecutive in every row.\n// The rows need\
    \ not include the identity permutation.\nclass CommonIntervalIndex {\npublic:\n\
    \    struct Node {\n        int l,r,parent;\n        bool linear;\n        std::vector<int>\
    \ children;\n    };\nprivate:\n    int n_ = 0;\n    std::vector<Node> nodes_;\n\
    \    std::vector<long long> starts_, ends_, above_;\n    std::vector<int> boundary_;\n\
    \n    // At a fixed right endpoint, store sum(max - min - length + 1)\n    //\
    \ over rows for each possible left endpoint. Zero means common.\n    struct Gaps\
    \ {\n        int n;\n        std::vector<long long> mn, tag;\n        explicit\
    \ Gaps(int n_): n(n_),mn(4*n),tag(4*n) {}\n        void add(int a,int b,long long\
    \ x,int p,int l,int r) {\n            if (a <= l && r <= b) {\n              \
    \  mn[p] += x;\n                tag[p] += x;\n                return;\n      \
    \      }\n            int mid = (l+r)/2;\n            if (a < mid) add(a,b,x,2*p,l,mid);\n\
    \            if (b > mid) add(a,b,x,2*p+1,mid,r);\n            mn[p] = tag[p]+std::min(mn[2*p],mn[2*p+1]);\n\
    \        }\n        void add(int a,int b,long long x) {\n            if (a < b)\
    \ add(a,b,x,1,0,n);\n        }\n        int last(int stop,int p,int l,int r,long\
    \ long shift) const {\n            if (l >= stop || mn[p]+shift > 0) return -1;\n\
    \            if (r-l == 1) return l;\n            int mid = (l+r)/2;\n       \
    \     shift += tag[p];\n            int z = last(stop,2*p+1,mid,r,shift);\n  \
    \          return z == -1 ? last(stop,2*p,l,mid,shift) : z;\n        }\n     \
    \   int last(int stop) const { return last(stop,1,0,n,0); }\n    };\n\n    void\
    \ decompose(const std::vector<std::vector<int>>& rows) {\n        Gaps gaps(n_);\n\
    \        const int k = int(rows.size());\n        std::vector<std::vector<int>>\
    \ low(k),high(k);\n        std::vector<int> roots;\n        // roots are the maximal\
    \ common intervals of the processed prefix.\n        for (int i = 0; i < n_; ++i)\
    \ {\n            gaps.add(0,i,-k);\n            for (int j = 0; j < k; ++j) {\n\
    \                auto extend = [&](std::vector<int>& s,bool max) {\n         \
    \           const auto& a = rows[j];\n                    while (!s.empty() &&\
    \ (max ? a[s.back()] < a[i] : a[s.back()] > a[i])) {\n                       \
    \ int q = s.back();\n                        s.pop_back();\n                 \
    \       gaps.add(s.empty() ? 0 : s.back()+1,q+1,max ? a[i]-a[q] : a[q]-a[i]);\n\
    \                    }\n                    s.push_back(i);\n                };\n\
    \                extend(low[j],false);\n                extend(high[j],true);\n\
    \            }\n            int v = int(nodes_.size());\n            nodes_.push_back({i,i+1,-1,true,{}});\n\
    \            while (!roots.empty()) {\n                int l = gaps.last(nodes_[v].l);\n\
    \                if (l < 0) break;\n                int u = roots.back();\n  \
    \              if (l > nodes_[u].l) {\n                    // The new suffix overlaps\
    \ the previous root: its last\n                    // child and v continue the\
    \ same linear run in each row.\n                    roots.pop_back();\n      \
    \              nodes_[u].r = i+1;\n                    nodes_[u].children.push_back(v);\n\
    \                    v = u;\n                } else {\n                    //\
    \ Exactly two blocks always make a linear node. A\n                    // larger\
    \ minimal suffix has no proper nonsingleton run.\n                    int first\
    \ = int(roots.size())-1;\n                    while (nodes_[roots[first]].l >\
    \ l) --first;\n                    std::vector<int> children(roots.begin()+first,roots.end());\n\
    \                    children.push_back(v);\n                    roots.resize(first);\n\
    \                    v = int(nodes_.size());\n                    nodes_.push_back({l,i+1,-1,children.size()==2,std::move(children)});\n\
    \                }\n            }\n            roots.push_back(v);\n        }\n\
    \        // Renumber in breadth-first order, even for trees of linear depth.\n\
    \        std::vector<int> order{roots[0]};\n        for (std::size_t i = 0; i\
    \ < order.size(); ++i) {\n            auto& x = nodes_[order[i]];\n          \
    \  for (int& c : x.children) {\n                nodes_[c].parent = int(i);\n \
    \               order.push_back(c);\n                c = int(order.size())-1;\n\
    \            }\n        }\n        std::vector<Node> out;\n        out.reserve(order.size());\n\
    \        for (int id : order) out.push_back(std::move(nodes_[id]));\n        nodes_.swap(out);\n\
    \    }\n\n    void index() {\n        starts_.assign(n_+1,0);\n        ends_.assign(n_+1,0);\n\
    \        above_.assign(nodes_.size(),0);\n        boundary_.assign(2*n_,int(nodes_.size()));\n\
    \        for (int v = 0; v < int(nodes_.size()); ++v) {\n            const auto&\
    \ x = nodes_[v];\n            int k = int(x.children.size());\n            //\
    \ A leaf or prime contributes only itself; each internal linear\n            //\
    \ node contributes every consecutive run of >= 2 children.\n            if (!x.linear\
    \ || !k) {\n                ++starts_[x.l+1];\n                ++ends_[x.r];\n\
    \            }\n            for (int i = 0; i < k; ++i) {\n                int\
    \ c = x.children[i];\n                const auto& y = nodes_[c];\n           \
    \     if (i) boundary_[n_+y.l] = v;\n                above_[c] = above_[v]+(x.linear\
    \ ? 1LL*(i+1)*(k-i)-1 : 1);\n                if (x.linear) {\n               \
    \     starts_[y.l+1] += k-1-i;\n                    ends_[y.r] += i;\n       \
    \         }\n            }\n        }\n        for (int i = 1; i <= n_; ++i) {\n\
    \            starts_[i] += starts_[i-1];\n            ends_[i] += ends_[i-1];\n\
    \        }\n        for (int i = n_-1; i > 0; --i)\n            boundary_[i] =\
    \ std::min(boundary_[2*i],boundary_[2*i+1]);\n    }\n\n    struct Span { int node,\
    \ left, right; };\n    Span span(int l,int r) const {\n        // [l,r) has >=2\
    \ positions. The smallest parent-before-child ID\n        // of an internal boundary\
    \ is the LCA of l and r-1.\n        int v = int(nodes_.size());\n        for (int\
    \ a = n_+l+1,b = n_+r; a < b; a /= 2,b /= 2) {\n            if (a&1) v = std::min(v,boundary_[a++]);\n\
    \            if (b&1) v = std::min(v,boundary_[--b]);\n        }\n        const\
    \ auto& ch = nodes_[v].children;\n        auto child = [&](int pos) {\n      \
    \      return int(std::lower_bound(ch.begin(),ch.end(),pos,\n                [&](int\
    \ c,int p) { return nodes_[c].r <= p; })-ch.begin());\n        };\n        return\
    \ {v,child(l),child(r-1)};\n    }\n    void check(int l,int r) const {\n     \
    \   if (l < 0 || l > r || r > n_) throw std::out_of_range(\"position interval\"\
    );\n    }\n\npublic:\n    explicit CommonIntervalIndex(const std::vector<std::vector<int>>&\
    \ rows) {\n        if (rows.empty()) throw std::invalid_argument(\"no permutations\"\
    );\n        constexpr auto lim = std::size_t(std::numeric_limits<int>::max());\n\
    \        if (rows.size() > lim || rows[0].size() > lim/4)\n            throw std::length_error(\"\
    permutations too large\");\n        n_ = int(rows[0].size());\n        std::vector<int>\
    \ seen(n_,-1);\n        for (int i = 0; i < int(rows.size()); ++i) {\n       \
    \     if (rows[i].size() != std::size_t(n_)) throw std::invalid_argument(\"row\
    \ length\");\n            for (int x : rows[i]) {\n                if (x < 0 ||\
    \ x >= n_ || seen[x] == i)\n                    throw std::invalid_argument(\"\
    not a permutation\");\n                seen[x] = i;\n            }\n        }\n\
    \        if (n_) decompose(rows);\n        index();\n    }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    long long total() const { return ends_[n_];\
    \ }\n    std::pair<int,int> closure(int l,int r) const {\n        check(l,r);\n\
    \        if (l == r) throw std::invalid_argument(\"empty interval\");\n      \
    \  if (l+1 == r) return {l,r};\n        auto [v,i,j] = span(l,r);\n        const\
    \ auto& x = nodes_[v];\n        if (!x.linear) return {x.l,x.r};\n        return\
    \ {nodes_[x.children[i]].l,nodes_[x.children[j]].r};\n    }\n    bool is_common(int\
    \ l,int r) const {\n        check(l,r);\n        return l < r && closure(l,r)\
    \ == std::pair{l,r};\n    }\n    long long count_inside(int l,int r) const {\n\
    \        check(l,r);\n        if (l == r) return 0;\n        long long ans = ends_[r]-starts_[l];\n\
    \        if (l && r < n_) {\n            // Restore intervals with start < l AND\
    \ end > r, i.e. those\n            // containing [l-1,r+1). At the LCA choose\
    \ both outer endpoints.\n            auto [v,i,j] = span(l-1,r+1);\n         \
    \   const auto& x = nodes_[v];\n            ans += above_[v]+(x.linear ? 1LL*(i+1)*(int(x.children.size())-j)\
    \ : 1);\n        }\n        return ans;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/tree/CommonIntervalIndex.hpp
  requiredBy:
  - tests/common_interval_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp
documentation_of: fast/tree/CommonIntervalIndex.hpp
layout: document
title: "\u8907\u6570\u9806\u5217\u3067\u5024\u96C6\u5408\u304C\u9023\u7D9A\u3059\u308B\
  \u5171\u901A\u533A\u9593\u306E\u5224\u5B9A\u30FB\u500B\u6570"
---

同じ長さの順列を複数与える。位置区間 `[l,r)` が、全ての行で
連続した値の集合をなすとき、これを共通区間と呼ぶ。
例えば並びが違っても、どの行でも3個の連続整数を含む同じ位置区間ならよい。
連続整数の開始値は行ごとに異なってよい。

共通区間を二次個まで列挙せず、共通区間の判定・最小包含区間・
指定窓に含まれる共通区間の数を返す索引を構築する。入力は構築後に不要。

## API

`#include "fast/tree/CommonIntervalIndex.hpp"`、型は `eez::fast::CommonIntervalIndex`。

- `CommonIntervalIndex(const std::vector<std::vector<int>>& rows)`:
  1行以上、各行は同じ長さ `n` で `[0,n)` の順列。恒等順列を含む必要はない。
  `n=0` は可。行数0・長さ不一致・非順列は `std::invalid_argument`。
  `n > INT_MAX/4` または行数が `INT_MAX` を超えると `std::length_error`。
- `nodes() const`: 強共通区間の木への参照。強共通区間は、どの共通区間とも
  包含・被包含・非交差のいずれかである共通区間。各 `Node` は
  `l,r,parent,linear,children` を持つ。根の番号は0で `parent=-1`。
  ノード番号は幅優先順、子は位置順。葉は `linear=true`。
  `n=0` では木は空。
- `is_common(l,r)`: 共通区間なら `true`。空区間は `false`。
- `closure(l,r)`: `[l,r)` を含む最小の共通区間をペアで返す。
  空区間は `std::invalid_argument`。
- `count_inside(l,r)`: `[l,r)` の中の空でない共通区間数。
  `total()` は全体の共通区間数。個数は `long long`。
  上限は `n(n+1)/2`、空区間の個数は0。
- 問い合わせは半開区間で、`0 <= l <= r <= n` の範囲外は
  `std::out_of_range`。

```cpp
#include "fast/tree/CommonIntervalIndex.hpp"
#include <cassert>
#include <utility>

int main() {
    eez::fast::CommonIntervalIndex idx({ {1,0,2,3}, {2,3,1,0} });
    assert(idx.is_common(0,2));
    assert(!idx.is_common(1,3));
    const std::pair<int,int> enclosing{0,3};
    assert(idx.closure(1,3) == enclosing);
    assert(idx.count_inside(0,3) == 5);
}
```

## 仕組み

右端を進め、各左端に対して各行の
`max - min - (区間長 - 1)` の和を管理する。各項は非負で、和0が共通区間を表す。
最大値・最小値の変化を単調スタックで列挙して区間加算し、
最小値セグメント木から指定位置より左にある最も右の0を探す。

交差する共通区間では、どの行でも値集合の和・積と両側の差が連続する。
位置は順列で値への全単射になっているため、これらは共通区間である。
この性質を使い、処理済み接頭辞の極大共通区間を森の根として持つ。
新たに連結する最も短い接尾辞の左端が、隣接していない以前の根の内部にあれば、
その根との差から、もっと右に共通接尾辞が得られて矛盾する。

隣接する根の内部から始まる場合、その根の交差部分と差の両方が共通なので
強い子を割らずに根を二分できる。子が3個以上の prime ノードは
2個以上の子の真の連続部分を共通区間にできないため、この根は linear。
その最後の子と追加部分も各行で連続し、元の並びと同じ向きに伸びるので、
同じ linear ノードを延長する（増加・減少の選択は行ごとに独立）。
接尾辞の左端が根の境界にちょうど合えば、2ブロック結合は linear、
3個以上の結合は prime。追加部分を含まない複数ブロックは
以前の極大性により結合できず、追加部分を含む真の接尾辞は
より右の0がないことにより結合できない。

これにより各共通区間は、葉・prime ノード全体・linear ノードの
2個以上の連続する子の列のいずれかに一意に対応する。
ある位置境界を子の境界とするノード番号を記録し、端点間の最小番号を取ると
両端の最小共通祖先になる。prime なら祖先全体、linear なら
両端を含む子を端にして最小包含区間を復元できる。

窓 `[l,r)` 内の個数は「終端が `r` 以下」から「開始が `l` 未満」を引き、
「開始が `l` 未満かつ終端が `r` より大きい」を足し戻す。
最後は `[l-1,r+1)` を含む区間数に等しく、その最小共通祖先での選択数と、
さらに上の祖先の寄与の和で求める（窓が外端に接する場合は足し戻し不要）。

## 計算量と実測

行数 `k`、長さ `n` として前処理 `O(kn log n)`、
構築中の作業領域は `O(kn)`、後に保持する索引は `O(n)`。
各行の単調スタックと森の結合は線形回数、区間加算と境界探索が対数時間。
`is_common`、`closure`、`count_inside` は `O(log n)`、
`total` と `nodes()` の参照取得は `O(1)`。

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、各3シードの中央値。
比較側は全区間を直接列挙し、各窓の答えを二次元表に前計算する。
そのため照会は定数時間だが、表に `O(n²)` メモリが必要。
下表の時間は「構築 / 全照会」。

| 入力 | 照会数 | 本実装 | 全列挙表 |
| --- | ---: | ---: | ---: |
| 16位置・ランダム3行 | 20万 | 0.0115 / 7.18 ms | 0.00205 / 0.224 ms |
| 2,000位置・ランダム1行 | 20万 | 0.539 / 39.5 ms | 9.67 / 1.22 ms |
| 2,000位置・ブロック交換3行 | 20万 | 1.19 / 15.7 ms | 15.7 / 1.51 ms |
| 50万位置・単調1行 | 10万 | 0.274 / 0.0866 s（約83.6 MiB） | 未計測 |
| 50万位置・ランダム1行 | 10万 | 0.237 / 0.0796 s（約84.4 MiB） | 未計測 |
| 50万位置・ブロック交換3行 | 10万 | 0.595 / 0.0199 s（約133 MiB） | 未計測 |

小規模または照会が非常に多ければ、メモリが許す限り全列挙表の方が速い場合がある。
表を比較したケースは全照会一致。大規模の単調列は全件を閉形式で確認、
他の2入力は各シード80件の短い窓を直接照合した。

Library Checker の `common_interval_decomposition_tree` の公式生成30ケースを
ローカルの公式チェッカーで確認した。これは1順列の木のみの検証で、
複数順列・窓照会は独立全列挙で確認した。オンライン提出はしていない。
