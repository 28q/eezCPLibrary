---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/WidthDAG.hpp
    title: "\u6D88\u53BB\u5E45\u5236\u9650\u4ED8\u304D DAG \u306E\u52D5\u7684\u7D4C\
      \u8DEF\u96C6\u7D04\uFF08\u8FBA\u91CD\u307F\u30FB\u9802\u70B9\u6709\u52B9\u6027\
      \u66F4\u65B0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    } // namespace eez::fast\n#line 2 \"tests/width_dag.cpp\"\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n\nusing eez::fast::WidthDAG;\n\nstruct\
    \ Mod {\n    using value_type=int;\n    int mod;\n    int zero()const{return 0;}\n\
    \    int one()const{return 1;}\n    int add(int a,int b)const{return (a+b)%mod;}\n\
    \    int mul(int a,int b)const{return (a*b)%mod;}\n    int weight(std::mt19937&\
    \ rng)const{return rng()%mod;}\n};\nstruct Max {\n    using value_type=long long;\n\
    \    long long zero()const{return -(1LL<<55);}\n    long long one()const{return\
    \ 0;}\n    long long add(long long a,long long b)const{return std::max(a,b);}\n\
    \    long long mul(long long a,long long b)const{return a==zero()||b==zero()?zero():a+b;}\n\
    \    long long weight(std::mt19937& rng)const{return int(rng()%61)-30;}\n};\n\
    struct Relation {\n    using value_type=unsigned char;\n    using T=value_type;\n\
    \    T zero()const{return 0;}\n    T one()const{return 9;}\n    T add(T a,T b)const{return\
    \ a|b;}\n    T mul(T a,T b)const{\n        T z=0;\n        for(int i=0;i<2;++i)for(int\
    \ k=0;k<2;++k)if((a>>(2*i+k))&1)\n            for(int j=0;j<2;++j)if((b>>(2*k+j))&1)z|=1<<(2*i+j);\n\
    \        return z;\n    }\n    T weight(std::mt19937& rng)const{return rng()%16;}\n\
    };\n\ntemplate<class S>\nvoid compare(S op) {\n    using T=typename S::value_type;\n\
    \    using G=WidthDAG<S>;\n    using E=typename G::Edge;\n    std::mt19937 rng(976413);\n\
    \    for(int trial=0;trial<500;++trial) {\n        const int n=1+rng()%9;\n  \
    \      std::vector<E> edges;\n        std::vector<std::vector<bool>> fill(n,std::vector<bool>(n));\n\
    \        for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)\n            if(rng()%(trial%5+2)==0)\
    \ {\n                fill[u][v]=fill[v][u]=true;\n                edges.push_back({u,v,op.weight(rng)});\n\
    \            }\n        std::shuffle(edges.begin(),edges.end(),rng);\n       \
    \ std::vector<int> order(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::shuffle(order.begin(),order.end(),rng);\n        auto oracle_order=order;\n\
    \        int width=0;\n        // Directly form the cliques in a boolean adjacency\
    \ matrix.\n        for(int u:order) {\n            std::vector<int> later;\n \
    \           for(int v=0;v<n;++v)if(fill[u][v])later.push_back(v);\n          \
    \  width=std::max(width,static_cast<int>(later.size()));\n            for(int\
    \ v:later) {\n                fill[u][v]=fill[v][u]=false;\n                for(int\
    \ w:later)if(v!=w)fill[v][w]=true;\n            }\n        }\n        G graph(n,edges,oracle_order,op,width);\n\
    \        assert(graph.width()==width);\n        if(width) {\n            try {G\
    \ bad(n,edges,order,op,width-1);assert(false);}\n            catch(const std::length_error&)\
    \ {}\n        }\n        std::vector<bool> enabled(n,true);\n        std::vector<std::vector<int>>\
    \ adjacency(n);\n        for(int j=0;j<int(edges.size());++j)adjacency[edges[j].from].push_back(j);\n\
    \        auto check=[&] {\n            for(int u=0;u<n;++u) {\n              \
    \  std::vector<T> path(n,op.zero());\n                if(enabled[u])path[u]=op.one();\n\
    \                for(int v=u;v<n;++v)if(enabled[v])\n                    for(int\
    \ j:adjacency[v]) {\n                        const auto e=edges[j];\n        \
    \                if(enabled[e.to])path[e.to]=op.add(path[e.to],op.mul(path[v],e.weight));\n\
    \                    }\n                for(int v=0;v<n;++v)assert(graph.path(u,v)==path[v]);\n\
    \            }\n        };\n        check();\n        for(int q=0;q<35;++q){\n\
    \            if(edges.empty() || rng()%3==0) {\n                const int i=rng()%n;\n\
    \                enabled[i]=rng()%2;\n                graph.set_enabled(i,enabled[i]);\n\
    \            } else {\n                const int e=rng()%edges.size();\n     \
    \           const T w=q%5?op.weight(rng):op.zero();\n                edges[e].weight=w;\n\
    \                graph.set_edge(e,w);\n            }\n            check();\n \
    \       }\n    }\n}\n\nint main() {\n    compare(Mod{31});\n    compare(Max{});\n\
    \    compare(Relation{});\n    WidthDAG<Mod> empty(0,{}, {},Mod{17},0);\n    assert(empty.width()==0);\n\
    \    using G=WidthDAG<Max>;\n    const int n=85000;\n    std::vector<int> order(n);\n\
    \    std::iota(order.begin(),order.end(),0);\n    std::vector<G::Edge> chain;\n\
    \    for(int i=1;i<n;++i)chain.push_back({i-1,i,1});\n    G g(n,chain,order,Max{},1);\n\
    \    assert(g.path(0,n-1)==n-1);\n    g.set_edge(n/2,4);\n    assert(g.path(0,n-1)==n+2);\n\
    \    g.set_enabled(n/2,false);\n    assert(g.path(0,n-1)==Max{}.zero());\n   \
    \ assert(g.path(n/2,n/2)==Max{}.zero());\n    g.set_enabled(n/2,true);\n    assert(g.path(0,n-1)==n+2);\n\
    \n    auto invalid=[](auto fn){try{fn();}catch(const std::invalid_argument&){return;}assert(false);};\n\
    \    auto range=[](auto fn){try{fn();}catch(const std::out_of_range&){return;}assert(false);};\n\
    \    invalid([]{G g(-1,{}, {},Max());});\n    invalid([]{G g(2,{}, {0,1},Max(),-1);});\n\
    \    invalid([]{G g(2,{}, {0},Max());});\n    invalid([]{G g(2,{}, {0,0},Max());});\n\
    \    invalid([]{G g(2,{}, {0,2},Max());});\n    invalid([]{G g(2,{{1,0,2}}, {0,1},Max());});\n\
    \    invalid([]{G g(2,{{1,1,2}}, {0,1},Max());});\n    invalid([]{G g(2,{{0,1,2},{0,1,1}},\
    \ {0,1},Max());});\n    range([]{G g(2,{{0,2,2}}, {0,1},Max());});\n    range([&]{g.set_enabled(-1,false);});\n\
    \    range([&]{g.set_edge(n-1,4);});\n    range([&]{g.path(0,n);});\n    range([&]{empty.path(0,0);});\n\
    }\n"
  code: "#include \"../fast/dp/WidthDAG.hpp\"\n#include <cassert>\n#include <numeric>\n\
    #include <random>\n\nusing eez::fast::WidthDAG;\n\nstruct Mod {\n    using value_type=int;\n\
    \    int mod;\n    int zero()const{return 0;}\n    int one()const{return 1;}\n\
    \    int add(int a,int b)const{return (a+b)%mod;}\n    int mul(int a,int b)const{return\
    \ (a*b)%mod;}\n    int weight(std::mt19937& rng)const{return rng()%mod;}\n};\n\
    struct Max {\n    using value_type=long long;\n    long long zero()const{return\
    \ -(1LL<<55);}\n    long long one()const{return 0;}\n    long long add(long long\
    \ a,long long b)const{return std::max(a,b);}\n    long long mul(long long a,long\
    \ long b)const{return a==zero()||b==zero()?zero():a+b;}\n    long long weight(std::mt19937&\
    \ rng)const{return int(rng()%61)-30;}\n};\nstruct Relation {\n    using value_type=unsigned\
    \ char;\n    using T=value_type;\n    T zero()const{return 0;}\n    T one()const{return\
    \ 9;}\n    T add(T a,T b)const{return a|b;}\n    T mul(T a,T b)const{\n      \
    \  T z=0;\n        for(int i=0;i<2;++i)for(int k=0;k<2;++k)if((a>>(2*i+k))&1)\n\
    \            for(int j=0;j<2;++j)if((b>>(2*k+j))&1)z|=1<<(2*i+j);\n        return\
    \ z;\n    }\n    T weight(std::mt19937& rng)const{return rng()%16;}\n};\n\ntemplate<class\
    \ S>\nvoid compare(S op) {\n    using T=typename S::value_type;\n    using G=WidthDAG<S>;\n\
    \    using E=typename G::Edge;\n    std::mt19937 rng(976413);\n    for(int trial=0;trial<500;++trial)\
    \ {\n        const int n=1+rng()%9;\n        std::vector<E> edges;\n        std::vector<std::vector<bool>>\
    \ fill(n,std::vector<bool>(n));\n        for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)\n\
    \            if(rng()%(trial%5+2)==0) {\n                fill[u][v]=fill[v][u]=true;\n\
    \                edges.push_back({u,v,op.weight(rng)});\n            }\n     \
    \   std::shuffle(edges.begin(),edges.end(),rng);\n        std::vector<int> order(n);\n\
    \        std::iota(order.begin(),order.end(),0);\n        std::shuffle(order.begin(),order.end(),rng);\n\
    \        auto oracle_order=order;\n        int width=0;\n        // Directly form\
    \ the cliques in a boolean adjacency matrix.\n        for(int u:order) {\n   \
    \         std::vector<int> later;\n            for(int v=0;v<n;++v)if(fill[u][v])later.push_back(v);\n\
    \            width=std::max(width,static_cast<int>(later.size()));\n         \
    \   for(int v:later) {\n                fill[u][v]=fill[v][u]=false;\n       \
    \         for(int w:later)if(v!=w)fill[v][w]=true;\n            }\n        }\n\
    \        G graph(n,edges,oracle_order,op,width);\n        assert(graph.width()==width);\n\
    \        if(width) {\n            try {G bad(n,edges,order,op,width-1);assert(false);}\n\
    \            catch(const std::length_error&) {}\n        }\n        std::vector<bool>\
    \ enabled(n,true);\n        std::vector<std::vector<int>> adjacency(n);\n    \
    \    for(int j=0;j<int(edges.size());++j)adjacency[edges[j].from].push_back(j);\n\
    \        auto check=[&] {\n            for(int u=0;u<n;++u) {\n              \
    \  std::vector<T> path(n,op.zero());\n                if(enabled[u])path[u]=op.one();\n\
    \                for(int v=u;v<n;++v)if(enabled[v])\n                    for(int\
    \ j:adjacency[v]) {\n                        const auto e=edges[j];\n        \
    \                if(enabled[e.to])path[e.to]=op.add(path[e.to],op.mul(path[v],e.weight));\n\
    \                    }\n                for(int v=0;v<n;++v)assert(graph.path(u,v)==path[v]);\n\
    \            }\n        };\n        check();\n        for(int q=0;q<35;++q){\n\
    \            if(edges.empty() || rng()%3==0) {\n                const int i=rng()%n;\n\
    \                enabled[i]=rng()%2;\n                graph.set_enabled(i,enabled[i]);\n\
    \            } else {\n                const int e=rng()%edges.size();\n     \
    \           const T w=q%5?op.weight(rng):op.zero();\n                edges[e].weight=w;\n\
    \                graph.set_edge(e,w);\n            }\n            check();\n \
    \       }\n    }\n}\n\nint main() {\n    compare(Mod{31});\n    compare(Max{});\n\
    \    compare(Relation{});\n    WidthDAG<Mod> empty(0,{}, {},Mod{17},0);\n    assert(empty.width()==0);\n\
    \    using G=WidthDAG<Max>;\n    const int n=85000;\n    std::vector<int> order(n);\n\
    \    std::iota(order.begin(),order.end(),0);\n    std::vector<G::Edge> chain;\n\
    \    for(int i=1;i<n;++i)chain.push_back({i-1,i,1});\n    G g(n,chain,order,Max{},1);\n\
    \    assert(g.path(0,n-1)==n-1);\n    g.set_edge(n/2,4);\n    assert(g.path(0,n-1)==n+2);\n\
    \    g.set_enabled(n/2,false);\n    assert(g.path(0,n-1)==Max{}.zero());\n   \
    \ assert(g.path(n/2,n/2)==Max{}.zero());\n    g.set_enabled(n/2,true);\n    assert(g.path(0,n-1)==n+2);\n\
    \n    auto invalid=[](auto fn){try{fn();}catch(const std::invalid_argument&){return;}assert(false);};\n\
    \    auto range=[](auto fn){try{fn();}catch(const std::out_of_range&){return;}assert(false);};\n\
    \    invalid([]{G g(-1,{}, {},Max());});\n    invalid([]{G g(2,{}, {0,1},Max(),-1);});\n\
    \    invalid([]{G g(2,{}, {0},Max());});\n    invalid([]{G g(2,{}, {0,0},Max());});\n\
    \    invalid([]{G g(2,{}, {0,2},Max());});\n    invalid([]{G g(2,{{1,0,2}}, {0,1},Max());});\n\
    \    invalid([]{G g(2,{{1,1,2}}, {0,1},Max());});\n    invalid([]{G g(2,{{0,1,2},{0,1,1}},\
    \ {0,1},Max());});\n    range([]{G g(2,{{0,2,2}}, {0,1},Max());});\n    range([&]{g.set_enabled(-1,false);});\n\
    \    range([&]{g.set_edge(n-1,4);});\n    range([&]{g.path(0,n);});\n    range([&]{empty.path(0,0);});\n\
    }\n"
  dependsOn:
  - fast/dp/WidthDAG.hpp
  isVerificationFile: false
  path: tests/width_dag.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/width_dag.cpp
layout: document
redirect_from:
- /library/tests/width_dag.cpp
- /library/tests/width_dag.cpp.html
title: tests/width_dag.cpp
---
