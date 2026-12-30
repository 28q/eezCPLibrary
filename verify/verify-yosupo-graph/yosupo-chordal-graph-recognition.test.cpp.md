---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/Chordal.hpp
    title: "\u5F26\u30B0\u30E9\u30D5\u306E\u5224\u5B9A\u30FB\u5F69\u8272\u30FB\u6700\
      \u5927\u30AF\u30EA\u30FC\u30AF\u30FB\u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\
      \u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/chordal_graph_recognition
    links:
    - https://judge.yosupo.jp/problem/chordal_graph_recognition
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/chordal_graph_recognition\"\
    \n#line 2 \"fast/graph/Chordal.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/Chordal.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nclass Chordal {\n    using V = std::vector<int>;\n\
    \    using Graph = std::vector<V>;\n    V order_, hole_, color_, clique_, parent_;\n\
    \    Graph bags_;\n\n    // Only used on failure. Components of the as yet unchosen\
    \ subgraph\n    // at selection time v are subtrees of a reverse union forest.\n\
    \    static V obstruction(const Graph& g, const V& seq, const V& pos) {\n    \
    \    int n = int(seq.size());\n        V dsu(n,-1), rep(n), size(n);\n       \
    \ auto find = [&](int v) {\n            while (dsu[v]>=0) {\n                if\
    \ (dsu[dsu[v]]>=0) dsu[v] = dsu[dsu[v]];\n                v = dsu[v];\n      \
    \      }\n            return v;\n        };\n        Graph child(n);\n       \
    \ for (int i=n-1; i>=0; --i) {\n            int v = seq[i], a = v;\n         \
    \   for (int w : g[v]) if (pos[w] > i) {\n                int b = find(w);\n \
    \               if (a == b) continue;\n                child[v].push_back(rep[b]);\n\
    \                if (dsu[a] > dsu[b]) std::swap(a,b);\n                dsu[a]\
    \ += dsu[b]; dsu[b] = a;\n            }\n            rep[a] = v;\n           \
    \ size[v] = -dsu[a];\n        }\n\n        // Distinct earlier neighbors of a\
    \ subtree, minus internal vertices\n        // having a later neighbor, gives\
    \ its external boundary cardinality.\n        V stack, post;\n        for (int\
    \ v=0; v<n; ++v) if (dsu[v]<0) stack.push_back(rep[v]);\n        while (!stack.empty())\
    \ {\n            int v = stack.back(); stack.pop_back();\n            post.push_back(v);\n\
    \            for (int w : child[v]) stack.push_back(w);\n        }\n        std::reverse(post.begin(),post.end());\n\
    \        V bit(n+1), last(n), inside(n+1);\n        auto add = [&](int i,int d){\
    \ for (; i<=n; i+=i&-i) bit[i]+=d; };\n        auto sum = [&](int i){ int s=0;\
    \ for (; i; i-=i&-i) s+=bit[i]; return s; };\n        int first = n;\n       \
    \ for (int i=1; i<=n; ++i) {\n            int v = post[i-1], earlier = 0;\n  \
    \          for (int w : g[v]) if (pos[w]<pos[v]) {\n                ++earlier;\n\
    \                if (last[w]) add(last[w],-1);\n                add(i,1);\n  \
    \              last[w] = i;\n            }\n            inside[i] = inside[i-1]+(earlier\
    \ < int(g[v].size()));\n            int j = i-size[v];\n            int boundary\
    \ = sum(i)-sum(j)-(inside[i]-inside[j]);\n            if (boundary > earlier)\
    \ first = std::min(first,pos[v]);\n        }\n        if (first == n) throw std::logic_error(\"\
    Chordal boundary\");\n        int p = seq[first], w = -1, u = -1;\n        V pred(n,-1),\
    \ adj(n), queue{p};\n        for (int v : g[p]) adj[v] = 1;\n        pred[p] =\
    \ p;\n        for (int i=0; i<int(queue.size()) && u<0; ++i) {\n            int\
    \ v = queue[i];\n            for (int x : g[v]) {\n                if (pos[x]<first)\
    \ {\n                    if (!adj[x]) { w = v; u = x; break; }\n             \
    \   } else if (pred[x]<0) {\n                    pred[x] = v;\n              \
    \      queue.push_back(x);\n                }\n            }\n        }\n    \
    \    if (u<0) throw std::logic_error(\"Chordal path\");\n\n        // Here u is\
    \ not adjacent to p but belongs to the clique boundary.\n        // MCS guarantees\
    \ some earlier neighbor x of p is not adjacent to w.\n        std::fill(adj.begin(),adj.end(),0);\n\
    \        for (int v : g[w]) adj[v] = 1;\n        int x = -1;\n        for (int\
    \ v : g[p]) if (pos[v]<first && !adj[v]) { x = v; break; }\n        if (x<0) throw\
    \ std::logic_error(\"Chordal witness\");\n        std::fill(adj.begin(),adj.end(),0);\n\
    \        for (int v : g[x]) adj[v] = 1;\n        V cycle{u};\n        for (int\
    \ v=w;; v=pred[v]) {\n            cycle.push_back(v);\n            if (adj[v])\
    \ break;\n        }\n        cycle.push_back(x);\n        return cycle;\n    }\n\
    \npublic:\n    struct Solution {\n        __int128_t weight = 0;\n        V ids;\n\
    \        std::vector<long long> cover; // multiplicity of each elimination clique\n\
    \    };\n\n    Chordal(int n,const std::vector<std::pair<int,int>>& edges) {\n\
    \        if (n<0) throw std::invalid_argument(\"Chordal size\");\n        if (n>INT_MAX/4)\
    \ throw std::length_error(\"Chordal size\");\n        Graph g(n);\n        for\
    \ (auto [u,v] : edges) {\n            if (u<0 || v<0 || u>=n || v>=n) throw std::out_of_range(\"\
    Chordal endpoint\");\n            if (u!=v) { g[u].push_back(v); g[v].push_back(u);\
    \ }\n        }\n        V mark(n,-1);\n        for (int v=0; v<n; ++v) {\n   \
    \         int k = 0;\n            for (int w : g[v]) if (mark[w]!=v) {\n     \
    \           mark[w] = v;\n                g[v][k++] = w;\n            }\n    \
    \        g[v].resize(k);\n        }\n        // Maximum cardinality search with\
    \ stale entries in lower buckets.\n        Graph bucket(n), children(n), bag(n);\n\
    \        V seq, degree(n), pos(n,-1), parent(n,-1);\n        int best = 0;\n \
    \       for (int i=0; i<n; ++i) bucket[0].push_back(i);\n        for (int i=0;\
    \ i<n; ++i) {\n            while (bucket[best].empty() || pos[bucket[best].back()]>=0)\
    \ {\n                if (bucket[best].empty()) --best;\n                else bucket[best].pop_back();\n\
    \            }\n            int v = bucket[best].back();\n            bucket[best].pop_back();\n\
    \            seq.push_back(v);\n            pos[v] = i;\n            bag[v].push_back(v);\n\
    \            for (int w : g[v]) {\n                if (pos[w]<0) {\n         \
    \           bucket[++degree[w]].push_back(w);\n                    best = std::max(best,degree[w]);\n\
    \                } else {\n                    bag[v].push_back(w);\n        \
    \            if (parent[v]<0 || pos[w]>pos[parent[v]]) parent[v] = w;\n      \
    \          }\n            }\n            if (parent[v]>=0) children[parent[v]].push_back(v);\n\
    \        }\n        // The earlier neighbors of v must lie in the clique of the\n\
    \        // latest such neighbor. Group by that parent for a linear check.\n \
    \       std::fill(mark.begin(),mark.end(),-1);\n        for (int p : seq) {\n\
    \            for (int x : bag[p]) mark[x] = p;\n            for (int v : children[p])\
    \ for (int x : bag[v]) if (x!=v && mark[x]!=p) {\n                hole_ = obstruction(g,seq,pos);\n\
    \                return;\n            }\n        }\n        color_.assign(n,-1);\n\
    \        std::fill(mark.begin(),mark.end(),-1);\n        int largest = -1;\n \
    \       for (int v : seq) {\n            if (largest<0 || bag[v].size()>bag[largest].size())\
    \ largest = v;\n            for (int w : bag[v]) if (w!=v) mark[color_[w]] = v;\n\
    \            int c = 0;\n            while (mark[c]==v) ++c;\n            color_[v]\
    \ = c;\n        }\n        if (largest>=0) clique_ = bag[largest];\n        order_.assign(seq.rbegin(),seq.rend());\n\
    \        parent_ = std::move(parent);\n        bags_ = std::move(bag);\n    }\n\
    \    bool chordal() const { return hole_.empty(); }\n    const V& order() const\
    \ { return order_; }\n    const V& hole() const { return hole_; }\n    const V&\
    \ color() const { return color_; }\n    const V& clique() const { return clique_;\
    \ }\n    const Graph& bags() const { return bags_; }\n    const V& parent() const\
    \ { return parent_; }\n\n    // Raise a clique price only when its first eliminated\
    \ vertex is still\n    // undercovered. In reverse, hit every positive-price clique\
    \ exactly once.\n    Solution independent(const std::vector<long long>& weights)\
    \ const {\n        if (!chordal()) throw std::logic_error(\"Chordal hole\");\n\
    \        if (weights.size()!=order_.size()) throw std::invalid_argument(\"Chordal\
    \ weights\");\n        Solution ans;\n        ans.cover.assign(weights.size(),0);\n\
    \        std::vector<__int128_t> need(weights.begin(),weights.end());\n      \
    \  for (int v : order_) if (need[v]>0) {\n            auto d = static_cast<long\
    \ long>(need[v]);\n            ans.cover[v] = d;\n            for (int w : bags_[v])\
    \ need[w]-=d;\n        }\n        std::vector<unsigned char> used(weights.size());\n\
    \        for (auto it=order_.rbegin(); it!=order_.rend(); ++it) {\n          \
    \  int v = *it;\n            if (!ans.cover[v]) continue;\n            bool hit\
    \ = false;\n            for (int w : bags_[v]) if (used[w]) { hit = true; break;\
    \ }\n            if (!hit) {\n                ans.ids.push_back(v);\n        \
    \        used[v] = 1;\n                ans.weight += weights[v];\n           \
    \ }\n        }\n        return ans;\n    }\n};\n\n} // namespace eez::fast\n#line\
    \ 3 \"verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp\"\n\
    #include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m;if(!(std::cin>>n>>m))return 0;\n std::vector<std::pair<int,int>> es(m);for(auto&\
    \ [u,v]:es)std::cin>>u>>v;\n eez::fast::Chordal f(n,es);std::cout<<(f.chordal()?\"\
    YES\\n\":\"NO\\n\");if(!f.chordal())std::cout<<f.hole().size()<<'\\n';\n const\
    \ auto& v=f.chordal()?f.order():f.hole();for(size_t i=0;i<v.size();++i){if(i)std::cout<<'\
    \ ';std::cout<<v[i];}std::cout<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/chordal_graph_recognition\"\
    \n#include \"../../fast/graph/Chordal.hpp\"\n#include <iostream>\nint main(){\n\
    \ std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return\
    \ 0;\n std::vector<std::pair<int,int>> es(m);for(auto& [u,v]:es)std::cin>>u>>v;\n\
    \ eez::fast::Chordal f(n,es);std::cout<<(f.chordal()?\"YES\\n\":\"NO\\n\");if(!f.chordal())std::cout<<f.hole().size()<<'\\\
    n';\n const auto& v=f.chordal()?f.order():f.hole();for(size_t i=0;i<v.size();++i){if(i)std::cout<<'\
    \ ';std::cout<<v[i];}std::cout<<'\\n';\n}\n"
  dependsOn:
  - fast/graph/Chordal.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp
---
