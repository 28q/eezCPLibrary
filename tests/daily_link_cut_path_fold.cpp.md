---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/LinkCutPathFold.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u304C\u3067\u304D\u308B\u68EE\
      \u306E\u30D1\u30B9\u96C6\u7D04 (LinkCutPathFold)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/LinkCutPathFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// The represented graph is an undirected forest.\
    \ Op combines the left word\n// with the right word and is associative with the\
    \ supplied identity.\ntemplate<class T,class Op>\nclass LinkCutPathFold {\n  \
    \  struct Node {\n        T value,forward,backward;\n        int child[2]{},parent\
    \ = 0,size = 1;\n        bool reversed = false;\n    };\n    Op op;\n    std::vector<Node>\
    \ node;\n    std::vector<int> stack;\n\n    int id(int v) const {\n        if\
    \ (v < 0 || static_cast<std::size_t>(v) >= node.size()-1)\n            throw std::out_of_range(\"\
    link-cut vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        auto&\
    \ v = node[x];\n        const auto& l = node[v.child[0]];\n        const auto&\
    \ r = node[v.child[1]];\n        v.size = 1+l.size+r.size;\n        v.forward\
    \ = op(op(l.forward,v.value),r.forward);\n        v.backward = op(op(r.backward,v.value),l.backward);\n\
    \    }\n    void flip(int x) {\n        if (!x) return;\n        auto& v = node[x];\n\
    \        std::swap(v.child[0],v.child[1]);\n        std::swap(v.forward,v.backward);\n\
    \        v.reversed = !v.reversed;\n    }\n    void push(int x) {\n        auto&\
    \ v = node[x];\n        if (v.reversed) {\n            flip(v.child[0]); flip(v.child[1]);\n\
    \            v.reversed = false;\n        }\n    }\n    void rotate(int x) {\n\
    \        const int p = node[x].parent,g = node[p].parent,d = node[p].child[1]\
    \ == x;\n        const int b = node[x].child[1-d];\n        if (!aux_root(p))\
    \ node[g].child[node[g].child[1] == p] = x;\n        node[x].parent = g;\n   \
    \     node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d] =\
    \ b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n \
    \   void splay(int x) {\n        stack.clear(); stack.push_back(x);\n        for\
    \ (int u = x; !aux_root(u);) { u = node[u].parent; stack.push_back(u); }\n   \
    \     for (auto i = stack.rbegin(); i != stack.rend(); ++i) push(*i);\n      \
    \  while (!aux_root(x)) {\n            const int p = node[x].parent,g = node[p].parent;\n\
    \            if (!aux_root(p)) {\n                const bool zigzig = (node[p].child[1]\
    \ == x) == (node[g].child[1] == p);\n                rotate(zigzig ? p : x);\n\
    \            }\n            rotate(x);\n        }\n    }\n    void access(int\
    \ x) {\n        int last = 0;\n        for (int y = x; y; y = node[y].parent)\
    \ {\n            splay(y);\n            node[y].child[1] = last;\n           \
    \ if (last) node[last].parent = y;\n            pull(y); last = y;\n        }\n\
    \        splay(x);\n    }\n    void make_root(int x) { access(x); flip(x); }\n\
    \    int find_root(int x) {\n        access(x);\n        while (node[x].child[0])\
    \ {\n            push(x);\n            x = node[x].child[0];\n        }\n    \
    \    splay(x);\n        return x;\n    }\n    bool expose(int x,int y) {\n   \
    \     make_root(x);\n        if (find_root(y) != x) return false;\n        access(y);\n\
    \        return true;\n    }\n    int select(int x,int k) {\n        for (;;)\
    \ {\n            push(x);\n            const int l = node[x].child[0],m = node[l].size;\n\
    \            if (k < m) x = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1];\
    \ }\n            else { splay(x); return x; }\n        }\n    }\n\npublic:\n \
    \   LinkCutPathFold(std::span<const T> values,T identity,Op combine) : op(std::move(combine))\
    \ {\n        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"link-cut forest size\");\n        node.reserve(values.size()+1);\n\
    \        node.push_back({identity,identity,identity,{},0,0,false});\n        for\
    \ (const auto& x : values) node.push_back({x,x,x});\n    }\n    int size() const\
    \ { return static_cast<int>(node.size()-1); }\n    bool connected(int u,int v)\
    \ {\n        const int x = id(u),y = id(v);\n        return x == y || find_root(x)\
    \ == find_root(y);\n    }\n    bool link(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\n\
    \        if (find_root(y) == x) return false;\n        node[x].parent = y;\n \
    \       return true;\n    }\n    bool cut(int u,int v) {\n        const int x\
    \ = id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\
    \ access(y);\n        if (node[y].child[0] != x || node[x].child[1]) return false;\n\
    \        node[y].child[0] = 0; node[x].parent = 0;\n        pull(y);\n       \
    \ return true;\n    }\n    void set(int v,T x) {\n        const int u = id(v);\n\
    \        access(u);\n        node[u].value = std::move(x);\n        pull(u);\n\
    \    }\n    std::optional<T> fold(int u,int v) {\n        const int x = id(u),y\
    \ = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return node[y].forward;\n\
    \    }\n    std::optional<int> path_size(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return\
    \ node[y].size;\n    }\n    std::optional<int> kth_on_path(int u,int v,int k)\
    \ {\n        const int x = id(u),y = id(v);\n        if (k < 0 || !expose(x,y)\
    \ || k >= node[y].size) return std::nullopt;\n        return select(y,k)-1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_link_cut_path_fold.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n\nusing namespace\
    \ eez::daily;\nint main() {\n    std::mt19937 rng(427580);\n    auto combine=[](const\
    \ std::string& a,const std::string& b){return a+b;};\n    for(int trial=0;trial<3600;++trial)\
    \ {\n        const int n=1+rng()%28;\n        std::vector<std::string> labels(n,\"\
    a\");\n        std::vector<std::vector<bool>> g(n,std::vector<bool>(n));\n   \
    \     LinkCutPathFold<std::string,decltype(combine)> live(labels,\"\",combine);\n\
    \        for(int i=0;i<100;++i) {\n            int u=rng()%n,v=rng()%n;\n    \
    \        std::vector<int> parent(n,-1),q{u};parent[u]=u;\n            for(std::size_t\
    \ j=0;j<q.size();++j)for(int z=0;z<n;++z)if(g[q[j]][z]&&parent[z]<0) {\n     \
    \           parent[z]=q[j];q.push_back(z);\n            }\n            const bool\
    \ connected=parent[v]>=0;\n            switch(rng()%6) {\n            case 0:\
    \ {\n                assert(live.link(u,v)==!connected);\n                if(!connected)g[u][v]=g[v][u]=true;\n\
    \                break;\n            }\n            case 1: {\n              \
    \  assert(live.cut(u,v)==g[u][v]);\n                if(g[u][v])g[u][v]=g[v][u]=false;\n\
    \                break;\n            }\n            case 2: {\n              \
    \  labels[u]=std::to_string(rng()%100);\n                live.set(u,labels[u]);\n\
    \                break;\n            }\n            default: {\n             \
    \   assert(live.connected(u,v)==connected);\n                const auto prod=live.fold(u,v);\n\
    \                const auto len=live.path_size(u,v);\n                assert(bool(prod)==connected\
    \ && bool(len)==connected);\n                if(!connected){assert(!live.kth_on_path(u,v,0));break;}\n\
    \                std::vector<int> path{v};\n                while(path.back()!=u)path.push_back(parent[path.back()]);\n\
    \                std::reverse(path.begin(),path.end());\n                std::string\
    \ answer;\n                for(int a:path)answer+=labels[a];\n               \
    \ assert(*prod==answer && *len==static_cast<int>(path.size()));\n            \
    \    const int k=rng()%path.size();\n                assert(live.kth_on_path(u,v,k)==path[k]);\n\
    \                assert(!live.kth_on_path(u,v,-1) && !live.kth_on_path(u,v,*len));\n\
    \            }\n            }\n        }\n    }\n    constexpr int n=180000;\n\
    \    const std::vector<int> weights(n,1);\n    const auto sum=[](int a,int b){return\
    \ a+b;};\n    LinkCutPathFold<int,decltype(sum)> line(weights,0,sum);\n    for(int\
    \ v=1;v<n;++v)assert(line.link(v-1,v));\n    for(int t=0;t<1200;++t) {\n     \
    \   const int split=1+t*131;\n        assert(line.cut(split-1,split));\n     \
    \   assert(!line.fold(0,n-1));\n        assert(line.fold(0,split-1)==split);\n\
    \        assert(line.link(split,split-1));\n        assert(line.fold(n-1,0)==n\
    \ && line.kth_on_path(n-1,0,split)==n-1-split);\n    }\n}\n"
  code: "#include \"../daily/tree/LinkCutPathFold.hpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <string>\n\nusing namespace eez::daily;\nint main() {\n \
    \   std::mt19937 rng(427580);\n    auto combine=[](const std::string& a,const\
    \ std::string& b){return a+b;};\n    for(int trial=0;trial<3600;++trial) {\n \
    \       const int n=1+rng()%28;\n        std::vector<std::string> labels(n,\"\
    a\");\n        std::vector<std::vector<bool>> g(n,std::vector<bool>(n));\n   \
    \     LinkCutPathFold<std::string,decltype(combine)> live(labels,\"\",combine);\n\
    \        for(int i=0;i<100;++i) {\n            int u=rng()%n,v=rng()%n;\n    \
    \        std::vector<int> parent(n,-1),q{u};parent[u]=u;\n            for(std::size_t\
    \ j=0;j<q.size();++j)for(int z=0;z<n;++z)if(g[q[j]][z]&&parent[z]<0) {\n     \
    \           parent[z]=q[j];q.push_back(z);\n            }\n            const bool\
    \ connected=parent[v]>=0;\n            switch(rng()%6) {\n            case 0:\
    \ {\n                assert(live.link(u,v)==!connected);\n                if(!connected)g[u][v]=g[v][u]=true;\n\
    \                break;\n            }\n            case 1: {\n              \
    \  assert(live.cut(u,v)==g[u][v]);\n                if(g[u][v])g[u][v]=g[v][u]=false;\n\
    \                break;\n            }\n            case 2: {\n              \
    \  labels[u]=std::to_string(rng()%100);\n                live.set(u,labels[u]);\n\
    \                break;\n            }\n            default: {\n             \
    \   assert(live.connected(u,v)==connected);\n                const auto prod=live.fold(u,v);\n\
    \                const auto len=live.path_size(u,v);\n                assert(bool(prod)==connected\
    \ && bool(len)==connected);\n                if(!connected){assert(!live.kth_on_path(u,v,0));break;}\n\
    \                std::vector<int> path{v};\n                while(path.back()!=u)path.push_back(parent[path.back()]);\n\
    \                std::reverse(path.begin(),path.end());\n                std::string\
    \ answer;\n                for(int a:path)answer+=labels[a];\n               \
    \ assert(*prod==answer && *len==static_cast<int>(path.size()));\n            \
    \    const int k=rng()%path.size();\n                assert(live.kth_on_path(u,v,k)==path[k]);\n\
    \                assert(!live.kth_on_path(u,v,-1) && !live.kth_on_path(u,v,*len));\n\
    \            }\n            }\n        }\n    }\n    constexpr int n=180000;\n\
    \    const std::vector<int> weights(n,1);\n    const auto sum=[](int a,int b){return\
    \ a+b;};\n    LinkCutPathFold<int,decltype(sum)> line(weights,0,sum);\n    for(int\
    \ v=1;v<n;++v)assert(line.link(v-1,v));\n    for(int t=0;t<1200;++t) {\n     \
    \   const int split=1+t*131;\n        assert(line.cut(split-1,split));\n     \
    \   assert(!line.fold(0,n-1));\n        assert(line.fold(0,split-1)==split);\n\
    \        assert(line.link(split,split-1));\n        assert(line.fold(n-1,0)==n\
    \ && line.kth_on_path(n-1,0,split)==n-1-split);\n    }\n}\n"
  dependsOn:
  - daily/tree/LinkCutPathFold.hpp
  isVerificationFile: false
  path: tests/daily_link_cut_path_fold.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_link_cut_path_fold.cpp
layout: document
redirect_from:
- /library/tests/daily_link_cut_path_fold.cpp
- /library/tests/daily_link_cut_path_fold.cpp.html
title: tests/daily_link_cut_path_fold.cpp
---
