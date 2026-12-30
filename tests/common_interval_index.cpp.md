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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ : 1);\n        }\n        return ans;\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"tests/common_interval_index.cpp\"\n#include <cassert>\n#include <numeric>\n\
    #include <random>\n#include <set>\n\nusing Index = eez::fast::CommonIntervalIndex;\n\
    using P = std::pair<int,int>;\nusing Rows = std::vector<std::vector<int>>;\nstatic\
    \ void check(const Rows& rows) {\n    const Index t(rows);\n    const int n =\
    \ int(rows[0].size());\n    std::set<P> common, strong, decomposition;\n    for\
    \ (int l = 0; l < n; ++l) for (int r = l+1; r <= n; ++r) {\n        bool good\
    \ = true;\n        for (const auto& a : rows) {\n            const auto [lo,hi]\
    \ = std::minmax_element(a.begin()+l,a.begin()+r);\n            good &= *hi-*lo\
    \ == r-l-1;\n        }\n        if (good) common.emplace(l,r);\n    }\n    for\
    \ (auto [l,r] : common) {\n        bool strong_interval = true;\n        for (auto\
    \ [a,b] : common)\n            if ((l<a && a<r && r<b) || (a<l && l<b && b<r))\
    \ strong_interval = false;\n        if (strong_interval) strong.emplace(l,r);\n\
    \    }\n    const auto& nodes = t.nodes();\n    std::set<P> actual;\n    for (std::size_t\
    \ i = 0; i < nodes.size(); ++i) {\n        const auto& a = nodes[i];\n       \
    \ assert(actual.emplace(a.l,a.r).second);\n        if (i == 0) assert(a.parent\
    \ == -1 && a.l == 0 && a.r == n);\n        else assert(a.parent >= 0 && std::size_t(a.parent)\
    \ < i);\n        if (a.children.empty()) {\n            assert(a.r == a.l+1);\n\
    \            assert(decomposition.emplace(a.l,a.r).second);\n        } else {\n\
    \            assert(a.children.size() >= 2);\n            int expected = a.l;\n\
    \            for (int c : a.children) {\n                assert(std::size_t(c)\
    \ > i && std::size_t(c) < nodes.size());\n                assert(nodes[c].parent\
    \ == int(i) && nodes[c].l == expected);\n                expected = nodes[c].r;\n\
    \            }\n            assert(expected == a.r);\n            if (a.linear)\
    \ {\n                for (std::size_t l = 0; l < a.children.size(); ++l)\n   \
    \                 for (std::size_t r = l+1; r < a.children.size(); ++r)\n    \
    \                    assert(decomposition.emplace(nodes[a.children[l]].l,nodes[a.children[r]].r).second);\n\
    \            } else {\n                assert(decomposition.emplace(a.l,a.r).second);\n\
    \            }\n        }\n    }\n    assert(strong == actual && common == decomposition\
    \ && t.total() == static_cast<long long>(common.size()));\n    for (int l = 0;\
    \ l <= n; ++l) for (int r = l; r <= n; ++r) {\n        const P span{l,r};\n  \
    \      long long inside = 0;\n        P closure{0,n};\n        for (auto [a,b]\
    \ : common) {\n            inside += l <= a && b <= r;\n            if (a <= l\
    \ && r <= b && b-a < closure.second-closure.first) closure = {a,b};\n        }\n\
    \        assert(t.count_inside(l,r) == inside);\n        assert(t.is_common(l,r)\
    \ == common.contains(span));\n        if (l != r) assert(t.closure(l,r) == closure);\n\
    \    }\n}\n\ntemplate<class E,class F> static void rejects(F f) {\n    try { f();\
    \ } catch (const E&) { return; }\n    assert(false);\n}\n\nint main() {\n    for\
    \ (int n = 0; n <= 7; ++n) {\n        Rows r(1,std::vector<int>(n));\n       \
    \ std::iota(r[0].begin(),r[0].end(),0);\n        do { check(r); } while (std::next_permutation(r[0].begin(),r[0].end()));\n\
    \    }\n    std::mt19937 rng(522019);\n    for (int i = 0; i < 1800; ++i) {\n\
    \        Rows r(1+rng()%5,std::vector<int>(rng()%18));\n        for (auto& row\
    \ : r) {\n            std::iota(row.begin(),row.end(),0);\n            std::shuffle(row.begin(),row.end(),rng);\n\
    \        }\n        check(r);\n    }\n    const int n = 80000;\n    Rows big(2,std::vector<int>(n));\n\
    \    std::iota(big[0].begin(),big[0].end(),0);\n    std::iota(big[1].rbegin(),big[1].rend(),0);\n\
    \    Index t(big);\n    assert(t.total() == 1LL*n*(n+1)/2);\n    assert(t.count_inside(100,1000)\
    \ == 900LL*901/2);\n    assert(t.is_common(1000,10000));\n    rejects<std::invalid_argument>([]{Index\
    \ t(Rows{});});\n    rejects<std::invalid_argument>([]{Index t(Rows{{0},{0,1}});});\n\
    \    rejects<std::invalid_argument>([]{Index t(Rows{{0,0}});});\n    rejects<std::invalid_argument>([]{Index\
    \ t(Rows{{1}});});\n    rejects<std::invalid_argument>([&]{t.closure(1,1);});\n\
    \    rejects<std::out_of_range>([&]{t.count_inside(-1,3);});\n    rejects<std::out_of_range>([&]{t.is_common(6,5);});\n\
    \    rejects<std::out_of_range>([&]{t.closure(0,n+1);});\n}\n"
  code: "#include \"../fast/tree/CommonIntervalIndex.hpp\"\n#include <cassert>\n#include\
    \ <numeric>\n#include <random>\n#include <set>\n\nusing Index = eez::fast::CommonIntervalIndex;\n\
    using P = std::pair<int,int>;\nusing Rows = std::vector<std::vector<int>>;\nstatic\
    \ void check(const Rows& rows) {\n    const Index t(rows);\n    const int n =\
    \ int(rows[0].size());\n    std::set<P> common, strong, decomposition;\n    for\
    \ (int l = 0; l < n; ++l) for (int r = l+1; r <= n; ++r) {\n        bool good\
    \ = true;\n        for (const auto& a : rows) {\n            const auto [lo,hi]\
    \ = std::minmax_element(a.begin()+l,a.begin()+r);\n            good &= *hi-*lo\
    \ == r-l-1;\n        }\n        if (good) common.emplace(l,r);\n    }\n    for\
    \ (auto [l,r] : common) {\n        bool strong_interval = true;\n        for (auto\
    \ [a,b] : common)\n            if ((l<a && a<r && r<b) || (a<l && l<b && b<r))\
    \ strong_interval = false;\n        if (strong_interval) strong.emplace(l,r);\n\
    \    }\n    const auto& nodes = t.nodes();\n    std::set<P> actual;\n    for (std::size_t\
    \ i = 0; i < nodes.size(); ++i) {\n        const auto& a = nodes[i];\n       \
    \ assert(actual.emplace(a.l,a.r).second);\n        if (i == 0) assert(a.parent\
    \ == -1 && a.l == 0 && a.r == n);\n        else assert(a.parent >= 0 && std::size_t(a.parent)\
    \ < i);\n        if (a.children.empty()) {\n            assert(a.r == a.l+1);\n\
    \            assert(decomposition.emplace(a.l,a.r).second);\n        } else {\n\
    \            assert(a.children.size() >= 2);\n            int expected = a.l;\n\
    \            for (int c : a.children) {\n                assert(std::size_t(c)\
    \ > i && std::size_t(c) < nodes.size());\n                assert(nodes[c].parent\
    \ == int(i) && nodes[c].l == expected);\n                expected = nodes[c].r;\n\
    \            }\n            assert(expected == a.r);\n            if (a.linear)\
    \ {\n                for (std::size_t l = 0; l < a.children.size(); ++l)\n   \
    \                 for (std::size_t r = l+1; r < a.children.size(); ++r)\n    \
    \                    assert(decomposition.emplace(nodes[a.children[l]].l,nodes[a.children[r]].r).second);\n\
    \            } else {\n                assert(decomposition.emplace(a.l,a.r).second);\n\
    \            }\n        }\n    }\n    assert(strong == actual && common == decomposition\
    \ && t.total() == static_cast<long long>(common.size()));\n    for (int l = 0;\
    \ l <= n; ++l) for (int r = l; r <= n; ++r) {\n        const P span{l,r};\n  \
    \      long long inside = 0;\n        P closure{0,n};\n        for (auto [a,b]\
    \ : common) {\n            inside += l <= a && b <= r;\n            if (a <= l\
    \ && r <= b && b-a < closure.second-closure.first) closure = {a,b};\n        }\n\
    \        assert(t.count_inside(l,r) == inside);\n        assert(t.is_common(l,r)\
    \ == common.contains(span));\n        if (l != r) assert(t.closure(l,r) == closure);\n\
    \    }\n}\n\ntemplate<class E,class F> static void rejects(F f) {\n    try { f();\
    \ } catch (const E&) { return; }\n    assert(false);\n}\n\nint main() {\n    for\
    \ (int n = 0; n <= 7; ++n) {\n        Rows r(1,std::vector<int>(n));\n       \
    \ std::iota(r[0].begin(),r[0].end(),0);\n        do { check(r); } while (std::next_permutation(r[0].begin(),r[0].end()));\n\
    \    }\n    std::mt19937 rng(522019);\n    for (int i = 0; i < 1800; ++i) {\n\
    \        Rows r(1+rng()%5,std::vector<int>(rng()%18));\n        for (auto& row\
    \ : r) {\n            std::iota(row.begin(),row.end(),0);\n            std::shuffle(row.begin(),row.end(),rng);\n\
    \        }\n        check(r);\n    }\n    const int n = 80000;\n    Rows big(2,std::vector<int>(n));\n\
    \    std::iota(big[0].begin(),big[0].end(),0);\n    std::iota(big[1].rbegin(),big[1].rend(),0);\n\
    \    Index t(big);\n    assert(t.total() == 1LL*n*(n+1)/2);\n    assert(t.count_inside(100,1000)\
    \ == 900LL*901/2);\n    assert(t.is_common(1000,10000));\n    rejects<std::invalid_argument>([]{Index\
    \ t(Rows{});});\n    rejects<std::invalid_argument>([]{Index t(Rows{{0},{0,1}});});\n\
    \    rejects<std::invalid_argument>([]{Index t(Rows{{0,0}});});\n    rejects<std::invalid_argument>([]{Index\
    \ t(Rows{{1}});});\n    rejects<std::invalid_argument>([&]{t.closure(1,1);});\n\
    \    rejects<std::out_of_range>([&]{t.count_inside(-1,3);});\n    rejects<std::out_of_range>([&]{t.is_common(6,5);});\n\
    \    rejects<std::out_of_range>([&]{t.closure(0,n+1);});\n}\n"
  dependsOn:
  - fast/tree/CommonIntervalIndex.hpp
  isVerificationFile: false
  path: tests/common_interval_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/common_interval_index.cpp
layout: document
redirect_from:
- /library/tests/common_interval_index.cpp
- /library/tests/common_interval_index.cpp.html
title: tests/common_interval_index.cpp
---
