---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/tree/DynamicReroot.hpp
    title: "\u9802\u70B9\u30FB\u8FBA\u306E\u5024\u66F4\u65B0\u4ED8\u304D\u5168\u65B9\
      \u4F4D\u6728 DP"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    } // namespace eez::fast\n#line 2 \"tests/dynamic_reroot.cpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\nstruct Policy{\n using I=long long;static\
    \ constexpr I mod=998244353;\n using vertex_type=I;struct A{I x,y;};using edge_type=A;using\
    \ value_type=A;struct map_type{I a,b,p,q,k;};\n A identity()const{return {0,0};}\n\
    \ A combine(A a,A b)const{return {(a.x+b.x)%mod,(a.y+b.y)%mod};}\n A finish(I\
    \ v,A x)const{return {(x.x+v)%mod,(x.y+1)%mod};}\n A lift(A e,A v)const{return\
    \ {(e.x*v.x+e.y*v.y)%mod,v.y};}\n map_type pass(I v,A e,A a,A b)const{A c=finish(v,combine(a,b));return\
    \ {e.x,e.y,c.x,c.y,1};}\n map_type identity_map()const{return {1,0,0,0,1};}\n\
    \ map_type constant(A v)const{return {0,0,v.x,v.y,0};}\n A apply(map_type a,A\
    \ b)const{return {(a.a*b.x+a.b*b.y+a.p)%mod,(a.k*b.y+a.q)%mod};}\n map_type compose(map_type\
    \ a,map_type b)const{return {a.a*b.a%mod,(a.a*b.b+a.b*b.k)%mod,(a.a*b.p+a.b*b.q+a.p)%mod,(a.k*b.q+a.q)%mod,a.k*b.k};}\n\
    };\nusing D=eez::fast::DynamicReroot<Policy>;\nusing A=Policy::A;\nbool eq(A a,A\
    \ b){return a.x==b.x&&a.y==b.y;}\nstruct Ref{\n std::vector<long long> weights;\n\
    \ std::vector<D::Edge> edges;\n std::vector<std::vector<int>> adj;\n std::vector<int>\
    \ order,back;\n std::vector<A> sub;\n Ref(const std::vector<long long>& a,const\
    \ std::vector<D::Edge>& e):weights(a),edges(e),adj(a.size()),back(a.size()),sub(a.size()){\n\
    \  for(int i=0;i<int(e.size());++i){adj[e[i].u].push_back(2*i);adj[e[i].v].push_back(2*i+1);}\n\
    \  order.reserve(a.size());\n }\n int to(int id)const{return id%2? edges[id/2].u:edges[id/2].v;}\n\
    \ A lift(int id,A a)const{return Policy{}.lift(id%2? edges[id/2].vu:edges[id/2].uv,a);}\n\
    \ A root(int r,int omit=-1){\n  order.clear();order.push_back(r);back[r]=-1;\n\
    \  for(size_t i=0;i<order.size();++i){\n   int u=order[i];for(int a:adj[u])if(a!=back[u]&&a/2!=omit){int\
    \ v=to(a);back[v]=a^1;order.push_back(v);}\n  }\n  for(auto i=order.rbegin();i!=order.rend();++i){\n\
    \   int u=*i;A z{weights[u],1};\n   for(int a:adj[u])if(a!=back[u]&&a/2!=omit)z=Policy{}.combine(z,lift(a^1,sub[to(a)]));\n\
    \   sub[u]=z;\n  }\n  return sub[r];\n }\n std::vector<A> all(){\n  root(0);auto\
    \ a=sub;\n  for(size_t i=1;i<order.size();++i){\n   int v=order[i],edge=back[v],p=to(edge);\n\
    \   A part=lift(edge,sub[v]);\n   A rest{(a[p].x-part.x+Policy::mod)%Policy::mod,(a[p].y-part.y+Policy::mod)%Policy::mod};\n\
    \   a[v]=Policy{}.combine(sub[v],lift(edge^1,rest));\n  }\n  return a;\n }\n};\n\
    \nstruct Ordered{\n using value_type=std::string;using vertex_type=char;using\
    \ edge_type=char;\n struct map_type{std::string a,b;bool keep;};\n std::string\
    \ identity()const{return {};}\n std::string combine(std::string a,std::string\
    \ b)const{return a+b;}\n std::string finish(char v,std::string x)const{return\
    \ x+v;}\n std::string lift(char e,std::string x)const{return e+x;}\n map_type\
    \ pass(char v,char e,std::string a,std::string b)const{return {a+e,b+v,true};}\n\
    \ map_type identity_map()const{return {{},{},true};}\n map_type constant(std::string\
    \ x)const{return {x,{},false};}\n std::string apply(map_type f,std::string x)const{return\
    \ f.a+(f.keep?x:f.b)+(f.keep?f.b:\"\");}\n map_type compose(map_type f,map_type\
    \ g)const{\n  if(!f.keep)return f;\n  if(!g.keep)return constant(apply(f,apply(g,{})));\n\
    \  return {f.a+g.a,g.b+f.b,true};\n }\n};\nint main(){\n eez::fast::DynamicReroot<Ordered>\
    \ ordered({'A','B','C'},{{0,2,'x','z'},{0,1,'w','y'}},{});\n assert(ordered.root(0)==\"\
    zCyBA\"&&ordered.root(1)==\"wzCAB\"&&ordered.root(2)==\"xyBAC\");\n ordered.set_vertex(2,'D');\n\
    \ assert(ordered.message(1,0)==\"zDA\"&&ordered.root(1)==\"wzDAB\");\n\n std::mt19937\
    \ rng(4831);\n for(int tc=0;tc<300;++tc){\n  int n=2+rng()%36;\n  auto value=[&]{return\
    \ static_cast<long long>(rng()%Policy::mod);};\n  auto random_edge=[&]{return\
    \ A{value(),value()};};\n  std::vector<long long> a(n);for(auto&x:a)x=value();\n\
    \  std::vector<D::Edge> e;\n  for(int i=1;i<n;++i)if(rng()%4 || e.empty()){\n\
    \   int u=i,v=rng()%i;if(rng()%2)std::swap(u,v);\n   e.push_back({u,v,random_edge(),random_edge()});\n\
    \  }\n  std::shuffle(e.begin(),e.end(),rng);\n  D d(a,e,{});Ref ref(a,e);\n  for(int\
    \ step=0;step<120;++step){\n   int id=rng()%e.size(),v=rng()%n;\n   if(step%2){auto\
    \ x=random_edge(),y=random_edge();d.set_edge(id,x,y);ref.edges[id].uv=x;ref.edges[id].vu=y;}\n\
    \   else{auto x=value();d.set_vertex(v,x);ref.weights[v]=x;}\n   assert(eq(d.root(v),ref.root(v)));\n\
    \   for(int u:{e[id].u,e[id].v})assert(eq(d.message(id,u),ref.root(u,id)));\n\
    \  }\n }\n D single({8},{},{});assert(eq(single.root(0),A{8,1}));\n int rejected=0;\n\
    \ try{(void)single.root(1);}catch(const std::out_of_range&){++rejected;}\n try{D\
    \ invalid({1,2,3},{{0,1,{1,0},{1,0}},{0,1,{1,0},{1,0}}},{});}\n catch(const std::invalid_argument&){++rejected;}\n\
    \ assert(rejected==2);\n}\n"
  code: "#include \"../fast/tree/DynamicReroot.hpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <string>\nstruct Policy{\n using I=long long;static constexpr\
    \ I mod=998244353;\n using vertex_type=I;struct A{I x,y;};using edge_type=A;using\
    \ value_type=A;struct map_type{I a,b,p,q,k;};\n A identity()const{return {0,0};}\n\
    \ A combine(A a,A b)const{return {(a.x+b.x)%mod,(a.y+b.y)%mod};}\n A finish(I\
    \ v,A x)const{return {(x.x+v)%mod,(x.y+1)%mod};}\n A lift(A e,A v)const{return\
    \ {(e.x*v.x+e.y*v.y)%mod,v.y};}\n map_type pass(I v,A e,A a,A b)const{A c=finish(v,combine(a,b));return\
    \ {e.x,e.y,c.x,c.y,1};}\n map_type identity_map()const{return {1,0,0,0,1};}\n\
    \ map_type constant(A v)const{return {0,0,v.x,v.y,0};}\n A apply(map_type a,A\
    \ b)const{return {(a.a*b.x+a.b*b.y+a.p)%mod,(a.k*b.y+a.q)%mod};}\n map_type compose(map_type\
    \ a,map_type b)const{return {a.a*b.a%mod,(a.a*b.b+a.b*b.k)%mod,(a.a*b.p+a.b*b.q+a.p)%mod,(a.k*b.q+a.q)%mod,a.k*b.k};}\n\
    };\nusing D=eez::fast::DynamicReroot<Policy>;\nusing A=Policy::A;\nbool eq(A a,A\
    \ b){return a.x==b.x&&a.y==b.y;}\nstruct Ref{\n std::vector<long long> weights;\n\
    \ std::vector<D::Edge> edges;\n std::vector<std::vector<int>> adj;\n std::vector<int>\
    \ order,back;\n std::vector<A> sub;\n Ref(const std::vector<long long>& a,const\
    \ std::vector<D::Edge>& e):weights(a),edges(e),adj(a.size()),back(a.size()),sub(a.size()){\n\
    \  for(int i=0;i<int(e.size());++i){adj[e[i].u].push_back(2*i);adj[e[i].v].push_back(2*i+1);}\n\
    \  order.reserve(a.size());\n }\n int to(int id)const{return id%2? edges[id/2].u:edges[id/2].v;}\n\
    \ A lift(int id,A a)const{return Policy{}.lift(id%2? edges[id/2].vu:edges[id/2].uv,a);}\n\
    \ A root(int r,int omit=-1){\n  order.clear();order.push_back(r);back[r]=-1;\n\
    \  for(size_t i=0;i<order.size();++i){\n   int u=order[i];for(int a:adj[u])if(a!=back[u]&&a/2!=omit){int\
    \ v=to(a);back[v]=a^1;order.push_back(v);}\n  }\n  for(auto i=order.rbegin();i!=order.rend();++i){\n\
    \   int u=*i;A z{weights[u],1};\n   for(int a:adj[u])if(a!=back[u]&&a/2!=omit)z=Policy{}.combine(z,lift(a^1,sub[to(a)]));\n\
    \   sub[u]=z;\n  }\n  return sub[r];\n }\n std::vector<A> all(){\n  root(0);auto\
    \ a=sub;\n  for(size_t i=1;i<order.size();++i){\n   int v=order[i],edge=back[v],p=to(edge);\n\
    \   A part=lift(edge,sub[v]);\n   A rest{(a[p].x-part.x+Policy::mod)%Policy::mod,(a[p].y-part.y+Policy::mod)%Policy::mod};\n\
    \   a[v]=Policy{}.combine(sub[v],lift(edge^1,rest));\n  }\n  return a;\n }\n};\n\
    \nstruct Ordered{\n using value_type=std::string;using vertex_type=char;using\
    \ edge_type=char;\n struct map_type{std::string a,b;bool keep;};\n std::string\
    \ identity()const{return {};}\n std::string combine(std::string a,std::string\
    \ b)const{return a+b;}\n std::string finish(char v,std::string x)const{return\
    \ x+v;}\n std::string lift(char e,std::string x)const{return e+x;}\n map_type\
    \ pass(char v,char e,std::string a,std::string b)const{return {a+e,b+v,true};}\n\
    \ map_type identity_map()const{return {{},{},true};}\n map_type constant(std::string\
    \ x)const{return {x,{},false};}\n std::string apply(map_type f,std::string x)const{return\
    \ f.a+(f.keep?x:f.b)+(f.keep?f.b:\"\");}\n map_type compose(map_type f,map_type\
    \ g)const{\n  if(!f.keep)return f;\n  if(!g.keep)return constant(apply(f,apply(g,{})));\n\
    \  return {f.a+g.a,g.b+f.b,true};\n }\n};\nint main(){\n eez::fast::DynamicReroot<Ordered>\
    \ ordered({'A','B','C'},{{0,2,'x','z'},{0,1,'w','y'}},{});\n assert(ordered.root(0)==\"\
    zCyBA\"&&ordered.root(1)==\"wzCAB\"&&ordered.root(2)==\"xyBAC\");\n ordered.set_vertex(2,'D');\n\
    \ assert(ordered.message(1,0)==\"zDA\"&&ordered.root(1)==\"wzDAB\");\n\n std::mt19937\
    \ rng(4831);\n for(int tc=0;tc<300;++tc){\n  int n=2+rng()%36;\n  auto value=[&]{return\
    \ static_cast<long long>(rng()%Policy::mod);};\n  auto random_edge=[&]{return\
    \ A{value(),value()};};\n  std::vector<long long> a(n);for(auto&x:a)x=value();\n\
    \  std::vector<D::Edge> e;\n  for(int i=1;i<n;++i)if(rng()%4 || e.empty()){\n\
    \   int u=i,v=rng()%i;if(rng()%2)std::swap(u,v);\n   e.push_back({u,v,random_edge(),random_edge()});\n\
    \  }\n  std::shuffle(e.begin(),e.end(),rng);\n  D d(a,e,{});Ref ref(a,e);\n  for(int\
    \ step=0;step<120;++step){\n   int id=rng()%e.size(),v=rng()%n;\n   if(step%2){auto\
    \ x=random_edge(),y=random_edge();d.set_edge(id,x,y);ref.edges[id].uv=x;ref.edges[id].vu=y;}\n\
    \   else{auto x=value();d.set_vertex(v,x);ref.weights[v]=x;}\n   assert(eq(d.root(v),ref.root(v)));\n\
    \   for(int u:{e[id].u,e[id].v})assert(eq(d.message(id,u),ref.root(u,id)));\n\
    \  }\n }\n D single({8},{},{});assert(eq(single.root(0),A{8,1}));\n int rejected=0;\n\
    \ try{(void)single.root(1);}catch(const std::out_of_range&){++rejected;}\n try{D\
    \ invalid({1,2,3},{{0,1,{1,0},{1,0}},{0,1,{1,0},{1,0}}},{});}\n catch(const std::invalid_argument&){++rejected;}\n\
    \ assert(rejected==2);\n}\n"
  dependsOn:
  - fast/tree/DynamicReroot.hpp
  isVerificationFile: false
  path: tests/dynamic_reroot.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_reroot.cpp
layout: document
redirect_from:
- /library/tests/dynamic_reroot.cpp
- /library/tests/dynamic_reroot.cpp.html
title: tests/dynamic_reroot.cpp
---
