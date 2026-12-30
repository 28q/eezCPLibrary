---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/tree/CommonIntervalIndex.hpp
    title: "\u8907\u6570\u9806\u5217\u3067\u5024\u96C6\u5408\u304C\u9023\u7D9A\u3059\
      \u308B\u5171\u901A\u533A\u9593\u306E\u5224\u5B9A\u30FB\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/common_interval_decomposition_tree
    links:
    - https://judge.yosupo.jp/problem/common_interval_decomposition_tree
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/common_interval_decomposition_tree\"\
    \n#line 2 \"fast/tree/CommonIntervalIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/CommonIntervalIndex.hpp.html\n\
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
    \ : 1);\n        }\n        return ans;\n    }\n};\n} // namespace eez::fast\n\
    #line 3 \"verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp\"\
    \nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n int\
    \ n;if(!(std::cin>>n))return 0;\n std::vector<std::vector<int>> a(1,std::vector<int>(n));for(auto&v:a.front())std::cin>>v;\n\
    \ const eez::fast::CommonIntervalIndex d(a);\n std::cout<<d.nodes().size()<<'\\\
    n';\n for(const auto& x:d.nodes())std::cout<<x.parent<<' '<<x.l<<' '<<x.r-1<<'\
    \ '<<(x.linear?\"linear\":\"prime\")<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/common_interval_decomposition_tree\"\
    \n#include \"../../fast/tree/CommonIntervalIndex.hpp\"\n#include <iostream>\n\
    #include <vector>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ int n;if(!(std::cin>>n))return 0;\n std::vector<std::vector<int>> a(1,std::vector<int>(n));for(auto&v:a.front())std::cin>>v;\n\
    \ const eez::fast::CommonIntervalIndex d(a);\n std::cout<<d.nodes().size()<<'\\\
    n';\n for(const auto& x:d.nodes())std::cout<<x.parent<<' '<<x.l<<' '<<x.r-1<<'\
    \ '<<(x.linear?\"linear\":\"prime\")<<'\\n';\n}\n"
  dependsOn:
  - fast/tree/CommonIntervalIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-common-interval-decomposition-tree.test.cpp
---
