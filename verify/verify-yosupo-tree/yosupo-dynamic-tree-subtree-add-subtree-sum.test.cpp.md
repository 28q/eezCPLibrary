---
data:
  _extendedDependsOn:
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
    PROBLEM: https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum
    links:
    - https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum\"\
    \n#line 2 \"fast/tree/TourForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html\n\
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
    \        return true;\n    }\n};\n} // namespace eez::fast\n#line 3 \"verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp\"\
    \n#include <iostream>\nstruct Add {\n using value_type=long long;using action_type=long\
    \ long;\n long long identity()const{return 0;} long long combine(long long a,long\
    \ long b)const{return a+b;}\n long long apply(long long d,long long a,int s)const{return\
    \ a+d*s;}\n long long compose(long long a,long long b)const{return a+b;}\n};\n\
    int main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n int n,q; if(!(std::cin>>n>>q))return\
    \ 0;\n std::vector<long long> a(n);for(auto& x:a)std::cin>>x;\n eez::fast::TourForest<Add>\
    \ f(a,{});\n for(int i=1,u,v;i<n;++i){std::cin>>u>>v;f.link(u,v);}\n for(int i=0,t,u,v;i<q;++i){\n\
    \  std::cin>>t>>u>>v;\n  if(t==0){int w,x; std::cin>>w>>x; f.cut(u,v); f.link(w,x);}\n\
    \  else if(t==1){long long d; std::cin>>d; f.apply_side(u,v,d);}\n  else std::cout<<*f.fold_side(u,v)<<'\\\
    n';\n }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum\"\
    \n#include \"../../fast/tree/TourForest.hpp\"\n#include <iostream>\nstruct Add\
    \ {\n using value_type=long long;using action_type=long long;\n long long identity()const{return\
    \ 0;} long long combine(long long a,long long b)const{return a+b;}\n long long\
    \ apply(long long d,long long a,int s)const{return a+d*s;}\n long long compose(long\
    \ long a,long long b)const{return a+b;}\n};\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n\
    \ int n,q; if(!(std::cin>>n>>q))return 0;\n std::vector<long long> a(n);for(auto&\
    \ x:a)std::cin>>x;\n eez::fast::TourForest<Add> f(a,{});\n for(int i=1,u,v;i<n;++i){std::cin>>u>>v;f.link(u,v);}\n\
    \ for(int i=0,t,u,v;i<q;++i){\n  std::cin>>t>>u>>v;\n  if(t==0){int w,x; std::cin>>w>>x;\
    \ f.cut(u,v); f.link(w,x);}\n  else if(t==1){long long d; std::cin>>d; f.apply_side(u,v,d);}\n\
    \  else std::cout<<*f.fold_side(u,v)<<'\\n';\n }\n}\n"
  dependsOn:
  - fast/tree/TourForest.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp
---
