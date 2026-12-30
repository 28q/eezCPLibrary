---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/tree/DynamicReroot.hpp
    title: "\u9802\u70B9\u30FB\u8FBA\u306E\u5024\u66F4\u65B0\u4ED8\u304D\u5168\u65B9\
      \u4F4D\u6728 DP"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root
    links:
    - https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root\"\
    \n#define FIXED\n#line 2 \"fast/tree/DynamicReroot.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/DynamicReroot.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Fixed forest\
    \ and adjacency order. An incoming message goes through\n// lift(edge, message);\
    \ finish(vertex, ordered product) is the raw DP value.\ntemplate<class Policy>\n\
    class DynamicReroot {\n    using V = typename Policy::vertex_type;\n    using\
    \ E = typename Policy::edge_type;\n    using M = typename Policy::value_type;\n\
    \    using T = typename Policy::map_type;\npublic:\n    struct Edge { int u,v;\
    \ E uv,vu; };\n\nprivate:\n    struct Both { T up,down; };\n    struct Block {\n\
    \        int offset, span;\n        int leaf(int i) const { return offset+span+i;\
    \ }\n    };\n    template<class X>\n    static Block allocate(std::vector<X>&\
    \ store,int count,const X& fill) {\n        int s=1;\n        while (s<count)\
    \ s*=2;\n        Block b{int(store.size()),s};\n        store.insert(store.end(),2*s,fill);\n\
    \        return b;\n    }\n    Policy op_;\n    std::vector<V> data_;\n    std::vector<Edge>\
    \ edge_;\n    std::vector<int> parent_, heavy_, head_, at_, slot_, degree_;\n\
    \    std::vector<Block> rake_, path_;\n    std::vector<M> light_;\n    std::vector<Both>\
    \ chain_;\n\n    void vertex(int v) const {\n        if (v<0 || v>=int(data_.size()))\
    \ throw std::out_of_range(\"DynamicReroot vertex\");\n    }\n    void check(int\
    \ id) const {\n        if (id<0 || id>=int(edge_.size())) throw std::out_of_range(\"\
    DynamicReroot edge\");\n    }\n    // Darts 2*i, 2*i+1 go from u to v, and from\
    \ v to u respectively.\n    int to(int a) const { return a&1 ? edge_[a/2].u :\
    \ edge_[a/2].v; }\n    const E& incoming(int a) const { return a&1 ? edge_[a/2].uv\
    \ : edge_[a/2].vu; }\n\n    M range(int v,int l,int r) const {\n        auto [o,s]=rake_[v];\n\
    \        M a=op_.identity(), b=op_.identity();\n        for (l+=s,r+=s; l<r; l/=2,r/=2)\
    \ {\n            if (l&1) a=op_.combine(a,light_[o+l++]);\n            if (r&1)\
    \ b=op_.combine(light_[o+--r],b);\n        }\n        return op_.combine(a,b);\n\
    \    }\n    void pull_light(int o,int i) {\n        light_[o+i]=op_.combine(light_[o+2*i],light_[o+2*i+1]);\n\
    \    }\n    T through(int v,int a) const {\n        if (a<0) return op_.constant(op_.finish(data_[v],light_[rake_[v].offset+1]));\n\
    \        int k=slot_[a];\n        return op_.pass(data_[v],incoming(a),range(v,0,k),range(v,k+1,degree_[v]));\n\
    \    }\n    Both leaf(int v) const { return {through(v,heavy_[v]),through(v,parent_[v])};\
    \ }\n    void pull_chain(int o,int i) {\n        const auto& a=chain_[o+2*i];\n\
    \        const auto& b=chain_[o+2*i+1];\n        chain_[o+i]={op_.compose(a.up,b.up),op_.compose(b.down,a.down)};\n\
    \    }\n    void refresh(int v) {\n        auto [o,s]=path_[head_[v]];\n     \
    \   int i=s+at_[v];\n        chain_[o+i]=leaf(v);\n        while ((i/=2)) pull_chain(o,i);\n\
    \    }\n    void bubble(int v) {\n        for (;;) {\n            refresh(v);\n\
    \            int h=head_[v], a=parent_[h];\n            if (a<0) return;\n   \
    \         v=to(a);\n            auto [o,s]=rake_[v];\n            int i=s+slot_[a^1];\n\
    \            const T& t=chain_[path_[h].offset+1].up;\n            light_[o+i]=op_.lift(incoming(a^1),op_.apply(t,op_.identity()));\n\
    \            while ((i/=2)) pull_light(o,i);\n        }\n    }\n\n    // Upward\
    \ suffix; padding is the identity, the last real map is constant.\n    M upward(int\
    \ v) const {\n        auto [o,s]=path_[head_[v]];\n        if (!at_[v]) return\
    \ op_.apply(chain_[o+1].up,op_.identity());\n        T acc=op_.identity_map();\n\
    \        for (int i=s+at_[v]; i>1; i=(i+1)/2)\n            if (i&1) acc=op_.compose(acc,chain_[o+i].up);\n\
    \        return op_.apply(acc,op_.identity());\n    }\n    // The only recursive\
    \ call in a chain goes through its light parent edge.\n    M above(int v) const\
    \ {\n        int h=head_[v], a=parent_[h];\n        M x=a<0 ? op_.identity() :\
    \ evaluate(to(a),a^1);\n        auto [o,s]=path_[h];\n        T acc=op_.identity_map();\n\
    \        for (int i=s+at_[v]; i>1; i/=2)\n            if (i&1) acc=op_.compose(acc,chain_[o+i-1].down);\n\
    \        return op_.apply(acc,x);\n    }\n\n    // The static rake array contains\
    \ light children in input order, with\n    // identity at both chain ports. Insert\
    \ those two values at their exact\n    // positions, optionally omitting a light\
    \ child on the new rootward path.\n    M evaluate(int v,int omit) const {\n  \
    \      int a=parent_[v], b=heavy_[v];\n        int ports[3], count=0;\n      \
    \  if (a>=0) ports[count++]=a;\n        if (b>=0) ports[count++]=b;\n        if\
    \ (omit>=0 && omit!=a && omit!=b) ports[count++]=omit;\n        for (int i=1;\
    \ i<count; ++i) for (int j=i; j && slot_[ports[j]]<slot_[ports[j-1]]; --j)\n \
    \           std::swap(ports[j],ports[j-1]);\n        int l=0;\n        M x=op_.identity();\n\
    \        for (int i=0; i<count; ++i) {\n            int e=ports[i], r=slot_[e];\n\
    \            if (l<r) x=op_.combine(x,range(v,l,r));\n            if (e!=omit)\
    \ {\n                M y=e==a ? above(v) : upward(to(e));\n                x=op_.combine(x,op_.lift(incoming(e),y));\n\
    \            }\n            l=r+1;\n        }\n        if (l<degree_[v]) x=op_.combine(x,range(v,l,degree_[v]));\n\
    \        return op_.finish(data_[v],x);\n    }\n\npublic:\n    DynamicReroot(std::vector<V>\
    \ vertex_data,std::vector<Edge> edges,Policy op)\n        : op_(std::move(op)),\
    \ data_(std::move(vertex_data)), edge_(std::move(edges)) {\n        if (data_.size()>INT_MAX/16)\
    \ throw std::length_error(\"DynamicReroot size\");\n        const int n=int(data_.size());\n\
    \        for (const auto& e : edge_) { vertex(e.u); vertex(e.v); }\n        if\
    \ (edge_.size()>=std::size_t(std::max(1,n)))\n            throw std::invalid_argument(\"\
    DynamicReroot forest\");\n        std::vector<std::vector<int>> adj(n);\n    \
    \    for (int a=0; a<2*int(edge_.size()); ++a) {\n            int v=to(a^1);\n\
    \            slot_.push_back(int(adj[v].size()));\n            adj[v].push_back(a);\n\
    \        }\n        using I=std::vector<int>;\n        I order, size(n,1), length(n);\n\
    \        parent_.assign(n,-2);\n        heavy_.assign(n,-1);\n        head_.resize(n);\n\
    \        at_.resize(n);\n        for (int root=0; root<n; ++root) if (parent_[root]==-2)\
    \ {\n            parent_[root]=-1;\n            int start=int(order.size());\n\
    \            order.push_back(root);\n            for (int i=start; i<int(order.size());\
    \ ++i) {\n                int v=order[i];\n                for (int a : adj[v])\
    \ if (a!=parent_[v]) {\n                    int w=to(a);\n                   \
    \ if (parent_[w]!=-2) throw std::invalid_argument(\"DynamicReroot cycle\");\n\
    \                    parent_[w]=a^1;\n                    order.push_back(w);\n\
    \                }\n            }\n        }\n        for (auto it=order.rbegin();\
    \ it!=order.rend(); ++it) {\n            int v=*it, a=parent_[v];\n          \
    \  if (a<0) continue;\n            int p=to(a);\n            size[p]+=size[v];\n\
    \            if (heavy_[p]<0 || size[to(heavy_[p])]<size[v]) heavy_[p]=a^1;\n\
    \        }\n        for (int v : order) {\n            int a=parent_[v];\n   \
    \         head_[v]=(a>=0 && heavy_[to(a)]==(a^1)) ? head_[to(a)] : v;\n      \
    \      at_[v]=length[head_[v]]++;\n        }\n        path_.resize(n);\n     \
    \   Both id{op_.identity_map(),op_.identity_map()};\n        for (int v=0; v<n;\
    \ ++v) {\n            degree_.push_back(int(adj[v].size()));\n            rake_.push_back(allocate(light_,degree_[v],op_.identity()));\n\
    \            if (length[v]) path_[v]=allocate(chain_,length[v],id);\n        }\n\
    \        std::vector<M> raw(n,op_.identity());\n        for (auto it=order.rbegin();\
    \ it!=order.rend(); ++it) {\n            int v=*it;\n            M total=op_.identity();\n\
    \            for (int a : adj[v]) if (a!=parent_[v]) {\n                M x=op_.lift(incoming(a),raw[to(a)]);\n\
    \                total=op_.combine(total,x);\n                if (a!=heavy_[v])\
    \ light_[rake_[v].leaf(slot_[a])]=x;\n            }\n            raw[v]=op_.finish(data_[v],total);\n\
    \            auto [o,s]=rake_[v];\n            for (int i=s-1; i>0; --i) pull_light(o,i);\n\
    \            chain_[path_[head_[v]].leaf(at_[v])]=leaf(v);\n        }\n      \
    \  for (int v=0; v<n; ++v) if (length[v]) {\n            auto [o,s]=path_[v];\n\
    \            for (int i=s-1; i>0; --i) pull_chain(o,i);\n        }\n    }\n\n\
    \    M root(int v) const { vertex(v); return evaluate(v,-1); }\n    M message(int\
    \ id,int from) const {\n        check(id);\n        int a=2*id;\n        if (from!=edge_[id].u)\
    \ {\n            if (from!=edge_[id].v) throw std::invalid_argument(\"DynamicReroot\
    \ incidence\");\n            ++a;\n        }\n        return a==parent_[from]\
    \ ? upward(from) : evaluate(from,a);\n    }\n    void set_vertex(int v,V value)\
    \ {\n        vertex(v);\n        data_[v]=std::move(value);\n        bubble(v);\n\
    \    }\n    void set_edge(int id,E uv,E vu) {\n        check(id);\n        auto&\
    \ e=edge_[id];\n        e.uv=std::move(uv); e.vu=std::move(vu);\n        int c=parent_[e.u]==2*id\
    \ ? e.u : e.v;\n        if (head_[c]==c) bubble(c);\n        else {\n        \
    \    refresh(c);\n            bubble(to(parent_[c]));\n        }\n    }\n};\n\n\
    } // namespace eez::fast\n#line 4 \"verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp\"\
    \n#include <iostream>\nstruct Policy{\n using I=long long;static constexpr I mod=998244353;\n\
    \ using vertex_type=I;struct A{I x,y;};using edge_type=A;using value_type=A;struct\
    \ map_type{I a,b,p,q,k;};\n A identity()const{return {0,0};}\n A combine(A a,A\
    \ b)const{return {(a.x+b.x)%mod,(a.y+b.y)%mod};}\n A finish(I v,A x)const{return\
    \ {(x.x+v)%mod,(x.y+1)%mod};}\n A lift(A e,A v)const{return {(e.x*v.x+e.y*v.y)%mod,v.y};}\n\
    \ map_type pass(I v,A e,A a,A b)const{A c=finish(v,combine(a,b));return {e.x,e.y,c.x,c.y,1};}\n\
    \ map_type identity_map()const{return {1,0,0,0,1};}\n map_type constant(A v)const{return\
    \ {0,0,v.x,v.y,0};}\n A apply(map_type a,A b)const{return {(a.a*b.x+a.b*b.y+a.p)%mod,(a.k*b.y+a.q)%mod};}\n\
    \ map_type compose(map_type a,map_type b)const{return {a.a*b.a%mod,(a.a*b.b+a.b*b.k)%mod,(a.a*b.p+a.b*b.q+a.p)%mod,(a.k*b.q+a.q)%mod,a.k*b.k};}\n\
    };\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int n,q;if(!(std::cin>>n>>q))return\
    \ 0;\n std::vector<long long> x(n);for(auto& y:x)std::cin>>y;\n using D=eez::fast::DynamicReroot<Policy>;std::vector<D::Edge>\
    \ e(n-1);\n for(auto& y:e){std::cin>>y.u>>y.v>>y.uv.x>>y.uv.y;y.vu=y.uv;}\n D\
    \ d(std::move(x),std::move(e),{});\n for(int t,j;q--;){std::cin>>t>>j;long long\
    \ u,v;std::cin>>u;if(t==0)d.set_vertex(j,u);else{std::cin>>v;d.set_edge(j,{u,v},{u,v});}\n\
    \  int r=0;\n#ifndef FIXED\n  std::cin>>r;\n#endif\n  std::cout<<d.root(r).x<<'\\\
    n';\n }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root\"\
    \n#define FIXED\n#include \"../../fast/tree/DynamicReroot.hpp\"\n#include <iostream>\n\
    struct Policy{\n using I=long long;static constexpr I mod=998244353;\n using vertex_type=I;struct\
    \ A{I x,y;};using edge_type=A;using value_type=A;struct map_type{I a,b,p,q,k;};\n\
    \ A identity()const{return {0,0};}\n A combine(A a,A b)const{return {(a.x+b.x)%mod,(a.y+b.y)%mod};}\n\
    \ A finish(I v,A x)const{return {(x.x+v)%mod,(x.y+1)%mod};}\n A lift(A e,A v)const{return\
    \ {(e.x*v.x+e.y*v.y)%mod,v.y};}\n map_type pass(I v,A e,A a,A b)const{A c=finish(v,combine(a,b));return\
    \ {e.x,e.y,c.x,c.y,1};}\n map_type identity_map()const{return {1,0,0,0,1};}\n\
    \ map_type constant(A v)const{return {0,0,v.x,v.y,0};}\n A apply(map_type a,A\
    \ b)const{return {(a.a*b.x+a.b*b.y+a.p)%mod,(a.k*b.y+a.q)%mod};}\n map_type compose(map_type\
    \ a,map_type b)const{return {a.a*b.a%mod,(a.a*b.b+a.b*b.k)%mod,(a.a*b.p+a.b*b.q+a.p)%mod,(a.k*b.q+a.q)%mod,a.k*b.k};}\n\
    };\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int n,q;if(!(std::cin>>n>>q))return\
    \ 0;\n std::vector<long long> x(n);for(auto& y:x)std::cin>>y;\n using D=eez::fast::DynamicReroot<Policy>;std::vector<D::Edge>\
    \ e(n-1);\n for(auto& y:e){std::cin>>y.u>>y.v>>y.uv.x>>y.uv.y;y.vu=y.uv;}\n D\
    \ d(std::move(x),std::move(e),{});\n for(int t,j;q--;){std::cin>>t>>j;long long\
    \ u,v;std::cin>>u;if(t==0)d.set_vertex(j,u);else{std::cin>>v;d.set_edge(j,{u,v},{u,v});}\n\
    \  int r=0;\n#ifndef FIXED\n  std::cin>>r;\n#endif\n  std::cout<<d.root(r).x<<'\\\
    n';\n }\n}\n"
  dependsOn:
  - fast/tree/DynamicReroot.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp
---
