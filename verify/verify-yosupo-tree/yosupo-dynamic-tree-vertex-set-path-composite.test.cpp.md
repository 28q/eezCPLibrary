---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/tree/PathActionForest.hpp
    title: "\u52D5\u7684\u68EE\u306E\u30D1\u30B9\u3078\u306E\u4F4D\u7F6E\u4F9D\u5B58\
      \u4F5C\u7528\u30FB\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite
    links:
    - https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite\"\
    \n#line 2 \"fast/tree/PathActionForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/PathActionForest.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Link-cut\
    \ forest. Both endpoints are included. A tag's position 0 is always\n// the first\
    \ vertex u of the exposed u -> v path, even after arbitrary reroots.\ntemplate<class\
    \ Ops>\nclass PathActionForest {\npublic:\n    using T = typename Ops::value_type;\n\
    \    using Tag = typename Ops::tag_type;\n\nprivate:\n    struct Node {\n    \
    \    int parent = -1, child[2] = {-1,-1}, count = 1;\n        int first,last;\n\
    \        bool flip = false;\n        T value,forward,backward;\n        std::optional<Tag>\
    \ lazy;\n        Node(int id, const T& x) : first(id), last(id), value(x), forward(x),\
    \ backward(x) {}\n    };\n    std::vector<Node> t_;\n    std::vector<int> stack_;\n\
    \    Ops op_;\n\n    void check(int x) const {\n        if (x < 0 || x >= size())\
    \ throw std::out_of_range(\"PathActionForest vertex\");\n    }\n    int count(int\
    \ x) const { return x < 0 ? 0 : t_[x].count; }\n    bool root(int x) const {\n\
    \        int p = t_[x].parent;\n        return p < 0 || (t_[p].child[0] != x &&\
    \ t_[p].child[1] != x);\n    }\n    void pull(int x) {\n        Node& v = t_[x];\n\
    \        int l = v.child[0], r = v.child[1];\n        v.count = 1+count(l)+count(r);\n\
    \        v.first = l < 0 ? x : t_[l].first;\n        v.last = r < 0 ? x : t_[r].last;\n\
    \        v.forward = v.backward = v.value;\n        if (l >= 0) {\n          \
    \  v.forward = op_.combine(t_[l].forward,v.forward);\n            v.backward =\
    \ op_.combine(v.backward,t_[l].backward);\n        }\n        if (r >= 0) {\n\
    \            v.forward = op_.combine(v.forward,t_[r].forward);\n            v.backward\
    \ = op_.combine(t_[r].backward,v.backward);\n        }\n    }\n    void reverse(int\
    \ x) {\n        Node& v = t_[x];\n        if (v.count == 1) return;\n        std::swap(v.child[0],v.child[1]);\n\
    \        std::swap(v.first,v.last);\n        std::swap(v.forward,v.backward);\n\
    \        if (v.lazy) v.lazy = op_.reversed(*v.lazy,v.count);\n        v.flip =\
    \ !v.flip;\n    }\n    void stamp(int x, const Tag& tag) {\n        Node& v =\
    \ t_[x];\n        if (v.count == 1) {\n            v.value = v.forward = v.backward\
    \ = op_.apply(tag,v.value,1);\n            return;\n        }\n        v.forward\
    \ = op_.apply(tag,v.forward,v.count);\n        v.backward = op_.apply(op_.reversed(tag,v.count),v.backward,v.count);\n\
    \        v.value = op_.apply(op_.shifted(tag,count(v.child[0])),v.value,1);\n\
    \        if (v.lazy) v.lazy = op_.compose(tag,*v.lazy);\n        else v.lazy =\
    \ tag;\n    }\n    void push(int x) {\n        Node& v = t_[x];\n        int l\
    \ = v.child[0], r = v.child[1];\n        if (v.flip) {\n            if (l >= 0)\
    \ reverse(l);\n            if (r >= 0) reverse(r);\n            v.flip = false;\n\
    \        }\n        if (v.lazy) {\n            if (l >= 0) stamp(l,*v.lazy);\n\
    \            if (r >= 0) stamp(r,op_.shifted(*v.lazy,count(l)+1));\n         \
    \   v.lazy.reset();\n        }\n    }\n    void rotate(int x) {\n        int y\
    \ = t_[x].parent, z = t_[y].parent, d = t_[y].child[1] == x;\n        if (!root(y))\
    \ t_[z].child[t_[z].child[1] == y] = x;\n        t_[x].parent = z;\n        int\
    \ b = t_[x].child[1-d];\n        t_[y].child[d] = b;\n        if (b >= 0) t_[b].parent\
    \ = y;\n        t_[x].child[1-d] = y;\n        t_[y].parent = x;\n        pull(y);\n\
    \        pull(x);\n    }\n    void splay(int x) {\n        stack_.clear();\n \
    \       for (int p=x;; p=t_[p].parent) {\n            stack_.push_back(p);\n \
    \           if (root(p)) break;\n        }\n        while (!stack_.empty()) {\n\
    \            push(stack_.back());\n            stack_.pop_back();\n        }\n\
    \        while (!root(x)) {\n            int y = t_[x].parent;\n            if\
    \ (!root(y)) {\n                int z = t_[y].parent;\n                rotate((t_[z].child[1]==y)\
    \ == (t_[y].child[1]==x) ? y : x);\n            }\n            rotate(x);\n  \
    \      }\n    }\n    void access(int x) {\n        int last = -1;\n        for\
    \ (int y=x; y>=0; y=t_[y].parent) {\n            splay(y);\n            // The\
    \ detached suffix keeps y as its path parent.\n            t_[y].child[1] = last;\n\
    \            pull(y);\n            last = y;\n        }\n        splay(x);\n \
    \   }\n    bool expose(int u, int v) {\n        check(u);\n        check(v);\n\
    \        access(u);\n        reverse(u);\n        access(v);\n        return t_[v].first\
    \ == u;\n    }\n    void path(int u, int v) {\n        if (!expose(u,v)) throw\
    \ std::invalid_argument(\"PathActionForest disconnected\");\n    }\n\npublic:\n\
    \    PathActionForest(std::vector<T> values, Ops op) : op_(std::move(op)) {\n\
    \        if (values.size() > INT_MAX) throw std::length_error(\"PathActionForest\
    \ size\");\n        t_.reserve(values.size());\n        stack_.reserve(values.size());\n\
    \        for (int i=0; i<int(values.size()); ++i) t_.emplace_back(i,values[i]);\n\
    \    }\n    int size() const { return int(t_.size()); }\n    bool connected(int\
    \ u, int v) { return expose(u,v); }\n    bool link(int u, int v) {\n        if\
    \ (expose(u,v)) return false;\n        t_[u].parent = v;\n        return true;\n\
    \    }\n    bool cut(int u, int v) {\n        if (!expose(u,v) || t_[v].count\
    \ != 2) return false;\n        t_[v].child[0] = -1;\n        t_[u].parent = -1;\n\
    \        pull(v);\n        return true;\n    }\n    void set(int v, const T& value)\
    \ {\n        check(v);\n        access(v);\n        t_[v].value = value;\n   \
    \     pull(v);\n    }\n    T get(int v) {\n        check(v);\n        access(v);\n\
    \        return t_[v].value;\n    }\n    int length(int u, int v) { path(u,v);\
    \ return t_[v].count; }\n    T fold(int u, int v) { path(u,v); return t_[v].forward;\
    \ }\n    void apply(int u, int v, const Tag& tag) { path(u,v); stamp(v,tag); }\n\
    \    int kth(int u, int v, int k) {\n        path(u,v);\n        if (k < 0 ||\
    \ k >= t_[v].count) throw std::out_of_range(\"PathActionForest rank\");\n    \
    \    for (int x=v;;) {\n            push(x);\n            int m = count(t_[x].child[0]);\n\
    \            if (k == m) {\n                splay(x);\n                return\
    \ x;\n            }\n            x = t_[x].child[k>m];\n            if (k > m)\
    \ k -= m+1;\n        }\n    }\n    // pred(identity()) must hold and true prefixes\
    \ must form an initial interval.\n    template<class Predicate>\n    int first_failure(int\
    \ u, int v, Predicate pred) {\n        path(u,v);\n        T prefix = op_.identity();\n\
    \        if (!pred(prefix)) throw std::invalid_argument(\"PathActionForest predicate\"\
    );\n        if (pred(t_[v].forward)) return -1;\n        for (int x=v;;) {\n \
    \           push(x);\n            int l = t_[x].child[0];\n            if (l >=\
    \ 0) {\n                auto y = op_.combine(prefix,t_[l].forward);\n        \
    \        if (!pred(y)) {\n                    x = l;\n                    continue;\n\
    \                }\n                prefix = std::move(y);\n            }\n  \
    \          prefix = op_.combine(prefix,t_[x].value);\n            if (!pred(prefix))\
    \ {\n                splay(x);\n                return x;\n            }\n   \
    \         x = t_[x].child[1];\n            if (x < 0) throw std::invalid_argument(\"\
    PathActionForest predicate\");\n        }\n    }\n};\n\n} // namespace eez::fast\n\
    #line 3 \"verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp\"\
    \n#include <iostream>\nconstexpr long long mod=998244353;\nstruct Ops{\n struct\
    \ value_type{long long a,b;}; using tag_type=int;\n value_type identity()const{return\
    \ {1,0};}\n value_type combine(value_type a,value_type b)const{return {b.a*a.a%mod,(b.a*a.b+b.b)%mod};}\n\
    \ value_type apply(int,value_type a,int)const{return a;}\n int compose(int,int)const{return\
    \ 0;}int shifted(int,int)const{return 0;}int reversed(int,int)const{return 0;}\n\
    };\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int n,q;if(!(std::cin>>n>>q))return\
    \ 0;\n std::vector<Ops::value_type> p(n);\n for(auto& [a,b]:p)std::cin>>a>>b;\n\
    \ eez::fast::PathActionForest<Ops> f(std::move(p),{});\n for(int i=1,u,v;i<n;++i){std::cin>>u>>v;f.link(u,v);}\n\
    \ for(int t,u,v;q--;){std::cin>>t>>u;\n  if(t==0){int x,y;std::cin>>v>>x>>y;f.cut(u,v);f.link(x,y);}\n\
    \  if(t==1){\n   long long a,b;std::cin>>a>>b;f.set(u,{a,b});\n  }\n  if(t==2){std::cin>>v;\n\
    \   long long x;std::cin>>x;auto [a,b]=f.fold(u,v);std::cout<<(a*x+b)%mod<<'\\\
    n';\n  }\n }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite\"\
    \n#include \"../../fast/tree/PathActionForest.hpp\"\n#include <iostream>\nconstexpr\
    \ long long mod=998244353;\nstruct Ops{\n struct value_type{long long a,b;}; using\
    \ tag_type=int;\n value_type identity()const{return {1,0};}\n value_type combine(value_type\
    \ a,value_type b)const{return {b.a*a.a%mod,(b.a*a.b+b.b)%mod};}\n value_type apply(int,value_type\
    \ a,int)const{return a;}\n int compose(int,int)const{return 0;}int shifted(int,int)const{return\
    \ 0;}int reversed(int,int)const{return 0;}\n};\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,q;if(!(std::cin>>n>>q))return 0;\n std::vector<Ops::value_type> p(n);\n for(auto&\
    \ [a,b]:p)std::cin>>a>>b;\n eez::fast::PathActionForest<Ops> f(std::move(p),{});\n\
    \ for(int i=1,u,v;i<n;++i){std::cin>>u>>v;f.link(u,v);}\n for(int t,u,v;q--;){std::cin>>t>>u;\n\
    \  if(t==0){int x,y;std::cin>>v>>x>>y;f.cut(u,v);f.link(x,y);}\n  if(t==1){\n\
    \   long long a,b;std::cin>>a>>b;f.set(u,{a,b});\n  }\n  if(t==2){std::cin>>v;\n\
    \   long long x;std::cin>>x;auto [a,b]=f.fold(u,v);std::cout<<(a*x+b)%mod<<'\\\
    n';\n  }\n }\n}\n"
  dependsOn:
  - fast/tree/PathActionForest.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp
---
