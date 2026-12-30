---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/CliqueCircuit.hpp
    title: "\u5168\u975E\u7A7A\u30AF\u30EA\u30FC\u30AF\u306E\u9802\u70B9\u91CD\u307F\
      \u7A4D\u548C\u30FB\u5F62\u5F0F\u5FAE\u5206\u30FB\u9806\u4F4D\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/CliqueCircuit.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/CliqueCircuit.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n\
    #include <cstdint>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// A decomposable arithmetic circuit for all nonempty\
    \ cliques.\n// The graph is undirected; loops and repeated edges have no effect.\n\
    class CliqueCircuit {\npublic:\n    using Count = unsigned __int128;\n    template<class\
    \ T>\n    struct Profile { T total; std::vector<T> gradient; };\n\nprivate:\n\
    \    using Mask = std::uint64_t;\n    enum Kind { input, sum, attach, join };\n\
    \    struct Gate { int a,b; Kind kind; };\n    static constexpr Count cap = Count(1)<<64;\n\
    \    int n_, width_ = 0, root_ = -1;\n    std::size_t limit_;\n    std::vector<Gate>\
    \ gates_;\n    std::vector<Count> ways_;\n\n    // sum = A+B, attach = A(1+B)\
    \ with a singleton A,\n    // join = A+B+AB on disjoint sets of input vertices.\n\
    \    int make(int a,int b,Kind kind) {\n        if (b < 0) return a;\n       \
    \ if (gates_.size() >= limit_) throw std::length_error(\"CliqueCircuit: node limit\"\
    );\n        Count x = ways_[a], y = ways_[b], z = cap;\n        if (x < cap &&\
    \ y < cap) {\n            if (kind == sum) z = x+y;\n            else if (kind\
    \ == attach) z = 1+y;\n            else z = x+y+x*y;\n        }\n        ways_.push_back(std::min(z,cap));\n\
    \        gates_.push_back({a,b,kind});\n        return int(gates_.size())-1;\n\
    \    }\n    static Mask component(Mask u,const std::vector<Mask>& adj,bool complement)\
    \ {\n        Mask reached = u & -u, todo = reached;\n        while (todo) {\n\
    \            Mask v = adj[std::countr_zero(todo)];\n            todo &= todo-1;\n\
    \            Mask fresh = (complement ? ~v : v) & u & ~reached;\n            todo\
    \ |= fresh;\n            reached |= fresh;\n        }\n        return reached;\n\
    \    }\n    // N(U) = circuit on the nonempty cliques in U. Cache within\n   \
    \ // each forward neighborhood; all children precede their parent.\n    int sub(Mask\
    \ u,const std::vector<int>& ids,const std::vector<Mask>& adj,\n            std::map<Mask,int>&\
    \ memo) {\n        if (!u) return -1;\n        if (!(u & (u-1))) return ids[std::countr_zero(u)];\n\
    \        if (auto found = memo.find(u); found != memo.end()) return found->second;\n\
    \        int answer;\n        Mask part = component(u,adj,false);\n        Kind\
    \ kind = sum;\n        if (part == u) {\n            part = component(u,adj,true);\n\
    \            kind = join;\n        }\n        if (part != u) {\n            int\
    \ a = sub(part,ids,adj,memo);\n            int b = sub(u^part,ids,adj,memo);\n\
    \            answer = make(a,b,kind);\n        } else {\n            int best\
    \ = -1, v = -1;\n            for (Mask m = u; m; m &= m-1) {\n               \
    \ int j = std::countr_zero(m);\n                int score = std::popcount(u &\
    \ ~adj[j]);\n                if (score > best) best = score, v = j;\n        \
    \    }\n            int a = sub(u^(Mask(1)<<v),ids,adj,memo);\n            int\
    \ b = sub(u&adj[v],ids,adj,memo);\n            answer = make(a,make(ids[v],b,attach),sum);\n\
    \        }\n        memo.emplace(u,answer);\n        return answer;\n    }\n\n\
    public:\n    CliqueCircuit(int n,const std::vector<std::pair<int,int>>& edges,\n\
    \                  std::size_t limit = 2'000'000)\n        : n_(n), limit_(std::min(limit,std::size_t(INT_MAX)))\
    \ {\n        if (n < 0) throw std::invalid_argument(\"CliqueCircuit: negative\
    \ size\");\n        if (std::size_t(n) > limit_) throw std::length_error(\"CliqueCircuit:\
    \ node limit\");\n        if (!n && edges.empty()) return;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (auto [u,v] : edges) {\n            if (u < 0 || u >= n ||\
    \ v < 0 || v >= n)\n                throw std::out_of_range(\"CliqueCircuit: endpoint\"\
    );\n            if (u != v) g[u].push_back(v), g[v].push_back(u);\n        }\n\
    \        std::vector<int> deg(n), order;\n        using Pair = std::pair<int,int>;\n\
    \        std::priority_queue<Pair,std::vector<Pair>,std::greater<Pair>> heap;\n\
    \        for (int u = 0; u < n; ++u) {\n            auto& v = g[u];\n        \
    \    std::sort(v.begin(),v.end());\n            v.erase(std::unique(v.begin(),v.end()),v.end());\n\
    \            deg[u] = int(v.size());\n            heap.emplace(deg[u],u);\n  \
    \      }\n        while (!heap.empty()) {\n            auto [d,u] = heap.top();\n\
    \            heap.pop();\n            if (d != deg[u]) continue;\n           \
    \ if (d > 64) throw std::length_error(\"CliqueCircuit: degeneracy\");\n      \
    \      width_ = std::max(width_,d);\n            deg[u] = -1;\n            order.push_back(u);\n\
    \            auto& v = g[u];\n            std::erase_if(v,[&](int j) { return\
    \ deg[j] < 0; });\n            for (int j : v) heap.emplace(--deg[j],j);\n   \
    \     }\n\n        gates_.resize(n,Gate{-1,-1,input});\n        ways_.resize(n,1);\n\
    \        std::vector<int> slot(n,-1);\n        for (int& u : order) {\n      \
    \      const auto& ids = g[u];\n            int d = int(ids.size());\n       \
    \     if (!d) continue;\n            for (int i = 0; i < d; ++i) slot[ids[i]]\
    \ = i;\n            std::vector<Mask> adj(d);\n            for (int i = 0; i <\
    \ d; ++i) for (int v : g[ids[i]]) {\n                int j = slot[v];\n      \
    \          if (j >= 0) {\n                    adj[i] |= Mask(1)<<j;\n        \
    \            adj[j] |= Mask(1)<<i;\n                }\n            }\n       \
    \     for (int i : ids) slot[i] = -1;\n            std::map<Mask,int> memo;\n\
    \            Mask all = d == 64 ? ~Mask(0) : (Mask(1)<<d)-1;\n            u =\
    \ make(u,sub(all,ids,adj,memo),attach);\n        }\n        while (order.size()\
    \ > 1) {\n            std::size_t k = 0;\n            for (std::size_t i = 0;\
    \ i < order.size(); i += 2)\n                order[k++] = make(order[i],i+1 <\
    \ order.size() ? order[i+1] : -1,sum);\n            order.resize(k);\n       \
    \ }\n        root_ = order.front();\n    }\n\n    int degeneracy() const { return\
    \ width_; }\n    std::size_t nodes() const { return gates_.size(); }\n    Count\
    \ count() const { return root_ < 0 ? 0 : ways_[root_]; }\n\n    // Zero-based\
    \ circuit order, not lexicographic. Returned IDs sorted.\n    std::optional<std::vector<int>>\
    \ kth(std::uint64_t k) const {\n        if (k >= count()) return std::nullopt;\n\
    \        std::vector<int> answer;\n        auto visit = [&](auto&& self,int v,Count\
    \ rank) -> void {\n            if (v < n_) { answer.push_back(v); return; }\n\
    \            auto [a,b,kind] = gates_[v];\n            if (kind == attach) {\n\
    \                answer.push_back(a);\n                if (rank) self(self,b,rank-1);\n\
    \            } else if (rank < ways_[a]) {\n                self(self,a,rank);\n\
    \            } else {\n                rank -= ways_[a];\n                if (rank\
    \ < ways_[b]) self(self,b,rank);\n                else {\n                   \
    \ rank -= ways_[b];\n                    self(self,a,rank/ways_[b]);\n       \
    \             self(self,b,rank%ways_[b]);\n                }\n            }\n\
    \        };\n        visit(visit,root_,k);\n        std::sort(answer.begin(),answer.end());\n\
    \        return answer;\n    }\n\n    // Any commutative semiring. Differentiate\
    \ formally; neither\n    // subtraction nor division by the weight is required.\n\
    \    template<class T,class S>\n    Profile<T> profile(const std::vector<T>& weights,const\
    \ S& op) const {\n        if (weights.size() != std::size_t(n_))\n           \
    \ throw std::invalid_argument(\"CliqueCircuit: weight count\");\n        if (root_\
    \ < 0) return {op.zero(),{}};\n        std::vector<T> val = weights;\n       \
    \ val.reserve(nodes());\n        for (int i = n_; i < int(nodes()); ++i) {\n \
    \           auto [a,b,kind] = gates_[i];\n            if (kind == sum) val.push_back(op.add(val[a],val[b]));\n\
    \            else {\n                T z = op.mul(val[a],op.add(op.one(),val[b]));\n\
    \                val.push_back(kind == attach ? z : op.add(z,val[b]));\n     \
    \       }\n        }\n        std::vector<T> der(nodes(),op.zero());\n       \
    \ der[root_] = op.one();\n        for (int i = int(nodes()); i-- > n_;) {\n  \
    \          auto [a,b,kind] = gates_[i];\n            if (kind == sum) {\n    \
    \            der[a] = op.add(der[a],der[i]);\n                der[b] = op.add(der[b],der[i]);\n\
    \            } else {\n                der[a] = op.add(der[a],op.mul(der[i],op.add(op.one(),val[b])));\n\
    \                T f = kind == attach ? T(val[a]) : op.add(op.one(),val[a]);\n\
    \                der[b] = op.add(der[b],op.mul(der[i],f));\n            }\n  \
    \      }\n        der.erase(der.begin()+n_,der.end());\n        return {val[root_],std::move(der)};\n\
    \    }\n};\n} // namespace eez::fast\n#line 3 \"tests/clique_circuit.cpp\"\n#include\
    \ <cassert>\n#line 5 \"tests/clique_circuit.cpp\"\n#include <iostream>\n#include\
    \ <random>\n#include <set>\n#line 10 \"tests/clique_circuit.cpp\"\nusing namespace\
    \ std;\nusing eez::fast::CliqueCircuit;\nusing Edge=pair<int,int>;\nstruct Ring{\n\
    \ struct T{unsigned x;T()=delete;explicit T(unsigned a):x(a){}};\n unsigned m;T\
    \ zero()const{return T(0);}T one()const{return T(1);}\n T add(const T& a,const\
    \ T&b)const{return T((a.x+b.x)%m);}\n T mul(const T& a,const T&b)const{return\
    \ T(a.x*b.x%m);}\n};\nint deg(int n,const vector<uint32_t>& adj){\n uint32_t s=(1u<<n)-1;int\
    \ ans=0;\n while(s){\n  int k=-1,v=n+1;for(int j=0;j<n;++j)if(s>>j&1u){int dv=__builtin_popcount(s&adj[j]);if(dv<v)v=dv,k=j;}\n\
    \  s^=1u<<k;ans=max(ans,v);\n }return ans;\n}\nvoid test(int n,const vector<Edge>&\
    \ e,const vector<Ring::T>& w,unsigned p){\n Ring op{p};CliqueCircuit d(n,e);\n\
    \ vector<uint32_t> adj(n);for(auto [a,b]:e)if(a!=b){adj[a]|=1u<<b;adj[b]|=1u<<a;}\n\
    \ assert(d.degeneracy()==deg(n,adj)&&d.nodes()>=static_cast<size_t>(n));\n set<uint32_t>\
    \ masks;\n vector<unsigned> gradient(n);unsigned total=0;\n for(uint32_t s=1;s<(1u<<n);++s){\n\
    \  bool ok=true;\n  for(int i=0;i<n;++i)if(s>>i&1u){if((adj[i]|(1u<<i))!=(adj[i]|s))ok=false;}\n\
    \  if(!ok)continue;\n  masks.insert(s);unsigned a=1;\n  for(int i=0;i<n;++i)if(s>>i&1u)a=a*w[i].x%p;\n\
    \  total=(total+a)%p;\n  for(int j=0;j<n;++j)if(s>>j&1u){\n   a=1;for(int i=0;i<n;++i)if(i!=j&&(s>>i&1u))a=a*w[i].x%p;gradient[j]=(gradient[j]+a)%p;\n\
    \  }\n }\n auto a=d.profile(w,op);assert(a.total.x==total&&a.gradient.size()==size_t(n));\n\
    \ for(int i=0;i<n;++i)assert(a.gradient[i].x==gradient[i]);\n auto cnt=masks.size();assert(d.count()==cnt&&!d.kth(cnt)&&!d.kth(UINT64_MAX));\n\
    \ for(size_t k=0;k<cnt;++k){\n  auto v=d.kth(k);assert(v&&!v->empty()&&is_sorted(v->begin(),v->end()));\n\
    \  uint32_t s=0;for(int x:*v){assert(0<=x&&x<n&&!(s>>x&1u));s|=1u<<x;}\n  assert(masks.erase(s)==1);\n\
    \ }\n}\nint main(){\n mt19937_64 g(765138);\n for(int n=0;n<=5;++n){\n  int m=n*(n-1)/2;\n\
    \  for(int s=0;s<(1<<m);++s){vector<Edge>e;int k=0;for(int i=0;i<n;++i)for(int\
    \ j=0;j<i;++j)if(s>>k++&1)e.emplace_back(j,i);\n   vector<Ring::T>w;for(int i=0;i<n;++i)w.emplace_back(g()%6);test(n,e,w,6);}\n\
    \ }\n for(int q=0;q<2950;++q){\n  int n=g()%13;vector<Edge>e;unsigned p=q%3?6:2;auto\
    \ prob=g()%101;vector<Ring::T>w;\n  for(int i=0;i<n;++i){w.emplace_back(g()%p);for(int\
    \ j=0;j<=i;++j)if(g()%100<prob){e.emplace_back(i,j);if(g()%3==0)e.emplace_back(j,i);}}\n\
    \  shuffle(e.begin(),e.end(),g);test(n,e,w,p);\n }\n auto complete=[](int n,int\
    \ blocks){vector<Edge>e;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(i%blocks!=j%blocks)e.emplace_back(i,j);return\
    \ e;};\n auto pw=[](unsigned a,int k){unsigned r=1;while(k--)r=r*a%97;return r;};\n\
    \ for(int n:{64,65}){\n  CliqueCircuit c(n,complete(n,n));assert(c.degeneracy()==n-1);\n\
    \  auto cap=static_cast<__uint128_t>(1)<<64;\n  assert(c.count()==(n==64?cap-1:cap));\n\
    \  assert(bool(c.kth(UINT64_MAX))==(n==65));assert(c.kth(UINT64_MAX-1));\n  set<vector<int>>\
    \ seen;\n  for(int i=0;i<2222;++i){auto a=c.kth(g());assert(a&&seen.insert(*a).second);}\n\
    \  auto a=c.profile(vector<Ring::T>(n,Ring::T(2)),Ring{97});\n  assert(a.total.x==(pw(3,n)+96)%97);for(auto\
    \ y:a.gradient)assert(y.x==pw(3,n-1));\n }\n {\n  int n=64,k=16;CliqueCircuit\
    \ c(n,complete(n,k));\n  auto count=[](){uint64_t r=1;for(int i=0;i<16;++i)r*=5;return\
    \ r-1;}();assert(c.count()==count&&c.degeneracy()==60);\n }\n auto fail=[]<class\
    \ E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<length_error>([&]{CliqueCircuit\
    \ c(66,complete(66,66));});\n fail.operator()<length_error>([]{CliqueCircuit c(1,{},0);});\n\
    \ fail.operator()<invalid_argument>([]{CliqueCircuit c(-1,{});});\n fail.operator()<out_of_range>([]{CliqueCircuit\
    \ c(1,{{0,1}});});\n fail.operator()<invalid_argument>([]{CliqueCircuit c(1,{});(void)c.profile(vector<Ring::T>{},Ring{11});});\n\
    \ cout<<\"passed\\n\";\n}\n"
  code: "#include \"../fast/graph/CliqueCircuit.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <iostream>\n#include <random>\n#include\
    \ <set>\n#include <stdexcept>\n#include <vector>\nusing namespace std;\nusing\
    \ eez::fast::CliqueCircuit;\nusing Edge=pair<int,int>;\nstruct Ring{\n struct\
    \ T{unsigned x;T()=delete;explicit T(unsigned a):x(a){}};\n unsigned m;T zero()const{return\
    \ T(0);}T one()const{return T(1);}\n T add(const T& a,const T&b)const{return T((a.x+b.x)%m);}\n\
    \ T mul(const T& a,const T&b)const{return T(a.x*b.x%m);}\n};\nint deg(int n,const\
    \ vector<uint32_t>& adj){\n uint32_t s=(1u<<n)-1;int ans=0;\n while(s){\n  int\
    \ k=-1,v=n+1;for(int j=0;j<n;++j)if(s>>j&1u){int dv=__builtin_popcount(s&adj[j]);if(dv<v)v=dv,k=j;}\n\
    \  s^=1u<<k;ans=max(ans,v);\n }return ans;\n}\nvoid test(int n,const vector<Edge>&\
    \ e,const vector<Ring::T>& w,unsigned p){\n Ring op{p};CliqueCircuit d(n,e);\n\
    \ vector<uint32_t> adj(n);for(auto [a,b]:e)if(a!=b){adj[a]|=1u<<b;adj[b]|=1u<<a;}\n\
    \ assert(d.degeneracy()==deg(n,adj)&&d.nodes()>=static_cast<size_t>(n));\n set<uint32_t>\
    \ masks;\n vector<unsigned> gradient(n);unsigned total=0;\n for(uint32_t s=1;s<(1u<<n);++s){\n\
    \  bool ok=true;\n  for(int i=0;i<n;++i)if(s>>i&1u){if((adj[i]|(1u<<i))!=(adj[i]|s))ok=false;}\n\
    \  if(!ok)continue;\n  masks.insert(s);unsigned a=1;\n  for(int i=0;i<n;++i)if(s>>i&1u)a=a*w[i].x%p;\n\
    \  total=(total+a)%p;\n  for(int j=0;j<n;++j)if(s>>j&1u){\n   a=1;for(int i=0;i<n;++i)if(i!=j&&(s>>i&1u))a=a*w[i].x%p;gradient[j]=(gradient[j]+a)%p;\n\
    \  }\n }\n auto a=d.profile(w,op);assert(a.total.x==total&&a.gradient.size()==size_t(n));\n\
    \ for(int i=0;i<n;++i)assert(a.gradient[i].x==gradient[i]);\n auto cnt=masks.size();assert(d.count()==cnt&&!d.kth(cnt)&&!d.kth(UINT64_MAX));\n\
    \ for(size_t k=0;k<cnt;++k){\n  auto v=d.kth(k);assert(v&&!v->empty()&&is_sorted(v->begin(),v->end()));\n\
    \  uint32_t s=0;for(int x:*v){assert(0<=x&&x<n&&!(s>>x&1u));s|=1u<<x;}\n  assert(masks.erase(s)==1);\n\
    \ }\n}\nint main(){\n mt19937_64 g(765138);\n for(int n=0;n<=5;++n){\n  int m=n*(n-1)/2;\n\
    \  for(int s=0;s<(1<<m);++s){vector<Edge>e;int k=0;for(int i=0;i<n;++i)for(int\
    \ j=0;j<i;++j)if(s>>k++&1)e.emplace_back(j,i);\n   vector<Ring::T>w;for(int i=0;i<n;++i)w.emplace_back(g()%6);test(n,e,w,6);}\n\
    \ }\n for(int q=0;q<2950;++q){\n  int n=g()%13;vector<Edge>e;unsigned p=q%3?6:2;auto\
    \ prob=g()%101;vector<Ring::T>w;\n  for(int i=0;i<n;++i){w.emplace_back(g()%p);for(int\
    \ j=0;j<=i;++j)if(g()%100<prob){e.emplace_back(i,j);if(g()%3==0)e.emplace_back(j,i);}}\n\
    \  shuffle(e.begin(),e.end(),g);test(n,e,w,p);\n }\n auto complete=[](int n,int\
    \ blocks){vector<Edge>e;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(i%blocks!=j%blocks)e.emplace_back(i,j);return\
    \ e;};\n auto pw=[](unsigned a,int k){unsigned r=1;while(k--)r=r*a%97;return r;};\n\
    \ for(int n:{64,65}){\n  CliqueCircuit c(n,complete(n,n));assert(c.degeneracy()==n-1);\n\
    \  auto cap=static_cast<__uint128_t>(1)<<64;\n  assert(c.count()==(n==64?cap-1:cap));\n\
    \  assert(bool(c.kth(UINT64_MAX))==(n==65));assert(c.kth(UINT64_MAX-1));\n  set<vector<int>>\
    \ seen;\n  for(int i=0;i<2222;++i){auto a=c.kth(g());assert(a&&seen.insert(*a).second);}\n\
    \  auto a=c.profile(vector<Ring::T>(n,Ring::T(2)),Ring{97});\n  assert(a.total.x==(pw(3,n)+96)%97);for(auto\
    \ y:a.gradient)assert(y.x==pw(3,n-1));\n }\n {\n  int n=64,k=16;CliqueCircuit\
    \ c(n,complete(n,k));\n  auto count=[](){uint64_t r=1;for(int i=0;i<16;++i)r*=5;return\
    \ r-1;}();assert(c.count()==count&&c.degeneracy()==60);\n }\n auto fail=[]<class\
    \ E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<length_error>([&]{CliqueCircuit\
    \ c(66,complete(66,66));});\n fail.operator()<length_error>([]{CliqueCircuit c(1,{},0);});\n\
    \ fail.operator()<invalid_argument>([]{CliqueCircuit c(-1,{});});\n fail.operator()<out_of_range>([]{CliqueCircuit\
    \ c(1,{{0,1}});});\n fail.operator()<invalid_argument>([]{CliqueCircuit c(1,{});(void)c.profile(vector<Ring::T>{},Ring{11});});\n\
    \ cout<<\"passed\\n\";\n}\n"
  dependsOn:
  - fast/graph/CliqueCircuit.hpp
  isVerificationFile: false
  path: tests/clique_circuit.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/clique_circuit.cpp
layout: document
redirect_from:
- /library/tests/clique_circuit.cpp
- /library/tests/clique_circuit.cpp.html
title: tests/clique_circuit.cpp
---
