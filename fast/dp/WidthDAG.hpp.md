---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/width_dag.cpp
    title: tests/width_dag.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/WidthDAG.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/WidthDAG.hpp
  bundledCode: "#line 2 \"fast/dp/WidthDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/WidthDAG.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n// A fixed simple DAG in topological numbering, with\
    \ an independent\n// elimination order of small filled width. Multiplication follows\
    \ the path.\ntemplate<class Semiring>\nclass WidthDAG {\npublic:\n    using value_type\
    \ = typename Semiring::value_type;\n    struct Edge { int from, to; value_type\
    \ weight; };\n\nprivate:\n    using T = value_type;\n    static_assert(!std::is_same_v<T,bool>,\
    \ \"use an integer or wrapper for Boolean values\");\n    using V = std::vector<int>;\n\
    \    using Row = std::vector<T>;\n    using Triple = std::array<int,3>;\n    struct\
    \ Node {\n        int parent = -1, depth = 0, head = -1;\n        Triple child{-1,-1,-1};\n\
    \        V bag, up; // bag[0..up.size()) = exported vertices, mapped to parent\n\
    \        Row matrix;\n        int size() const { return int(bag.size()); }\n \
    \       int find(int u) const { return int(std::find(bag.begin(),bag.end(),u)-bag.begin());\
    \ }\n        std::size_t at(int i,int j) const { return std::size_t(i)*size()+j;\
    \ }\n    };\n    struct Local { int owner, next, i, j; };\n    int n_, width_\
    \ = 0;\n    Semiring op_;\n    T zero_, one_;\n    std::vector<Node> tree_;\n\
    \    V home_;\n    std::vector<unsigned char> active_;\n    std::vector<Local>\
    \ edges_;\n    Row weight_;\n\n    void check(int v) const {\n        if (v <\
    \ 0 || v >= n_) throw std::out_of_range(\"vertex index\");\n    }\n\n    void\
    \ accum(T& z,const T& x,const T& y) const {\n        if (!(x == zero_) && !(y\
    \ == zero_)) z = op_.add(z,op_.mul(x,y));\n    }\n\n    // R[i,j] counts nonempty\
    \ paths inside this component. Only vertices\n    // forgotten here or below may\
    \ be internal; endpoints are not filtered.\n    void pull(int a) {\n        auto&\
    \ t = tree_[a];\n        const int d = t.size();\n        auto& r = t.matrix;\n\
    \        std::fill(r.begin(),r.end(),zero_);\n        for (int e = t.head; e >=\
    \ 0; e = edges_[e].next)\n            r[t.at(edges_[e].i,edges_[e].j)] = weight_[e];\n\
    \        for (int c : t.child) if (c >= 0) {\n            const auto& s = tree_[c];\n\
    \            int b = int(s.up.size());\n            for (int i = 0; i < b; ++i)\
    \ for (int j = 0; j < b; ++j) {\n                const T& x = s.matrix[s.at(i,j)];\n\
    \                if (x == zero_) continue;\n                T& z = r[t.at(s.up[i],s.up[j])];\n\
    \                z = op_.add(z,x);\n            }\n        }\n        for (int\
    \ k = int(t.up.size()); k < d; ++k) if (active_[t.bag[k]])\n            for (int\
    \ i = 0; i < d; ++i) if (!(r[t.at(i,k)] == zero_))\n                for (int j\
    \ = 0; j < d; ++j)\n                    accum(r[t.at(i,j)],r[t.at(i,k)],r[t.at(k,j)]);\n\
    \    }\n\n    // Elimination bags form a tree. Duplicate bags to limit degree\
    \ to\n    // three, then split components with at most two outside contacts.\n\
    \    void build(const std::vector<Edge>& edges,const V& order,int max_width) {\n\
    \        V rank(n_,-1);\n        for (int i = 0; i < n_; ++i) {\n            int\
    \ u = order[i];\n            if (u < 0 || u >= n_ || rank[u] != -1)\n        \
    \        throw std::invalid_argument(\"invalid elimination order\");\n       \
    \     rank[u] = i;\n        }\n        std::vector<V> bags(n_);\n        bags.reserve(2*n_);\n\
    \        auto link = [&](int a,int b,bool original) {\n            if (rank[a]\
    \ > rank[b]) std::swap(a,b);\n            auto& f = bags[a];\n            if (std::find(f.begin(),f.end(),b)\
    \ == f.end()) {\n                if (int(f.size()) >= max_width) throw std::length_error(\"\
    width limit exceeded\");\n                f.push_back(b);\n            } else\
    \ if (original) throw std::invalid_argument(\"duplicate edge\");\n           \
    \ return a;\n        };\n        V head(n_,-1);\n        for (const auto& e :\
    \ edges) {\n            check(e.from);\n            check(e.to);\n           \
    \ if (e.from >= e.to) throw std::invalid_argument(\"edge must be forward\");\n\
    \            int a = link(e.from,e.to,true);\n            edges_.push_back({a,head[a],-1,-1});\n\
    \            weight_.push_back(e.weight);\n            head[a] = int(edges_.size())-1;\n\
    \        }\n        std::vector<Triple> adj(n_,Triple{-1,-1,-1});\n        adj.reserve(2*n_);\n\
    \        V tail(n_);\n        for (int i = 0; i < n_; ++i) tail[i] = i;\n    \
    \    // Slots 0,1 hold children. Slot 2 points to the parent.\n        for (int\
    \ u : order) {\n            auto& f = bags[u];\n            const int d = int(f.size());\n\
    \            width_ = std::max(width_,d);\n            int p = order.back();\n\
    \            for (int i = 0; i < d; ++i) {\n                if (rank[f[i]] < rank[p])\
    \ p = f[i];\n                for (int j = 0; j < i; ++j) link(f[i],f[j],false);\n\
    \            }\n            f.push_back(u);\n            if (u == p) continue;\n\
    \            int a = tail[p];\n            if (adj[a][1] != -1) {\n          \
    \      int b = int(adj.size()), old = adj[a][1];\n                adj[a][1] =\
    \ b;\n                adj[old][2] = b;\n                adj.push_back({old,-1,a});\n\
    \                bags.emplace_back(); // copy the final bag after all fill is\
    \ known\n                head.push_back(-1);\n                tail[p] = a = b;\n\
    \            }\n            adj[a][adj[a][0] != -1] = u;\n            adj[u][2]\
    \ = a;\n        }\n        for (int i = n_; i < int(adj.size()); ++i) bags[i]\
    \ = bags[adj[i][2]];\n\n        int count = int(adj.size());\n        tree_.resize(count);\n\
    \        V parent(count), size(count), depth(count), work;\n        std::vector<unsigned\
    \ char> removed(count);\n        auto lca = [&](int a,int b) {\n            while\
    \ (depth[a] > depth[b]) a = parent[a];\n            while (depth[b] > depth[a])\
    \ b = parent[b];\n            while (a != b) a = parent[a], b = parent[b];\n \
    \           return a;\n        };\n        auto split = [&](auto&& self,int start,int\
    \ outside)->int {\n            V exposed;\n            int x = -1, y = -1;\n \
    \           work.clear();\n            work.push_back(start);\n            parent[start]\
    \ = -1;\n            depth[start] = 0;\n            for (std::size_t i = 0; i\
    \ < work.size(); ++i) {\n                int u = work[i];\n                size[u]\
    \ = 1;\n                for (int v : adj[u]) if (v >= 0 && v != parent[u]) {\n\
    \                    if (removed[v]) {\n                        if (x == -1) x\
    \ = u;\n                        else y = u;\n                        // The vertices\
    \ crossing a cut are exactly the\n                        // intersection of the\
    \ two bags incident to it.\n                        for (int w : bags[u])\n  \
    \                          if (std::find(bags[v].begin(),bags[v].end(),w) != bags[v].end()\
    \ &&\n                                std::find(exposed.begin(),exposed.end(),w)\
    \ == exposed.end())\n                                exposed.push_back(w);\n \
    \                   } else {\n                        parent[v] = u;\n       \
    \                 depth[v] = depth[u]+1;\n                        work.push_back(v);\n\
    \                    }\n                }\n            }\n            int a =\
    \ start;\n            for (int i = int(work.size()); i-- > 0;) {\n           \
    \     int u = work[i];\n                if (size[u] > int(work.size()/2) && a\
    \ == start) a = u;\n                if (parent[u] != -1) size[parent[u]] += size[u];\n\
    \            }\n            if (y != -1) {\n                // Project the centroid\
    \ to the path between contacts.\n                // A child larger than half has\
    \ only one contact, so it\n                // is halved unconditionally on the\
    \ next level.\n                int c = lca(x,y);\n                for (int b :\
    \ {lca(a,x),lca(a,y)}) if (depth[b] > depth[c]) c = b;\n                a = c;\n\
    \            }\n\n            auto& t = tree_[a];\n            t.parent = outside;\n\
    \            t.bag.swap(exposed);\n            if (outside != -1) {\n        \
    \        t.depth = tree_[outside].depth+1;\n                for (int u : t.bag)\
    \ t.up.push_back(tree_[outside].find(u));\n            }\n            for (int\
    \ u : bags[a]) if (t.find(u) == t.size()) {\n                home_[u] = a;\n \
    \               t.bag.push_back(u);\n            }\n            t.head = head[a];\n\
    \            for (int e = t.head; e >= 0; e = edges_[e].next) {\n            \
    \    edges_[e].i = t.find(edges[e].from);\n                edges_[e].j = t.find(edges[e].to);\n\
    \            }\n            const auto d = std::size_t(t.size());\n          \
    \  if (d && d > t.matrix.max_size() / d)\n                throw std::length_error(\"\
    separator matrix too large\");\n            t.matrix.assign(d*d,zero_);\n    \
    \        removed[a] = 1;\n            int pos = 0;\n            for (int v : adj[a])\
    \ if (v != -1 && !removed[v])\n                t.child[pos++] = self(self,v,a);\n\
    \            pull(a);\n            return a;\n        };\n        split(split,0,-1);\n\
    \    }\n\n    void refresh(int a) {\n        for (; a != -1; a = tree_[a].parent)\
    \ pull(a);\n    }\n\npublic:\n    WidthDAG(int n,const std::vector<Edge>& edges,const\
    \ V& order,Semiring ops,int max_width = 8)\n        : n_(n), op_(std::move(ops)),\
    \ zero_(op_.zero()), one_(op_.one()) {\n        if (n < 0 || max_width < 0 ||\
    \ order.size() != std::size_t(n))\n            throw std::invalid_argument(\"\
    invalid dimensions\");\n        if (n > std::numeric_limits<int>::max()/2 ||\n\
    \            edges.size() > std::size_t(std::numeric_limits<int>::max()))\n  \
    \          throw std::length_error(\"network too large\");\n        home_.resize(n);\n\
    \        active_.assign(n,1);\n        edges_.reserve(edges.size());\n       \
    \ weight_.reserve(edges.size());\n        if (n || !edges.empty()) build(edges,order,max_width);\n\
    \    }\n\n    int width() const { return width_; }\n\n    void set_edge(int id,T\
    \ value) {\n        if (id < 0 || id >= int(edges_.size())) throw std::out_of_range(\"\
    edge index\");\n        weight_[id] = std::move(value);\n        refresh(edges_[id].owner);\n\
    \    }\n\n    void set_enabled(int v,bool active) {\n        check(v);\n     \
    \   if (active_[v] == active) return;\n        active_[v] = active;\n        refresh(home_[v]);\n\
    \    }\n\n    T path(int u,int v) const {\n        check(u);\n        check(v);\n\
    \        if (u > v || !active_[u] || !active_[v]) return zero_;\n        if (u\
    \ == v) return one_;\n        int a = home_[u], b = home_[v];\n        Row f(tree_[a].size(),zero_),\
    \ g(tree_[b].size(),zero_), tmp;\n        f[tree_[a].find(u)] = one_;\n      \
    \  g[tree_[b].find(v)] = one_;\n        T answer = zero_;\n        // f,g stop\
    \ at the first/last interface hit. Internal vertices\n        // forgotten here\
    \ can now be traversed, but exports remain stops.\n        while (a != -1) {\n\
    \            const bool both = a == b;\n            const bool left = tree_[a].depth\
    \ >= tree_[b].depth;\n            const auto& t = tree_[left ? a : b];\n     \
    \       int h = int(t.up.size()), d = t.size();\n            int p = t.parent,\
    \ next = p == -1 ? 0 : tree_[p].size();\n            if (!left || both) {\n  \
    \              tmp.assign(next,zero_);\n                for (int i = 0; i < (both\
    \ ? d : h); ++i) {\n                    T sum = g[i];\n                    for\
    \ (int j = h; j < d; ++j) if (active_[t.bag[j]])\n                        accum(sum,t.matrix[t.at(i,j)],g[j]);\n\
    \                    if (i < h) tmp[t.up[i]] = std::move(sum);\n             \
    \       else if (active_[t.bag[i]]) accum(answer,f[i],sum);\n                }\n\
    \                g.swap(tmp);\n                b = p;\n            }\n       \
    \     if (left) {\n                tmp.assign(next,zero_);\n                for\
    \ (int j = 0; j < h; ++j) {\n                    T sum = f[j];\n             \
    \       for (int i = h; i < d; ++i) if (active_[t.bag[i]])\n                 \
    \       accum(sum,f[i],t.matrix[t.at(i,j)]);\n                    tmp[t.up[j]]\
    \ = std::move(sum);\n                }\n                f.swap(tmp);\n       \
    \         a = p;\n            }\n        }\n        return answer;\n    }\n};\n\
    } // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/WidthDAG.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/WidthDAG.hpp.html\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// A fixed simple DAG in topological numbering, with an independent\n// elimination\
    \ order of small filled width. Multiplication follows the path.\ntemplate<class\
    \ Semiring>\nclass WidthDAG {\npublic:\n    using value_type = typename Semiring::value_type;\n\
    \    struct Edge { int from, to; value_type weight; };\n\nprivate:\n    using\
    \ T = value_type;\n    static_assert(!std::is_same_v<T,bool>, \"use an integer\
    \ or wrapper for Boolean values\");\n    using V = std::vector<int>;\n    using\
    \ Row = std::vector<T>;\n    using Triple = std::array<int,3>;\n    struct Node\
    \ {\n        int parent = -1, depth = 0, head = -1;\n        Triple child{-1,-1,-1};\n\
    \        V bag, up; // bag[0..up.size()) = exported vertices, mapped to parent\n\
    \        Row matrix;\n        int size() const { return int(bag.size()); }\n \
    \       int find(int u) const { return int(std::find(bag.begin(),bag.end(),u)-bag.begin());\
    \ }\n        std::size_t at(int i,int j) const { return std::size_t(i)*size()+j;\
    \ }\n    };\n    struct Local { int owner, next, i, j; };\n    int n_, width_\
    \ = 0;\n    Semiring op_;\n    T zero_, one_;\n    std::vector<Node> tree_;\n\
    \    V home_;\n    std::vector<unsigned char> active_;\n    std::vector<Local>\
    \ edges_;\n    Row weight_;\n\n    void check(int v) const {\n        if (v <\
    \ 0 || v >= n_) throw std::out_of_range(\"vertex index\");\n    }\n\n    void\
    \ accum(T& z,const T& x,const T& y) const {\n        if (!(x == zero_) && !(y\
    \ == zero_)) z = op_.add(z,op_.mul(x,y));\n    }\n\n    // R[i,j] counts nonempty\
    \ paths inside this component. Only vertices\n    // forgotten here or below may\
    \ be internal; endpoints are not filtered.\n    void pull(int a) {\n        auto&\
    \ t = tree_[a];\n        const int d = t.size();\n        auto& r = t.matrix;\n\
    \        std::fill(r.begin(),r.end(),zero_);\n        for (int e = t.head; e >=\
    \ 0; e = edges_[e].next)\n            r[t.at(edges_[e].i,edges_[e].j)] = weight_[e];\n\
    \        for (int c : t.child) if (c >= 0) {\n            const auto& s = tree_[c];\n\
    \            int b = int(s.up.size());\n            for (int i = 0; i < b; ++i)\
    \ for (int j = 0; j < b; ++j) {\n                const T& x = s.matrix[s.at(i,j)];\n\
    \                if (x == zero_) continue;\n                T& z = r[t.at(s.up[i],s.up[j])];\n\
    \                z = op_.add(z,x);\n            }\n        }\n        for (int\
    \ k = int(t.up.size()); k < d; ++k) if (active_[t.bag[k]])\n            for (int\
    \ i = 0; i < d; ++i) if (!(r[t.at(i,k)] == zero_))\n                for (int j\
    \ = 0; j < d; ++j)\n                    accum(r[t.at(i,j)],r[t.at(i,k)],r[t.at(k,j)]);\n\
    \    }\n\n    // Elimination bags form a tree. Duplicate bags to limit degree\
    \ to\n    // three, then split components with at most two outside contacts.\n\
    \    void build(const std::vector<Edge>& edges,const V& order,int max_width) {\n\
    \        V rank(n_,-1);\n        for (int i = 0; i < n_; ++i) {\n            int\
    \ u = order[i];\n            if (u < 0 || u >= n_ || rank[u] != -1)\n        \
    \        throw std::invalid_argument(\"invalid elimination order\");\n       \
    \     rank[u] = i;\n        }\n        std::vector<V> bags(n_);\n        bags.reserve(2*n_);\n\
    \        auto link = [&](int a,int b,bool original) {\n            if (rank[a]\
    \ > rank[b]) std::swap(a,b);\n            auto& f = bags[a];\n            if (std::find(f.begin(),f.end(),b)\
    \ == f.end()) {\n                if (int(f.size()) >= max_width) throw std::length_error(\"\
    width limit exceeded\");\n                f.push_back(b);\n            } else\
    \ if (original) throw std::invalid_argument(\"duplicate edge\");\n           \
    \ return a;\n        };\n        V head(n_,-1);\n        for (const auto& e :\
    \ edges) {\n            check(e.from);\n            check(e.to);\n           \
    \ if (e.from >= e.to) throw std::invalid_argument(\"edge must be forward\");\n\
    \            int a = link(e.from,e.to,true);\n            edges_.push_back({a,head[a],-1,-1});\n\
    \            weight_.push_back(e.weight);\n            head[a] = int(edges_.size())-1;\n\
    \        }\n        std::vector<Triple> adj(n_,Triple{-1,-1,-1});\n        adj.reserve(2*n_);\n\
    \        V tail(n_);\n        for (int i = 0; i < n_; ++i) tail[i] = i;\n    \
    \    // Slots 0,1 hold children. Slot 2 points to the parent.\n        for (int\
    \ u : order) {\n            auto& f = bags[u];\n            const int d = int(f.size());\n\
    \            width_ = std::max(width_,d);\n            int p = order.back();\n\
    \            for (int i = 0; i < d; ++i) {\n                if (rank[f[i]] < rank[p])\
    \ p = f[i];\n                for (int j = 0; j < i; ++j) link(f[i],f[j],false);\n\
    \            }\n            f.push_back(u);\n            if (u == p) continue;\n\
    \            int a = tail[p];\n            if (adj[a][1] != -1) {\n          \
    \      int b = int(adj.size()), old = adj[a][1];\n                adj[a][1] =\
    \ b;\n                adj[old][2] = b;\n                adj.push_back({old,-1,a});\n\
    \                bags.emplace_back(); // copy the final bag after all fill is\
    \ known\n                head.push_back(-1);\n                tail[p] = a = b;\n\
    \            }\n            adj[a][adj[a][0] != -1] = u;\n            adj[u][2]\
    \ = a;\n        }\n        for (int i = n_; i < int(adj.size()); ++i) bags[i]\
    \ = bags[adj[i][2]];\n\n        int count = int(adj.size());\n        tree_.resize(count);\n\
    \        V parent(count), size(count), depth(count), work;\n        std::vector<unsigned\
    \ char> removed(count);\n        auto lca = [&](int a,int b) {\n            while\
    \ (depth[a] > depth[b]) a = parent[a];\n            while (depth[b] > depth[a])\
    \ b = parent[b];\n            while (a != b) a = parent[a], b = parent[b];\n \
    \           return a;\n        };\n        auto split = [&](auto&& self,int start,int\
    \ outside)->int {\n            V exposed;\n            int x = -1, y = -1;\n \
    \           work.clear();\n            work.push_back(start);\n            parent[start]\
    \ = -1;\n            depth[start] = 0;\n            for (std::size_t i = 0; i\
    \ < work.size(); ++i) {\n                int u = work[i];\n                size[u]\
    \ = 1;\n                for (int v : adj[u]) if (v >= 0 && v != parent[u]) {\n\
    \                    if (removed[v]) {\n                        if (x == -1) x\
    \ = u;\n                        else y = u;\n                        // The vertices\
    \ crossing a cut are exactly the\n                        // intersection of the\
    \ two bags incident to it.\n                        for (int w : bags[u])\n  \
    \                          if (std::find(bags[v].begin(),bags[v].end(),w) != bags[v].end()\
    \ &&\n                                std::find(exposed.begin(),exposed.end(),w)\
    \ == exposed.end())\n                                exposed.push_back(w);\n \
    \                   } else {\n                        parent[v] = u;\n       \
    \                 depth[v] = depth[u]+1;\n                        work.push_back(v);\n\
    \                    }\n                }\n            }\n            int a =\
    \ start;\n            for (int i = int(work.size()); i-- > 0;) {\n           \
    \     int u = work[i];\n                if (size[u] > int(work.size()/2) && a\
    \ == start) a = u;\n                if (parent[u] != -1) size[parent[u]] += size[u];\n\
    \            }\n            if (y != -1) {\n                // Project the centroid\
    \ to the path between contacts.\n                // A child larger than half has\
    \ only one contact, so it\n                // is halved unconditionally on the\
    \ next level.\n                int c = lca(x,y);\n                for (int b :\
    \ {lca(a,x),lca(a,y)}) if (depth[b] > depth[c]) c = b;\n                a = c;\n\
    \            }\n\n            auto& t = tree_[a];\n            t.parent = outside;\n\
    \            t.bag.swap(exposed);\n            if (outside != -1) {\n        \
    \        t.depth = tree_[outside].depth+1;\n                for (int u : t.bag)\
    \ t.up.push_back(tree_[outside].find(u));\n            }\n            for (int\
    \ u : bags[a]) if (t.find(u) == t.size()) {\n                home_[u] = a;\n \
    \               t.bag.push_back(u);\n            }\n            t.head = head[a];\n\
    \            for (int e = t.head; e >= 0; e = edges_[e].next) {\n            \
    \    edges_[e].i = t.find(edges[e].from);\n                edges_[e].j = t.find(edges[e].to);\n\
    \            }\n            const auto d = std::size_t(t.size());\n          \
    \  if (d && d > t.matrix.max_size() / d)\n                throw std::length_error(\"\
    separator matrix too large\");\n            t.matrix.assign(d*d,zero_);\n    \
    \        removed[a] = 1;\n            int pos = 0;\n            for (int v : adj[a])\
    \ if (v != -1 && !removed[v])\n                t.child[pos++] = self(self,v,a);\n\
    \            pull(a);\n            return a;\n        };\n        split(split,0,-1);\n\
    \    }\n\n    void refresh(int a) {\n        for (; a != -1; a = tree_[a].parent)\
    \ pull(a);\n    }\n\npublic:\n    WidthDAG(int n,const std::vector<Edge>& edges,const\
    \ V& order,Semiring ops,int max_width = 8)\n        : n_(n), op_(std::move(ops)),\
    \ zero_(op_.zero()), one_(op_.one()) {\n        if (n < 0 || max_width < 0 ||\
    \ order.size() != std::size_t(n))\n            throw std::invalid_argument(\"\
    invalid dimensions\");\n        if (n > std::numeric_limits<int>::max()/2 ||\n\
    \            edges.size() > std::size_t(std::numeric_limits<int>::max()))\n  \
    \          throw std::length_error(\"network too large\");\n        home_.resize(n);\n\
    \        active_.assign(n,1);\n        edges_.reserve(edges.size());\n       \
    \ weight_.reserve(edges.size());\n        if (n || !edges.empty()) build(edges,order,max_width);\n\
    \    }\n\n    int width() const { return width_; }\n\n    void set_edge(int id,T\
    \ value) {\n        if (id < 0 || id >= int(edges_.size())) throw std::out_of_range(\"\
    edge index\");\n        weight_[id] = std::move(value);\n        refresh(edges_[id].owner);\n\
    \    }\n\n    void set_enabled(int v,bool active) {\n        check(v);\n     \
    \   if (active_[v] == active) return;\n        active_[v] = active;\n        refresh(home_[v]);\n\
    \    }\n\n    T path(int u,int v) const {\n        check(u);\n        check(v);\n\
    \        if (u > v || !active_[u] || !active_[v]) return zero_;\n        if (u\
    \ == v) return one_;\n        int a = home_[u], b = home_[v];\n        Row f(tree_[a].size(),zero_),\
    \ g(tree_[b].size(),zero_), tmp;\n        f[tree_[a].find(u)] = one_;\n      \
    \  g[tree_[b].find(v)] = one_;\n        T answer = zero_;\n        // f,g stop\
    \ at the first/last interface hit. Internal vertices\n        // forgotten here\
    \ can now be traversed, but exports remain stops.\n        while (a != -1) {\n\
    \            const bool both = a == b;\n            const bool left = tree_[a].depth\
    \ >= tree_[b].depth;\n            const auto& t = tree_[left ? a : b];\n     \
    \       int h = int(t.up.size()), d = t.size();\n            int p = t.parent,\
    \ next = p == -1 ? 0 : tree_[p].size();\n            if (!left || both) {\n  \
    \              tmp.assign(next,zero_);\n                for (int i = 0; i < (both\
    \ ? d : h); ++i) {\n                    T sum = g[i];\n                    for\
    \ (int j = h; j < d; ++j) if (active_[t.bag[j]])\n                        accum(sum,t.matrix[t.at(i,j)],g[j]);\n\
    \                    if (i < h) tmp[t.up[i]] = std::move(sum);\n             \
    \       else if (active_[t.bag[i]]) accum(answer,f[i],sum);\n                }\n\
    \                g.swap(tmp);\n                b = p;\n            }\n       \
    \     if (left) {\n                tmp.assign(next,zero_);\n                for\
    \ (int j = 0; j < h; ++j) {\n                    T sum = f[j];\n             \
    \       for (int i = h; i < d; ++i) if (active_[t.bag[i]])\n                 \
    \       accum(sum,f[i],t.matrix[t.at(i,j)]);\n                    tmp[t.up[j]]\
    \ = std::move(sum);\n                }\n                f.swap(tmp);\n       \
    \         a = p;\n            }\n        }\n        return answer;\n    }\n};\n\
    } // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/WidthDAG.hpp
  requiredBy:
  - tests/width_dag.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/WidthDAG.hpp
layout: document
title: "\u6D88\u53BB\u5E45\u5236\u9650\u4ED8\u304D DAG \u306E\u52D5\u7684\u7D4C\u8DEF\
  \u96C6\u7D04\uFF08\u8FBA\u91CD\u307F\u30FB\u9802\u70B9\u6709\u52B9\u6027\u66F4\u65B0\
  \uFF09"
---

小さい消去幅を持つ固定 DAG に対して、辺の重みと頂点の有効・無効を更新しながら、
任意の始点・終点間の経路を集約します。
たとえば経路の最大重み、最小重み、個数を半環で表現できます。
辺の飛び幅には制約がなく、長い辺が交差しても構いません。
ただし、**位相順の頂点番号と幅の小さい消去順は呼び出し側が与える**必要があります。
この実装は良い消去順を探索しません。

## API

ヘッダー: `fast/dp/WidthDAG.hpp`。型: `eez::fast::WidthDAG<Semiring>`。

- `WidthDAG(n, edges, order, ops, max_width = 8)`:
  頂点番号は `[0,n)`、`edges` は `std::vector<WidthDAG<Semiring>::Edge>`。
  各要素は `from, to, weight` を持ち、`from < to` を満たす必要があります。
  固定された単純グラフで、自己ループと同じ組の並行辺は不可です。
  `order` は**最初に消す頂点から**並べた頂点番号の置換です。
  位相順と一致する必要はありません。全頂点を有効にして始めます。
- `width() -> int`:
  辺を無向と見なし、各頂点を消すときに残っている隣接頂点をクリークにする操作で、
  消す直前の隣接頂点数の最大値です。この入力順に対する幅で、最小幅の保証はありません。
- `set_edge(id,w)`: 入力順の辺 ID の重みを置換します。
  加法単位元にすると経路に寄与しません。未登録の辺は追加できません。
- `set_enabled(v,active)`: v を有効または無効にします。無効な頂点は
  始点・終点・途中のどこにも使えません。再有効化しても辺の保存済み重みはそのままです。
- `path(u,v) -> value_type`: u→v の各経路上の積を加法で集約します。
  到達不能、`u>v`、無効な端点では加法単位元です。
  有効な `u==v` では空経路の乗法単位元です。

`Semiring` には `value_type` と、const で呼べる
`zero()`、`one()`、`add(a,b)`、`mul(a,b)` が必要です。
加法は可換で、加法単位元は乗法の左右からの吸収元です。
積の順は経路に沿って保たれるので、乗法は非可換でも構いません。
値はコピー・代入・厳密な `==` ができる型（`bool` を除く）です。
演算中の値が型の範囲内であり、演算と更新中のコピー・代入が例外を投げないことを前提にします。

頂点や辺 ID が範囲外なら `std::out_of_range`、
不正な次元・消去順・後退辺・重複辺は `std::invalid_argument`、
幅の上限を超えることが分かった場合や、添字・行列を表現できない大きさは
`std::length_error` です。頂点数は `INT_MAX/2` 以下、辺数は `INT_MAX` 以下です。

## 使用例

飛び幅の長い辺 (0,2) と (1,3) が交差するグラフで、最長路を更新します。

```cpp
#include "fast/dp/WidthDAG.hpp"
#include <cassert>

struct MaxPlus {
    using value_type = long long;
    value_type zero() const { return -(1LL << 60); }
    value_type one() const { return 0; }
    value_type add(value_type a, value_type b) const { return a > b ? a : b; }
    value_type mul(value_type a, value_type b) const {
        return a == zero() || b == zero() ? zero() : a + b;
    }
};

int main() {
    using Graph = eez::fast::WidthDAG<MaxPlus>;
    const std::vector<Graph::Edge> edges = { {0,1,2}, {1,2,3}, {2,3,1}, {0,2,1}, {1,3,4} };
    Graph dag(4, edges, {0,1,2,3}, MaxPlus());
    assert(dag.path(0,3) == 6 && dag.width() == 2);
    dag.set_enabled(1, false);
    assert(dag.path(0,3) == 2);
    dag.set_edge(3, 10);
    assert(dag.path(0,3) == 11);
}
```

## 仕組みと計算量

各消去頂点と、その時点の後続隣接頂点をバッグにします。
後続隣接頂点のうち最初に消える頂点を親にすると、追加したクリーク辺により、
同じ頂点を含むバッグが木の中で連結になります。
非連結成分の根バッグは、最後に消す頂点のバッグへ任意に結んで 1 本の木にします。
バッグを複製して木の次数を 3 以下にし、各部分木が外と接する辺を高々 2 本に保ちます。

接点が 1 本以下なら重心で切ります。2 本なら、重心を二つの接点を結ぶパスへ射影して
切ります。半分を超える子成分ができても、その成分には新しい接点しか残らないため、
次のレベルで通常の重心により半分になります。従って深さは対数です。
切断辺で外へ伝える頂点は、両側のバッグの共通部分です。

各成分では、外へ伝える頂点とその場で忘れる頂点の両方に行・列を持つ
非空経路の行列を保持します。親に渡すのは、外へ伝える頂点同士の部分行列だけです。
子の部分行列とこの成分で管理する元の辺を加え、有効な忘却頂点を経由する
連結だけを追加します。DAG なので同じ頂点を周回しません。
頂点の有効・無効を変えたときは、その頂点を初めて忘れる成分とその祖先だけを
再計算します。その頂点に接する全辺を走査する必要はありません。

任意端点の問い合わせでは、始点側から境界への**最初の到達**と、
境界から終点側への**最後の通過**を別々に集約しながら、両成分を祖先へたどります。
同じ成分に合流したとき、その場で新たに忘れる最初の頂点 x と最後の頂点 y を
経由する経路を数えます。x から y の間は保存した経路行列を使い、
x=y のときは空経路とします。外へ伝える境界しか通らない部分は、上の成分で処理します。
この分割により同じ経路を二重に集約しません。

`k = width()+1` とすると、子の境界の個数とバッグの大きさは `O(k)` です。
消去時のクリーク追加、切断ごとのバッグ共通部分、経路行列の合成を含む計算量は次の通りです。

| 操作 | 時間 |
| --- | --- |
| 構築 | `O(n k³ + n log n)` |
| 辺・頂点の更新 | `O(k³ log n)` |
| 任意の始点・終点間の経路集約 | `O(k² log n)` |

保持領域は `O(n k²)`、問い合わせ時の作業領域は `O(k)` です。
幅が大きい入力や、幅の小さい消去順が不明な入力には向きません。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 シードの中央値。
max-plus で辺更新・頂点切替と任意端点の経路問い合わせを交互に行いました。

| 入力 | 構築 | 更新＋問い合わせ | ピーク RSS |
| --- | ---: | ---: | ---: |
| 20 万頂点の鎖、消去幅 1、各 5 万回 | 約 0.122 秒 | 約 0.223 秒 | 約 78 MiB |
| 20 万頂点、鎖＋遠い 3 ハブへの辺（約 80 万辺）、消去幅 4、各 5 万回 | 約 0.406 秒 | 約 0.383 秒 | 約 151 MiB |
| 同系統の 2.5 万頂点・約 10 万辺、各 6,000 回 | 約 0.021 秒 | 約 0.020 秒 | 約 20 MiB |

最後の行を問い合わせごとに前向き DP で再計算すると、同じ全結果が得られ、
更新＋問い合わせは約 0.063 秒でした。
一方、最大ジャンプ幅 4 の局所的な 10 万頂点・各 5 万回の辺更新と問い合わせでは、
この実装が約 0.812 秒・約 97 MiB、同じ操作列を束ねた
[最大ジャンプ幅付き動的 DAG DP](https://28q.github.io/eezCPLibrary/fast/dp/BoundedJumpDAGDP.hpp.html) が
約 0.147 秒・約 16 MiB でした。局所性がある場合は後者を優先してください。
