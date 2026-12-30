---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/EdgeCutIndex.hpp
    title: "\u9AD8\u30052\u8FBA\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027\u30FB\u4E09\
      \u8FBA\u9023\u7D50\u6210\u5206"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/EdgeCutIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/EdgeCutIndex.hpp.html\n\
    #include <climits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Static undirected multigraph.\
    \ A nonempty signature consists of the fundamental\n// cycles through an edge.\
    \ The algorithm compares these sets exactly, without hashing.\nclass EdgeCutIndex\
    \ {\n    struct DSU {\n        std::vector<int> p;\n        explicit DSU(int n)\
    \ : p(n,-1) {}\n        int find(int v) { return p[v] < 0 ? v : p[v] = find(p[v]);\
    \ }\n        int unite(int x, int y) {\n            x = find(x);\n           \
    \ y = find(y);\n            if (x == y) return x;\n            if (p[x] > p[y])\
    \ std::swap(x,y);\n            p[x] += p[y];\n            p[y] = x;\n        \
    \    return x;\n        }\n    };\n    std::vector<int> tin_, out_, root_, label_,\
    \ child_, key_;\n    std::vector<std::vector<int>> classes_;\n    int parts_ =\
    \ 0, groups_ = 0;\n\n    void vertex(int v) const {\n        if (v < 0 || v >=\
    \ int(tin_.size())) throw std::out_of_range(\"EdgeCutIndex vertex\");\n    }\n\
    \    void edge(int e) const {\n        if (e < 0 || e >= int(key_.size())) throw\
    \ std::out_of_range(\"EdgeCutIndex edge\");\n    }\n    bool inside(int v, int\
    \ u) const { return tin_[v] <= tin_[u] && tin_[u] < out_[v]; }\n    bool crosses(int\
    \ u, int v, int e) const {\n        int x = child_[e];\n        return x >= 0\
    \ && (inside(x,u) != inside(x,v));\n    }\n\npublic:\n    EdgeCutIndex(int n,\
    \ const std::vector<std::pair<int,int>>& edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    EdgeCutIndex size\");\n        if (edges.size() >= INT_MAX) throw std::length_error(\"\
    EdgeCutIndex edges\");\n        int m = int(edges.size());\n        tin_.assign(n,-1);\n\
    \        out_.resize(n);\n        root_.resize(n);\n        child_.assign(m,-1);\n\
    \        key_.resize(m);\n        std::iota(key_.begin(),key_.end(),0);\n    \
    \    std::vector<int> par(n), up(n,-1), order, card(n), singleton(n), top(n,-1);\n\
    \        order.reserve(n);\n        {\n            std::vector<std::vector<int>>\
    \ adj(n), down(n);\n            for (int e=0; e<m; ++e) {\n                auto\
    \ [u,v] = edges[e];\n                vertex(u);\n                vertex(v);\n\
    \                if (u != v) {\n                    adj[u].push_back(e);\n   \
    \                 adj[v].push_back(e);\n                }\n            }\n   \
    \         // DFS differences: each back edge covers its path up to but not\n \
    \           // including its upper endpoint. XOR is used ONLY on singleton sets.\n\
    \            std::vector<int> stack, cursor(n);\n            for (int r=0; r<n;\
    \ ++r) if (tin_[r] < 0) {\n                ++parts_;\n                par[r] =\
    \ root_[r] = r;\n                tin_[r] = int(order.size());\n              \
    \  order.push_back(r);\n                stack.push_back(r);\n                while\
    \ (!stack.empty()) {\n                    int v = stack.back();\n            \
    \        if (cursor[v] == int(adj[v].size())) {\n                        out_[v]\
    \ = int(order.size());\n                        if (v != r) {\n              \
    \              card[par[v]] += card[v];\n                            singleton[par[v]]\
    \ ^= singleton[v];\n                        }\n                        stack.pop_back();\n\
    \                        continue;\n                    }\n                  \
    \  int e = adj[v][cursor[v]++];\n                    if (e == up[v]) continue;\n\
    \                    int w = edges[e].first ^ edges[e].second ^ v;\n         \
    \           if (tin_[w] < 0) {\n                        par[w] = v;\n        \
    \                up[w] = e;\n                        child_[e] = w;\n        \
    \                root_[w] = r;\n                        tin_[w] = int(order.size());\n\
    \                        order.push_back(w);\n                        stack.push_back(w);\n\
    \                    } else if (tin_[w] < tin_[v]) {\n                       \
    \ down[w].push_back(v);\n                        ++card[v];\n                \
    \        --card[w];\n                        singleton[v] ^= e;\n            \
    \            singleton[w] ^= e;\n                    }\n                }\n  \
    \          }\n            // Paint from deepest upper endpoints first. Each child\
    \ edge is\n            // painted once; the DSU skips runs already painted on\
    \ the way up.\n            DSU skip(n);\n            std::vector<int> next(n);\n\
    \            std::iota(next.begin(),next.end(),0);\n            for (int i=n-1;\
    \ i>=0; --i) {\n                int u = order[i];\n                for (int x\
    \ : down[u]) {\n                    int v = next[skip.find(x)];\n            \
    \        while (tin_[v] > i) {\n                        top[v] = i;\n        \
    \                int w = next[skip.find(par[v])];\n                        next[skip.unite(v,w)]\
    \ = w;\n                        v = w;\n                    }\n              \
    \  }\n            }\n        }\n\n        std::vector<int> head(m+1,-1), prev(n,-1),\
    \ bottom(m,-1);\n        for (int v : order) if (up[v] >= 0) {\n            int\
    \ e = up[v], c = card[v];\n            if (!c) key_[e] = -1;\n            else\
    \ if (c == 1) key_[e] = singleton[v];\n            else {\n                //\
    \ For the nearest ancestor w with equal cardinality, containment\n           \
    \     // S(v) subset S(w) is equivalent to top[v] < tin[w].\n                int&\
    \ w = head[c];\n                while (w >= 0 && !inside(w,v)) w = prev[w];\n\
    \                if (w >= 0 && top[v] < tin_[w]) key_[e] = key_[up[w]];\n    \
    \            bottom[key_[e]] = v;\n                prev[v] = w;\n            \
    \    w = v;\n            }\n        }\n        // Repeated tree edges of one class\
    \ are nested. Identify only the outer\n        // endpoints, NOT the interior\
    \ vertices of the chain between them.\n        DSU uf(n);\n        for (int e=0;\
    \ e<m; ++e) if (bottom[e] >= 0)\n            uf.unite(par[child_[e]],bottom[e]);\n\
    \        label_.resize(n);\n        std::vector<int> id(n,-1);\n        for (int\
    \ v=0; v<n; ++v) {\n            int& x = id[uf.find(v)];\n            if (x <\
    \ 0) x = groups_++;\n            label_[v] = x;\n        }\n\n        std::vector<int>\
    \ count(m), pos(m,-1);\n        for (int k : key_) if (k >= 0) ++count[k];\n \
    \       for (int e=0; e<m; ++e) {\n            int k = key_[e];\n            if\
    \ (k < 0 || count[k] < 2) continue;\n            if (pos[k] < 0) {\n         \
    \       pos[k] = int(classes_.size());\n                classes_.emplace_back();\n\
    \            }\n            classes_[pos[k]].push_back(e);\n        }\n    }\n\
    \n    int component_count() const { return groups_; }\n    int component(int v)\
    \ const { vertex(v); return label_[v]; }\n    const std::vector<std::vector<int>>&\
    \ cut_classes() const { return classes_; }\n\n    bool bridge(int e) const { edge(e);\
    \ return key_[e] < 0; }\n    bool cut_pair(int e, int f) const {\n        edge(e);\n\
    \        edge(f);\n        return e != f && key_[e] >= 0 && key_[e] == key_[f];\n\
    \    }\n    bool connected(int u, int v) const {\n        vertex(u);\n       \
    \ vertex(v);\n        return root_[u] == root_[v];\n    }\n    // Same ID twice\
    \ deletes only that edge.\n    int parts_after(int e, int f) const {\n       \
    \ edge(e);\n        edge(f);\n        return parts_+int(bridge(e))+int(e != f\
    \ && bridge(f))+int(cut_pair(e,f));\n    }\n    bool connected_after(int u, int\
    \ v, int e, int f) const {\n        edge(e);\n        edge(f);\n        if (!connected(u,v))\
    \ return false;\n        bool x = crosses(u,v,e), y = crosses(u,v,f);\n      \
    \  return !(x && bridge(e)) && !(y && bridge(f)) && !(x != y && cut_pair(e,f));\n\
    \    }\n};\n\n} // namespace eez::fast\n#line 2 \"tests/edge_cut_index.cpp\"\n\
    #include <cassert>\n#include <random>\n#line 5 \"tests/edge_cut_index.cpp\"\n\
    using E=std::pair<int,int>;\nusing eez::fast::EdgeCutIndex;\nstruct Parts { int\
    \ count; std::vector<int> label; };\nParts bfs(int n,const std::vector<E>& es,int\
    \ e,int f) {\n    std::vector<std::vector<int>> adj(n);\n    for(int i=0;i<int(es.size());++i)if(i!=e&&i!=f)\
    \ {\n        auto [u,v]=es[i];adj[u].push_back(v);adj[v].push_back(u);\n    }\n\
    \    Parts p{0,std::vector<int>(n,-1)};\n    for(int i=0;i<n;++i)if(p.label[i]<0){\n\
    \        std::vector<int> q{i};p.label[i]=p.count++;\n        for(size_t j=0;j<q.size();++j)for(int\
    \ w:adj[q[j]])if(p.label[w]<0){\n            p.label[w]=p.label[i];q.push_back(w);\n\
    \        }\n    }\n    return p;\n}\nint main(){\n    EdgeCutIndex empty(0,{});\n\
    \    assert(empty.component_count()==0 && empty.cut_classes().empty());\n    std::mt19937\
    \ rng(91375);\n    for(int tc=0;tc<630;++tc){\n        int n=1+rng()%9,m=rng()%22;\n\
    \        std::vector<E> e(m);\n        for(auto&[u,v]:e){u=rng()%n;v=rng()%n;}\n\
    \        EdgeCutIndex s(n,e);auto base=bfs(n,e,-1,-1);\n        std::vector<int>\
    \ cls(m,-1);\n        auto& cc=s.cut_classes();\n        for(int i=0;i<int(cc.size());++i){\n\
    \            assert(cc[i].size()>=2);\n            int prev=-1;\n            for(int\
    \ j:cc[i]){assert(j>prev&&j<m&&cls[j]<0);cls[j]=i;prev=j;}\n        }\n      \
    \  std::vector<bool> invariant(n*n);\n        for(int u=0;u<n;++u)for(int v=0;v<n;++v){\n\
    \            invariant[u*n+v]=base.label[u]==base.label[v];\n            assert(s.connected(u,v)==invariant[u*n+v]);\n\
    \        }\n        for(int a=0;a<m;++a)assert(s.bridge(a)==(bfs(n,e,a,-1).count>base.count));\n\
    \        for(int a=0;a<m;++a)for(int b=a;b<m;++b){\n            auto p=bfs(n,e,a,b);\n\
    \            assert(p.count==s.parts_after(a,b));\n            bool same=a!=b&&cls[a]>=0&&cls[a]==cls[b];\n\
    \            assert(same==s.cut_pair(a,b));\n            bool cut=a!=b&&!s.bridge(a)&&!s.bridge(b)&&p.count>base.count;\n\
    \            assert(same==cut);\n            for(int u=0;u<n;++u)for(int v=0;v<n;++v){\n\
    \                bool joined=p.label[u]==p.label[v];\n                assert(s.connected_after(u,v,a,b)==joined);\n\
    \                invariant[u*n+v]=invariant[u*n+v]&&joined;\n            }\n \
    \       }\n        std::vector<bool> labels(s.component_count());\n        for(int\
    \ u=0;u<n;++u){\n            auto id=s.component(u);assert(0<=id&&id<s.component_count());\n\
    \            labels[id]=true;\n            for(int v=0;v<n;++v)assert((id==s.component(v))==invariant[u*n+v]);\n\
    \        }\n        for(bool t:labels)assert(t);\n    }\n    int n=100001;std::vector<E>\
    \ cycle;\n    for(int i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);\n    EdgeCutIndex\
    \ s(n,cycle);\n    assert(s.component_count()==n&&s.cut_classes().size()==1);\n\
    \    assert(s.parts_after(0,n-1)==2&&!s.connected_after(0,1,0,n-1));\n    assert(s.connected_after(0,1,0,0));\n\
    \    EdgeCutIndex outer(3,{{0,1},{1,2},{0,2},{0,2}});\n    assert(outer.component(0)==outer.component(2)&&outer.component(1)!=outer.component(2));\n\
    \    int bad=0;\n    try { (void)s.connected(n,0); } catch(const std::out_of_range&)\
    \ {++bad;}\n    try { (void)s.parts_after(-1,0); } catch(const std::out_of_range&)\
    \ {++bad;}\n    try { (void)EdgeCutIndex(-1,{}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    assert(bad==3);\n}\n"
  code: "#include \"../fast/graph/EdgeCutIndex.hpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <vector>\nusing E=std::pair<int,int>;\nusing eez::fast::EdgeCutIndex;\n\
    struct Parts { int count; std::vector<int> label; };\nParts bfs(int n,const std::vector<E>&\
    \ es,int e,int f) {\n    std::vector<std::vector<int>> adj(n);\n    for(int i=0;i<int(es.size());++i)if(i!=e&&i!=f)\
    \ {\n        auto [u,v]=es[i];adj[u].push_back(v);adj[v].push_back(u);\n    }\n\
    \    Parts p{0,std::vector<int>(n,-1)};\n    for(int i=0;i<n;++i)if(p.label[i]<0){\n\
    \        std::vector<int> q{i};p.label[i]=p.count++;\n        for(size_t j=0;j<q.size();++j)for(int\
    \ w:adj[q[j]])if(p.label[w]<0){\n            p.label[w]=p.label[i];q.push_back(w);\n\
    \        }\n    }\n    return p;\n}\nint main(){\n    EdgeCutIndex empty(0,{});\n\
    \    assert(empty.component_count()==0 && empty.cut_classes().empty());\n    std::mt19937\
    \ rng(91375);\n    for(int tc=0;tc<630;++tc){\n        int n=1+rng()%9,m=rng()%22;\n\
    \        std::vector<E> e(m);\n        for(auto&[u,v]:e){u=rng()%n;v=rng()%n;}\n\
    \        EdgeCutIndex s(n,e);auto base=bfs(n,e,-1,-1);\n        std::vector<int>\
    \ cls(m,-1);\n        auto& cc=s.cut_classes();\n        for(int i=0;i<int(cc.size());++i){\n\
    \            assert(cc[i].size()>=2);\n            int prev=-1;\n            for(int\
    \ j:cc[i]){assert(j>prev&&j<m&&cls[j]<0);cls[j]=i;prev=j;}\n        }\n      \
    \  std::vector<bool> invariant(n*n);\n        for(int u=0;u<n;++u)for(int v=0;v<n;++v){\n\
    \            invariant[u*n+v]=base.label[u]==base.label[v];\n            assert(s.connected(u,v)==invariant[u*n+v]);\n\
    \        }\n        for(int a=0;a<m;++a)assert(s.bridge(a)==(bfs(n,e,a,-1).count>base.count));\n\
    \        for(int a=0;a<m;++a)for(int b=a;b<m;++b){\n            auto p=bfs(n,e,a,b);\n\
    \            assert(p.count==s.parts_after(a,b));\n            bool same=a!=b&&cls[a]>=0&&cls[a]==cls[b];\n\
    \            assert(same==s.cut_pair(a,b));\n            bool cut=a!=b&&!s.bridge(a)&&!s.bridge(b)&&p.count>base.count;\n\
    \            assert(same==cut);\n            for(int u=0;u<n;++u)for(int v=0;v<n;++v){\n\
    \                bool joined=p.label[u]==p.label[v];\n                assert(s.connected_after(u,v,a,b)==joined);\n\
    \                invariant[u*n+v]=invariant[u*n+v]&&joined;\n            }\n \
    \       }\n        std::vector<bool> labels(s.component_count());\n        for(int\
    \ u=0;u<n;++u){\n            auto id=s.component(u);assert(0<=id&&id<s.component_count());\n\
    \            labels[id]=true;\n            for(int v=0;v<n;++v)assert((id==s.component(v))==invariant[u*n+v]);\n\
    \        }\n        for(bool t:labels)assert(t);\n    }\n    int n=100001;std::vector<E>\
    \ cycle;\n    for(int i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);\n    EdgeCutIndex\
    \ s(n,cycle);\n    assert(s.component_count()==n&&s.cut_classes().size()==1);\n\
    \    assert(s.parts_after(0,n-1)==2&&!s.connected_after(0,1,0,n-1));\n    assert(s.connected_after(0,1,0,0));\n\
    \    EdgeCutIndex outer(3,{{0,1},{1,2},{0,2},{0,2}});\n    assert(outer.component(0)==outer.component(2)&&outer.component(1)!=outer.component(2));\n\
    \    int bad=0;\n    try { (void)s.connected(n,0); } catch(const std::out_of_range&)\
    \ {++bad;}\n    try { (void)s.parts_after(-1,0); } catch(const std::out_of_range&)\
    \ {++bad;}\n    try { (void)EdgeCutIndex(-1,{}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    assert(bad==3);\n}\n"
  dependsOn:
  - fast/graph/EdgeCutIndex.hpp
  isVerificationFile: false
  path: tests/edge_cut_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/edge_cut_index.cpp
layout: document
redirect_from:
- /library/tests/edge_cut_index.cpp
- /library/tests/edge_cut_index.cpp.html
title: tests/edge_cut_index.cpp
---
