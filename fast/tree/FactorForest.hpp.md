---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/factor_forest.cpp
    title: tests/factor_forest.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/tree/FactorForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/tree/FactorForest.hpp
  bundledCode: "#line 2 \"fast/tree/FactorForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/FactorForest.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n// Dynamic sum-product on an undirected forest. A directed\
    \ view of each\n// edge stores W[state_here][state_neighbor], not necessarily\
    \ symmetric.\ntemplate<int D,class Semiring>\nclass FactorForest {\n    static_assert(D\
    \ > 0);\npublic:\n    using T = typename Semiring::value_type;\n    using Row\
    \ = std::array<T,D>;\n    using Matrix = std::array<Row,D>;\n\nprivate:\n    struct\
    \ Node {\n        int up = -1, child[2] = {-1,-1}, first = -1, last = -1, incident\
    \ = -1;\n        bool flip = false;\n        Row unary;\n        Matrix joint;\n\
    \    };\n    // Per-vertex AVL of directed incidences. Nonvirtual entries contribute\n\
    \    // a vector of ones. No inverse is ever needed on removal.\n    struct Edge\
    \ {\n        int key, child[2], height;\n        Matrix weight;\n        Row message,\
    \ product;\n    };\n    Semiring op_;\n    T zero_;\n    Row ones_;\n    std::vector<Node>\
    \ tree_;\n    std::vector<Edge> edges_;\n    std::vector<int> spine_;\n    int\
    \ free_ = -1;\n\n    void check(int v) const {\n        if (v < 0 || std::size_t(v)\
    \ >= tree_.size()) throw std::out_of_range(\"vertex index\");\n    }\n    static\
    \ Matrix transpose(Matrix w) {\n        for (int i = 0; i < D; ++i)\n        \
    \    for (int j = 0; j < i; ++j) std::swap(w[i][j],w[j][i]);\n        return w;\n\
    \    }\n    Matrix mult(const Matrix& a,const Matrix& b) const {\n        Matrix\
    \ c;\n        for (int i = 0; i < D; ++i) for (int j = 0; j < D; ++j) {\n    \
    \        T z = zero_;\n            for (int k = 0; k < D; ++k) z = op_.add(z,op_.mul(a[i][k],b[k][j]));\n\
    \            c[i][j] = z;\n        }\n        return c;\n    }\n    const Row&\
    \ product(int p) const { return p < 0 ? ones_ : edges_[p].product; }\n    int\
    \ height(int p) const { return p < 0 ? 0 : edges_[p].height; }\n    void renew(int\
    \ p) {\n        auto& e = edges_[p];\n        int l = e.child[0], r = e.child[1];\n\
    \        e.height = 1+std::max(height(l),height(r));\n        for (int j = 0;\
    \ j < D; ++j)\n            e.product[j] = op_.mul(e.message[j],op_.mul(product(l)[j],product(r)[j]));\n\
    \    }\n    int tilt(int p,int d) {\n        int t = edges_[p].child[d];\n   \
    \     edges_[p].child[d] = edges_[t].child[d^1];\n        edges_[t].child[d^1]\
    \ = p;\n        renew(p);\n        renew(t);\n        return t;\n    }\n    int\
    \ balance(int p) {\n        for (int d : {0,1}) {\n            int& c = edges_[p].child[d];\n\
    \            if (height(c) <= 1+height(edges_[p].child[d^1])) continue;\n    \
    \        if (height(edges_[c].child[d]) < height(edges_[c].child[d^1]))\n    \
    \            c = tilt(c,d^1);\n            return tilt(p,d);\n        }\n    \
    \    renew(p);\n        return p;\n    }\n    int insert(int p,int v,const Matrix&\
    \ w) {\n        if (p < 0) {\n            int t = free_;\n            free_ =\
    \ edges_[t].child[0];\n            edges_[t] = Edge{v,{-1,-1},1,w,ones_,ones_};\n\
    \            return t;\n        }\n        int& c = edges_[p].child[v > edges_[p].key];\n\
    \        c = insert(c,v,w);\n        return balance(p);\n    }\n    int erase(int\
    \ p,int v) {\n        auto& e = edges_[p];\n        if (e.key == v) {\n      \
    \      if (e.child[0] < 0 || e.child[1] < 0) {\n                int live = std::max(e.child[0],e.child[1]);\n\
    \                e.child[0] = free_;\n                free_ = p;\n           \
    \     return live;\n            }\n            int t = e.child[1];\n         \
    \   while (edges_[t].child[0] >= 0) t = edges_[t].child[0];\n            e.key\
    \ = edges_[t].key;\n            e.weight = edges_[t].weight;\n            e.message\
    \ = edges_[t].message;\n            e.child[1] = erase(e.child[1],e.key);\n  \
    \      } else {\n            int& c = e.child[v > e.key];\n            c = erase(c,v);\n\
    \        }\n        return balance(p);\n    }\n    int edge(int u,int v) const\
    \ {\n        int p = tree_[u].incident;\n        while (p >= 0 && edges_[p].key\
    \ != v) p = edges_[p].child[v > edges_[p].key];\n        return p;\n    }\n  \
    \  void message(int p,int v,const Row& values) {\n        auto& e = edges_[p];\n\
    \        if (v == e.key) e.message = values;\n        else message(e.child[v >\
    \ e.key],v,values);\n        renew(p);\n    }\n\n    // Preferred-path summary,\
    \ including all virtual branches. Each endpoint\n    // is an exposed axis; a\
    \ singleton has only diagonal entries.\n    void pull(int x) {\n        auto&\
    \ t = tree_[x];\n        int l = t.child[0], r = t.child[1];\n        t.first\
    \ = l < 0 ? x : tree_[l].first;\n        t.last = r < 0 ? x : tree_[r].last;\n\
    \        const Row& side = product(t.incident);\n        if (l < 0) {\n      \
    \      for (int i = 0; i < D; ++i) {\n                t.joint[i].fill(zero_);\n\
    \                t.joint[i][i] = op_.mul(t.unary[i],side[i]);\n            }\n\
    \        } else {\n            t.joint = mult(tree_[l].joint,edges_[edge(tree_[l].last,x)].weight);\n\
    \            for (int i = 0; i < D; ++i) {\n                T w = op_.mul(t.unary[i],side[i]);\n\
    \                for (int j = 0; j < D; ++j) t.joint[j][i] = op_.mul(t.joint[j][i],w);\n\
    \            }\n        }\n        if (r >= 0)\n            t.joint = mult(mult(t.joint,edges_[edge(x,tree_[r].first)].weight),tree_[r].joint);\n\
    \    }\n    void reverse(int x) {\n        if (x < 0) return;\n        auto& t\
    \ = tree_[x];\n        std::swap(t.first,t.last);\n        std::swap(t.child[0],t.child[1]);\n\
    \        t.joint = transpose(t.joint);\n        t.flip = !t.flip;\n    }\n   \
    \ void push(int x) {\n        auto& t = tree_[x];\n        if (t.flip) {\n   \
    \         reverse(t.child[0]);\n            reverse(t.child[1]);\n           \
    \ t.flip = false;\n        }\n    }\n    bool root(int x) const {\n        int\
    \ p = tree_[x].up;\n        return p < 0 || (tree_[p].child[0] != x && tree_[p].child[1]\
    \ != x);\n    }\n    int side(int x) const { return tree_[tree_[x].up].child[1]\
    \ == x; }\n    void rotate(int x) {\n        int p = tree_[x].up, g = tree_[p].up,\
    \ d = side(x);\n        int b = tree_[x].child[d^1];\n        if (!root(p)) tree_[g].child[side(p)]\
    \ = x;\n        tree_[x].up = g;\n        tree_[p].up = x;\n        tree_[x].child[d^1]\
    \ = p;\n        tree_[p].child[d] = b;\n        if (b >= 0) tree_[b].up = p;\n\
    \        pull(p);\n        pull(x);\n    }\n    void splay(int x) {\n        spine_.clear();\n\
    \        for (int p = x;;p = tree_[p].up) {\n            spine_.push_back(p);\n\
    \            if (root(p)) break;\n        }\n        for (auto it = spine_.rbegin();\
    \ it != spine_.rend(); ++it) push(*it);\n        while (!root(x)) {\n        \
    \    int p = tree_[x].up;\n            if (!root(p)) rotate(side(x) == side(p)\
    \ ? p : x);\n            rotate(x);\n        }\n    }\n    // Key by the adjacent\
    \ endpoint (first of a preferred suffix), not its\n    // auxiliary root, which\
    \ changes on rotations.\n    void make_virtual(int x,int suffix) {\n        const\
    \ auto& s = tree_[suffix];\n        const auto& w = edges_[edge(x,s.first)].weight;\n\
    \        Row sum, contribution;\n        for (int i = 0; i < D; ++i) {\n     \
    \       sum[i] = zero_;\n            for (const auto& y : s.joint[i]) sum[i] =\
    \ op_.add(sum[i],y);\n        }\n        for (int i = 0; i < D; ++i) {\n     \
    \       contribution[i] = zero_;\n            for (int j = 0; j < D; ++j)\n  \
    \              contribution[i] = op_.add(contribution[i],op_.mul(w[i][j],sum[j]));\n\
    \        }\n        message(tree_[x].incident,s.first,contribution);\n    }\n\
    \    void access(int u) {\n        int last = -1;\n        for (int x = u; x >=\
    \ 0; x = tree_[x].up) {\n            splay(x);\n            int& r = tree_[x].child[1];\n\
    \            if (r >= 0) make_virtual(x,r); // r keeps its path-parent pointer\n\
    \            if (last >= 0) message(tree_[x].incident,tree_[last].first,ones_);\n\
    \            r = last;\n            pull(x);\n            last = x;\n        }\n\
    \        splay(u);\n    }\n    bool expose(int u,int v) {\n        check(u);\n\
    \        check(v);\n        access(u);\n        reverse(u);\n        access(v);\n\
    \        return tree_[v].first == u;\n    }\n\npublic:\n    FactorForest(const\
    \ std::vector<Row>& unary,Semiring ops)\n        : op_(std::move(ops)), zero_(op_.zero())\
    \ {\n        if (unary.size() > std::size_t(std::numeric_limits<int>::max()/2))\n\
    \            throw std::length_error(\"too many vertices\");\n        ones_.fill(op_.one());\n\
    \        tree_.resize(unary.size());\n        spine_.reserve(unary.size());\n\
    \        edges_.resize(2*unary.size());\n        for (int i = 0; i < int(edges_.size());\
    \ ++i) {\n            edges_[i].child[0] = free_;\n            free_ = i;\n  \
    \      }\n        for (int i = 0; i < int(tree_.size()); ++i) {\n            tree_[i].unary\
    \ = unary[i];\n            pull(i);\n        }\n    }\n\n    bool link(int u,int\
    \ v,const Matrix& w) {\n        if (expose(u,v)) return false;\n        auto&\
    \ a = tree_[u];\n        auto& b = tree_[v];\n        a.incident = insert(a.incident,v,w);\n\
    \        b.incident = insert(b.incident,u,transpose(w));\n        a.up = v;\n\
    \        make_virtual(v,u);\n        pull(v);\n        return true;\n    }\n\n\
    \    bool cut(int u,int v) {\n        check(u);\n        check(v);\n        if\
    \ (edge(u,v) < 0) return false;\n        expose(u,v);\n        auto& a = tree_[u];\n\
    \        auto& b = tree_[v];\n        b.child[0] = a.up = -1;\n        a.incident\
    \ = erase(a.incident,v);\n        b.incident = erase(b.incident,u);\n        pull(u);\n\
    \        pull(v);\n        return true;\n    }\n\n    bool set_edge(int u,int\
    \ v,const Matrix& w) {\n        check(u);\n        check(v);\n        if (edge(u,v)\
    \ < 0) return false;\n        expose(u,v);\n        edges_[edge(u,v)].weight =\
    \ w;\n        edges_[edge(v,u)].weight = transpose(w);\n        pull(v);\n   \
    \     return true;\n    }\n\n    void set_vertex(int v,const Row& unary) {\n \
    \       check(v);\n        access(v);\n        tree_[v].unary = unary;\n     \
    \   pull(v);\n    }\n\n    bool connected(int u,int v) { return expose(u,v); }\n\
    \n    std::optional<Matrix> joint(int u,int v) {\n        if (!expose(u,v)) return\
    \ std::nullopt;\n        return tree_[v].joint;\n    }\n\n    Row marginal(int\
    \ v) {\n        check(v);\n        access(v);\n        Row answer;\n        answer.fill(zero_);\n\
    \        for (const auto& r : tree_[v].joint)\n            for (int j = 0; j <\
    \ D; ++j) answer[j] = op_.add(answer[j],r[j]);\n        return answer;\n    }\n\
    \n    T total(int v) {\n        T answer = zero_;\n        for (const auto& x\
    \ : marginal(v)) answer = op_.add(answer,x);\n        return answer;\n    }\n\
    };\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/FactorForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/tree/FactorForest.hpp.html\n#include\
    \ <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::fast {\n// Dynamic sum-product on an undirected forest. A directed\
    \ view of each\n// edge stores W[state_here][state_neighbor], not necessarily\
    \ symmetric.\ntemplate<int D,class Semiring>\nclass FactorForest {\n    static_assert(D\
    \ > 0);\npublic:\n    using T = typename Semiring::value_type;\n    using Row\
    \ = std::array<T,D>;\n    using Matrix = std::array<Row,D>;\n\nprivate:\n    struct\
    \ Node {\n        int up = -1, child[2] = {-1,-1}, first = -1, last = -1, incident\
    \ = -1;\n        bool flip = false;\n        Row unary;\n        Matrix joint;\n\
    \    };\n    // Per-vertex AVL of directed incidences. Nonvirtual entries contribute\n\
    \    // a vector of ones. No inverse is ever needed on removal.\n    struct Edge\
    \ {\n        int key, child[2], height;\n        Matrix weight;\n        Row message,\
    \ product;\n    };\n    Semiring op_;\n    T zero_;\n    Row ones_;\n    std::vector<Node>\
    \ tree_;\n    std::vector<Edge> edges_;\n    std::vector<int> spine_;\n    int\
    \ free_ = -1;\n\n    void check(int v) const {\n        if (v < 0 || std::size_t(v)\
    \ >= tree_.size()) throw std::out_of_range(\"vertex index\");\n    }\n    static\
    \ Matrix transpose(Matrix w) {\n        for (int i = 0; i < D; ++i)\n        \
    \    for (int j = 0; j < i; ++j) std::swap(w[i][j],w[j][i]);\n        return w;\n\
    \    }\n    Matrix mult(const Matrix& a,const Matrix& b) const {\n        Matrix\
    \ c;\n        for (int i = 0; i < D; ++i) for (int j = 0; j < D; ++j) {\n    \
    \        T z = zero_;\n            for (int k = 0; k < D; ++k) z = op_.add(z,op_.mul(a[i][k],b[k][j]));\n\
    \            c[i][j] = z;\n        }\n        return c;\n    }\n    const Row&\
    \ product(int p) const { return p < 0 ? ones_ : edges_[p].product; }\n    int\
    \ height(int p) const { return p < 0 ? 0 : edges_[p].height; }\n    void renew(int\
    \ p) {\n        auto& e = edges_[p];\n        int l = e.child[0], r = e.child[1];\n\
    \        e.height = 1+std::max(height(l),height(r));\n        for (int j = 0;\
    \ j < D; ++j)\n            e.product[j] = op_.mul(e.message[j],op_.mul(product(l)[j],product(r)[j]));\n\
    \    }\n    int tilt(int p,int d) {\n        int t = edges_[p].child[d];\n   \
    \     edges_[p].child[d] = edges_[t].child[d^1];\n        edges_[t].child[d^1]\
    \ = p;\n        renew(p);\n        renew(t);\n        return t;\n    }\n    int\
    \ balance(int p) {\n        for (int d : {0,1}) {\n            int& c = edges_[p].child[d];\n\
    \            if (height(c) <= 1+height(edges_[p].child[d^1])) continue;\n    \
    \        if (height(edges_[c].child[d]) < height(edges_[c].child[d^1]))\n    \
    \            c = tilt(c,d^1);\n            return tilt(p,d);\n        }\n    \
    \    renew(p);\n        return p;\n    }\n    int insert(int p,int v,const Matrix&\
    \ w) {\n        if (p < 0) {\n            int t = free_;\n            free_ =\
    \ edges_[t].child[0];\n            edges_[t] = Edge{v,{-1,-1},1,w,ones_,ones_};\n\
    \            return t;\n        }\n        int& c = edges_[p].child[v > edges_[p].key];\n\
    \        c = insert(c,v,w);\n        return balance(p);\n    }\n    int erase(int\
    \ p,int v) {\n        auto& e = edges_[p];\n        if (e.key == v) {\n      \
    \      if (e.child[0] < 0 || e.child[1] < 0) {\n                int live = std::max(e.child[0],e.child[1]);\n\
    \                e.child[0] = free_;\n                free_ = p;\n           \
    \     return live;\n            }\n            int t = e.child[1];\n         \
    \   while (edges_[t].child[0] >= 0) t = edges_[t].child[0];\n            e.key\
    \ = edges_[t].key;\n            e.weight = edges_[t].weight;\n            e.message\
    \ = edges_[t].message;\n            e.child[1] = erase(e.child[1],e.key);\n  \
    \      } else {\n            int& c = e.child[v > e.key];\n            c = erase(c,v);\n\
    \        }\n        return balance(p);\n    }\n    int edge(int u,int v) const\
    \ {\n        int p = tree_[u].incident;\n        while (p >= 0 && edges_[p].key\
    \ != v) p = edges_[p].child[v > edges_[p].key];\n        return p;\n    }\n  \
    \  void message(int p,int v,const Row& values) {\n        auto& e = edges_[p];\n\
    \        if (v == e.key) e.message = values;\n        else message(e.child[v >\
    \ e.key],v,values);\n        renew(p);\n    }\n\n    // Preferred-path summary,\
    \ including all virtual branches. Each endpoint\n    // is an exposed axis; a\
    \ singleton has only diagonal entries.\n    void pull(int x) {\n        auto&\
    \ t = tree_[x];\n        int l = t.child[0], r = t.child[1];\n        t.first\
    \ = l < 0 ? x : tree_[l].first;\n        t.last = r < 0 ? x : tree_[r].last;\n\
    \        const Row& side = product(t.incident);\n        if (l < 0) {\n      \
    \      for (int i = 0; i < D; ++i) {\n                t.joint[i].fill(zero_);\n\
    \                t.joint[i][i] = op_.mul(t.unary[i],side[i]);\n            }\n\
    \        } else {\n            t.joint = mult(tree_[l].joint,edges_[edge(tree_[l].last,x)].weight);\n\
    \            for (int i = 0; i < D; ++i) {\n                T w = op_.mul(t.unary[i],side[i]);\n\
    \                for (int j = 0; j < D; ++j) t.joint[j][i] = op_.mul(t.joint[j][i],w);\n\
    \            }\n        }\n        if (r >= 0)\n            t.joint = mult(mult(t.joint,edges_[edge(x,tree_[r].first)].weight),tree_[r].joint);\n\
    \    }\n    void reverse(int x) {\n        if (x < 0) return;\n        auto& t\
    \ = tree_[x];\n        std::swap(t.first,t.last);\n        std::swap(t.child[0],t.child[1]);\n\
    \        t.joint = transpose(t.joint);\n        t.flip = !t.flip;\n    }\n   \
    \ void push(int x) {\n        auto& t = tree_[x];\n        if (t.flip) {\n   \
    \         reverse(t.child[0]);\n            reverse(t.child[1]);\n           \
    \ t.flip = false;\n        }\n    }\n    bool root(int x) const {\n        int\
    \ p = tree_[x].up;\n        return p < 0 || (tree_[p].child[0] != x && tree_[p].child[1]\
    \ != x);\n    }\n    int side(int x) const { return tree_[tree_[x].up].child[1]\
    \ == x; }\n    void rotate(int x) {\n        int p = tree_[x].up, g = tree_[p].up,\
    \ d = side(x);\n        int b = tree_[x].child[d^1];\n        if (!root(p)) tree_[g].child[side(p)]\
    \ = x;\n        tree_[x].up = g;\n        tree_[p].up = x;\n        tree_[x].child[d^1]\
    \ = p;\n        tree_[p].child[d] = b;\n        if (b >= 0) tree_[b].up = p;\n\
    \        pull(p);\n        pull(x);\n    }\n    void splay(int x) {\n        spine_.clear();\n\
    \        for (int p = x;;p = tree_[p].up) {\n            spine_.push_back(p);\n\
    \            if (root(p)) break;\n        }\n        for (auto it = spine_.rbegin();\
    \ it != spine_.rend(); ++it) push(*it);\n        while (!root(x)) {\n        \
    \    int p = tree_[x].up;\n            if (!root(p)) rotate(side(x) == side(p)\
    \ ? p : x);\n            rotate(x);\n        }\n    }\n    // Key by the adjacent\
    \ endpoint (first of a preferred suffix), not its\n    // auxiliary root, which\
    \ changes on rotations.\n    void make_virtual(int x,int suffix) {\n        const\
    \ auto& s = tree_[suffix];\n        const auto& w = edges_[edge(x,s.first)].weight;\n\
    \        Row sum, contribution;\n        for (int i = 0; i < D; ++i) {\n     \
    \       sum[i] = zero_;\n            for (const auto& y : s.joint[i]) sum[i] =\
    \ op_.add(sum[i],y);\n        }\n        for (int i = 0; i < D; ++i) {\n     \
    \       contribution[i] = zero_;\n            for (int j = 0; j < D; ++j)\n  \
    \              contribution[i] = op_.add(contribution[i],op_.mul(w[i][j],sum[j]));\n\
    \        }\n        message(tree_[x].incident,s.first,contribution);\n    }\n\
    \    void access(int u) {\n        int last = -1;\n        for (int x = u; x >=\
    \ 0; x = tree_[x].up) {\n            splay(x);\n            int& r = tree_[x].child[1];\n\
    \            if (r >= 0) make_virtual(x,r); // r keeps its path-parent pointer\n\
    \            if (last >= 0) message(tree_[x].incident,tree_[last].first,ones_);\n\
    \            r = last;\n            pull(x);\n            last = x;\n        }\n\
    \        splay(u);\n    }\n    bool expose(int u,int v) {\n        check(u);\n\
    \        check(v);\n        access(u);\n        reverse(u);\n        access(v);\n\
    \        return tree_[v].first == u;\n    }\n\npublic:\n    FactorForest(const\
    \ std::vector<Row>& unary,Semiring ops)\n        : op_(std::move(ops)), zero_(op_.zero())\
    \ {\n        if (unary.size() > std::size_t(std::numeric_limits<int>::max()/2))\n\
    \            throw std::length_error(\"too many vertices\");\n        ones_.fill(op_.one());\n\
    \        tree_.resize(unary.size());\n        spine_.reserve(unary.size());\n\
    \        edges_.resize(2*unary.size());\n        for (int i = 0; i < int(edges_.size());\
    \ ++i) {\n            edges_[i].child[0] = free_;\n            free_ = i;\n  \
    \      }\n        for (int i = 0; i < int(tree_.size()); ++i) {\n            tree_[i].unary\
    \ = unary[i];\n            pull(i);\n        }\n    }\n\n    bool link(int u,int\
    \ v,const Matrix& w) {\n        if (expose(u,v)) return false;\n        auto&\
    \ a = tree_[u];\n        auto& b = tree_[v];\n        a.incident = insert(a.incident,v,w);\n\
    \        b.incident = insert(b.incident,u,transpose(w));\n        a.up = v;\n\
    \        make_virtual(v,u);\n        pull(v);\n        return true;\n    }\n\n\
    \    bool cut(int u,int v) {\n        check(u);\n        check(v);\n        if\
    \ (edge(u,v) < 0) return false;\n        expose(u,v);\n        auto& a = tree_[u];\n\
    \        auto& b = tree_[v];\n        b.child[0] = a.up = -1;\n        a.incident\
    \ = erase(a.incident,v);\n        b.incident = erase(b.incident,u);\n        pull(u);\n\
    \        pull(v);\n        return true;\n    }\n\n    bool set_edge(int u,int\
    \ v,const Matrix& w) {\n        check(u);\n        check(v);\n        if (edge(u,v)\
    \ < 0) return false;\n        expose(u,v);\n        edges_[edge(u,v)].weight =\
    \ w;\n        edges_[edge(v,u)].weight = transpose(w);\n        pull(v);\n   \
    \     return true;\n    }\n\n    void set_vertex(int v,const Row& unary) {\n \
    \       check(v);\n        access(v);\n        tree_[v].unary = unary;\n     \
    \   pull(v);\n    }\n\n    bool connected(int u,int v) { return expose(u,v); }\n\
    \n    std::optional<Matrix> joint(int u,int v) {\n        if (!expose(u,v)) return\
    \ std::nullopt;\n        return tree_[v].joint;\n    }\n\n    Row marginal(int\
    \ v) {\n        check(v);\n        access(v);\n        Row answer;\n        answer.fill(zero_);\n\
    \        for (const auto& r : tree_[v].joint)\n            for (int j = 0; j <\
    \ D; ++j) answer[j] = op_.add(answer[j],r[j]);\n        return answer;\n    }\n\
    \n    T total(int v) {\n        T answer = zero_;\n        for (const auto& x\
    \ : marginal(v)) answer = op_.add(answer,x);\n        return answer;\n    }\n\
    };\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/tree/FactorForest.hpp
  requiredBy:
  - tests/factor_forest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/tree/FactorForest.hpp
layout: document
title: "\u52D5\u7684\u68EE\u4E0A\u306E\u5358\u9805\u30FB\u4E8C\u9805\u56E0\u5B50 DP\uFF08\
  \u72B6\u614B\u5272\u5F53\u3066\u306E\u96C6\u7D04\uFF09"
---

森の各頂点に単項因子、各辺に二項因子を付ける。
各頂点の状態を割り当てたときの因子の積を、ある連結成分の中で全割り当てにわたって集計する。
辺の接続・切断や因子の変更を累積でき、指定頂点の状態を固定した値もオンラインで求められる。
重み付き独立集合数や、min-plus での木上の状態割り当てが例となる。

[FactorCavity](https://28q.github.io/eezCPLibrary/fast/dp/FactorCavity.hpp.html) は静的な一般次数の因子を扱い、
元のモデルから独立した一因子差し替えを計算する。
こちらは森上の単項・二項因子に限る代わりに、構造・因子とも累積変更できる。
[WidthDAG](https://28q.github.io/eezCPLibrary/fast/dp/WidthDAG.hpp.html) が固定有向グラフ上の経路を集計するのに対し、
こちらが集計する対象は成分全体の状態割り当てである（枝上の因子も含む）。

## API

`#include "fast/tree/FactorForest.hpp"`、型は `eez::fast::FactorForest<D,Semiring>`。
`D > 0` はコンパイル時に決める全頂点共通の状態数。
`T = Semiring::value_type`、`Row = std::array<T,D>`、
`Matrix = std::array<Row,D>`。状態・頂点とも0始まり。

- `FactorForest(unary, ops)`: `std::vector<Row>` を渡す。初期状態は辺のない森。
  `unary[v][a]` が頂点 `v` の状態 `a` の重み。
- `link(u,v,w)`: 別成分なら辺を張り `true`。既に同じ成分なら
  サイクルを作るため `false`（自己辺・重複辺も含む）。
  `w[a][b]` が `u=a, v=b` のときの二項因子。対称でなくてよい。
- `cut(u,v)`: 両者の間に直接の辺があるときだけ取り除き `true`。
  辺がなければ（間接的に連結でも）`false`。
- `set_edge(u,v,w)`: 直接の辺があれば因子を置き換え `true`、なければ `false`。
  行が今渡した `u`、列が今渡した `v`。接続時と逆順で指定してもよい。
- `set_vertex(v,row)`: 単項因子を置き換える。
- `connected(u,v)`: 同一成分かどうか。
- `joint(u,v)`: 同一成分で `u=a, v=b` に固定した集計値を
  行 `a`、列 `b` に持つ `std::optional<Matrix>`。
  別成分なら `std::nullopt`。同一頂点なら非対角は `zero()`。
- `marginal(v)`: `v` の状態ごとの非正規化集計値を返す。
  `total(v)`: 同一成分の集計値を返す。別成分は含まない。

範囲外の頂点番号は `std::out_of_range`、頂点数が `INT_MAX/2` を超えると
`std::length_error`。失敗を `false` で返す更新は因子と辺を変えない。
照会も内部の補助木を並べ替えるため非 `const`。

半環は `zero(), one(), add(), mul()` を提供する。
加算・乗算とも可換・結合的で、単位元を持ち、乗算は加算へ分配し
`zero()` が乗算を吸収する。逆元・除算は使わない。
値型はデフォルト構築・コピー・代入でき、照会を含む操作中の演算や
値のコピー・移動・代入などが例外を投げないこと。
整数型で実装する場合は全中間演算が表現可能であること。

```cpp
#include "fast/tree/FactorForest.hpp"
#include <cassert>
#include <vector>

struct Counts {
    using value_type = int;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a, int b) const { return a+b; }
    int mul(int a, int b) const { return a*b; }
};
int main() {
    using F = eez::fast::FactorForest<2,Counts>;
    F f(std::vector<F::Row>(3,F::Row{1,1}),Counts{});
    // 0が非選択、1が選択。両端を選ぶ割り当てだけ禁止する。
    const F::Matrix edge{F::Row{1,1}, F::Row{1,0}};
    assert(f.link(0,1,edge) && f.link(1,2,edge));
    assert(f.total(0) == 5 && (*f.joint(0,2))[1][1] == 1);
    f.set_vertex(1,F::Row{1,4});
    assert(f.total(0) == 8);
    assert(f.cut(0,1) && !f.joint(0,2));
    assert(f.total(0) == 2 && f.total(2) == 6);
}
```

## 仕組みと計算量

リンクカット木の優先パスに、その両端点の状態を固定した集計値を行列で持つ。
パス同士を実辺で結合する際には、境界状態を足し上げながら辺の行列を掛ける。
パスに含まれない仮想子の寄与は親の状態ごとのベクトルになる。
各頂点の入射辺AVL木でこれを状態ごとに掛け合わせ、単項因子にも掛ける。
AVL木を使うため、寄与の取り外しで逆元や除算を必要としない。

仮想子の識別子は補助木の根ではなく、実辺で隣接する頂点。
これにより回転しても同じ寄与を更新できる。優先パスに載せ替えるときは
仮想側の寄与を単位元に戻し、更新前にパスを露出して古い仮想寄与を外す。
パスの向きが反転すると端点の行列を転置し、接続に使う辺も逆向きの行列を使う。
露出したパスの集計値には全ての枝が含まれるので `joint` が得られる。

初期化と保持領域は `O(nD²)`。辺の領域は切断後に再利用する。
パスの行列演算・入射辺検索・仮想寄与更新を含めた償却時間は
`O(D³ log n + D log² n)`。
照会も同様で、1操作ごとの最悪時間を保証するものではない。
`D` が大きいと行列のコストが急増する。

## 実測

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、3シードの中央値。
`D=2`、998244353 上の重み付き独立集合。頂点0を根とする鎖、星、
各頂点の初期親を自分より小さい番号から一様に選ぶ木を使った。
1組は単項または二項因子の更新と、ランダムな2頂点の順序付き `joint`。
ランダム木では約10%の組で切断・非連結確認・別の親への接続を行った。

| 入力 | 初期辺の接続込み | 更新＋照会 | 比較 |
| --- | ---: | ---: | --- |
| ランダム木2,000頂点、1,200組 | 0.00391 s | 0.00734 s | 毎回の根付き線形DP 0.0681 s、全件一致 |
| 鎖20万頂点、4万組 | 0.0280 s | 0.841 s | 大規模の線形DP照合は各シード26件のみ |
| 星20万頂点、4万組 | 0.168 s | 0.247 s | 同上 |
| ランダム木20万頂点、4万組 | 1.00 s | 0.811 s | 同上 |

大規模測定のピークRSSは入力と解を含め約38.4 MiB。
鎖専用の行列セグメント木を同じ4万組で別に比較すると、0.0701 s 対
本実装 0.964 s（全件一致）。固定の鎖には専用実装が速い。
このライブラリの利点は、一般の森で枝の付け替えも同じAPIで扱えることにある。
