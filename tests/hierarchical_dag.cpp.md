---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/HierarchicalDAG.hpp
    title: "\u5206\u5272\u6728\u3067\u4F4E\u30E9\u30F3\u30AF\u306A\u8FBA\u3092\u8868\
      \u3059\u52D5\u7684 DAG \u306E\u7D4C\u8DEF\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \        return result;\n    }\n};\n\n} // namespace eez::fast\n#line 3 \"tests/hierarchical_dag.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <iostream>\n#include <random>\n\
    #line 9 \"tests/hierarchical_dag.cpp\"\nstruct Mat{\n struct T{std::array<int,4>a;T()=delete;explicit\
    \ T(std::array<int,4>b):a(b){}};\n T zero()const{return T({0,0,0,0});}\n T add(const\
    \ T&x,const T&y)const{T z=zero();for(int i=0;i<4;++i)z.a[i]=(x.a[i]+y.a[i])%7;return\
    \ z;}\n T mul(const T&x,const T&y)const{T z=zero();for(int i=0;i<2;++i)for(int\
    \ j=0;j<2;++j)for(int k=0;k<2;++k)z.a[i*2+j]=(z.a[i*2+j]+x.a[i*2+k]*y.a[k*2+j])%7;return\
    \ z;}\n T sample(std::mt19937&g)const{auto z=zero();for(int&i:z.a)i=g()%7;return\
    \ z;}\n bool eq(T x,T y)const{return x.a==y.a;}\n};\nstruct Max{\n using T=int;int\
    \ minus=-10000000;\n T zero()const{return minus;}T add(T x,T y)const{return std::max(x,y);}T\
    \ mul(T x,T y)const{return x==minus||y==minus?minus:x+y;}\n T sample(std::mt19937&g)const{int\
    \ x=g()%20;return x==0?minus:x-10;}\n bool eq(T x,T y)const{return x==y;}\n};\n\
    template<class S>void tests(std::mt19937&g,S op,int runs){\n using D=eez::fast::HierarchicalDAG<S>;using\
    \ V=typename D::Vertex;using T=decltype(op.zero());\n for(int trial=0;trial<runs;++trial){\n\
    \  int n=1+g()%23,k=1+g()%4;\n  auto gen=[&](int a){std::vector<T>x;while(a--)x.push_back(op.sample(g));return\
    \ x;};\n  std::vector<V> v;for(int i=0;i<n;++i)v.push_back({gen(k),gen(k),op.sample(g),op.sample(g)});\n\
    \  std::vector<std::vector<T>> a;for(int i=1;i<n;++i)a.push_back(gen(k*k));\n\
    \  std::vector<int> pr,rank(n-1);if(trial%2)for(int i=1;i<n;++i)pr.push_back(int(g()%7)-3);\n\
    \  auto build=[&](auto&&self,int l,int r,int depth)->int{\n   if(l==r)return depth;\n\
    \   int p=(l+r)/2;\n   if(!pr.empty())p=std::min_element(pr.begin()+l,pr.begin()+r)-pr.begin();\n\
    \   rank[p]=depth;\n   return std::max(self(self,l,p,depth+1),self(self,p+1,r,depth+1));\n\
    \  };\n  D d(k,v,a,pr,op);assert(d.height()==build(build,0,n-1,0));\n  auto calc=[&](int\
    \ s,int t,bool seed){\n   if(s>t)return op.zero();\n   std::vector<T>x(n,op.zero());\n\
    \   for(int i=s;i<=t;++i){\n    if(seed)x[i]=op.add(x[i],v[i].seed);else if(i==s)x[i]=v[s].weight;\n\
    \    if(seed||i!=s)x[i]=op.mul(x[i],v[i].weight);\n    for(int j=i+1;j<=t;++j){\n\
    \     int p=std::min_element(rank.begin()+i,rank.begin()+j)-rank.begin();\n  \
    \   T e=op.zero();for(int c=0;c<k;++c)for(int f=0;f<k;++f)e=op.add(e,op.mul(op.mul(v[i].outgoing[c],a[p][c*k+f]),v[j].incoming[f]));\n\
    \     x[j]=op.add(x[j],op.mul(x[i],e));\n    }\n   }\n   return x[t];\n  };\n\
    \  for(int i=0;i<110;++i){\n   int w=g()%n,p=n>1?g()%(n-1):0;\n   switch(g()%9){\n\
    \    case 0:v[w].incoming=gen(k);d.set_in(w,v[w].incoming);break;\n    case 1:v[w].outgoing=gen(k);d.set_out(w,v[w].outgoing);break;\n\
    \    case 2:v[w].weight=op.sample(g);d.set_weight(w,v[w].weight);break;\n    case\
    \ 3:v[w].seed=op.sample(g);d.set_seed(w,v[w].seed);break;\n    case 4:if(n>1){a[p]=gen(k*k);d.set_gate(p,a[p]);}break;\n\
    \    case 5:v[w].incoming.assign(k,op.zero());d.clear_in(w);break;\n    case 6:v[w].outgoing.assign(k,op.zero());d.clear_out(w);break;\n\
    \    case 7:v[w].incoming.assign(k,op.zero());v[w].outgoing.assign(k,op.zero());d.clear_incident(w);break;\n\
    \    default:break;\n   }\n   int s=g()%n,t=g()%n;assert(op.eq(d.paths(s,t),calc(s,t,false)));assert(op.eq(d.dp(t),calc(0,t,true)));\n\
    \  }\n }\n}\nvoid errors(){using D=eez::fast::HierarchicalDAG<Max>; D e(1,{},{});\
    \ assert(e.height()==0); auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const\
    \ E&) {}}; fail.operator()<std::out_of_range>([&]{e.dp(0);}); fail.operator()<std::invalid_argument>([]{D\
    \ d(0,{},{});}); fail.operator()<std::invalid_argument>([]{D d(1025,{},{});});\
    \ D d(1,{{{0},{0},1,2},{{0},{0},3,4}},{{5}}); assert(d.paths(0,1)==9); d.clear_in(1);\
    \ assert(d.paths(0,1)==Max{}.zero()); d.set_in(1,{0});assert(d.paths(0,1)==9);\
    \ fail.operator()<std::out_of_range>([&]{d.set_gate(1,{0});}); fail.operator()<std::invalid_argument>([&]{d.set_gate(0,{});});\
    \ fail.operator()<std::invalid_argument>([&]{d.set_out(1,{0,0});}); fail.operator()<std::out_of_range>([&]{d.clear_incident(-1);});\
    \ assert(d.paths(0,1)==9);}\nint main(){errors();\n std::mt19937 g(785453);tests(g,Mat{},850);tests(g,Max{},550);\n\
    \ using D=eez::fast::HierarchicalDAG<Max>;int n=100000;\n std::vector<D::Vertex>\
    \ v(n,D::Vertex{{0},{0},0,-10000000});v[0].seed=0;\n std::vector<std::vector<int>>\
    \ a(n-1,std::vector<int>{1});std::vector<int> p(n-1);\n D d(1,v,a,p,Max{});\n\
    \ assert(d.height()==n-1&&d.dp(n-1)==n-1&&d.paths(0,n-1)==n-1);\n d.clear_incident(n/2);assert(d.dp(n-1)==n-2);d.set_in(n/2,{0});d.set_out(n/2,{0});assert(d.dp(n-1)==n-1);\n\
    \ std::cout<<\"passed\\n\";\n}\n"
  code: "#include \"../fast/dp/HierarchicalDAG.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <iostream>\n#include <random>\n#include\
    \ <stdexcept>\n#include <vector>\nstruct Mat{\n struct T{std::array<int,4>a;T()=delete;explicit\
    \ T(std::array<int,4>b):a(b){}};\n T zero()const{return T({0,0,0,0});}\n T add(const\
    \ T&x,const T&y)const{T z=zero();for(int i=0;i<4;++i)z.a[i]=(x.a[i]+y.a[i])%7;return\
    \ z;}\n T mul(const T&x,const T&y)const{T z=zero();for(int i=0;i<2;++i)for(int\
    \ j=0;j<2;++j)for(int k=0;k<2;++k)z.a[i*2+j]=(z.a[i*2+j]+x.a[i*2+k]*y.a[k*2+j])%7;return\
    \ z;}\n T sample(std::mt19937&g)const{auto z=zero();for(int&i:z.a)i=g()%7;return\
    \ z;}\n bool eq(T x,T y)const{return x.a==y.a;}\n};\nstruct Max{\n using T=int;int\
    \ minus=-10000000;\n T zero()const{return minus;}T add(T x,T y)const{return std::max(x,y);}T\
    \ mul(T x,T y)const{return x==minus||y==minus?minus:x+y;}\n T sample(std::mt19937&g)const{int\
    \ x=g()%20;return x==0?minus:x-10;}\n bool eq(T x,T y)const{return x==y;}\n};\n\
    template<class S>void tests(std::mt19937&g,S op,int runs){\n using D=eez::fast::HierarchicalDAG<S>;using\
    \ V=typename D::Vertex;using T=decltype(op.zero());\n for(int trial=0;trial<runs;++trial){\n\
    \  int n=1+g()%23,k=1+g()%4;\n  auto gen=[&](int a){std::vector<T>x;while(a--)x.push_back(op.sample(g));return\
    \ x;};\n  std::vector<V> v;for(int i=0;i<n;++i)v.push_back({gen(k),gen(k),op.sample(g),op.sample(g)});\n\
    \  std::vector<std::vector<T>> a;for(int i=1;i<n;++i)a.push_back(gen(k*k));\n\
    \  std::vector<int> pr,rank(n-1);if(trial%2)for(int i=1;i<n;++i)pr.push_back(int(g()%7)-3);\n\
    \  auto build=[&](auto&&self,int l,int r,int depth)->int{\n   if(l==r)return depth;\n\
    \   int p=(l+r)/2;\n   if(!pr.empty())p=std::min_element(pr.begin()+l,pr.begin()+r)-pr.begin();\n\
    \   rank[p]=depth;\n   return std::max(self(self,l,p,depth+1),self(self,p+1,r,depth+1));\n\
    \  };\n  D d(k,v,a,pr,op);assert(d.height()==build(build,0,n-1,0));\n  auto calc=[&](int\
    \ s,int t,bool seed){\n   if(s>t)return op.zero();\n   std::vector<T>x(n,op.zero());\n\
    \   for(int i=s;i<=t;++i){\n    if(seed)x[i]=op.add(x[i],v[i].seed);else if(i==s)x[i]=v[s].weight;\n\
    \    if(seed||i!=s)x[i]=op.mul(x[i],v[i].weight);\n    for(int j=i+1;j<=t;++j){\n\
    \     int p=std::min_element(rank.begin()+i,rank.begin()+j)-rank.begin();\n  \
    \   T e=op.zero();for(int c=0;c<k;++c)for(int f=0;f<k;++f)e=op.add(e,op.mul(op.mul(v[i].outgoing[c],a[p][c*k+f]),v[j].incoming[f]));\n\
    \     x[j]=op.add(x[j],op.mul(x[i],e));\n    }\n   }\n   return x[t];\n  };\n\
    \  for(int i=0;i<110;++i){\n   int w=g()%n,p=n>1?g()%(n-1):0;\n   switch(g()%9){\n\
    \    case 0:v[w].incoming=gen(k);d.set_in(w,v[w].incoming);break;\n    case 1:v[w].outgoing=gen(k);d.set_out(w,v[w].outgoing);break;\n\
    \    case 2:v[w].weight=op.sample(g);d.set_weight(w,v[w].weight);break;\n    case\
    \ 3:v[w].seed=op.sample(g);d.set_seed(w,v[w].seed);break;\n    case 4:if(n>1){a[p]=gen(k*k);d.set_gate(p,a[p]);}break;\n\
    \    case 5:v[w].incoming.assign(k,op.zero());d.clear_in(w);break;\n    case 6:v[w].outgoing.assign(k,op.zero());d.clear_out(w);break;\n\
    \    case 7:v[w].incoming.assign(k,op.zero());v[w].outgoing.assign(k,op.zero());d.clear_incident(w);break;\n\
    \    default:break;\n   }\n   int s=g()%n,t=g()%n;assert(op.eq(d.paths(s,t),calc(s,t,false)));assert(op.eq(d.dp(t),calc(0,t,true)));\n\
    \  }\n }\n}\nvoid errors(){using D=eez::fast::HierarchicalDAG<Max>; D e(1,{},{});\
    \ assert(e.height()==0); auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const\
    \ E&) {}}; fail.operator()<std::out_of_range>([&]{e.dp(0);}); fail.operator()<std::invalid_argument>([]{D\
    \ d(0,{},{});}); fail.operator()<std::invalid_argument>([]{D d(1025,{},{});});\
    \ D d(1,{{{0},{0},1,2},{{0},{0},3,4}},{{5}}); assert(d.paths(0,1)==9); d.clear_in(1);\
    \ assert(d.paths(0,1)==Max{}.zero()); d.set_in(1,{0});assert(d.paths(0,1)==9);\
    \ fail.operator()<std::out_of_range>([&]{d.set_gate(1,{0});}); fail.operator()<std::invalid_argument>([&]{d.set_gate(0,{});});\
    \ fail.operator()<std::invalid_argument>([&]{d.set_out(1,{0,0});}); fail.operator()<std::out_of_range>([&]{d.clear_incident(-1);});\
    \ assert(d.paths(0,1)==9);}\nint main(){errors();\n std::mt19937 g(785453);tests(g,Mat{},850);tests(g,Max{},550);\n\
    \ using D=eez::fast::HierarchicalDAG<Max>;int n=100000;\n std::vector<D::Vertex>\
    \ v(n,D::Vertex{{0},{0},0,-10000000});v[0].seed=0;\n std::vector<std::vector<int>>\
    \ a(n-1,std::vector<int>{1});std::vector<int> p(n-1);\n D d(1,v,a,p,Max{});\n\
    \ assert(d.height()==n-1&&d.dp(n-1)==n-1&&d.paths(0,n-1)==n-1);\n d.clear_incident(n/2);assert(d.dp(n-1)==n-2);d.set_in(n/2,{0});d.set_out(n/2,{0});assert(d.dp(n-1)==n-1);\n\
    \ std::cout<<\"passed\\n\";\n}\n"
  dependsOn:
  - fast/dp/HierarchicalDAG.hpp
  isVerificationFile: false
  path: tests/hierarchical_dag.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/hierarchical_dag.cpp
layout: document
redirect_from:
- /library/tests/hierarchical_dag.cpp
- /library/tests/hierarchical_dag.cpp.html
title: tests/hierarchical_dag.cpp
---
