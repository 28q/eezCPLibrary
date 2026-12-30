---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/dynamic_reroot.cpp
    title: tests/dynamic_reroot.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp
    title: verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum.test.cpp
    title: verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/tree/DynamicReroot.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/tree/DynamicReroot.hpp
  bundledCode: "#line 2 \"fast/tree/DynamicReroot.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/DynamicReroot.hpp.html\n\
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
    } // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/DynamicReroot.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/tree/DynamicReroot.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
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
    } // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/tree/DynamicReroot.hpp
  requiredBy:
  - tests/dynamic_reroot.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum-fixed-root.test.cpp
  - verify/verify-yosupo-tree/yosupo-point-set-tree-path-composite-sum.test.cpp
documentation_of: fast/tree/DynamicReroot.hpp
layout: document
title: "\u9802\u70B9\u30FB\u8FBA\u306E\u5024\u66F4\u65B0\u4ED8\u304D\u5168\u65B9\u4F4D\
  \u6728 DP"
---

辺集合が固定された森で、頂点や有向辺の値を変更しながら、任意の根や辺の片側での DP 値を求める。link/cut は不可。[静的な全方位木 DP](https://28q.github.io/eezCPLibrary/daily/tree/RerootMessages.hpp.html) と違って値更新に対応するが、ポリシーには合成可能な写像表現が必要。

## API

`eez::fast::DynamicReroot<Policy>(vertex_data,edges,policy)`。頂点・辺は入力順の 0-index。`Edge{u,v,uv,vu}` の最後の二つは各方向に異なる値を指定可能。

- `set_vertex(v,data)`, `set_edge(id,uv,vu)`: 値を置換する。変更は以後の問い合わせに反映。
- `root(v)`: 頂点 $$v$$ を根とする成分の DP 値。
- `message(id,from)`: 辺を除いたときの `from` 側の値。`from` はその辺の端点で、除いた辺の作用は含めない。

`Policy` は `vertex_type`, `edge_type`, `value_type`, `map_type` を定義する。`identity()` と結合的な `combine(a,b)` で子の寄与を**入力辺 ID 順**に畳む。可換性は不要。`lift(e,x)` は指定有向辺を経由する寄与、`finish(v,x)` は頂点情報を足した結果。

`pass(v,e,L,R)` は $$x\mapsto\mathrm{finish}(v,\mathrm{combine}(\mathrm{combine}(L,\mathrm{lift}(e,x)),R))$$ を表す。`constant(x)`、`identity_map()`、写像評価 `apply(f,x)` と合成 `compose(f,g)`（先に $$g$$、後に $$f$$）も必要。これらは同じ写像モノイド内で閉じ、任意の入れ子の DP 関数を自動生成するインターフェースではない。例えばスカラー値に作用する `x → x²+1` は一般には affine 写像で表せず、反復合成した多項式の次数も増えるため、固定サイズの affine ポリシーでは扱えない。中間値を正確に表せる型を選び、演算中は例外を投げないこと。

頂点数上限は `INT_MAX/16`。循環や不正な端点、辺に接しない `from` は例外。孤立点は `finish(data,identity())`。

```cpp
#include "fast/tree/DynamicReroot.hpp"
#include <cassert>
struct Sum {
    using vertex_type=int; using edge_type=int;
    using value_type=int;
    struct map_type { int a,b; };
    int identity()const{return 0;}
    int combine(int x,int y)const{return x+y;}
    int finish(int v,int x)const{return v+x;}
    int lift(int edge,int x)const{return edge*x;}
    map_type pass(int v,int e,int l,int r)const{return {e,v+l+r};}
    map_type identity_map()const{return {1,0};}
    map_type constant(int x)const{return {0,x};}
    int apply(map_type f,int x)const{return f.a*x+f.b;}
    map_type compose(map_type f,map_type g)const{return {f.a*g.a,f.a*g.b+f.b};}
};
int main(){
    eez::fast::DynamicReroot<Sum> d({1,2}, { {0,1,3,4} }, {});
    assert(d.root(0)==9 && d.root(1)==5);
    d.set_edge(0,5,7);
    assert(d.message(0,1)==2 && d.root(0)==15 && d.root(1)==7);
}
```

## 仕組みと計算量

初期の根を固定して Heavy–Light 分解する。各頂点には軽い子の寄与の順序付き区間木を持ち、親・重い子のポートをその元の位置へ挿入する。重い道には上向き・下向きの写像の合成を別々に保持する。更新点の道を直してから軽辺の上端へ寄与を伝え、問い合わせでは逆向きに必要な部分だけを合成する。除く辺も同じ順序の中の一要素として飛ばす。軽辺を渡る回数は $$O(\log n)$$。構築とメモリは $$O(n)$$、各値更新・照会は $$O(\log^2 n)$$（ポリシー演算を定数時間とする）。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の affine transport、3 試行の中央値。方向別の係数を別々に変更した。12 頂点・12,000 更新＋照会は本実装 3.10 ms 対、直接 DP 2.39 ms。6,000 頂点の平衡木・2,000 組は構築 2.27 ms＋照会 12.7 ms 対、直接 208 ms（全値一致）。

20 万頂点・20 万組では構築／処理が平衡木 0.112／2.44 秒、乱数木 0.284／1.63 秒、一本道 0.0755／1.03 秒、星形 0.0645／0.521 秒（ピーク RSS の中央値は独立照合用データ込みで約 102〜107 MiB）。照合は平衡木で各試行 194 根・約 779 有向メッセージ、他の形で 50 根・98 メッセージ。更新がない一本道では専用二巡 DP の前処理 15.4 ms＋20 万照会 32.5 ms が汎用版の 137 ms＋276 ms より速い（全根照会一致）。

Library Checker の [Point Set Tree Path Composite Sum](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum) と [Fixed Root](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root) の各 26 ケースをローカル照合。公式問題が検証するのは affine の特殊化のみ。
