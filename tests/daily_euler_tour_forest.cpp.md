---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/EulerTourForest.hpp
    title: "\u8FBA\u306E\u5909\u66F4\u306B\u5BFE\u5FDC\u3059\u308B\u68EE\u306E\u90E8\
      \u5206\u6728\u52A0\u7B97\u30FB\u7DCF\u548C (EulerTourForest)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/EulerTourForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/EulerTourForest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <random>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Vertex-valued undirected forest; topology changes are independent of all\
    \ query roots.\ntemplate<class T>\nclass EulerTourForest {\npublic:\n    struct\
    \ Summary { int size; T sum; };\nprivate:\n    struct Node {\n        T value{},sum{},lazy{};\n\
    \        std::uint64_t priority = 0;\n        int left = 0,right = 0,parent =\
    \ 0,tokens = 0,vertices = 0;\n        bool vertex = false,pending = false;\n \
    \   };\n    std::vector<Node> node{Node{}};\n    std::vector<int> free_markers;\n\
    \    std::map<std::pair<int,int>,std::pair<int,int>> edge;\n    int vertices;\n\
    \    std::uint64_t state;\n\n    static int checked(std::size_t n) {\n       \
    \ if (n > static_cast<std::size_t>(std::numeric_limits<int>::max())/3)\n     \
    \       throw std::length_error(\"Euler tour forest too large\");\n        return\
    \ static_cast<int>(n);\n    }\n    int id(int v) const {\n        if (v < 0 ||\
    \ v >= vertices) throw std::out_of_range(\"Euler tour forest vertex\");\n    \
    \    return v+1;\n    }\n    std::uint64_t random() {\n        auto z = (state\
    \ += UINT64_C(0x9e3779b97f4a7c15));\n        z = (z^(z>>30))*UINT64_C(0xbf58476d1ce4e5b9);\n\
    \        z = (z^(z>>27))*UINT64_C(0x94d049bb133111eb);\n        return z^(z>>31);\n\
    \    }\n    int new_node(bool v,const T& x) {\n        int i;\n        if (!v\
    \ && !free_markers.empty()) {\n            i = free_markers.back(); free_markers.pop_back();\n\
    \        } else {\n            i = static_cast<int>(node.size());\n          \
    \  node.emplace_back();\n        }\n        node[i] = Node{x,x,T{},random(),0,0,0,1,static_cast<int>(v),v,false};\n\
    \        return i;\n    }\n    void apply(int u,const T& delta) {\n        if\
    \ (!node[u].vertices) return;\n        auto& x = node[u];\n        if (x.vertex)\
    \ x.value = x.value+delta;\n        x.sum = x.sum+delta*x.vertices;\n        x.lazy\
    \ = x.lazy+delta;\n        x.pending = true;\n    }\n    void push(int u) {\n\
    \        auto& x = node[u];\n        if (!x.pending) return;\n        apply(x.left,x.lazy);\
    \ apply(x.right,x.lazy);\n        x.lazy = T{}; x.pending = false;\n    }\n  \
    \  void pull(int u) {\n        auto& x = node[u];\n        const auto& l = node[x.left];\n\
    \        const auto& r = node[x.right];\n        if (x.left) node[x.left].parent\
    \ = u;\n        if (x.right) node[x.right].parent = u;\n        x.tokens = 1+l.tokens+r.tokens;\n\
    \        x.vertices = static_cast<int>(x.vertex)+l.vertices+r.vertices;\n    \
    \    x.sum = l.sum+x.value+r.sum;\n    }\n    int root(int u) const {\n      \
    \  while (node[u].parent) u = node[u].parent;\n        return u;\n    }\n    int\
    \ position(int u) const {\n        int p = node[node[u].left].tokens;\n      \
    \  while (node[u].parent) {\n            const int v = node[u].parent;\n     \
    \       if (node[v].right == u) p += node[node[v].left].tokens+1;\n          \
    \  u = v;\n        }\n        return p;\n    }\n    int merge(int a,int b) {\n\
    \        if (!a || !b) {\n            const int x = a ? a : b;\n            if\
    \ (x) node[x].parent = 0;\n            return x;\n        }\n        if (node[a].priority\
    \ < node[b].priority) {\n            push(a);\n            node[a].right = merge(node[a].right,b);\n\
    \            pull(a); node[a].parent = 0;\n            return a;\n        }\n\
    \        push(b);\n        node[b].left = merge(a,node[b].left);\n        pull(b);\
    \ node[b].parent = 0;\n        return b;\n    }\n    std::pair<int,int> split(int\
    \ u,int k) {\n        if (!u) return {0,0};\n        push(u);\n        const int\
    \ l = node[node[u].left].tokens;\n        if (k <= l) {\n            auto [a,b]\
    \ = split(node[u].left,k);\n            node[u].left = b;\n            pull(u);\
    \ node[u].parent = 0;\n            return {a,u};\n        }\n        auto [a,b]\
    \ = split(node[u].right,k-l-1);\n        node[u].right = a;\n        pull(u);\
    \ node[u].parent = 0;\n        return {u,b};\n    }\n    int rotate(int u) {\n\
    \        const auto [a,b] = split(root(u),position(u));\n        return merge(b,a);\n\
    \    }\n    static std::pair<int,int> key(int u,int v) {\n        return u < v\
    \ ? std::pair{u,v} : std::pair{v,u};\n    }\n    std::pair<int,int> markers(int\
    \ u,int v) const {\n        const auto it = edge.find(key(u,v));\n        if (it\
    \ == edge.end()) return {0,0};\n        const auto [a,b] = it->second;\n     \
    \   return u < v ? std::pair{a,b} : std::pair{b,a};\n    }\n    template<class\
    \ Action>\n    void section(int first,int last,Action action) {\n        const\
    \ int tour = rotate(first),end = position(last);\n        const auto [a,rest]\
    \ = split(tour,1);\n        const auto [mid,b] = split(rest,end-1);\n        action(mid);\n\
    \        merge(merge(a,mid),b);\n    }\n    Summary stats(int i) const { return\
    \ {node[i].vertices,node[i].sum}; }\n\npublic:\n    explicit EulerTourForest(std::span<const\
    \ T> values,std::uint64_t seed = std::random_device{}())\n        : vertices(checked(values.size())),state(seed)\
    \ {\n        node.reserve(3*values.size()+1);\n        for (const auto& x : values)\
    \ new_node(true,x);\n    }\n    int size() const { return vertices; }\n    bool\
    \ connected(int u,int v) const { return root(id(u)) == root(id(v)); }\n    bool\
    \ link(int u,int v) {\n        const int x = id(u),y = id(v);\n        if (root(x)\
    \ == root(y)) return false;\n        const int a = new_node(false,T{}),b = new_node(false,T{});\n\
    \        edge.emplace(key(x,y),x < y ? std::pair{a,b} : std::pair{b,a});\n   \
    \     const int ux = rotate(x),vy = rotate(y);\n        merge(merge(merge(ux,a),vy),b);\n\
    \        return true;\n    }\n    bool cut(int u,int v) {\n        const int x\
    \ = id(u),y = id(v);\n        const auto [a,b] = markers(x,y);\n        if (!a)\
    \ return false;\n        const int tour = rotate(a),p = position(b);\n       \
    \ const auto rest = split(tour,1).second;\n        const auto after = split(rest,p-1).second;\n\
    \        split(after,1);\n        free_markers.push_back(a); free_markers.push_back(b);\n\
    \        edge.erase(key(x,y));\n        return true;\n    }\n    Summary component(int\
    \ v) const { return stats(root(id(v))); }\n    void add_component(int v,const\
    \ T& delta) { apply(root(id(v)),delta); }\n    std::optional<Summary> subtree(int\
    \ v,int parent) {\n        const auto [a,b] = markers(id(parent),id(v));\n   \
    \     if (!a) return std::nullopt;\n        std::optional<Summary> answer;\n \
    \       section(a,b,[&](int mid) { answer = stats(mid); });\n        return answer;\n\
    \    }\n    bool add_subtree(int v,int parent,const T& delta) {\n        const\
    \ auto [a,b] = markers(id(parent),id(v));\n        if (!a) return false;\n   \
    \     section(a,b,[&](int mid) { apply(mid,delta); });\n        return true;\n\
    \    }\n    void set(int v,const T& value) {\n        const int u = id(v),p =\
    \ position(u);\n        const auto [a,r] = split(root(u),p);\n        const auto\
    \ [mid,b] = split(r,1);\n        node[mid].value = value;\n        pull(mid);\n\
    \        merge(merge(a,mid),b);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"tests/daily_euler_tour_forest.cpp\"\n#include <cassert>\n#line 4 \"tests/daily_euler_tour_forest.cpp\"\
    \n\nusing namespace eez::daily;\nint main() {\n    using I=long long;\n    std::mt19937\
    \ rng(124756);\n    for(int trial=0;trial<3000;++trial) {\n        const int n=1+rng()%30;\n\
    \        std::vector<I> values(n);\n        std::vector<std::vector<bool>> g(n,std::vector<bool>(n));\n\
    \        for(auto& x:values)x=static_cast<int>(rng()%100)-50;\n        EulerTourForest<I>\
    \ f(values,trial);\n        auto component=[&](int u,int blocked) {\n        \
    \    std::vector<int> todo{u};\n            std::vector<bool> seen(n);seen[u]=true;\n\
    \            for(std::size_t i=0;i<todo.size();++i)for(int v=0;v<n;++v) {\n  \
    \              int x=todo[i];\n                if(x==u&&v==blocked)continue;\n\
    \                if(g[x][v]&&!seen[v]){seen[v]=true;todo.push_back(v);}\n    \
    \        }\n            return todo;\n        };\n        auto sum=[&](const std::vector<int>&\
    \ a) {\n            I x=0;\n            for(int v:a)x+=values[v];\n          \
    \  return x;\n        };\n        for(int q=0;q<133;++q) {\n            const\
    \ int u=rng()%n,v=rng()%n;\n            const I delta=static_cast<int>(rng()%30)-15;\n\
    \            const auto before=component(u,-1);\n            const auto connected=std::find(before.begin(),before.end(),v)!=before.end();\n\
    \            assert(f.connected(u,v)==connected);\n            switch(rng()%8)\
    \ {\n            case 0:\n                assert(f.link(u,v)==!connected);\n \
    \               if(!connected)g[u][v]=g[v][u]=true;\n                break;\n\
    \            case 1:\n                assert(f.cut(u,v)==g[u][v]);\n         \
    \       if(g[u][v])g[u][v]=g[v][u]=false;\n                break;\n          \
    \  case 2:\n                f.add_component(u,delta);\n                for(int\
    \ x:before)values[x]+=delta;\n                break;\n            case 3:\n  \
    \              assert(f.add_subtree(u,v,delta)==g[u][v]);\n                if(g[u][v])for(int\
    \ x:component(u,v))values[x]+=delta;\n                break;\n            case\
    \ 4:\n                f.set(v,delta);values[v]=delta;break;\n            default:\n\
    \                const auto query=f.subtree(u,v);\n                assert(bool(query)==g[u][v]);\n\
    \                if (query) {\n                    const auto side=component(u,v);\n\
    \                    assert(query->sum==sum(side) && query->size==static_cast<int>(side.size()));\n\
    \                }\n            }\n            const auto check=component(u,-1);\n\
    \            const auto got=f.component(u);\n            assert(got.sum==sum(check)\
    \ && got.size==static_cast<int>(check.size()));\n        }\n    }\n    constexpr\
    \ int n=155000;\n    EulerTourForest<I> line(std::vector<I>(n,1),259);\n    for(int\
    \ v=1;v<n;++v)assert(line.link(v-1,v));\n    for(int t=0;t<1300;++t) {\n     \
    \   const int mid=n/2;\n        assert(line.add_subtree(mid,mid-1,1));\n     \
    \   assert(line.subtree(mid,mid-1)->sum==1LL*(n-mid)*(t+2));\n        assert(line.cut(mid-1,mid));\n\
    \        assert(!line.connected(0,n-1));\n        assert(line.component(0).sum==mid\
    \ && line.component(n-1).sum==1LL*(n-mid)*(t+2));\n        assert(line.link(mid,mid-1));\n\
    \    }\n}\n"
  code: "#include \"../daily/tree/EulerTourForest.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nint main() {\n    using I=long long;\n\
    \    std::mt19937 rng(124756);\n    for(int trial=0;trial<3000;++trial) {\n  \
    \      const int n=1+rng()%30;\n        std::vector<I> values(n);\n        std::vector<std::vector<bool>>\
    \ g(n,std::vector<bool>(n));\n        for(auto& x:values)x=static_cast<int>(rng()%100)-50;\n\
    \        EulerTourForest<I> f(values,trial);\n        auto component=[&](int u,int\
    \ blocked) {\n            std::vector<int> todo{u};\n            std::vector<bool>\
    \ seen(n);seen[u]=true;\n            for(std::size_t i=0;i<todo.size();++i)for(int\
    \ v=0;v<n;++v) {\n                int x=todo[i];\n                if(x==u&&v==blocked)continue;\n\
    \                if(g[x][v]&&!seen[v]){seen[v]=true;todo.push_back(v);}\n    \
    \        }\n            return todo;\n        };\n        auto sum=[&](const std::vector<int>&\
    \ a) {\n            I x=0;\n            for(int v:a)x+=values[v];\n          \
    \  return x;\n        };\n        for(int q=0;q<133;++q) {\n            const\
    \ int u=rng()%n,v=rng()%n;\n            const I delta=static_cast<int>(rng()%30)-15;\n\
    \            const auto before=component(u,-1);\n            const auto connected=std::find(before.begin(),before.end(),v)!=before.end();\n\
    \            assert(f.connected(u,v)==connected);\n            switch(rng()%8)\
    \ {\n            case 0:\n                assert(f.link(u,v)==!connected);\n \
    \               if(!connected)g[u][v]=g[v][u]=true;\n                break;\n\
    \            case 1:\n                assert(f.cut(u,v)==g[u][v]);\n         \
    \       if(g[u][v])g[u][v]=g[v][u]=false;\n                break;\n          \
    \  case 2:\n                f.add_component(u,delta);\n                for(int\
    \ x:before)values[x]+=delta;\n                break;\n            case 3:\n  \
    \              assert(f.add_subtree(u,v,delta)==g[u][v]);\n                if(g[u][v])for(int\
    \ x:component(u,v))values[x]+=delta;\n                break;\n            case\
    \ 4:\n                f.set(v,delta);values[v]=delta;break;\n            default:\n\
    \                const auto query=f.subtree(u,v);\n                assert(bool(query)==g[u][v]);\n\
    \                if (query) {\n                    const auto side=component(u,v);\n\
    \                    assert(query->sum==sum(side) && query->size==static_cast<int>(side.size()));\n\
    \                }\n            }\n            const auto check=component(u,-1);\n\
    \            const auto got=f.component(u);\n            assert(got.sum==sum(check)\
    \ && got.size==static_cast<int>(check.size()));\n        }\n    }\n    constexpr\
    \ int n=155000;\n    EulerTourForest<I> line(std::vector<I>(n,1),259);\n    for(int\
    \ v=1;v<n;++v)assert(line.link(v-1,v));\n    for(int t=0;t<1300;++t) {\n     \
    \   const int mid=n/2;\n        assert(line.add_subtree(mid,mid-1,1));\n     \
    \   assert(line.subtree(mid,mid-1)->sum==1LL*(n-mid)*(t+2));\n        assert(line.cut(mid-1,mid));\n\
    \        assert(!line.connected(0,n-1));\n        assert(line.component(0).sum==mid\
    \ && line.component(n-1).sum==1LL*(n-mid)*(t+2));\n        assert(line.link(mid,mid-1));\n\
    \    }\n}\n"
  dependsOn:
  - daily/tree/EulerTourForest.hpp
  isVerificationFile: false
  path: tests/daily_euler_tour_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_euler_tour_forest.cpp
layout: document
redirect_from:
- /library/tests/daily_euler_tour_forest.cpp
- /library/tests/daily_euler_tour_forest.cpp.html
title: tests/daily_euler_tour_forest.cpp
---
