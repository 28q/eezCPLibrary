---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/IncrementalDAG.hpp
    title: "\u8FBA\u91CD\u307F\u66F4\u65B0\u4ED8\u304D DAG DP\uFF08\u5024\u5909\u66F4\
      \u306E\u4F1D\u64AD\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/IncrementalDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/IncrementalDAG.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <variant>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Editable forward DAG, one edge\
    \ per ordered pair. Pull a prefix only\n// when queried; propagate further only\
    \ after an actual state change.\ntemplate<class Policy>\nclass IncrementalDAG\
    \ {\n    template<class P> static auto summary(int) -> typename P::aggregate_type;\n\
    \    template<class P> static auto summary(...) -> std::monostate;\n    static\
    \ constexpr bool folded = requires { typename Policy::aggregate_type; };\npublic:\n\
    \    using Seed = typename Policy::seed_type;\n    using Weight = typename Policy::weight_type;\n\
    \    using Value = typename Policy::value_type;\n    using Aggregate = decltype(summary<Policy>(0));\n\
    \nprivate:\n    struct Vertex {\n        Seed seed;\n        Value state;\n  \
    \      int root = -1, head = -1;\n        bool pending = false;\n    };\n    //\
    \ An edge simultaneously belongs to a target's AVL and a source's\n    // doubly\
    \ linked list. Tree rotations never change the stable slot.\n    struct Edge {\n\
    \        int u, v;\n        Weight weight;\n        [[no_unique_address]] Aggregate\
    \ total;\n        int child[2] = {-1,-1}, height = 1;\n        int prev = -1,\
    \ next = -1;\n    };\n    Policy op_;\n    std::vector<Vertex> graph_;\n    std::vector<Edge>\
    \ edges_;\n    int free_ = -1, count_ = 0;\n    std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ dirty_;\n\n    void check(int v) const {\n        if (v < 0 || v >= int(graph_.size()))\
    \ throw std::out_of_range(\"vertex\");\n    }\n    void forward(int u,int v) const\
    \ {\n        check(u);\n        check(v);\n        if (u >= v) throw std::invalid_argument(\"\
    not forward\");\n    }\n    void mark(int v) {\n        if (!graph_[v].pending)\
    \ {\n            dirty_.push(v);\n            graph_[v].pending = true;\n    \
    \    }\n    }\n\n    template<class F>\n    void walk(int x,F& visit) const {\n\
    \        if (x < 0) return;\n        const Edge& e = edges_[x];\n        walk(e.child[0],visit);\n\
    \        visit(e.u,e.weight,graph_[e.u].state);\n        walk(e.child[1],visit);\n\
    \    }\n    Aggregate unit() const {\n        if constexpr (folded) return op_.identity();\n\
    \        else return {};\n    }\n    Value evaluate(int v,const Seed& seed,int\
    \ root) const {\n        if constexpr (folded) {\n            if (root < 0) return\
    \ op_.finish(v,seed,unit());\n            return op_.finish(v,seed,edges_[root].total);\n\
    \        } else {\n            return op_.finish_each(v,seed,[&](auto&& f) { walk(root,f);\
    \ });\n        }\n    }\n    int height(int x) const { return x < 0 ? 0 : edges_[x].height;\
    \ }\n    void pull(int x) {\n        Edge& e = edges_[x];\n        const int a\
    \ = e.child[0], b = e.child[1];\n        e.height = 1+std::max(height(a),height(b));\n\
    \        if constexpr (folded) {\n            const Policy& op = op_;\n      \
    \      auto z = op.lift(e.u,e.v,e.weight,graph_[e.u].state);\n            if (a\
    \ >= 0) z = op.combine(edges_[a].total,z);\n            if (b >= 0) z = op.combine(z,edges_[b].total);\n\
    \            e.total = std::move(z);\n        }\n    }\n    int rotate(int x,int\
    \ side) {\n        int y = edges_[x].child[side];\n        edges_[x].child[side]\
    \ = edges_[y].child[1-side];\n        edges_[y].child[1-side] = x;\n        pull(x);\n\
    \        pull(y);\n        return y;\n    }\n    int balance(int x) {\n      \
    \  pull(x);\n        int* c = edges_[x].child;\n        for (int d = 0; d < 2;\
    \ ++d) {\n            if (height(c[d]) <= height(c[1-d])+1) continue;\n      \
    \      const int* z = edges_[c[d]].child;\n            if (height(z[d]) < height(z[1-d]))\
    \ c[d] = rotate(c[d],1-d);\n            return rotate(x,d);\n        }\n     \
    \   return x;\n    }\n    int find(int x,int u) const {\n        while (x >= 0\
    \ && edges_[x].u != u) x = edges_[x].child[u > edges_[x].u];\n        return x;\n\
    \    }\n    int put(int x,int id) {\n        if (x < 0) {\n            pull(id);\n\
    \            return id;\n        }\n        int& c = edges_[x].child[edges_[id].u\
    \ > edges_[x].u];\n        c = put(c,id);\n        return balance(x);\n    }\n\
    \    int extract(int x,int& id) {\n        int& left = edges_[x].child[0];\n \
    \       if (left < 0) {\n            id = x;\n            return edges_[x].child[1];\n\
    \        }\n        left = extract(left,id);\n        return balance(x);\n   \
    \ }\n    int remove(int x,int u) {\n        auto& e = edges_[x];\n        if (e.u\
    \ != u) {\n            int& c = e.child[u > e.u];\n            c = remove(c,u);\n\
    \            return balance(x);\n        }\n        if (e.child[1] < 0) return\
    \ e.child[0];\n        int y = -1;\n        int rest = extract(e.child[1],y);\n\
    \        edges_[y].child[0] = e.child[0];\n        edges_[y].child[1] = rest;\n\
    \        return balance(y);\n    }\n    void release(int x) {\n        auto& e\
    \ = edges_[x];\n        if (e.prev < 0) graph_[e.u].head = e.next;\n        else\
    \ edges_[e.prev].next = e.next;\n        if (e.next >= 0) edges_[e.next].prev\
    \ = e.prev;\n        e.next = free_;\n        free_ = x;\n        --count_;\n\
    \    }\n    void drop(int x) {\n        if (x < 0) return;\n        drop(edges_[x].child[0]);\n\
    \        drop(edges_[x].child[1]);\n        release(x);\n    }\n\n    void refresh(int\
    \ x,int u) {\n        if (edges_[x].u != u) refresh(edges_[x].child[u > edges_[x].u],u);\n\
    \        pull(x);\n    }\n    void settle(int r) {\n        while (!dirty_.empty()\
    \ && dirty_.top() <= r) {\n            const int u = dirty_.top();\n         \
    \   dirty_.pop();\n            auto& a = graph_[u];\n            a.pending = false;\n\
    \            auto z = evaluate(u,a.seed,a.root);\n            if (z == a.state)\
    \ continue;\n            a.state = std::move(z);\n            for (int x = a.head;\
    \ x >= 0; x = edges_[x].next) {\n                int v = edges_[x].v;\n      \
    \          if constexpr (folded) refresh(graph_[v].root,u);\n                mark(v);\n\
    \            }\n        }\n    }\n\npublic:\n    explicit IncrementalDAG(std::vector<Seed>\
    \ seeds,Policy op): op_(std::move(op)) {\n        if (seeds.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many vertices\");\n        graph_.reserve(seeds.size());\n\
    \        for (int v = 0; v < int(seeds.size()); ++v) {\n            Seed s = std::move(seeds[v]);\n\
    \            auto state = evaluate(v,s,-1);\n            graph_.push_back({std::move(s),std::move(state)});\n\
    \        }\n    }\n    int edge_count() const { return count_; }\n    void set_seed(int\
    \ v,Seed seed) {\n        check(v);\n        graph_[v].seed = std::move(seed);\n\
    \        mark(v);\n    }\n    void set_edge(int u,int v,Weight weight) {\n   \
    \     forward(u,v);\n        int& root = graph_[v].root;\n        int x = find(root,u);\n\
    \        if (x < 0) {\n            Edge fresh{u,v,std::move(weight),unit()};\n\
    \            if (free_ < 0) {\n                if (count_ == std::numeric_limits<int>::max())\n\
    \                    throw std::length_error(\"too many edges\");\n          \
    \      x = count_;\n                edges_.push_back(std::move(fresh));\n    \
    \        } else {\n                x = free_;\n                free_ = edges_[x].next;\n\
    \                edges_[x] = std::move(fresh);\n            }\n            ++count_;\n\
    \            int& h = graph_[u].head;\n            edges_[x].next = h;\n     \
    \       if (h >= 0) edges_[h].prev = x;\n            h = x;\n            root\
    \ = put(root,x);\n        } else {\n            edges_[x].weight = std::move(weight);\n\
    \            if constexpr (folded) refresh(root,u);\n        }\n        mark(v);\n\
    \    }\n    bool erase_edge(int u,int v) {\n        forward(u,v);\n        int&\
    \ root = graph_[v].root;\n        int x = find(root,u);\n        if (x < 0) return\
    \ false;\n        root = remove(root,u);\n        release(x);\n        mark(v);\n\
    \        return true;\n    }\n    void clear_in(int v) {\n        check(v);\n\
    \        if (graph_[v].root < 0) return;\n        drop(graph_[v].root);\n    \
    \    graph_[v].root = -1;\n        mark(v);\n    }\n    void clear_out(int u)\
    \ {\n        check(u);\n        while (graph_[u].head >= 0) erase_edge(u,edges_[graph_[u].head].v);\n\
    \    }\n    void clear_incident(int v) {\n        clear_in(v);\n        clear_out(v);\n\
    \    }\n\n    Value dp(int v) {\n        check(v);\n        settle(v);\n     \
    \   return graph_[v].state;\n    }\n    Aggregate input(int v) requires folded\
    \ {\n        check(v);\n        settle(v-1);\n        int x = graph_[v].root;\n\
    \        if (x < 0) return unit();\n        return edges_[x].total;\n    }\n \
    \   template<class F>\n    void for_each_input(int v,F&& visit) {\n        check(v);\n\
    \        settle(v-1);\n        walk(graph_[v].root,visit);\n    }\n};\n} // namespace\
    \ eez::fast\n#line 2 \"tests/incremental_dag.cpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <map>\n#include <random>\n#line 7 \"tests/incremental_dag.cpp\"\
    \n\nstruct Fold {\n    using seed_type = int;\n    using weight_type = int;\n\
    \    using value_type = int;\n    using aggregate_type = std::array<int,2>;\n\
    \    aggregate_type identity() const { return {1,0}; }\n    aggregate_type lift(int\
    \ u,int v,int w,int x) const { return {1+(u+w)%6,(v+x+w)%97}; }\n    aggregate_type\
    \ combine(aggregate_type a,aggregate_type b) const {\n        return {a[0]*b[0]%97,(b[0]*a[1]+b[1])%97};\n\
    \    }\n    int finish(int v,int s,aggregate_type a) const {return (v+s*a[0]+a[1])%97;}\n\
    };\nstruct Direct {\n    using seed_type = int;\n    using weight_type = int;\n\
    \    using value_type = int;\n    template<class Scan> int finish_each(int v,int\
    \ s,Scan scan) const {\n        Fold f;\n        auto a=f.identity();\n      \
    \  scan([&](int u,int w,int x){a=f.combine(a,f.lift(u,v,w,x));});\n        return\
    \ f.finish(v,s,a);\n    }\n};\nint main() {\n    std::mt19937 r(41202);\n    for(int\
    \ t=0;t<320;++t) {\n        const int n=2+int(r()%29);\n        std::vector<int>\
    \ seeds(n);\n        for(int& x:seeds)x=int(r()%91);\n        eez::fast::IncrementalDAG<Fold>\
    \ f(seeds,Fold{});\n        eez::fast::IncrementalDAG<Direct> d(seeds,Direct{});\n\
    \        std::vector<std::map<int,int>> e(n);\n        for(int j=0;j<300;++j){\n\
    \            int u=int(r()%(n-1)),v=u+1+int(r()%(n-u-1)),z=int(r()%83);\n    \
    \        switch(r()%7){\n            case 0:case 1:\n                e[v][u]=z;f.set_edge(u,v,z);d.set_edge(u,v,z);break;\n\
    \            case 2:{\n                bool present=e[v].erase(u);\n         \
    \       assert(f.erase_edge(u,v)==present&&d.erase_edge(u,v)==present);break;}\n\
    \            case 3:\n                f.clear_in(u);d.clear_in(u);e[u].clear();break;\n\
    \            case 4:\n                f.clear_out(u);d.clear_out(u);for(auto&\
    \ row:e)row.erase(u);break;\n            case 5:\n                f.clear_incident(v);d.clear_incident(v);e[v].clear();for(auto&\
    \ row:e)row.erase(v);break;\n            case 6:\n                seeds[u]=z;f.set_seed(u,z);d.set_seed(u,z);break;\n\
    \            }\n            if(j%5!=0)continue;\n            Fold ops;\n     \
    \       std::vector<int> x(n);\n            std::vector<Fold::aggregate_type>\
    \ sums(n);\n            int count=0;\n            for(int b=0;b<n;++b){\n    \
    \            auto a=ops.identity();\n                for(auto [p,w]:e[b]){a=ops.combine(a,ops.lift(p,b,w,x[p]));++count;}\n\
    \                sums[b]=a;x[b]=ops.finish(b,seeds[b],a);\n            }\n   \
    \         assert(f.edge_count()==count&&d.edge_count()==count);\n            int\
    \ b=int(r()%n);\n            assert(f.input(b)==sums[b]&&f.dp(b)==x[b]&&d.dp(b)==x[b]);\n\
    \            auto it=e[b].begin();\n            d.for_each_input(b,[&](int p,int\
    \ w,int y){\n                assert(it!=e[b].end()&&it->first==p&&it->second==w&&x[p]==y);++it;\n\
    \            });\n            assert(it==e[b].end());\n        }\n    }\n    eez::fast::IncrementalDAG<Fold>\
    \ f({1,2},Fold{});\n    try{f.set_edge(1,0,1);assert(false);}catch(const std::invalid_argument&){}\n\
    \    try{(void)f.dp(2);assert(false);}catch(const std::out_of_range&){}\n}\n"
  code: "#include \"../fast/dp/IncrementalDAG.hpp\"\n#include <array>\n#include <cassert>\n\
    #include <map>\n#include <random>\n#include <vector>\n\nstruct Fold {\n    using\
    \ seed_type = int;\n    using weight_type = int;\n    using value_type = int;\n\
    \    using aggregate_type = std::array<int,2>;\n    aggregate_type identity()\
    \ const { return {1,0}; }\n    aggregate_type lift(int u,int v,int w,int x) const\
    \ { return {1+(u+w)%6,(v+x+w)%97}; }\n    aggregate_type combine(aggregate_type\
    \ a,aggregate_type b) const {\n        return {a[0]*b[0]%97,(b[0]*a[1]+b[1])%97};\n\
    \    }\n    int finish(int v,int s,aggregate_type a) const {return (v+s*a[0]+a[1])%97;}\n\
    };\nstruct Direct {\n    using seed_type = int;\n    using weight_type = int;\n\
    \    using value_type = int;\n    template<class Scan> int finish_each(int v,int\
    \ s,Scan scan) const {\n        Fold f;\n        auto a=f.identity();\n      \
    \  scan([&](int u,int w,int x){a=f.combine(a,f.lift(u,v,w,x));});\n        return\
    \ f.finish(v,s,a);\n    }\n};\nint main() {\n    std::mt19937 r(41202);\n    for(int\
    \ t=0;t<320;++t) {\n        const int n=2+int(r()%29);\n        std::vector<int>\
    \ seeds(n);\n        for(int& x:seeds)x=int(r()%91);\n        eez::fast::IncrementalDAG<Fold>\
    \ f(seeds,Fold{});\n        eez::fast::IncrementalDAG<Direct> d(seeds,Direct{});\n\
    \        std::vector<std::map<int,int>> e(n);\n        for(int j=0;j<300;++j){\n\
    \            int u=int(r()%(n-1)),v=u+1+int(r()%(n-u-1)),z=int(r()%83);\n    \
    \        switch(r()%7){\n            case 0:case 1:\n                e[v][u]=z;f.set_edge(u,v,z);d.set_edge(u,v,z);break;\n\
    \            case 2:{\n                bool present=e[v].erase(u);\n         \
    \       assert(f.erase_edge(u,v)==present&&d.erase_edge(u,v)==present);break;}\n\
    \            case 3:\n                f.clear_in(u);d.clear_in(u);e[u].clear();break;\n\
    \            case 4:\n                f.clear_out(u);d.clear_out(u);for(auto&\
    \ row:e)row.erase(u);break;\n            case 5:\n                f.clear_incident(v);d.clear_incident(v);e[v].clear();for(auto&\
    \ row:e)row.erase(v);break;\n            case 6:\n                seeds[u]=z;f.set_seed(u,z);d.set_seed(u,z);break;\n\
    \            }\n            if(j%5!=0)continue;\n            Fold ops;\n     \
    \       std::vector<int> x(n);\n            std::vector<Fold::aggregate_type>\
    \ sums(n);\n            int count=0;\n            for(int b=0;b<n;++b){\n    \
    \            auto a=ops.identity();\n                for(auto [p,w]:e[b]){a=ops.combine(a,ops.lift(p,b,w,x[p]));++count;}\n\
    \                sums[b]=a;x[b]=ops.finish(b,seeds[b],a);\n            }\n   \
    \         assert(f.edge_count()==count&&d.edge_count()==count);\n            int\
    \ b=int(r()%n);\n            assert(f.input(b)==sums[b]&&f.dp(b)==x[b]&&d.dp(b)==x[b]);\n\
    \            auto it=e[b].begin();\n            d.for_each_input(b,[&](int p,int\
    \ w,int y){\n                assert(it!=e[b].end()&&it->first==p&&it->second==w&&x[p]==y);++it;\n\
    \            });\n            assert(it==e[b].end());\n        }\n    }\n    eez::fast::IncrementalDAG<Fold>\
    \ f({1,2},Fold{});\n    try{f.set_edge(1,0,1);assert(false);}catch(const std::invalid_argument&){}\n\
    \    try{(void)f.dp(2);assert(false);}catch(const std::out_of_range&){}\n}\n"
  dependsOn:
  - fast/dp/IncrementalDAG.hpp
  isVerificationFile: false
  path: tests/incremental_dag.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/incremental_dag.cpp
layout: document
redirect_from:
- /library/tests/incremental_dag.cpp
- /library/tests/incremental_dag.cpp.html
title: tests/incremental_dag.cpp
---
