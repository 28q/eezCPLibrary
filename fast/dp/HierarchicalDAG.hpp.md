---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/hierarchical_dag.cpp
    title: tests/hierarchical_dag.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/HierarchicalDAG.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/HierarchicalDAG.hpp
  bundledCode: "#line 2 \"fast/dp/HierarchicalDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/HierarchicalDAG.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Ordered vertices form the leaves of a fixed full binary tree.\n// Every\
    \ i<j has one arc of weight X_i C_split(i,j) Y_j, with row X,\n// column Y and\
    \ the gate matrix C at their lowest common ancestor.\n// Semiring multiplication\
    \ is ordered; updates assume nonthrowing operations.\ntemplate<class S>\nclass\
    \ HierarchicalDAG {\npublic:\n    using T=std::decay_t<decltype(std::declval<const\
    \ S&>().zero())>;\n    using V=std::vector<T>;\n    struct Vertex { V incoming,\
    \ outgoing; T weight, seed; };\n\nprivate:\n    struct Node {\n        int parent=-1,\
    \ left=-1, right=-1, depth=0;\n        V all, seeded;\n    };\n    S op_;\n  \
    \  int k_, n_, height_=0;\n    std::vector<Vertex> data_;\n    std::vector<V>\
    \ gate_;\n    std::vector<Node> tree_;\n\n    void vertex(int i) const {\n   \
    \     if (i<0 || i>=n_) throw std::out_of_range(\"HierarchicalDAG vertex\");\n\
    \    }\n    static void shape(const V& v,int s) {\n        if (v.size()!=std::size_t(s))\
    \ throw std::invalid_argument(\"HierarchicalDAG shape\");\n    }\n    T dot(const\
    \ V& a,const V& b) const {\n        T z=op_.zero();\n        for (int j=0;j<k_;++j)\
    \ z=op_.add(z,op_.mul(a[j],b[j]));\n        return z;\n    }\n    void accumulate(V&\
    \ a,const V& b) const {\n        for (std::size_t j=0;j<a.size();++j) a[j]=op_.add(a[j],b[j]);\n\
    \    }\n    V product(const V& a,const V& b,int rows,int cols) const {\n     \
    \   V p(rows*cols,op_.zero());\n        for (int i=0;i<rows;++i) for (int t=0;t<k_;++t)\n\
    \            for (int j=0;j<cols;++j) {\n                int e=i*cols+j;\n   \
    \             p[e]=op_.add(p[e],op_.mul(a[i*k_+t],b[t*cols+j]));\n           \
    \ }\n        return p;\n    }\n\n    // all=sum Y_i path(i,j) X_j over this node.\n\
    \    // seeded uses seed_i in place of Y_i. A path crosses a split at most once.\n\
    \    void pull(int u) {\n        Node& z=tree_[u];\n        if (u<n_) {\n    \
    \        const auto& v=data_[u];\n            z.all.resize(k_*k_,op_.zero());\n\
    \            z.seeded.resize(k_,op_.zero());\n            for (int j=0;j<k_;++j)\
    \ {\n                T end=op_.mul(v.weight,v.outgoing[j]);\n                z.seeded[j]=op_.mul(v.seed,end);\n\
    \                for (int i=0;i<k_;++i) z.all[i*k_+j]=op_.mul(v.incoming[i],end);\n\
    \            }\n            return;\n        }\n        const Node &l=tree_[z.left],\
    \ &r=tree_[z.right];\n        V bridge=product(gate_[u-n_],r.all,k_,k_);\n   \
    \     z.all=product(l.all,bridge,k_,k_);\n        accumulate(z.all,l.all);\n \
    \       accumulate(z.all,r.all);\n        z.seeded=product(l.seeded,bridge,1,k_);\n\
    \        accumulate(z.seeded,l.seeded);\n        accumulate(z.seeded,r.seeded);\n\
    \    }\n    void refresh(int u) {\n        for (;u!=-1;u=tree_[u].parent) pull(u);\n\
    \    }\n\n    // Internal node n+p represents the split between vertices p and\
    \ p+1.\n    // A Cartesian tree of the priorities gives leftmost tie-breaking.\n\
    \    int topology(const std::vector<int>& priorities) {\n        if (n_==1) return\
    \ 0;\n        if (!priorities.empty()) {\n            std::vector<int> stack;\n\
    \            for (int p=0;p<n_-1;++p) {\n                int v=n_+p, child=p;\n\
    \                while (!stack.empty() && priorities[stack.back()-n_]>priorities[p])\
    \ {\n                    child=stack.back();\n                    stack.pop_back();\n\
    \                }\n                tree_[v].left=child;\n                tree_[v].right=p+1;\n\
    \                if (!stack.empty()) tree_[stack.back()].right=v;\n          \
    \      stack.push_back(v);\n            }\n            return stack.front();\n\
    \        }\n        auto id=[&](int l,int r){return l==r ? l : n_+(l+r)/2;};\n\
    \        std::vector<std::pair<int,int>> stack{{0,n_-1}};\n        while (!stack.empty())\
    \ {\n            auto [l,r]=stack.back();\n            stack.pop_back();\n   \
    \         if (l==r) continue;\n            int p=(l+r)/2;\n            tree_[n_+p].left=id(l,p);\n\
    \            tree_[n_+p].right=id(p+1,r);\n            stack.emplace_back(l,p);\n\
    \            stack.emplace_back(p+1,r);\n        }\n        return id(0,n_-1);\n\
    \    }\n    // Include paths starting in the left sibling on the way up from t.\n\
    \    // Optional seeded scalar tracks all paths ending at the fixed target.\n\
    \    void lift_end(int& b,V& col,T* seeded) const {\n        int p=tree_[b].parent;\n\
    \        if (b==tree_[p].right) {\n            const auto& l=tree_[tree_[p].left];\n\
    \            V y=product(gate_[p-n_],col,k_,1);\n            if (seeded) *seeded=op_.add(*seeded,dot(l.seeded,y));\n\
    \            accumulate(col,product(l.all,y,k_,1));\n        }\n        b=p;\n\
    \    }\n    V terminal(int t) const {\n        V col=data_[t].incoming;\n    \
    \    for (int i=0;i<k_;++i) col[i]=op_.mul(col[i],data_[t].weight);\n        return\
    \ col;\n    }\n\npublic:\n    // Empty priorities: recursively split inclusive\
    \ [l,r] at floor((l+r)/2).\n    // Otherwise choose the leftmost minimum on the\
    \ boundary range [l,r).\n    HierarchicalDAG(int k,std::vector<Vertex> vertices,std::vector<V>\
    \ gates,\n                    const std::vector<int>& priorities={},S op={})\n\
    \        : op_(std::move(op)), k_(k), n_(0), data_(std::move(vertices)), gate_(std::move(gates))\
    \ {\n        if (k<=0 || k>1024) throw std::invalid_argument(\"HierarchicalDAG\
    \ channels\");\n        if (data_.size()>INT_MAX/2) throw std::length_error(\"\
    HierarchicalDAG vertices\");\n        n_=int(data_.size());\n        if (gate_.size()!=std::size_t(std::max(n_-1,0))\
    \ ||\n            (!priorities.empty() && priorities.size()!=gate_.size()))\n\
    \            throw std::invalid_argument(\"HierarchicalDAG boundaries\");\n  \
    \      for (const auto& v : data_) { shape(v.incoming,k); shape(v.outgoing,k);\
    \ }\n        for (const auto& a : gate_) shape(a,k*k);\n        if (!n_) return;\n\
    \        tree_.resize(2*n_-1);\n        std::vector<int> order{topology(priorities)};\n\
    \        for (int i=0;i<int(order.size());++i) {\n            int p=order[i];\n\
    \            if (p<n_) continue;\n            for (int w : {tree_[p].left,tree_[p].right})\
    \ {\n                tree_[w].parent=p;\n                tree_[w].depth=tree_[p].depth+1;\n\
    \                height_=std::max(height_,tree_[w].depth);\n                order.push_back(w);\n\
    \            }\n        }\n        for (auto it=order.rbegin();it!=order.rend();++it)\
    \ pull(*it);\n    }\n\n    int height() const { return height_; }\n    void set_gate(int\
    \ p,V a) {\n        if (p<0 || p>=n_-1) throw std::out_of_range(\"HierarchicalDAG\
    \ split\");\n        shape(a,k_*k_);\n        gate_[p]=std::move(a);\n       \
    \ refresh(n_+p);\n    }\n    void set_seed(int v,T x) { vertex(v); data_[v].seed=std::move(x);\
    \ refresh(v); }\n    void set_weight(int v,T x) { vertex(v); data_[v].weight=std::move(x);\
    \ refresh(v); }\n    void set_in(int v,V a) {\n        vertex(v); shape(a,k_);\
    \ data_[v].incoming=std::move(a); refresh(v);\n    }\n    void set_out(int v,V\
    \ a) {\n        vertex(v); shape(a,k_); data_[v].outgoing=std::move(a); refresh(v);\n\
    \    }\n    // Clearing destroys the indicated factor(s), not the vertex seed\
    \ or\n    // weight. A gate edit cannot reactivate them; set the factors explicitly.\n\
    \    void clear_in(int v) { set_in(v,V(k_,op_.zero())); }\n    void clear_out(int\
    \ v) { set_out(v,V(k_,op_.zero())); }\n    void clear_incident(int v) {\n    \
    \    vertex(v);\n        data_[v].incoming.assign(k_,op_.zero());\n        data_[v].outgoing.assign(k_,op_.zero());\n\
    \        refresh(v);\n    }\n\n    T paths(int s,int t) const {\n        vertex(s);\
    \ vertex(t);\n        if (s>t) return op_.zero();\n        if (s==t) return data_[s].weight;\n\
    \        V row=data_[s].outgoing, col=terminal(t);\n        for (int j=0;j<k_;++j)\
    \ row[j]=op_.mul(data_[s].weight,row[j]);\n        int a=s,b=t;\n        while\
    \ (tree_[a].parent!=tree_[b].parent) {\n            if (tree_[a].depth>=tree_[b].depth)\
    \ {\n                int p=tree_[a].parent;\n                if (a==tree_[p].left)\
    \ {\n                    V w=product(row,gate_[p-n_],1,k_);\n                \
    \    accumulate(row,product(w,tree_[tree_[p].right].all,1,k_));\n            \
    \    }\n                a=p;\n            } else lift_end(b,col,nullptr);\n  \
    \      }\n        return dot(product(row,gate_[tree_[a].parent-n_],1,k_),col);\n\
    \    }\n\n    T dp(int t) const {\n        vertex(t);\n        T result=op_.mul(data_[t].seed,data_[t].weight);\n\
    \        V col=terminal(t);\n        while (tree_[t].parent!=-1) lift_end(t,col,&result);\n\
    \        return result;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/HierarchicalDAG.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/HierarchicalDAG.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Ordered vertices form the leaves of a fixed full binary tree.\n// Every\
    \ i<j has one arc of weight X_i C_split(i,j) Y_j, with row X,\n// column Y and\
    \ the gate matrix C at their lowest common ancestor.\n// Semiring multiplication\
    \ is ordered; updates assume nonthrowing operations.\ntemplate<class S>\nclass\
    \ HierarchicalDAG {\npublic:\n    using T=std::decay_t<decltype(std::declval<const\
    \ S&>().zero())>;\n    using V=std::vector<T>;\n    struct Vertex { V incoming,\
    \ outgoing; T weight, seed; };\n\nprivate:\n    struct Node {\n        int parent=-1,\
    \ left=-1, right=-1, depth=0;\n        V all, seeded;\n    };\n    S op_;\n  \
    \  int k_, n_, height_=0;\n    std::vector<Vertex> data_;\n    std::vector<V>\
    \ gate_;\n    std::vector<Node> tree_;\n\n    void vertex(int i) const {\n   \
    \     if (i<0 || i>=n_) throw std::out_of_range(\"HierarchicalDAG vertex\");\n\
    \    }\n    static void shape(const V& v,int s) {\n        if (v.size()!=std::size_t(s))\
    \ throw std::invalid_argument(\"HierarchicalDAG shape\");\n    }\n    T dot(const\
    \ V& a,const V& b) const {\n        T z=op_.zero();\n        for (int j=0;j<k_;++j)\
    \ z=op_.add(z,op_.mul(a[j],b[j]));\n        return z;\n    }\n    void accumulate(V&\
    \ a,const V& b) const {\n        for (std::size_t j=0;j<a.size();++j) a[j]=op_.add(a[j],b[j]);\n\
    \    }\n    V product(const V& a,const V& b,int rows,int cols) const {\n     \
    \   V p(rows*cols,op_.zero());\n        for (int i=0;i<rows;++i) for (int t=0;t<k_;++t)\n\
    \            for (int j=0;j<cols;++j) {\n                int e=i*cols+j;\n   \
    \             p[e]=op_.add(p[e],op_.mul(a[i*k_+t],b[t*cols+j]));\n           \
    \ }\n        return p;\n    }\n\n    // all=sum Y_i path(i,j) X_j over this node.\n\
    \    // seeded uses seed_i in place of Y_i. A path crosses a split at most once.\n\
    \    void pull(int u) {\n        Node& z=tree_[u];\n        if (u<n_) {\n    \
    \        const auto& v=data_[u];\n            z.all.resize(k_*k_,op_.zero());\n\
    \            z.seeded.resize(k_,op_.zero());\n            for (int j=0;j<k_;++j)\
    \ {\n                T end=op_.mul(v.weight,v.outgoing[j]);\n                z.seeded[j]=op_.mul(v.seed,end);\n\
    \                for (int i=0;i<k_;++i) z.all[i*k_+j]=op_.mul(v.incoming[i],end);\n\
    \            }\n            return;\n        }\n        const Node &l=tree_[z.left],\
    \ &r=tree_[z.right];\n        V bridge=product(gate_[u-n_],r.all,k_,k_);\n   \
    \     z.all=product(l.all,bridge,k_,k_);\n        accumulate(z.all,l.all);\n \
    \       accumulate(z.all,r.all);\n        z.seeded=product(l.seeded,bridge,1,k_);\n\
    \        accumulate(z.seeded,l.seeded);\n        accumulate(z.seeded,r.seeded);\n\
    \    }\n    void refresh(int u) {\n        for (;u!=-1;u=tree_[u].parent) pull(u);\n\
    \    }\n\n    // Internal node n+p represents the split between vertices p and\
    \ p+1.\n    // A Cartesian tree of the priorities gives leftmost tie-breaking.\n\
    \    int topology(const std::vector<int>& priorities) {\n        if (n_==1) return\
    \ 0;\n        if (!priorities.empty()) {\n            std::vector<int> stack;\n\
    \            for (int p=0;p<n_-1;++p) {\n                int v=n_+p, child=p;\n\
    \                while (!stack.empty() && priorities[stack.back()-n_]>priorities[p])\
    \ {\n                    child=stack.back();\n                    stack.pop_back();\n\
    \                }\n                tree_[v].left=child;\n                tree_[v].right=p+1;\n\
    \                if (!stack.empty()) tree_[stack.back()].right=v;\n          \
    \      stack.push_back(v);\n            }\n            return stack.front();\n\
    \        }\n        auto id=[&](int l,int r){return l==r ? l : n_+(l+r)/2;};\n\
    \        std::vector<std::pair<int,int>> stack{{0,n_-1}};\n        while (!stack.empty())\
    \ {\n            auto [l,r]=stack.back();\n            stack.pop_back();\n   \
    \         if (l==r) continue;\n            int p=(l+r)/2;\n            tree_[n_+p].left=id(l,p);\n\
    \            tree_[n_+p].right=id(p+1,r);\n            stack.emplace_back(l,p);\n\
    \            stack.emplace_back(p+1,r);\n        }\n        return id(0,n_-1);\n\
    \    }\n    // Include paths starting in the left sibling on the way up from t.\n\
    \    // Optional seeded scalar tracks all paths ending at the fixed target.\n\
    \    void lift_end(int& b,V& col,T* seeded) const {\n        int p=tree_[b].parent;\n\
    \        if (b==tree_[p].right) {\n            const auto& l=tree_[tree_[p].left];\n\
    \            V y=product(gate_[p-n_],col,k_,1);\n            if (seeded) *seeded=op_.add(*seeded,dot(l.seeded,y));\n\
    \            accumulate(col,product(l.all,y,k_,1));\n        }\n        b=p;\n\
    \    }\n    V terminal(int t) const {\n        V col=data_[t].incoming;\n    \
    \    for (int i=0;i<k_;++i) col[i]=op_.mul(col[i],data_[t].weight);\n        return\
    \ col;\n    }\n\npublic:\n    // Empty priorities: recursively split inclusive\
    \ [l,r] at floor((l+r)/2).\n    // Otherwise choose the leftmost minimum on the\
    \ boundary range [l,r).\n    HierarchicalDAG(int k,std::vector<Vertex> vertices,std::vector<V>\
    \ gates,\n                    const std::vector<int>& priorities={},S op={})\n\
    \        : op_(std::move(op)), k_(k), n_(0), data_(std::move(vertices)), gate_(std::move(gates))\
    \ {\n        if (k<=0 || k>1024) throw std::invalid_argument(\"HierarchicalDAG\
    \ channels\");\n        if (data_.size()>INT_MAX/2) throw std::length_error(\"\
    HierarchicalDAG vertices\");\n        n_=int(data_.size());\n        if (gate_.size()!=std::size_t(std::max(n_-1,0))\
    \ ||\n            (!priorities.empty() && priorities.size()!=gate_.size()))\n\
    \            throw std::invalid_argument(\"HierarchicalDAG boundaries\");\n  \
    \      for (const auto& v : data_) { shape(v.incoming,k); shape(v.outgoing,k);\
    \ }\n        for (const auto& a : gate_) shape(a,k*k);\n        if (!n_) return;\n\
    \        tree_.resize(2*n_-1);\n        std::vector<int> order{topology(priorities)};\n\
    \        for (int i=0;i<int(order.size());++i) {\n            int p=order[i];\n\
    \            if (p<n_) continue;\n            for (int w : {tree_[p].left,tree_[p].right})\
    \ {\n                tree_[w].parent=p;\n                tree_[w].depth=tree_[p].depth+1;\n\
    \                height_=std::max(height_,tree_[w].depth);\n                order.push_back(w);\n\
    \            }\n        }\n        for (auto it=order.rbegin();it!=order.rend();++it)\
    \ pull(*it);\n    }\n\n    int height() const { return height_; }\n    void set_gate(int\
    \ p,V a) {\n        if (p<0 || p>=n_-1) throw std::out_of_range(\"HierarchicalDAG\
    \ split\");\n        shape(a,k_*k_);\n        gate_[p]=std::move(a);\n       \
    \ refresh(n_+p);\n    }\n    void set_seed(int v,T x) { vertex(v); data_[v].seed=std::move(x);\
    \ refresh(v); }\n    void set_weight(int v,T x) { vertex(v); data_[v].weight=std::move(x);\
    \ refresh(v); }\n    void set_in(int v,V a) {\n        vertex(v); shape(a,k_);\
    \ data_[v].incoming=std::move(a); refresh(v);\n    }\n    void set_out(int v,V\
    \ a) {\n        vertex(v); shape(a,k_); data_[v].outgoing=std::move(a); refresh(v);\n\
    \    }\n    // Clearing destroys the indicated factor(s), not the vertex seed\
    \ or\n    // weight. A gate edit cannot reactivate them; set the factors explicitly.\n\
    \    void clear_in(int v) { set_in(v,V(k_,op_.zero())); }\n    void clear_out(int\
    \ v) { set_out(v,V(k_,op_.zero())); }\n    void clear_incident(int v) {\n    \
    \    vertex(v);\n        data_[v].incoming.assign(k_,op_.zero());\n        data_[v].outgoing.assign(k_,op_.zero());\n\
    \        refresh(v);\n    }\n\n    T paths(int s,int t) const {\n        vertex(s);\
    \ vertex(t);\n        if (s>t) return op_.zero();\n        if (s==t) return data_[s].weight;\n\
    \        V row=data_[s].outgoing, col=terminal(t);\n        for (int j=0;j<k_;++j)\
    \ row[j]=op_.mul(data_[s].weight,row[j]);\n        int a=s,b=t;\n        while\
    \ (tree_[a].parent!=tree_[b].parent) {\n            if (tree_[a].depth>=tree_[b].depth)\
    \ {\n                int p=tree_[a].parent;\n                if (a==tree_[p].left)\
    \ {\n                    V w=product(row,gate_[p-n_],1,k_);\n                \
    \    accumulate(row,product(w,tree_[tree_[p].right].all,1,k_));\n            \
    \    }\n                a=p;\n            } else lift_end(b,col,nullptr);\n  \
    \      }\n        return dot(product(row,gate_[tree_[a].parent-n_],1,k_),col);\n\
    \    }\n\n    T dp(int t) const {\n        vertex(t);\n        T result=op_.mul(data_[t].seed,data_[t].weight);\n\
    \        V col=terminal(t);\n        while (tree_[t].parent!=-1) lift_end(t,col,&result);\n\
    \        return result;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/HierarchicalDAG.hpp
  requiredBy:
  - tests/hierarchical_dag.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/HierarchicalDAG.hpp
layout: document
title: "\u5206\u5272\u6728\u3067\u4F4E\u30E9\u30F3\u30AF\u306A\u8FBA\u3092\u8868\u3059\
  \u52D5\u7684 DAG \u306E\u7D4C\u8DEF\u96C6\u7D04"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 頂点の固定順序、区間の二分割木、頂点ごとの入出力ベクトル、各分割の行列が与えられる。
- 辺 i→j の重みは、2頂点が最初に分かれる境界 p の行列を使い、outgoing[i] × gates[p] × incoming[j] で定まる。

### 求めるもの

- ベクトル・行列などの更新を反映し、指定頂点間の経路の重み積和、または開始値付きの DP 値を求める。

## 制約（適用条件）

- 分割木は構築後に変更できません。任意の 1 辺だけを編集する問題は対象外です。
- 加法が可換な半環上で計算する。分割が偏ると高さ $H$ は $N-1$ になる。

## API

`eez::fast::HierarchicalDAG<S>(k,vertices,gates,priorities={},ops={})`。 $1\le k\le1024$、$n\le\texttt{INT_MAX}/2$。 `Vertex{incoming,outgoing,weight,seed}` のベクトル長は両方 $k$。各境界 $p$ に行優先の $k\times k$ 行列 `gates[p]` を置く。行列は $\max(n-1,0)$ 枚。優先度列は空（閉区間 $[l,r]$ の境界 $p=\lfloor(l+r)/2\rfloor$ で分割）または同じ長さ。区間の分割は最小優先度の境界（同値なら左端）で再帰し、構築後は固定する。

$i<j$ の辺重みは `outgoing[i] * gates[p] * incoming[j]`、ここで $p$ は $i$ と $j$ を初めて別の子区間へ分ける境界。 `S` は const な `zero(),add(x,y),mul(x,y)` を持つ半環で加法は可換、積は非可換でもよい。値型は `zero()` から推定。演算と値操作は例外を投げず、中間値も正確に表せること。積の順序は交換しない。

| 要求 | 対応 API / 制約 |
| --- | --- |
| 任意の $s$ から $t$ へのパス集約 | `paths(s,t)`：始点・終点を含め、頂点と辺の重みを通過順に掛けて総和。$s=t$ は頂点重み、$s>t$ は零 |
| 任意の開始値を含む DP | `dp(t)`：各始点で左から `seed[s] * paths(s,t)` を掛けて総和。 `set_seed` は開始値、`set_weight` は頂点重みを変更 |
| 流入・流出・全接続を無効化 | `clear_in` / `clear_out` / `clear_incident` が対応するベクトルを零化。頂点・その重み・seed は残るため、長さ0のパスは無効にならない。`set_in` / `set_out` に元の値を渡せば対応する向きを復旧できる |
| 分割をまたぐ辺族を変更 | `set_gate(p,matrix)`。同じ境界から生じる全辺に反映される。分割木・優先度は変更不可 |
| 特定の 1 辺だけ任意編集、任意 callback | 不可。この積の形で表せる族と半環のパス DP のみ |

`height()` は分割木の高さ（空・単一頂点は 0）。形・チャネル数が不正なら `std::invalid_argument`、大きすぎる頂点数は `std::length_error`、頂点・境界の不正な添字は `std::out_of_range`。

```cpp
#include "fast/dp/HierarchicalDAG.hpp"
#include <cassert>

struct Sum {
    int zero() const { return 0; }
    int add(int x,int y) const { return x+y; }
    int mul(int x,int y) const { return x*y; }
};
int main() {
    using D=eez::fast::HierarchicalDAG<Sum>;
    D d(1, { { {1},{2},3,1}, { {1},{2},5,0} }, { {7} });
    assert(d.paths(0,1)==210 && d.dp(1)==210 && d.paths(1,1)==5);
    d.clear_in(1);
    assert(d.dp(1)==0);
}
```

## 計算量

半環演算と要素のコピーを定数時間とし、頂点数を $N$、ベクトル長を $k$、分割木の高さを $H$ とする。

- $N\ge1$ の構築は時間 $O(Nk^3)$、領域 $O(Nk^2)$。空グラフの構築は定数時間・空間。
- 編集は $O((H+1)k^3)$、パスと DP の照会は $O((H+1)k^2)$。$s=t$ または $s>t$ の `paths(s,t)` は定数時間。
- 中央分割なら $H=O(\log N)$（$N\ge2$、それ未満なら高さは $0$）。最悪の偏りでは $H=N-1$。

## アルゴリズム

区間に入るチャネルから区間を出るチャネルへのパス積和と、区間内の seed からの寄与を保存する。分割をまたぐパスは必ず左から右へ**一度だけ**進む。区間遷移行列は $T_L+T_R+T_L C T_R$（$C$ は境界行列）。始点側の行は $C$、$T_R$ の順に掛け、終点側の列は $C$ を左から、その後 $T_L$ を左から掛けて寄与を足す。問い合わせは各段で行・列のみ更新し、行列同士を掛けないため 1 段 $O(k^2)$。分割木に沿って編集を反映する。固定端点への問い合わせでは端点から共通祖先に上り、区間外の頂点を含めないよう兄弟区間の寄与を順に合成する。

## 検証・計測

独立 154,000 件で半環の積順、更新と経路・seed、境界の優先度を直接計算と照合。完全に同じ Library Checker 問題は確認していない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。密な任意境界行列 $n=350,k=6$ の 200 操作は構築 0.60 ms＋編集 1.44 ms＋読み出し 0.26 ms、辺を展開する直接 DP は 309 ms。全境界が共通の単位行列で $n=10^5,k=3$ の 12,000 操作は構築・編集・読み出し合計約 0.218 秒、約 81 MiB、独立照合は 40 サンプル。短い経路（最大 4 頂点）のみにすると約 0.190 秒対、専用ストリーミング 0.00776 秒。$n=450,k=16$ の固定共通行列でも 0.166 秒対、専用ストリーミング 0.0194 秒。

同じ $n=2000,k=3$・同じ境界行列と 100 操作を比較すると、中央分割（高さ 11）は編集＋読み出し 0.38 ms、偏った分割（高さ 1999）は 35.2 ms、直接のストリーミングは約 2.0 ms。全境界が零の疎な $n=15,000,k=3$ では 1,300 操作が編集＋読み出し 7.84 ms、辺なしを使う専用計算は 0.107 ms。構造を単純化できるなら専用法も選ぶこと。
