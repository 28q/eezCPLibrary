---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentFoldDeque.hpp
    title: "\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04\u304C\u3067\u304D\u308B\u5B8C\u5168\
      \u6C38\u7D9A deque (PersistentFoldDeque)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/persistent_queue
    links:
    - https://judge.yosupo.jp/problem/persistent_queue
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/persistent_queue\"\n#line\
    \ 2 \"daily/data-structure/PersistentFoldDeque.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentFoldDeque.hpp.html\n\
    \n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Fully persistent deque over\
    \ a (possibly noncommutative) monoid.\n// Version 0 is empty. Every update appends\
    \ a new version.\ntemplate<class T,class Op>\nclass PersistentFoldDeque {\n  \
    \  struct Node {\n        int parent,jump,depth;\n        T value,up,down; //\
    \ both jump aggregates exclude the jump endpoint\n    };\n    struct Version {\
    \ int first,last,size; };\n    T id;\n    [[no_unique_address]] Op op;\n    std::vector<Node>\
    \ nodes;\n    std::vector<Version> versions;\n    static constexpr int max_size=std::numeric_limits<int>::max()/2;\n\
    \n    int new_node(int p,const T& x) {\n        if (nodes.size()>=std::size_t(max_size))\
    \ throw std::length_error(\"deque nodes\");\n        const int v=int(nodes.size()),q=nodes[p].jump,r=nodes[q].jump;\n\
    \        const int depth=nodes[p].depth+1;\n        if (nodes[p].depth-nodes[q].depth==nodes[q].depth-nodes[r].depth)\
    \ {\n            T up=op(op(x,nodes[p].up),nodes[q].up);\n            T down=op(op(nodes[q].down,nodes[p].down),x);\n\
    \            nodes.push_back({p,r,depth,x,std::move(up),std::move(down)});\n \
    \       } else {\n            nodes.push_back({p,p,depth,x,x,x});\n        }\n\
    \        return v;\n    }\n    int save(Version v) {\n        if (versions.size()>=std::size_t(max_size))\
    \ throw std::length_error(\"deque versions\");\n        const int i=int(versions.size());\n\
    \        versions.push_back(v);\n        return i;\n    }\n    int climb(int v,int\
    \ target_depth) const {\n        while (nodes[v].depth!=target_depth) {\n    \
    \        int j=nodes[v].jump;\n            v=nodes[j].depth>=target_depth ? j\
    \ : nodes[v].parent;\n        }\n        return v;\n    }\n    int lca(int a,int\
    \ b) const {\n        if (nodes[a].depth>nodes[b].depth) a=climb(a,nodes[b].depth);\n\
    \        else if (nodes[b].depth>nodes[a].depth) b=climb(b,nodes[a].depth);\n\
    \        while (a!=b) {\n            int ja=nodes[a].jump,jb=nodes[b].jump;\n\
    \            if (ja!=jb) { a=ja; b=jb; }\n            else { a=nodes[a].parent;\
    \ b=nodes[b].parent; }\n        }\n        return a;\n    }\n    int node_at(Version\
    \ v,int i) const {\n        if (i<0 || i>=v.size) throw std::out_of_range(\"deque\
    \ index\");\n        int w=lca(v.first,v.last);\n        const int left=nodes[v.first].depth-nodes[w].depth;\n\
    \        if (i<=left) return climb(v.first,nodes[v.first].depth-i);\n        return\
    \ climb(v.last,nodes[v.last].depth-(v.size-1-i));\n    }\n    // Walk from v toward\
    \ ancestor a. Exclude a from the aggregate.\n    T fold_to(int v,int a,bool reverse)\
    \ const {\n        T acc=id;\n        while (v!=a) {\n            const auto&\
    \ x=nodes[v];\n            if (nodes[x.jump].depth>=nodes[a].depth) {\n      \
    \          acc=reverse ? op(x.down,acc) : op(acc,x.up);\n                v=x.jump;\n\
    \            } else {\n                acc=reverse ? op(x.value,acc) : op(acc,x.value);\n\
    \                v=x.parent;\n            }\n        }\n        return acc;\n\
    \    }\n\npublic:\n    explicit PersistentFoldDeque(T identity,Op multiply,std::size_t\
    \ reserve_updates=0)\n        : id(std::move(identity)),op(std::move(multiply))\
    \ {\n        if (reserve_updates>=std::size_t(max_size)) throw std::length_error(\"\
    deque reserve\");\n        nodes.reserve(reserve_updates+1);\n        versions.reserve(reserve_updates+1);\n\
    \        nodes.push_back({0,0,0,id,id,id});\n        versions.push_back({0,0,0});\n\
    \    }\n    int size(int version) const { return versions.at(version).size; }\n\
    \    bool empty(int version) const { return size(version)==0; }\n\n    int push_front(int\
    \ version,const T& x) {\n        auto v=versions.at(version);\n        const int\
    \ a=new_node(v.first,x);\n        return save({a,v.size?v.last:a,v.size+1});\n\
    \    }\n    int push_back(int version,const T& x) {\n        auto v=versions.at(version);\n\
    \        const int b=new_node(v.last,x);\n        return save({v.size?v.first:b,b,v.size+1});\n\
    \    }\n    int pop_front(int version) {\n        auto v=versions.at(version);\n\
    \        if (!v.size) throw std::out_of_range(\"pop empty deque\");\n        return\
    \ v.size==1 ? save({0,0,0}) : save({node_at(v,1),v.last,v.size-1});\n    }\n \
    \   int pop_back(int version) {\n        auto v=versions.at(version);\n      \
    \  if (!v.size) throw std::out_of_range(\"pop empty deque\");\n        return\
    \ v.size==1 ? save({0,0,0}) : save({v.first,node_at(v,v.size-2),v.size-1});\n\
    \    }\n    int reverse(int version) {\n        auto v=versions.at(version);\n\
    \        return save({v.last,v.first,v.size});\n    }\n\n    T at(int version,int\
    \ i) const { return nodes[node_at(versions.at(version),i)].value; }\n    T front(int\
    \ version) const {\n        auto v=versions.at(version);\n        if (!v.size)\
    \ throw std::out_of_range(\"front empty deque\");\n        return nodes[v.first].value;\n\
    \    }\n    T back(int version) const {\n        auto v=versions.at(version);\n\
    \        if (!v.size) throw std::out_of_range(\"back empty deque\");\n       \
    \ return nodes[v.last].value;\n    }\n    T fold(int version) const {\n      \
    \  auto v=versions.at(version);\n        if (!v.size) return id;\n        int\
    \ w=lca(v.first,v.last);\n        return op(op(fold_to(v.first,w,false),nodes[w].value),fold_to(v.last,w,true));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp\"\
    \n\n#include <iostream>\n#line 6 \"verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int q;\n    if (!(std::cin>>q)) return 0;\n    auto sum=[](long long a,long\
    \ long b){return a+b;};\n    eez::daily::PersistentFoldDeque d(0LL,sum,q);\n \
    \   std::vector<int> versions(q+1);\n    for(int i=1;i<=q;++i) {\n        int\
    \ type,t;\n        std::cin>>type>>t;\n        int v=versions[t+1];\n        if(!type)\
    \ {\n            long long x;\n            std::cin>>x;\n            versions[i]=d.push_back(v,x);\n\
    \        } else {\n            std::cout<<d.front(v)<<'\\n';\n            versions[i]=d.pop_front(v);\n\
    \        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/persistent_queue\"\n#include\
    \ \"../../daily/data-structure/PersistentFoldDeque.hpp\"\n\n#include <iostream>\n\
    #include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    int q;\n    if (!(std::cin>>q)) return 0;\n    auto\
    \ sum=[](long long a,long long b){return a+b;};\n    eez::daily::PersistentFoldDeque\
    \ d(0LL,sum,q);\n    std::vector<int> versions(q+1);\n    for(int i=1;i<=q;++i)\
    \ {\n        int type,t;\n        std::cin>>type>>t;\n        int v=versions[t+1];\n\
    \        if(!type) {\n            long long x;\n            std::cin>>x;\n   \
    \         versions[i]=d.push_back(v,x);\n        } else {\n            std::cout<<d.front(v)<<'\\\
    n';\n            versions[i]=d.pop_front(v);\n        }\n    }\n}\n"
  dependsOn:
  - daily/data-structure/PersistentFoldDeque.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp
---
