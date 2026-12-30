---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/CutwidthDAG.hpp
    title: "\u30AB\u30C3\u30C8\u5E45\u5236\u9650\u4ED8\u304D\u52D5\u7684 DAG \u306E\
      \u7D4C\u8DEF\u91CD\u307F\u7A4D\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/CutwidthDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/CutwidthDAG.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <climits>\n#include <map>\n\
    #include <set>\n#include <type_traits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Dynamic forward arcs, fixed vertex\
    \ order. The cut after i counts every\n// active u->v with u <= i < v, including\
    \ parallel and zero-weight arcs.\n// S::mul is ordered; S::add is commutative.\
    \ Use exact, nonthrowing policies.\ntemplate<class S>\nclass CutwidthDAG {\npublic:\n\
    \    using value_type = std::remove_cvref_t<decltype(std::declval<const S&>().zero())>;\n\
    \    using T = value_type;\n    struct Edge { int id, u, v; T value; };\nprivate:\n\
    \    using List = std::vector<int>;\n    using Values = std::vector<T>;\n    struct\
    \ Load { int net = 0, peak = 0; };\n    static Load append(Load a, Load b) {\n\
    \        return {a.net + b.net, std::max(a.peak, a.net + b.peak)};\n    }\n  \
    \  struct Block {\n        // Rows: unit at first vertex, actual seeds, then incoming\
    \ arc IDs.\n        // Columns: final vertex, then outgoing arc IDs (weight included).\n\
    \        List in, out;\n        Values mat;\n        Load load;\n        int cols()\
    \ const { return int(out.size())+1; }\n        int rows() const { return int(in.size())+2;\
    \ }\n        void reset(const T& zero) { mat.assign(std::size_t(rows())*cols(),\
    \ zero); }\n        T at(int i, int j) const { return mat[i*cols()+j]; }\n   \
    \ };\n\n    int n_, limit_;\n    S op_;\n    std::vector<Block> tree_;\n    List\
    \ leaf_;\n    Values vertex_, seed_;\n    std::vector<Values> weight_;\n    std::map<int,std::pair<int,int>>\
    \ ends_;\n\n    void check(int x) const {\n        if (x < 0 || x >= n_) throw\
    \ std::out_of_range(\"CutwidthDAG: vertex\");\n    }\n    void validate(const\
    \ Edge& e) const {\n        check(e.u);\n        check(e.v);\n        if (e.u\
    \ >= e.v || ends_.count(e.id))\n            throw std::invalid_argument(\"CutwidthDAG:\
    \ nonforward or duplicate ID\");\n    }\n    static int find(const List& a, int\
    \ id) {\n        return int(std::find(a.begin(),a.end(),id) - a.begin());\n  \
    \  }\n    void attach(const Edge& e) {\n        ends_.emplace(e.id,std::pair{e.u,e.v});\n\
    \        tree_[leaf_[e.u]].out.push_back(e.id);\n        weight_[e.u].push_back(e.value);\n\
    \        tree_[leaf_[e.v]].in.push_back(e.id);\n    }\n    void single(Block&\
    \ a, int x) {\n        int d = int(a.out.size()) - int(a.in.size());\n       \
    \ a.load = {d,std::max(0,d)};\n        a.reset(op_.zero());\n        for (int\
    \ i = 0; i < a.rows(); ++i) {\n            T w = i == 1 ? op_.mul(seed_[x],vertex_[x])\
    \ : T(vertex_[x]);\n            int base = i*a.cols();\n            a.mat[base]\
    \ = w;\n            for (int j = 0; j < int(a.out.size()); ++j)\n            \
    \    a.mat[base+1+j] = op_.mul(w,weight_[x][j]);\n        }\n    }\n\n    // Arcs\
    \ skipping the entire block are deliberately absent. Only an arc\n    // with\
    \ an endpoint here can affect the block, even after insertion.\n    void merge(Block&\
    \ z, const Block& a, const Block& b) const {\n        z.load = append(a.load,b.load);\n\
    \        z.in = a.in;\n        z.out = b.out;\n        for (int id : b.in)\n \
    \           if (find(a.out,id) == int(a.out.size())) z.in.push_back(id);\n   \
    \     for (int id : a.out)\n            if (find(b.in,id) == int(b.in.size()))\
    \ z.out.push_back(id);\n\n        z.reset(op_.zero());\n        // Contributions\
    \ that start on the right (including the seed row).\n        for (int i = 1; i\
    \ < b.rows(); ++i) {\n            int k = i == 1 ? 1 : 2 + find(z.in,b.in[i-2]);\n\
    \            if (k == z.rows()) continue;\n            for (int j = 0; j < b.cols();\
    \ ++j) z.mat[k*z.cols()+j] = b.at(i,j);\n        }\n        // Each left-to-right\
    \ path uses exactly one connecting arc.\n        for (int p = 1; p < a.cols();\
    \ ++p) {\n            int q = find(b.in,a.out[p-1]) + 2;\n            if (q ==\
    \ b.rows()) {\n                int col = find(z.out,a.out[p-1]) + 1;\n       \
    \         for (int i = 0; i < a.rows(); ++i) z.mat[i*z.cols()+col] = a.at(i,p);\n\
    \                continue;\n            }\n            for (int i = 0; i < a.rows();\
    \ ++i) {\n                T w = a.at(i,p);\n                for (int j = 0; j\
    \ < b.cols(); ++j) {\n                    int idx = i*z.cols()+j;\n          \
    \          z.mat[idx] = op_.add(z.mat[idx],op_.mul(w,b.at(q,j)));\n          \
    \      }\n            }\n        }\n    }\n    void rebuild(int x, int l, int\
    \ r, int u, int v) {\n        if (u >= 0 && (u < l || u >= r) && (v < l || v >=\
    \ r)) return;\n        if (r-l == 1) {\n            leaf_[l] = x;\n          \
    \  single(tree_[x],l);\n            return;\n        }\n        int m = (l+r)/2,\
    \ y = x+2*(m-l);\n        rebuild(x+1,l,m,u,v);\n        rebuild(y,m,r,u,v);\n\
    \        merge(tree_[x],tree_[x+1],tree_[y]);\n    }\n    void refresh(int u,\
    \ int v = -1) { rebuild(0,0,n_,u,v); }\n    Load traffic(int x, int l, int r,\
    \ int a, int b) const {\n        if (r <= a || b <= l) return {};\n        if\
    \ (a <= l && r <= b) return tree_[x].load;\n        int m = (l+r)/2;\n       \
    \ return append(traffic(x+1,l,m,a,b), traffic(x+2*(m-l),m,r,a,b));\n    }\n\n\
    \    int peak(int u, int v) const {\n        return traffic(0,0,n_,0,u+1).net\
    \ + traffic(0,0,n_,u+1,v).peak;\n    }\n    void refresh_many(int x, int l, int\
    \ r, const List& points, int& next) {\n        if (next == int(points.size())\
    \ || points[next] >= r) return;\n        if (r-l == 1) {\n            single(tree_[x],l);\n\
    \            ++next;\n            return;\n        }\n        int m = (l+r)/2,\
    \ y = x+2*(m-l);\n        refresh_many(x+1,l,m,points,next);\n        refresh_many(y,m,r,points,next);\n\
    \        merge(tree_[x],tree_[x+1],tree_[y]);\n    }\n\n    T evaluate(int s,\
    \ int t, bool seeds) const {\n        if (s > t) return op_.zero();\n        std::vector<std::pair<int,T>>\
    \ carry;\n        Values row;\n        auto walk = [&](auto&& self, int x, int\
    \ l, int r) -> void {\n            if (r <= s || l > t) return;\n            if\
    \ (l < s || r > t+1) {\n                int m = (l+r)/2;\n                self(self,x+1,l,m);\n\
    \                self(self,x+2*(m-l),m,r);\n                return;\n        \
    \    }\n            const Block& a = tree_[x];\n            row.assign(a.cols(),op_.zero());\n\
    \            if (seeds || l == s)\n                for (int j = 0; j < a.cols();\
    \ ++j) row[j] = a.at(seeds ? 1 : 0,j);\n            // Keep arcs that bypass this\
    \ block without examining their span.\n            for (int i = 0; i < int(carry.size());)\
    \ {\n                int k = find(a.in,carry[i].first)+2;\n                if\
    \ (k == a.rows()) { ++i; continue; }\n                for (int j = 0; j < a.cols();\
    \ ++j)\n                    row[j] = op_.add(row[j],op_.mul(carry[i].second,a.at(k,j)));\n\
    \                if (i+1 != int(carry.size())) carry[i] = carry.back();\n    \
    \            carry.pop_back();\n            }\n            for (int j = 1; j <\
    \ a.cols(); ++j)\n                carry.emplace_back(a.out[j-1],row[j]);\n   \
    \     };\n        walk(walk,0,0,n_);\n        return row[0];\n    }\n\npublic:\n\
    \    CutwidthDAG(int n, int k, const std::vector<Edge>& edges = {}, S op = {})\n\
    \        : n_(n), limit_(k), op_(std::move(op)) {\n        if (n < 0 || k < 0)\
    \ throw std::invalid_argument(\"CutwidthDAG: negative size\");\n        if (k\
    \ > 4096 || n > (1<<26)) throw std::length_error(\"CutwidthDAG: size\");\n   \
    \     leaf_.resize(n);\n        vertex_.assign(n,op_.one());\n        seed_.assign(n,op_.zero());\n\
    \        weight_.resize(n);\n        if (n) {\n            tree_.resize(2*n-1);\n\
    \            refresh(-1);\n        }\n        // Validate coverage before allocating\
    \ any nontrivial matrix.\n        List diff(n);\n        for (const auto& e :\
    \ edges) {\n            validate(e);\n            if (tree_[leaf_[e.u]].out.size()\
    \ >= std::size_t(k) ||\n                tree_[leaf_[e.v]].in.size() >= std::size_t(k))\n\
    \                throw std::length_error(\"CutwidthDAG: width\");\n          \
    \  attach(e);\n            ++diff[e.u];\n            --diff[e.v];\n        }\n\
    \        int load = 0;\n        for (int d : diff) if ((load += d) > k) throw\
    \ std::length_error(\"CutwidthDAG: width\");\n        if (!edges.empty()) refresh(-1);\n\
    \    }\n\n    int width() const { return n_ ? tree_[0].load.peak : 0; }\n    void\
    \ insert(const Edge& e) {\n        validate(e);\n        // Load at u, plus the\
    \ largest prefix increase strictly before v.\n        if (peak(e.u,e.v) >= limit_)\
    \ throw std::length_error(\"CutwidthDAG: width\");\n        attach(e);\n     \
    \   refresh(e.u,e.v);\n    }\n    // Check the entire explicit batch before installing\
    \ any of its IDs.\n    // Allocation failures and exceptions from user operations\
    \ are not covered.\n    void insert_many(const std::vector<Edge>& edges) {\n \
    \       if (edges.empty()) return;\n        if (edges.size() > INT_MAX) throw\
    \ std::length_error(\"CutwidthDAG: batch size\");\n        std::set<int> ids;\n\
    \        std::map<int,int> delta;\n        for (const Edge& e : edges) {\n   \
    \         validate(e);\n            if (!ids.insert(e.id).second) throw std::invalid_argument(\"\
    CutwidthDAG: duplicate ID\");\n            ++delta[e.u];\n            --delta[e.v];\n\
    \        }\n        List points;\n        int prev = 0, added = 0;\n        for\
    \ (auto [x,d] : delta) {\n            if (added && added > limit_-peak(prev,x))\n\
    \                throw std::length_error(\"CutwidthDAG: width\");\n          \
    \  points.push_back(x);\n            added += d;\n            prev = x;\n    \
    \    }\n        for (const Edge& e : edges) attach(e);\n        int next = 0;\n\
    \        refresh_many(0,0,n_,points,next);\n    }\n    bool erase(int id) {\n\
    \        auto pos = ends_.find(id);\n        if (pos == ends_.end()) return false;\n\
    \        auto [u,v] = pos->second;\n        List& a = tree_[leaf_[u]].out;\n \
    \       List& b = tree_[leaf_[v]].in;\n        int j = find(a,id);\n        a.erase(a.begin()+j);\n\
    \        weight_[u].erase(weight_[u].begin()+j);\n        b.erase(b.begin()+find(b,id));\n\
    \        ends_.erase(pos);\n        refresh(u,v);\n        return true;\n    }\n\
    \    void set_edge(int id, T value) {\n        auto pos = ends_.find(id);\n  \
    \      if (pos == ends_.end()) throw std::out_of_range(\"CutwidthDAG: edge\");\n\
    \        int u = pos->second.first;\n        weight_[u][find(tree_[leaf_[u]].out,id)]\
    \ = std::move(value);\n        refresh(u);\n    }\n    void set_seed(int v, T\
    \ value) {\n        check(v);\n        seed_[v] = std::move(value);\n        refresh(v);\n\
    \    }\n    void set_vertex(int v, T value) {\n        check(v);\n        vertex_[v]\
    \ = std::move(value);\n        refresh(v);\n    }\n    int clear_in(int v) {\n\
    \        check(v);\n        const List& ids = tree_[leaf_[v]].in;\n        int\
    \ count = int(ids.size());\n        while (!ids.empty()) erase(ids.back());\n\
    \        return count;\n    }\n    int clear_incident(int v) {\n        int count\
    \ = clear_in(v);\n        return count + clear_out(v);\n    }\n    int clear_out(int\
    \ v) {\n        check(v);\n        const List& ids = tree_[leaf_[v]].out;\n  \
    \      int count = int(ids.size());\n        while (!ids.empty()) erase(ids.back());\n\
    \        return count;\n    }\n    // Endpoints included. The trivial path at\
    \ v contributes vertex[v].\n    T paths(int s, int t) const { check(s); check(t);\
    \ return evaluate(s,t,false); }\n    T dp(int t) const { check(t); return evaluate(0,t,true);\
    \ }\n};\n} // namespace eez::fast\n#line 2 \"tests/cutwidth_dag.cpp\"\n#include\
    \ <array>\n#line 4 \"tests/cutwidth_dag.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #line 7 \"tests/cutwidth_dag.cpp\"\n#include <random>\n#line 10 \"tests/cutwidth_dag.cpp\"\
    \nstruct Matrix{\n struct T{std::array<unsigned,4>a;T()=delete;explicit T(std::array<unsigned,4>m):a(m){}bool\
    \ operator==(const T&)const=default;};\n static T zero(){return T({0,0,0,0});}static\
    \ T one(){return T({1,0,0,1});}\n static T add(const T&x,const T&y){T z=zero();for(int\
    \ i=0;i<4;++i)z.a[i]=(x.a[i]+y.a[i])%7;return z;}\n static T mul(const T&x,const\
    \ T&y){T z=zero();for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)z.a[i*2+j]=(z.a[i*2+j]+x.a[i*2+k]*y.a[k*2+j])%7;return\
    \ z;}\n static T random(std::mt19937&g){auto z=zero();for(auto&i:z.a)i=g()%7;return\
    \ z;}\n};\nstruct Tropical{\n using T=int;static T zero(){return -1000000;}static\
    \ T one(){return 0;}\n static T add(T a,T b){return std::max(a,b);}static T mul(T\
    \ a,T b){return a==zero()||b==zero()?zero():a+b;}\n static T random(std::mt19937&g){int\
    \ x=int(g()%20)-10;return x==-10?zero():x;}\n};\ntemplate<class S>void exercise(std::mt19937&g,int\
    \ cases){\n using D=eez::fast::CutwidthDAG<S>;using T=typename S::T;using E=typename\
    \ D::Edge;\n for(int q=0;q<cases;++q){\n  const int n=1+g()%30,k=g()%10;\n  std::map<int,E>\
    \ arcs;\n  std::vector<T> vert(n,S::one()),seed(n,S::zero());\n  auto width=[&](){std::vector<int>\
    \ dif(n);for(const auto&[i,e]:arcs){++dif[e.u];--dif[e.v];}int w=0,b=0;for(int\
    \ x:dif)b=std::max(b,w+=x);return b;};\n  auto pick=[&](){int u=g()%n,v=g()%n;if(u>v)std::swap(u,v);return\
    \ std::pair{u,v};};\n  std::vector<E> init;\n  for(int i=0;i<n;++i){\n   auto\
    \ [u,v]=pick();if(u==v)continue; E e{100+i,u,v,S::random(g)};arcs.emplace(e.id,e);\n\
    \   if(width()>k){arcs.erase(e.id);continue;}init.push_back(e);\n  }\n  D d(n,k,init);\n\
    \  auto ref=[&](int source,bool seeds){\n   std::vector<T> a(n,S::zero());\n \
    \  for(int v=0;v<n;++v){\n    if(seeds)a[v]=S::add(a[v],seed[v]);\n    else if(v==source)a[v]=S::one();\n\
    \    a[v]=S::mul(a[v],vert[v]);\n    for(const auto& [id,e]:arcs)if(e.u==v)a[e.v]=S::add(a[e.v],S::mul(a[v],e.value));\n\
    \   }\n   return a;\n  };\n  for(int i=0;i<210;++i){\n   int v=g()%n, id=int(g()%65)-32;\n\
    \   auto t=S::random(g);\n   switch(g()%9){\n    case 0:case 1:{\n     auto [u,w]=pick();if(u==w)break;E\
    \ e{id,u,w,t};\n     if(arcs.contains(id)){try{d.insert(e);assert(false);}catch(const\
    \ std::invalid_argument&){}break;}\n     arcs.emplace(id,e);\n     if(width()>k){arcs.erase(id);try{d.insert(e);assert(false);}catch(const\
    \ std::length_error&){}}\n     else d.insert(e);\n     break;\n    }\n    case\
    \ 2:assert(d.erase(id)==(arcs.erase(id)!=0));break;\n    case 3:if(!arcs.empty()){\n\
    \     auto it=arcs.begin();std::advance(it,g()%arcs.size());d.set_edge(it->first,t);it->second.value=t;\n\
    \    }else{try{d.set_edge(id,t);assert(false);}catch(const std::out_of_range&){}}break;\n\
    \    case 4:d.set_vertex(v,t);vert[v]=t;break;\n    case 5:d.set_seed(v,t);seed[v]=t;break;\n\
    \    case 6:case 7:{\n     bool in=g()&1;int c=0;\n     for(auto it=arcs.begin();it!=arcs.end();){if((in?it->second.v:it->second.u)==v){it=arcs.erase(it);++c;}else\
    \ ++it;}\n     assert((in?d.clear_in(v):d.clear_out(v))==c);break;\n    }\n  \
    \  default:break;\n   }\n   assert(d.width()==width());\n   int s=g()%n,w=g()%n;\n\
    \   assert(d.dp(v)==ref(0,true)[v]);\n   auto f=ref(s,false);assert(d.paths(s,w)==f[w]&&d.paths(s,s)==f[s]);\n\
    \  }\n }\n}\nint main(){\n std::mt19937 g(89651324);\n exercise<Matrix>(g,900);exercise<Tropical>(g,600);\n\
    \ using D=eez::fast::CutwidthDAG<Tropical>;\n auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const\
    \ E&){}};\n fail.operator()<std::length_error>([]{D d(1,4097);});\n fail.operator()<std::invalid_argument>([]{D\
    \ d(-1,1);});\n fail.operator()<std::invalid_argument>([]{D d(1,-1);});\n fail.operator()<std::invalid_argument>([]{D\
    \ d(2,2,{{0,0,1,0},{0,0,1,0}});});\n fail.operator()<std::length_error>([]{D d(3,1,{{0,0,1,0},{1,0,2,0}});});\n\
    \ fail.operator()<std::invalid_argument>([]{D d(3,2,{{0,2,2,0}});});\n fail.operator()<std::out_of_range>([]{D\
    \ d(3,2,{{0,2,3,0}});});\n fail.operator()<std::out_of_range>([]{D d(0,0);d.dp(0);});\n\
    \ {\n  D d(15,2,{{-11,0,3,0},{-15,0,3,Tropical::zero()},{2,4,8,3}});\n  assert(d.width()==2);\n\
    \  d.insert({3,4,9,4});assert(d.width()==2);\n  fail.operator()<std::length_error>([&]{d.insert({4,2,7,0});});assert(d.width()==2&&!d.erase(4));\n\
    \  assert(d.erase(-11)&&d.width()==2);\n  d.insert({4,2,4,0});assert(d.width()==2);assert(d.clear_in(3)==1&&d.clear_out(4)==2&&d.width()==1);\n\
    \ }\n {\n  D d(7,1,{{INT32_MIN,0,2,5},{INT32_MAX,2,4,8},{-3,4,6,13}});\n  assert(d.width()==1&&d.paths(0,6)==26);\n\
    \  d.set_seed(0,17);assert(d.dp(6)==43);\n  fail.operator()<std::invalid_argument>([&]{d.insert({INT32_MIN,5,6,0});});\n\
    \  fail.operator()<std::length_error>([&]{d.insert({0,1,3,0});});\n  assert(!d.erase(0)&&d.dp(6)==43);\n\
    \  assert(d.erase(INT32_MAX)&&d.dp(6)==Tropical::zero());\n  d.insert({INT32_MAX,2,4,9});assert(d.dp(6)==44);\n\
    \ }\n {\n  struct Bare{\n   struct T{int i;T()=delete;explicit T(int a):i(a){}};\n\
    \   static T zero(){return T(0);}static T one(){return T(1);}\n   static T add(const\
    \ T& a,const T& b){return T((a.i+b.i)%11);}\n   static T mul(const T& a,const\
    \ T& b){return T(a.i*b.i%11);}\n  };\n  eez::fast::CutwidthDAG<Bare> d(5,1);\n\
    \  d.insert({INT32_MIN,0,2,Bare::T(3)});d.insert({INT32_MAX,2,4,Bare::T(5)});\n\
    \  d.set_vertex(2,Bare::T(4));d.set_seed(0,Bare::T(2));\n  assert(d.paths(0,4).i==5&&d.dp(4).i==10);\n\
    \ }\n {\n  D d(8,2,{{INT32_MIN,0,2,7},{INT32_MAX,3,6,9},{17,4,6,11}});\n  d.set_seed(0,5);\n\
    \  const auto before=d.dp(6);\n  fail.operator()<std::length_error>([&]{d.insert_many({{4,2,3,1},{5,2,5,2}});});\n\
    \  assert(d.width()==2&&d.dp(6)==before&&!d.erase(4)&&!d.erase(5));\n  fail.operator()<std::invalid_argument>([&]{d.insert_many({{4,2,3,1},{4,3,4,2}});});\n\
    \  fail.operator()<std::invalid_argument>([&]{d.insert_many({{4,2,3,1},{17,6,7,2}});});\n\
    \  fail.operator()<std::out_of_range>([&]{d.insert_many({{4,2,3,1},{6,6,8,2}});});\n\
    \  assert(!d.erase(4)&&d.dp(6)==before);\n  d.insert_many({{4,2,3,1},{5,6,7,2}});\n\
    \  assert(d.paths(0,7)==19&&d.dp(7)==24);\n  assert(d.clear_incident(3)==2&&d.dp(7)==Tropical::zero());\n\
    \  assert(d.clear_incident(3)==0&&!d.erase(4)&&!d.erase(INT32_MAX));\n }\n {\n\
    \  struct Policy{\n   struct V{int x;explicit V(int i):x(i){}};\n   int p;\n \
    \  explicit Policy(int q):p(q){}\n   V zero()const{return V(0);}V one()const{return\
    \ V(1);}\n   V add(const V& a,const V& b)const{return V((a.x+b.x)%p);}\n   V mul(const\
    \ V& a,const V& b)const{return V(a.x*b.x%p);}\n  };\n  using X=eez::fast::CutwidthDAG<Policy>;\n\
    \  for(int p:{7,11,12}){\n   X d(6,2,{},Policy(p));\n   d.insert_many({{0,0,3,Policy::V(5)},{1,0,3,Policy::V(6)},{2,3,5,Policy::V(4)}});\n\
    \   d.set_vertex(0,Policy::V(3));d.set_vertex(3,Policy::V(2));d.set_seed(0,Policy::V(5));\n\
    \   assert(d.dp(5).x==5*3*11*2*4%p);\n   assert(d.paths(0,5).x==3*11*2*4%p);\n\
    \  }\n }\n {\n  for(int trial=0;trial<1000;++trial){\n   int len=1+g()%25,cap=g()%8;\n\
    \   D d(len,cap);\n   std::map<int,std::pair<int,int>> ends;\n   for(int it=0;it<45;++it){\n\
    \    std::vector<D::Edge> add;\n    std::vector<int> counts(len);\n    for(auto\
    \ [id,uv]:ends)for(int j=uv.first;j<uv.second;++j)++counts[j];\n    int next=it*9,\
    \ batch=g()%10;\n    for(int k=0;k<batch;++k){int u=g()%len,v=g()%len;if(u==v)continue;if(u>v)std::swap(u,v);add.push_back({next+k,u,v,1});for(int\
    \ j=u;j<v;++j)++counts[j];}\n    int w=*std::max_element(counts.begin(),counts.end());\n\
    \    if(w>cap){fail.operator()<std::length_error>([&]{d.insert_many(add);});for(auto\
    \ e:add)assert(!d.erase(e.id));}\n    else{d.insert_many(add);for(auto e:add)ends.emplace(e.id,std::pair{e.u,e.v});assert(d.width()==w);}\n\
    \    if(g()%3==0){int v=g()%len, removed=0;for(auto k=ends.begin();k!=ends.end();){if(k->second.first==v||k->second.second==v){k=ends.erase(k);++removed;}else\
    \ ++k;}assert(d.clear_incident(v)==removed);}\n    for(int j=0;j<len;++j)counts[j]=0;\n\
    \    for(auto [id,uv]:ends)for(int j=uv.first;j<uv.second;++j)++counts[j];\n \
    \   assert(d.width()==*std::max_element(counts.begin(),counts.end()));\n   }\n\
    \  }\n }\n const int n=200000;std::vector<D::Edge>a;\n for(int i=1;i<n;++i)a.push_back({-i,i-1,i,1});\n\
    \ for(int i=3;i<n;i+=3)a.push_back({i,i-3,i,9});\n D d(n,2,a);assert(d.width()==2&&d.paths(0,n-1)==((n-1)/3)*9+(n-1)%3);\n\
    \ for(int i=0;i<1000;++i){assert(d.erase(i*3+3));d.insert({i*3+3,i*3,i*3+3,9});}\n\
    \ std::cout<<\"passed\\n\";\n}\n"
  code: "#include \"../fast/dp/CutwidthDAG.hpp\"\n#include <array>\n#include <algorithm>\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <stdexcept>\n#include <vector>\nstruct Matrix{\n struct T{std::array<unsigned,4>a;T()=delete;explicit\
    \ T(std::array<unsigned,4>m):a(m){}bool operator==(const T&)const=default;};\n\
    \ static T zero(){return T({0,0,0,0});}static T one(){return T({1,0,0,1});}\n\
    \ static T add(const T&x,const T&y){T z=zero();for(int i=0;i<4;++i)z.a[i]=(x.a[i]+y.a[i])%7;return\
    \ z;}\n static T mul(const T&x,const T&y){T z=zero();for(int i=0;i<2;++i)for(int\
    \ j=0;j<2;++j)for(int k=0;k<2;++k)z.a[i*2+j]=(z.a[i*2+j]+x.a[i*2+k]*y.a[k*2+j])%7;return\
    \ z;}\n static T random(std::mt19937&g){auto z=zero();for(auto&i:z.a)i=g()%7;return\
    \ z;}\n};\nstruct Tropical{\n using T=int;static T zero(){return -1000000;}static\
    \ T one(){return 0;}\n static T add(T a,T b){return std::max(a,b);}static T mul(T\
    \ a,T b){return a==zero()||b==zero()?zero():a+b;}\n static T random(std::mt19937&g){int\
    \ x=int(g()%20)-10;return x==-10?zero():x;}\n};\ntemplate<class S>void exercise(std::mt19937&g,int\
    \ cases){\n using D=eez::fast::CutwidthDAG<S>;using T=typename S::T;using E=typename\
    \ D::Edge;\n for(int q=0;q<cases;++q){\n  const int n=1+g()%30,k=g()%10;\n  std::map<int,E>\
    \ arcs;\n  std::vector<T> vert(n,S::one()),seed(n,S::zero());\n  auto width=[&](){std::vector<int>\
    \ dif(n);for(const auto&[i,e]:arcs){++dif[e.u];--dif[e.v];}int w=0,b=0;for(int\
    \ x:dif)b=std::max(b,w+=x);return b;};\n  auto pick=[&](){int u=g()%n,v=g()%n;if(u>v)std::swap(u,v);return\
    \ std::pair{u,v};};\n  std::vector<E> init;\n  for(int i=0;i<n;++i){\n   auto\
    \ [u,v]=pick();if(u==v)continue; E e{100+i,u,v,S::random(g)};arcs.emplace(e.id,e);\n\
    \   if(width()>k){arcs.erase(e.id);continue;}init.push_back(e);\n  }\n  D d(n,k,init);\n\
    \  auto ref=[&](int source,bool seeds){\n   std::vector<T> a(n,S::zero());\n \
    \  for(int v=0;v<n;++v){\n    if(seeds)a[v]=S::add(a[v],seed[v]);\n    else if(v==source)a[v]=S::one();\n\
    \    a[v]=S::mul(a[v],vert[v]);\n    for(const auto& [id,e]:arcs)if(e.u==v)a[e.v]=S::add(a[e.v],S::mul(a[v],e.value));\n\
    \   }\n   return a;\n  };\n  for(int i=0;i<210;++i){\n   int v=g()%n, id=int(g()%65)-32;\n\
    \   auto t=S::random(g);\n   switch(g()%9){\n    case 0:case 1:{\n     auto [u,w]=pick();if(u==w)break;E\
    \ e{id,u,w,t};\n     if(arcs.contains(id)){try{d.insert(e);assert(false);}catch(const\
    \ std::invalid_argument&){}break;}\n     arcs.emplace(id,e);\n     if(width()>k){arcs.erase(id);try{d.insert(e);assert(false);}catch(const\
    \ std::length_error&){}}\n     else d.insert(e);\n     break;\n    }\n    case\
    \ 2:assert(d.erase(id)==(arcs.erase(id)!=0));break;\n    case 3:if(!arcs.empty()){\n\
    \     auto it=arcs.begin();std::advance(it,g()%arcs.size());d.set_edge(it->first,t);it->second.value=t;\n\
    \    }else{try{d.set_edge(id,t);assert(false);}catch(const std::out_of_range&){}}break;\n\
    \    case 4:d.set_vertex(v,t);vert[v]=t;break;\n    case 5:d.set_seed(v,t);seed[v]=t;break;\n\
    \    case 6:case 7:{\n     bool in=g()&1;int c=0;\n     for(auto it=arcs.begin();it!=arcs.end();){if((in?it->second.v:it->second.u)==v){it=arcs.erase(it);++c;}else\
    \ ++it;}\n     assert((in?d.clear_in(v):d.clear_out(v))==c);break;\n    }\n  \
    \  default:break;\n   }\n   assert(d.width()==width());\n   int s=g()%n,w=g()%n;\n\
    \   assert(d.dp(v)==ref(0,true)[v]);\n   auto f=ref(s,false);assert(d.paths(s,w)==f[w]&&d.paths(s,s)==f[s]);\n\
    \  }\n }\n}\nint main(){\n std::mt19937 g(89651324);\n exercise<Matrix>(g,900);exercise<Tropical>(g,600);\n\
    \ using D=eez::fast::CutwidthDAG<Tropical>;\n auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const\
    \ E&){}};\n fail.operator()<std::length_error>([]{D d(1,4097);});\n fail.operator()<std::invalid_argument>([]{D\
    \ d(-1,1);});\n fail.operator()<std::invalid_argument>([]{D d(1,-1);});\n fail.operator()<std::invalid_argument>([]{D\
    \ d(2,2,{{0,0,1,0},{0,0,1,0}});});\n fail.operator()<std::length_error>([]{D d(3,1,{{0,0,1,0},{1,0,2,0}});});\n\
    \ fail.operator()<std::invalid_argument>([]{D d(3,2,{{0,2,2,0}});});\n fail.operator()<std::out_of_range>([]{D\
    \ d(3,2,{{0,2,3,0}});});\n fail.operator()<std::out_of_range>([]{D d(0,0);d.dp(0);});\n\
    \ {\n  D d(15,2,{{-11,0,3,0},{-15,0,3,Tropical::zero()},{2,4,8,3}});\n  assert(d.width()==2);\n\
    \  d.insert({3,4,9,4});assert(d.width()==2);\n  fail.operator()<std::length_error>([&]{d.insert({4,2,7,0});});assert(d.width()==2&&!d.erase(4));\n\
    \  assert(d.erase(-11)&&d.width()==2);\n  d.insert({4,2,4,0});assert(d.width()==2);assert(d.clear_in(3)==1&&d.clear_out(4)==2&&d.width()==1);\n\
    \ }\n {\n  D d(7,1,{{INT32_MIN,0,2,5},{INT32_MAX,2,4,8},{-3,4,6,13}});\n  assert(d.width()==1&&d.paths(0,6)==26);\n\
    \  d.set_seed(0,17);assert(d.dp(6)==43);\n  fail.operator()<std::invalid_argument>([&]{d.insert({INT32_MIN,5,6,0});});\n\
    \  fail.operator()<std::length_error>([&]{d.insert({0,1,3,0});});\n  assert(!d.erase(0)&&d.dp(6)==43);\n\
    \  assert(d.erase(INT32_MAX)&&d.dp(6)==Tropical::zero());\n  d.insert({INT32_MAX,2,4,9});assert(d.dp(6)==44);\n\
    \ }\n {\n  struct Bare{\n   struct T{int i;T()=delete;explicit T(int a):i(a){}};\n\
    \   static T zero(){return T(0);}static T one(){return T(1);}\n   static T add(const\
    \ T& a,const T& b){return T((a.i+b.i)%11);}\n   static T mul(const T& a,const\
    \ T& b){return T(a.i*b.i%11);}\n  };\n  eez::fast::CutwidthDAG<Bare> d(5,1);\n\
    \  d.insert({INT32_MIN,0,2,Bare::T(3)});d.insert({INT32_MAX,2,4,Bare::T(5)});\n\
    \  d.set_vertex(2,Bare::T(4));d.set_seed(0,Bare::T(2));\n  assert(d.paths(0,4).i==5&&d.dp(4).i==10);\n\
    \ }\n {\n  D d(8,2,{{INT32_MIN,0,2,7},{INT32_MAX,3,6,9},{17,4,6,11}});\n  d.set_seed(0,5);\n\
    \  const auto before=d.dp(6);\n  fail.operator()<std::length_error>([&]{d.insert_many({{4,2,3,1},{5,2,5,2}});});\n\
    \  assert(d.width()==2&&d.dp(6)==before&&!d.erase(4)&&!d.erase(5));\n  fail.operator()<std::invalid_argument>([&]{d.insert_many({{4,2,3,1},{4,3,4,2}});});\n\
    \  fail.operator()<std::invalid_argument>([&]{d.insert_many({{4,2,3,1},{17,6,7,2}});});\n\
    \  fail.operator()<std::out_of_range>([&]{d.insert_many({{4,2,3,1},{6,6,8,2}});});\n\
    \  assert(!d.erase(4)&&d.dp(6)==before);\n  d.insert_many({{4,2,3,1},{5,6,7,2}});\n\
    \  assert(d.paths(0,7)==19&&d.dp(7)==24);\n  assert(d.clear_incident(3)==2&&d.dp(7)==Tropical::zero());\n\
    \  assert(d.clear_incident(3)==0&&!d.erase(4)&&!d.erase(INT32_MAX));\n }\n {\n\
    \  struct Policy{\n   struct V{int x;explicit V(int i):x(i){}};\n   int p;\n \
    \  explicit Policy(int q):p(q){}\n   V zero()const{return V(0);}V one()const{return\
    \ V(1);}\n   V add(const V& a,const V& b)const{return V((a.x+b.x)%p);}\n   V mul(const\
    \ V& a,const V& b)const{return V(a.x*b.x%p);}\n  };\n  using X=eez::fast::CutwidthDAG<Policy>;\n\
    \  for(int p:{7,11,12}){\n   X d(6,2,{},Policy(p));\n   d.insert_many({{0,0,3,Policy::V(5)},{1,0,3,Policy::V(6)},{2,3,5,Policy::V(4)}});\n\
    \   d.set_vertex(0,Policy::V(3));d.set_vertex(3,Policy::V(2));d.set_seed(0,Policy::V(5));\n\
    \   assert(d.dp(5).x==5*3*11*2*4%p);\n   assert(d.paths(0,5).x==3*11*2*4%p);\n\
    \  }\n }\n {\n  for(int trial=0;trial<1000;++trial){\n   int len=1+g()%25,cap=g()%8;\n\
    \   D d(len,cap);\n   std::map<int,std::pair<int,int>> ends;\n   for(int it=0;it<45;++it){\n\
    \    std::vector<D::Edge> add;\n    std::vector<int> counts(len);\n    for(auto\
    \ [id,uv]:ends)for(int j=uv.first;j<uv.second;++j)++counts[j];\n    int next=it*9,\
    \ batch=g()%10;\n    for(int k=0;k<batch;++k){int u=g()%len,v=g()%len;if(u==v)continue;if(u>v)std::swap(u,v);add.push_back({next+k,u,v,1});for(int\
    \ j=u;j<v;++j)++counts[j];}\n    int w=*std::max_element(counts.begin(),counts.end());\n\
    \    if(w>cap){fail.operator()<std::length_error>([&]{d.insert_many(add);});for(auto\
    \ e:add)assert(!d.erase(e.id));}\n    else{d.insert_many(add);for(auto e:add)ends.emplace(e.id,std::pair{e.u,e.v});assert(d.width()==w);}\n\
    \    if(g()%3==0){int v=g()%len, removed=0;for(auto k=ends.begin();k!=ends.end();){if(k->second.first==v||k->second.second==v){k=ends.erase(k);++removed;}else\
    \ ++k;}assert(d.clear_incident(v)==removed);}\n    for(int j=0;j<len;++j)counts[j]=0;\n\
    \    for(auto [id,uv]:ends)for(int j=uv.first;j<uv.second;++j)++counts[j];\n \
    \   assert(d.width()==*std::max_element(counts.begin(),counts.end()));\n   }\n\
    \  }\n }\n const int n=200000;std::vector<D::Edge>a;\n for(int i=1;i<n;++i)a.push_back({-i,i-1,i,1});\n\
    \ for(int i=3;i<n;i+=3)a.push_back({i,i-3,i,9});\n D d(n,2,a);assert(d.width()==2&&d.paths(0,n-1)==((n-1)/3)*9+(n-1)%3);\n\
    \ for(int i=0;i<1000;++i){assert(d.erase(i*3+3));d.insert({i*3+3,i*3,i*3+3,9});}\n\
    \ std::cout<<\"passed\\n\";\n}\n"
  dependsOn:
  - fast/dp/CutwidthDAG.hpp
  isVerificationFile: false
  path: tests/cutwidth_dag.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/cutwidth_dag.cpp
layout: document
redirect_from:
- /library/tests/cutwidth_dag.cpp
- /library/tests/cutwidth_dag.cpp.html
title: tests/cutwidth_dag.cpp
---
