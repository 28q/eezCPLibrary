---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/DynamicComponents.hpp
    title: "\u5B8C\u5168\u52D5\u7684\u9023\u7D50\u6027\u30FB\u9023\u7D50\u6210\u5206\
      \u306E\u4E00\u62EC\u66F4\u65B0\u3068\u96C6\u7D04"
  - icon: ':heavy_check_mark:'
    path: fast/tree/TourForest.hpp
    title: "\u52D5\u7684\u68EE\u306E\u8FBA\u3067\u5206\u96E2\u3057\u305F\u7247\u5074\
      \u3078\u306E\u4E00\u62EC\u66F4\u65B0\u30FB\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum
    links:
    - https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum\"\
    \n#line 2 \"fast/graph/DynamicComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/DynamicComponents.hpp.html\n\
    #line 2 \"fast/tree/TourForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Cyclic Euler tours with one value token per vertex\
    \ and two unweighted\n// delimiters per edge. Only vertex tokens count towards\
    \ lazy actions.\n// Algebra: commutative monoid; compose(newer,older) applies\
    \ older first.\ntemplate<class Algebra>\nclass TourForest {\npublic:\n    using\
    \ value_type = typename Algebra::value_type;\n    using action_type = typename\
    \ Algebra::action_type;\nprivate:\n    using T = value_type;\n    using F = action_type;\n\
    \    struct Node {\n        int child[2], up, count;\n        T value,sum;\n \
    \       std::optional<F> lazy;\n    };\n    int n_ = 0;\n    Algebra ops_;\n \
    \   std::vector<Node> a_;\n    std::vector<int> path_, spare_;\n    std::map<std::pair<int,int>,int>\
    \ edge_;\n\n    void check(int v) const {\n        if (v < 0 || v >= n_) throw\
    \ std::out_of_range(\"vertex\");\n    }\n    void pull(int x) {\n        auto&\
    \ v = a_[x];\n        const auto& l = a_[v.child[0]];\n        const auto& r =\
    \ a_[v.child[1]];\n        v.count = l.count+r.count+(x <= n_);\n        v.sum\
    \ = ops_.combine(ops_.combine(l.sum,v.value),r.sum);\n    }\n    void cover(int\
    \ x,const F& f) {\n        auto& v = a_[x];\n        if (!v.count) return;\n \
    \       v.sum = ops_.apply(f,v.sum,v.count);\n        if (x <= n_) v.value = ops_.apply(f,v.value,1);\n\
    \        if (v.lazy) v.lazy = ops_.compose(f,*v.lazy);\n        else v.lazy =\
    \ f;\n    }\n    void push(int x) {\n        auto& v = a_[x];\n        if (!v.lazy)\
    \ return;\n        cover(v.child[0],*v.lazy);\n        cover(v.child[1],*v.lazy);\n\
    \        v.lazy.reset();\n    }\n    void attach(int p,int dir,int x) {\n    \
    \    a_[p].child[dir] = x;\n        if (x) a_[x].up = p;\n    }\n    void rotate(int\
    \ x) {\n        int p = a_[x].up, g = a_[p].up;\n        int d = a_[p].child[1]\
    \ == x;\n        if (g) attach(g,a_[g].child[1] == p,x);\n        else a_[x].up\
    \ = 0;\n        attach(p,d,a_[x].child[1-d]);\n        attach(x,1-d,p);\n    \
    \    pull(p);\n        pull(x);\n    }\n    void splay(int x) {\n        path_.clear();\n\
    \        for (int p = x; p; p = a_[p].up) path_.push_back(p);\n        for (auto\
    \ i = path_.rbegin(); i != path_.rend(); ++i) push(*i);\n        while (int p\
    \ = a_[x].up) {\n            if (int g = a_[p].up) {\n                bool zigzig\
    \ = (a_[g].child[1] == p) == (a_[p].child[1] == x);\n                rotate(zigzig\
    \ ? p : x);\n            }\n            rotate(x);\n        }\n    }\n    int\
    \ detach(int x,int d) {\n        int y = std::exchange(a_[x].child[d],0);\n  \
    \      if (y) a_[y].up = 0;\n        pull(x);\n        return y;\n    }\n    //\
    \ Rotate a cyclic sequence to start at x. No reversal is needed.\n    int start_at(int\
    \ x) {\n        splay(x);\n        int prefix = detach(x,0);\n        if (!prefix)\
    \ return x;\n        while (a_[x].child[1]) x = a_[x].child[1];\n        splay(x);\n\
    \        attach(x,1,prefix);\n        pull(x);\n        return x;\n    }\n   \
    \ // Rotate to p->v; the entire v-side (and the inbound delimiter)\n    // is\
    \ now exactly the left subtree of v->p.\n    int expose(int v,int p) {\n     \
    \   check(v); check(p);\n        auto it = edge_.find(std::minmax(v,p));\n   \
    \     if (it == edge_.end()) return 0;\n        int t = it->second;\n        start_at(t+(p\
    \ > v));\n        int out = t+(v > p);\n        splay(out);\n        return out;\n\
    \    }\n\npublic:\n    TourForest(const std::vector<T>& values,Algebra ops): ops_(std::move(ops))\
    \ {\n        if (values.size() > std::size_t(std::numeric_limits<int>::max()-1)/3)\n\
    \            throw std::length_error(\"too many vertices\");\n        n_ = int(values.size());\n\
    \        T e = ops_.identity();\n        a_.assign(3*n_+1,Node{{0,0},0,0,e,e,std::nullopt});\n\
    \        path_.reserve(3*n_);\n        spare_.reserve(n_);\n        for (int i\
    \ = 1; i <= n_; ++i) {\n            a_[i].count = 1;\n            a_[i].value\
    \ = a_[i].sum = values[i-1];\n            spare_.push_back(n_+2*i-1);\n      \
    \  }\n    }\n\n    bool connected(int u,int v) {\n        check(u); check(v);\n\
    \        if (u == v) return true;\n        splay(u+1);\n        splay(v+1);\n\
    \        return a_[u+1].up != 0;\n    }\n    bool link(int u,int v) {\n      \
    \  if (connected(u,v)) return false;\n        int t = spare_.back();\n       \
    \ edge_.emplace(std::minmax(u,v),t);\n        spare_.pop_back();\n        int\
    \ a = t+(u > v), b = t+(v > u);\n        int x = start_at(u+1), y = start_at(v+1);\n\
    \        // tour(u), u->v, tour(v), v->u\n        attach(a,0,x);\n        attach(a,1,y);\n\
    \        pull(a);\n        attach(b,0,a);\n        pull(b);\n        return true;\n\
    \    }\n    bool cut(int u,int v) {\n        int out = expose(u,v);\n        if\
    \ (!out) return false;\n        int t = out-(u > v);\n        int in = t+(v >\
    \ u);\n        detach(out,0);\n        detach(out,1);\n        splay(in); // first\
    \ token in the detached prefix\n        detach(in,1);\n        a_[in] = a_[out]\
    \ = a_[0];\n        edge_.erase(std::minmax(u,v));\n        spare_.push_back(t);\n\
    \        return true;\n    }\n    void set(int v,const T& x) {\n        check(v);\
    \ splay(v+1);\n        a_[v+1].value = x;\n        pull(v+1);\n    }\n    T get(int\
    \ v) {\n        check(v); splay(v+1);\n        return a_[v+1].value;\n    }\n\
    \    int component_size(int v) {\n        check(v); splay(v+1);\n        return\
    \ a_[v+1].count;\n    }\n    T fold(int v) {\n        check(v); splay(v+1);\n\
    \        return a_[v+1].sum;\n    }\n    void apply(int v,const F& f) {\n    \
    \    check(v); splay(v+1);\n        cover(v+1,f);\n    }\n    int side_size(int\
    \ v,int p) {\n        int x = expose(v,p);\n        return x ? a_[a_[x].child[0]].count\
    \ : 0;\n    }\n    std::optional<T> fold_side(int v,int p) {\n        int x =\
    \ expose(v,p);\n        if (!x) return std::nullopt;\n        return a_[a_[x].child[0]].sum;\n\
    \    }\n    bool apply_side(int v,int p,const F& f) {\n        int x = expose(v,p);\n\
    \        if (!x) return false;\n        cover(a_[x].child[0],f);\n        pull(x);\n\
    \        return true;\n    }\n};\n} // namespace eez::fast\n#line 7 \"fast/graph/DynamicComponents.hpp\"\
    \n#include <memory>\n#line 11 \"fast/graph/DynamicComponents.hpp\"\n\nnamespace\
    \ eez::fast {\n\n// Online undirected multigraph, stable insertion IDs. The spanning\
    \ forest\n// uses Holm-de Lichtenberg-Thorup levels; vertex values live only in\
    \ a\n// separate TourForest shadowing level zero, not in every search level.\n\
    template<class Algebra>\nclass DynamicComponents {\npublic:\n    using value_type\
    \ = typename Algebra::value_type;\n    using action_type = typename Algebra::action_type;\n\
    private:\n    static constexpr int cap = std::numeric_limits<int>::max()/4;\n\
    \    static constexpr int incident = 1, exact = 2;\n    struct Edge {\n      \
    \  int end[2], level = 0, top = 0;\n        int prev[2] = {}, next[2] = {};\n\
    \        int side(int v) const { return end[1] == v; }\n    };\n\n    // Compact\
    \ Euler tours. A vertex stores its first exact-level nontree\n    // incidence;\
    \ each directed token pair stores (-id or 0, lower-level pair).\n    // info =\
    \ 4 * vertex count + OR of the two search flags in the subtree.\n    struct Level\
    \ {\n        struct Node {\n            int child[2] = {}, up = 0, info = 4, key\
    \ = 0;\n        };\n        static constexpr int shift = 10, block = 1<<shift;\n\
    \        int n, used, spare = 0;\n        std::vector<std::unique_ptr<Node[]>>\
    \ pages;\n        explicit Level(int size): n(size), used(n), pages((3*n>>shift)+1)\
    \ {\n            ensure(0);\n            at(0).info = 0;\n        }\n        void\
    \ ensure(int x) {\n            auto& p = pages[x>>shift];\n            if (!p)\
    \ p = std::make_unique<Node[]>(block);\n        }\n        Node& at(int x) { return\
    \ pages[x>>shift][x&(block-1)]; }\n        int mark(int x) {\n            int\
    \ k = at(x).key;\n            return x <= n ? (k ? incident : 0) : (k < 0 ? exact\
    \ : 0);\n        }\n        void pull(int x) {\n            Node& t = at(x);\n\
    \            int a = at(t.child[0]).info, b = at(t.child[1]).info;\n         \
    \   t.info = ((a&~3)+(b&~3)+(x<=n ? 4 : 0)) | ((a|b)&3) | mark(x);\n        }\n\
    \        void attach(int x,int d,int y) {\n            at(x).child[d] = y;\n \
    \           if (y) at(y).up = x;\n        }\n        int detach(int x,int d) {\n\
    \            int y = std::exchange(at(x).child[d],0);\n            if (y) at(y).up\
    \ = 0;\n            pull(x);\n            return y;\n        }\n        void rotate(int\
    \ x) {\n            int p = at(x).up, g = at(p).up, d = at(p).child[1] == x;\n\
    \            if (g) attach(g,at(g).child[1] == p,x);\n            else at(x).up\
    \ = 0;\n            attach(p,d,at(x).child[1-d]);\n            attach(x,1-d,p);\n\
    \            pull(p);\n            pull(x);\n        }\n        void splay(int\
    \ x) {\n            ensure(x);\n            while (int p = at(x).up) {\n     \
    \           if (int g = at(p).up) {\n                    bool same = (at(g).child[1]\
    \ == p) == (at(p).child[1] == x);\n                    rotate(same ? p : x);\n\
    \                }\n                rotate(x);\n            }\n        }\n   \
    \     int start(int x) {\n            splay(x);\n            int y = detach(x,0);\n\
    \            if (!y) return x;\n            while (at(x).child[1]) x = at(x).child[1];\n\
    \            splay(x);\n            attach(x,1,y);\n            pull(x);\n   \
    \         return x;\n        }\n        bool same(int x,int y) {\n           \
    \ splay(x); splay(y);\n            return x == y || at(x).up;\n        }\n   \
    \     int size(int x) {\n            splay(x);\n            return at(x).info>>2;\n\
    \        }\n        int set_first(int x,int id) {\n            splay(x);\n   \
    \         int old = std::exchange(at(x).key,id);\n            pull(x);\n     \
    \       return old;\n        }\n        // Return a marked edge. Searching by\
    \ descent ends in a splay too.\n        int find(int x,int flag) {\n         \
    \   splay(x);\n            if (!(at(x).info&flag)) return 0;\n            while\
    \ (mark(x) != flag) {\n                int a = at(x).child[0];\n             \
    \   x = (at(a).info&flag) ? a : at(x).child[1];\n            }\n            splay(x);\n\
    \            if (flag == incident) return at(x).key;\n            int id = -std::exchange(at(x).key,0);\n\
    \            pull(x); // exact-level tree edge is about to be promoted\n     \
    \       return id;\n        }\n        int link(int x,int y,int id,int lower)\
    \ {\n            int t = spare;\n            if (t) spare = at(t).key;\n     \
    \       else {\n                t = used+1;\n                ensure(t); ensure(t+1);\n\
    \                used += 2;\n            }\n            at(t) = at(t+1) = Node{};\n\
    \            at(t).key = -id;\n            at(t+1).key = lower;\n            attach(t,0,start(x));\n\
    \            attach(t,1,start(y));\n            pull(t);\n            attach(t+1,0,t);\n\
    \            pull(t+1);\n            return t;\n        }\n        int cut(int\
    \ t) {\n            int lower = at(t+1).key;\n            start(t);\n        \
    \    splay(t+1);\n            detach(t+1,0);\n            detach(t+1,1);\n   \
    \         splay(t);\n            detach(t,1);\n            at(t).key = spare;\n\
    \            spare = t;\n            return lower;\n        }\n    };\n\n    int\
    \ n_ = 0, components_ = 0;\n    TourForest<Algebra> values_;\n    std::vector<Level>\
    \ levels_;\n    std::vector<Edge> edges_;\n    static const std::vector<value_type>&\
    \ checked(const std::vector<value_type>& values) {\n        if (values.size()\
    \ > std::size_t(cap)) throw std::length_error(\"too many vertices\");\n      \
    \  return values;\n    }\n    void vertex(int v) const {\n        if (v < 0 ||\
    \ v >= n_) throw std::out_of_range(\"vertex\");\n    }\n    int token(int id)\
    \ const {\n        if (id < 0 || id >= int(edges_.size())-1) throw std::out_of_range(\"\
    edge ID\");\n        return id+1;\n    }\n    void add_incidence(int id) {\n \
    \       auto& e = edges_[id];\n        for (int j = 0; j < 2; ++j) {\n       \
    \     int v = e.end[j];\n            int a = levels_[e.level].set_first(v,id);\n\
    \            e.prev[j] = 0;\n            e.next[j] = a;\n            if (a) edges_[a].prev[edges_[a].side(v)]\
    \ = id;\n        }\n    }\n    void remove_incidence(int id) {\n        auto&\
    \ e = edges_[id];\n        for (int j = 0; j < 2; ++j) {\n            int v =\
    \ e.end[j], a = e.prev[j], b = e.next[j];\n            if (a) edges_[a].next[edges_[a].side(v)]\
    \ = b;\n            else levels_[e.level].set_first(v,b);\n            if (b)\
    \ edges_[b].prev[edges_[b].side(v)] = a;\n        }\n    }\n    void join(int\
    \ id) {\n        auto& e = edges_[id];\n        auto [x,y] = e.end;\n        for\
    \ (int i = 0; i <= e.level; ++i)\n            e.top = levels_[i].link(x,y,i ==\
    \ e.level ? id : 0,e.top);\n        values_.link(x-1,y-1);\n        --components_;\n\
    \    }\n    int reconnect(int a,int b,int top) {\n        for (int i = top; i\
    \ >= 0; --i) {\n            auto& f = levels_[i];\n            if (f.size(a) >\
    \ f.size(b)) std::swap(a,b);\n            bool lifted = false;\n            while\
    \ (int id = f.find(a,incident)) {\n                auto& e = edges_[id];\n   \
    \             remove_incidence(id);\n                if (!f.same(e.end[0],e.end[1]))\
    \ {\n                    join(id);\n                    return id-1;\n       \
    \         }\n                // Only the first internal chord actually needs the\
    \ smaller\n                // side lifted. With no chord (or an immediate replacement),\n\
    \                // changing any levels here would be wasted work.\n         \
    \       if (!lifted) {\n                    while (int tree = f.find(a,exact))\
    \ {\n                        auto& t = edges_[tree];\n                       \
    \ ++t.level;\n                        t.top = levels_[i+1].link(t.end[0],t.end[1],tree,t.top);\n\
    \                    }\n                    lifted = true;\n                }\n\
    \                ++e.level;\n                add_incidence(id);\n            }\n\
    \        }\n        return -1;\n    }\n\npublic:\n    DynamicComponents(const\
    \ std::vector<value_type>& values,Algebra ops)\n        : values_(checked(values),std::move(ops))\
    \ {\n        n_ = components_ = int(values.size());\n        edges_.push_back(Edge{});\n\
    \        for (int k = n_; k; k /= 2) levels_.emplace_back(n_);\n    }\n    int\
    \ components() const { return components_; }\n    int insert(int u,int v) {\n\
    \        vertex(u); vertex(v);\n        if (edges_.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many insertions\");\n        int id\
    \ = int(edges_.size());\n        edges_.push_back(Edge{{u+1,v+1}});\n        if\
    \ (u != v) {\n            if (!levels_[0].same(u+1,v+1)) join(id);\n         \
    \   else add_incidence(id);\n        }\n        return id-1;\n    }\n    // Returns\
    \ false for a stale ID. replacement, if provided, receives the\n    // edge entering\
    \ the forest or -1 if no such exchange was necessary.\n    bool erase(int id,int*\
    \ replacement = nullptr) {\n        int k = token(id);\n        if (replacement)\
    \ *replacement = -1;\n        auto& e = edges_[k];\n        if (e.level < 0) return\
    \ false;\n        auto [x,y] = e.end;\n        if (e.top) {\n            values_.cut(x-1,y-1);\n\
    \            ++components_;\n            for (int i = e.level; i >= 0; --i) e.top\
    \ = levels_[i].cut(e.top);\n            int r = reconnect(x,y,e.level);\n    \
    \        if (replacement) *replacement = r;\n        } else if (x != y) remove_incidence(k);\n\
    \        e.level = -1;\n        return true;\n    }\n    bool active(int id) const\
    \ { return edges_[token(id)].level >= 0; }\n    bool tree_edge(int id) const {\
    \ return edges_[token(id)].top != 0; }\n    bool connected(int u,int v) { return\
    \ values_.connected(u,v); }\n    int component_size(int v) { return values_.component_size(v);\
    \ }\n    value_type get(int v) { return values_.get(v); }\n    void set(int v,const\
    \ value_type& x) { values_.set(v,x); }\n    value_type fold(int v) { return values_.fold(v);\
    \ }\n    void apply(int v,const action_type& f) { values_.apply(v,f); }\n};\n\
    } // namespace eez::fast\n#line 3 \"verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp\"\
    \n#include <iostream>\n#include <cstdint>\n#include <unordered_map>\nstruct Add\
    \ {\n using value_type=long long;using action_type=long long;\n long long identity()const{return\
    \ 0;} long long combine(long long a,long long b)const{return a+b;}\n long long\
    \ apply(long long d,long long a,int s)const{return a+d*s;}\n long long compose(long\
    \ long a,long long b)const{return a+b;}\n};\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n\
    \ int n,q; if(!(std::cin>>n>>q))return 0;\n std::vector<long long> a(n);for(auto&\
    \ x:a)std::cin>>x;\n eez::fast::DynamicComponents<Add> f(a,{});\n std::unordered_map<std::uint64_t,int>\
    \ ids;ids.reserve(q);\n for(int i=0,t,u;i<q;++i){\n  std::cin>>t>>u;\n  if(t<2){int\
    \ v;std::cin>>v;auto k=(std::uint64_t(std::min(u,v))<<32)|std::uint32_t(std::max(u,v));if(t==0)ids.emplace(k,f.insert(u,v));else{f.erase(ids.at(k));ids.erase(k);}}\n\
    \  else if(t==2){long long d;std::cin>>d;f.set(u,f.get(u)+d);}\n  else std::cout<<f.fold(u)<<'\\\
    n';\n }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum\"\
    \n#include \"../../fast/graph/DynamicComponents.hpp\"\n#include <iostream>\n#include\
    \ <cstdint>\n#include <unordered_map>\nstruct Add {\n using value_type=long long;using\
    \ action_type=long long;\n long long identity()const{return 0;} long long combine(long\
    \ long a,long long b)const{return a+b;}\n long long apply(long long d,long long\
    \ a,int s)const{return a+d*s;}\n long long compose(long long a,long long b)const{return\
    \ a+b;}\n};\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n int\
    \ n,q; if(!(std::cin>>n>>q))return 0;\n std::vector<long long> a(n);for(auto&\
    \ x:a)std::cin>>x;\n eez::fast::DynamicComponents<Add> f(a,{});\n std::unordered_map<std::uint64_t,int>\
    \ ids;ids.reserve(q);\n for(int i=0,t,u;i<q;++i){\n  std::cin>>t>>u;\n  if(t<2){int\
    \ v;std::cin>>v;auto k=(std::uint64_t(std::min(u,v))<<32)|std::uint32_t(std::max(u,v));if(t==0)ids.emplace(k,f.insert(u,v));else{f.erase(ids.at(k));ids.erase(k);}}\n\
    \  else if(t==2){long long d;std::cin>>d;f.set(u,f.get(u)+d);}\n  else std::cout<<f.fold(u)<<'\\\
    n';\n }\n}\n"
  dependsOn:
  - fast/graph/DynamicComponents.hpp
  - fast/tree/TourForest.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp
---
