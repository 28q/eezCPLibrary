---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/tree/FactorForest.hpp
    title: "\u52D5\u7684\u68EE\u4E0A\u306E\u5358\u9805\u30FB\u4E8C\u9805\u56E0\u5B50\
      \ DP\uFF08\u72B6\u614B\u5272\u5F53\u3066\u306E\u96C6\u7D04\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    };\n} // namespace eez::fast\n#line 2 \"tests/factor_forest.cpp\"\n#include <cassert>\n\
    #include <random>\n\nstruct Mod {\n    using value_type = int;\n    int zero()\
    \ const { return 0; }\n    int one() const { return 1; }\n    int add(int a,int\
    \ b) const { return (a+b)%11; }\n    int mul(int a,int b) const { return a*b%11;\
    \ }\n};\n\ntemplate<int D> static void exercise(std::mt19937& rng) {\n    using\
    \ Forest = eez::fast::FactorForest<D,Mod>;\n    using Row = typename Forest::Row;\n\
    \    using Matrix = typename Forest::Matrix;\n    const Mod op;\n    constexpr\
    \ int n = 6;\n    auto row = [&]{\n        Row a{};\n        for (int& z : a)\
    \ z = int(rng()%11);\n        return a;\n    };\n    auto matrix = [&]{\n    \
    \    Matrix a{};\n        for (auto& r : a) r = row();\n        return a;\n  \
    \  };\n    std::vector<Row> unary(n);\n    for (Row& r : unary) r = row();\n \
    \   Forest f(unary,op);\n    std::vector adj(n,std::vector<std::optional<Matrix>>(n));\n\
    \    auto component = [&](int v){\n        std::vector<int> q{v};\n        std::array<bool,n>\
    \ seen{};\n        seen[v] = true;\n        for (std::size_t i = 0; i < q.size();\
    \ ++i)\n            for (int u = 0; u < n; ++u) if (adj[q[i]][u] && !seen[u])\
    \ {\n                seen[u] = true;\n                q.push_back(u);\n      \
    \      }\n        return q;\n    };\n    auto store = [&](int a,int b,Matrix w){\n\
    \        adj[a][b] = w;\n        for (int i = 0; i < D; ++i) for (int j = 0; j\
    \ < i; ++j) std::swap(w[i][j],w[j][i]);\n        adj[b][a] = w;\n    };\n    auto\
    \ joint = [&](int v,int u)->std::optional<Matrix> {\n        auto q = component(v);\n\
    \        if (std::find(q.begin(),q.end(),u) == q.end()) return std::nullopt;\n\
    \        int all = 1;\n        for (int ignored : q) { (void)ignored; all *= D;\
    \ }\n        Matrix m{};\n        std::array<int,n> x{};\n        for (int s =\
    \ 0; s < all; ++s) {\n            int t = s,value = 1;\n            for (int w\
    \ : q) {\n                x[w] = t%D;\n                t /= D;\n             \
    \   value = op.mul(value,unary[w][x[w]]);\n            }\n            for (int\
    \ a : q) for (int b : q) if (a < b && adj[a][b])\n                value = op.mul(value,(*adj[a][b])[x[a]][x[b]]);\n\
    \            int& z = m[x[v]][x[u]];\n            z = op.add(z,value);\n     \
    \   }\n        return m;\n    };\n    for (int it = 0; it < 160; ++it) {\n   \
    \     int a = int(rng()%n),b = int(rng()%n);\n        if (it%5 == 0) {\n     \
    \       const auto q = component(a);\n            const bool ok = std::find(q.begin(),q.end(),b)\
    \ == q.end();\n            auto w = matrix();\n            assert(f.link(a,b,w)\
    \ == ok);\n            if (ok) store(a,b,w);\n        } else if (it%5 == 1) {\n\
    \            const bool ok = adj[a][b].has_value();\n            assert(f.cut(a,b)\
    \ == ok);\n            adj[a][b].reset();\n            adj[b][a].reset();\n  \
    \      } else if (it%5 == 2) {\n            auto w = matrix();\n            const\
    \ bool ok = adj[a][b].has_value();\n            assert(f.set_edge(a,b,w) == ok);\n\
    \            if (ok) store(a,b,w);\n        } else if (it%5 == 3) {\n        \
    \    f.set_vertex(a,unary[a] = row());\n        } else {\n            const bool\
    \ ok = joint(a,b).has_value();\n            assert(f.connected(a,b) == ok);\n\
    \        }\n        const int x = int(rng()%n), y = int(rng()%n);\n        assert(f.joint(x,y)\
    \ == joint(x,y));\n        assert(f.joint(y,x) == joint(y,x));\n        const\
    \ auto all = *joint(x,x);\n        Row r{};\n        int z = 0;\n        for (int\
    \ i = 0; i < D; ++i) { r[i] = all[i][i]; z = op.add(z,r[i]); }\n        assert(f.marginal(x)\
    \ == r && f.total(x) == z);\n    }\n}\n\nint main() {\n    std::mt19937 rng(190229);\n\
    \    for (int i = 0; i < 80; ++i) { exercise<2>(rng); exercise<3>(rng); }\n  \
    \  exercise<1>(rng);\n    using F = eez::fast::FactorForest<2,Mod>;\n    const\
    \ int n = 50000;\n    const F::Matrix w{F::Row{1,0},F::Row{0,1}};\n    F f(std::vector<F::Row>(n,F::Row{1,1}),Mod{});\n\
    \    for (int i = 1; i < n; ++i) assert(f.link(i,i-1,w));\n    assert(f.joint(0,n-1)\
    \ == w);\n    assert(f.cut(1,0) && !f.connected(0,n-1));\n    assert(!f.joint(0,n-1));\n\
    \    assert(f.link(n-1,0,w) && f.joint(0,1) == w);\n    bool bad = false;\n  \
    \  try { f.set_vertex(-1,F::Row{}); } catch (const std::out_of_range&) { bad =\
    \ true; }\n    assert(bad);\n}\n"
  code: "#include \"../fast/tree/FactorForest.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nstruct Mod {\n    using value_type = int;\n    int zero() const\
    \ { return 0; }\n    int one() const { return 1; }\n    int add(int a,int b) const\
    \ { return (a+b)%11; }\n    int mul(int a,int b) const { return a*b%11; }\n};\n\
    \ntemplate<int D> static void exercise(std::mt19937& rng) {\n    using Forest\
    \ = eez::fast::FactorForest<D,Mod>;\n    using Row = typename Forest::Row;\n \
    \   using Matrix = typename Forest::Matrix;\n    const Mod op;\n    constexpr\
    \ int n = 6;\n    auto row = [&]{\n        Row a{};\n        for (int& z : a)\
    \ z = int(rng()%11);\n        return a;\n    };\n    auto matrix = [&]{\n    \
    \    Matrix a{};\n        for (auto& r : a) r = row();\n        return a;\n  \
    \  };\n    std::vector<Row> unary(n);\n    for (Row& r : unary) r = row();\n \
    \   Forest f(unary,op);\n    std::vector adj(n,std::vector<std::optional<Matrix>>(n));\n\
    \    auto component = [&](int v){\n        std::vector<int> q{v};\n        std::array<bool,n>\
    \ seen{};\n        seen[v] = true;\n        for (std::size_t i = 0; i < q.size();\
    \ ++i)\n            for (int u = 0; u < n; ++u) if (adj[q[i]][u] && !seen[u])\
    \ {\n                seen[u] = true;\n                q.push_back(u);\n      \
    \      }\n        return q;\n    };\n    auto store = [&](int a,int b,Matrix w){\n\
    \        adj[a][b] = w;\n        for (int i = 0; i < D; ++i) for (int j = 0; j\
    \ < i; ++j) std::swap(w[i][j],w[j][i]);\n        adj[b][a] = w;\n    };\n    auto\
    \ joint = [&](int v,int u)->std::optional<Matrix> {\n        auto q = component(v);\n\
    \        if (std::find(q.begin(),q.end(),u) == q.end()) return std::nullopt;\n\
    \        int all = 1;\n        for (int ignored : q) { (void)ignored; all *= D;\
    \ }\n        Matrix m{};\n        std::array<int,n> x{};\n        for (int s =\
    \ 0; s < all; ++s) {\n            int t = s,value = 1;\n            for (int w\
    \ : q) {\n                x[w] = t%D;\n                t /= D;\n             \
    \   value = op.mul(value,unary[w][x[w]]);\n            }\n            for (int\
    \ a : q) for (int b : q) if (a < b && adj[a][b])\n                value = op.mul(value,(*adj[a][b])[x[a]][x[b]]);\n\
    \            int& z = m[x[v]][x[u]];\n            z = op.add(z,value);\n     \
    \   }\n        return m;\n    };\n    for (int it = 0; it < 160; ++it) {\n   \
    \     int a = int(rng()%n),b = int(rng()%n);\n        if (it%5 == 0) {\n     \
    \       const auto q = component(a);\n            const bool ok = std::find(q.begin(),q.end(),b)\
    \ == q.end();\n            auto w = matrix();\n            assert(f.link(a,b,w)\
    \ == ok);\n            if (ok) store(a,b,w);\n        } else if (it%5 == 1) {\n\
    \            const bool ok = adj[a][b].has_value();\n            assert(f.cut(a,b)\
    \ == ok);\n            adj[a][b].reset();\n            adj[b][a].reset();\n  \
    \      } else if (it%5 == 2) {\n            auto w = matrix();\n            const\
    \ bool ok = adj[a][b].has_value();\n            assert(f.set_edge(a,b,w) == ok);\n\
    \            if (ok) store(a,b,w);\n        } else if (it%5 == 3) {\n        \
    \    f.set_vertex(a,unary[a] = row());\n        } else {\n            const bool\
    \ ok = joint(a,b).has_value();\n            assert(f.connected(a,b) == ok);\n\
    \        }\n        const int x = int(rng()%n), y = int(rng()%n);\n        assert(f.joint(x,y)\
    \ == joint(x,y));\n        assert(f.joint(y,x) == joint(y,x));\n        const\
    \ auto all = *joint(x,x);\n        Row r{};\n        int z = 0;\n        for (int\
    \ i = 0; i < D; ++i) { r[i] = all[i][i]; z = op.add(z,r[i]); }\n        assert(f.marginal(x)\
    \ == r && f.total(x) == z);\n    }\n}\n\nint main() {\n    std::mt19937 rng(190229);\n\
    \    for (int i = 0; i < 80; ++i) { exercise<2>(rng); exercise<3>(rng); }\n  \
    \  exercise<1>(rng);\n    using F = eez::fast::FactorForest<2,Mod>;\n    const\
    \ int n = 50000;\n    const F::Matrix w{F::Row{1,0},F::Row{0,1}};\n    F f(std::vector<F::Row>(n,F::Row{1,1}),Mod{});\n\
    \    for (int i = 1; i < n; ++i) assert(f.link(i,i-1,w));\n    assert(f.joint(0,n-1)\
    \ == w);\n    assert(f.cut(1,0) && !f.connected(0,n-1));\n    assert(!f.joint(0,n-1));\n\
    \    assert(f.link(n-1,0,w) && f.joint(0,1) == w);\n    bool bad = false;\n  \
    \  try { f.set_vertex(-1,F::Row{}); } catch (const std::out_of_range&) { bad =\
    \ true; }\n    assert(bad);\n}\n"
  dependsOn:
  - fast/tree/FactorForest.hpp
  isVerificationFile: false
  path: tests/factor_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/factor_forest.cpp
layout: document
redirect_from:
- /library/tests/factor_forest.cpp
- /library/tests/factor_forest.cpp.html
title: tests/factor_forest.cpp
---
