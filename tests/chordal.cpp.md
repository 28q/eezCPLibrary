---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/Chordal.hpp
    title: "\u5F26\u30B0\u30E9\u30D5\u306E\u5224\u5B9A\u30FB\u5F69\u8272\u30FB\u6700\
      \u5927\u30AF\u30EA\u30FC\u30AF\u30FB\u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\
      \u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/Chordal.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/Chordal.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nclass Chordal {\n    using V = std::vector<int>;\n\
    \    using Graph = std::vector<V>;\n    V order_, hole_, color_, clique_, parent_;\n\
    \    Graph bags_;\n\n    // Only used on failure. Components of the as yet unchosen\
    \ subgraph\n    // at selection time v are subtrees of a reverse union forest.\n\
    \    static V obstruction(const Graph& g, const V& seq, const V& pos) {\n    \
    \    int n = int(seq.size());\n        V dsu(n,-1), rep(n), size(n);\n       \
    \ auto find = [&](int v) {\n            while (dsu[v]>=0) {\n                if\
    \ (dsu[dsu[v]]>=0) dsu[v] = dsu[dsu[v]];\n                v = dsu[v];\n      \
    \      }\n            return v;\n        };\n        Graph child(n);\n       \
    \ for (int i=n-1; i>=0; --i) {\n            int v = seq[i], a = v;\n         \
    \   for (int w : g[v]) if (pos[w] > i) {\n                int b = find(w);\n \
    \               if (a == b) continue;\n                child[v].push_back(rep[b]);\n\
    \                if (dsu[a] > dsu[b]) std::swap(a,b);\n                dsu[a]\
    \ += dsu[b]; dsu[b] = a;\n            }\n            rep[a] = v;\n           \
    \ size[v] = -dsu[a];\n        }\n\n        // Distinct earlier neighbors of a\
    \ subtree, minus internal vertices\n        // having a later neighbor, gives\
    \ its external boundary cardinality.\n        V stack, post;\n        for (int\
    \ v=0; v<n; ++v) if (dsu[v]<0) stack.push_back(rep[v]);\n        while (!stack.empty())\
    \ {\n            int v = stack.back(); stack.pop_back();\n            post.push_back(v);\n\
    \            for (int w : child[v]) stack.push_back(w);\n        }\n        std::reverse(post.begin(),post.end());\n\
    \        V bit(n+1), last(n), inside(n+1);\n        auto add = [&](int i,int d){\
    \ for (; i<=n; i+=i&-i) bit[i]+=d; };\n        auto sum = [&](int i){ int s=0;\
    \ for (; i; i-=i&-i) s+=bit[i]; return s; };\n        int first = n;\n       \
    \ for (int i=1; i<=n; ++i) {\n            int v = post[i-1], earlier = 0;\n  \
    \          for (int w : g[v]) if (pos[w]<pos[v]) {\n                ++earlier;\n\
    \                if (last[w]) add(last[w],-1);\n                add(i,1);\n  \
    \              last[w] = i;\n            }\n            inside[i] = inside[i-1]+(earlier\
    \ < int(g[v].size()));\n            int j = i-size[v];\n            int boundary\
    \ = sum(i)-sum(j)-(inside[i]-inside[j]);\n            if (boundary > earlier)\
    \ first = std::min(first,pos[v]);\n        }\n        if (first == n) throw std::logic_error(\"\
    Chordal boundary\");\n        int p = seq[first], w = -1, u = -1;\n        V pred(n,-1),\
    \ adj(n), queue{p};\n        for (int v : g[p]) adj[v] = 1;\n        pred[p] =\
    \ p;\n        for (int i=0; i<int(queue.size()) && u<0; ++i) {\n            int\
    \ v = queue[i];\n            for (int x : g[v]) {\n                if (pos[x]<first)\
    \ {\n                    if (!adj[x]) { w = v; u = x; break; }\n             \
    \   } else if (pred[x]<0) {\n                    pred[x] = v;\n              \
    \      queue.push_back(x);\n                }\n            }\n        }\n    \
    \    if (u<0) throw std::logic_error(\"Chordal path\");\n\n        // Here u is\
    \ not adjacent to p but belongs to the clique boundary.\n        // MCS guarantees\
    \ some earlier neighbor x of p is not adjacent to w.\n        std::fill(adj.begin(),adj.end(),0);\n\
    \        for (int v : g[w]) adj[v] = 1;\n        int x = -1;\n        for (int\
    \ v : g[p]) if (pos[v]<first && !adj[v]) { x = v; break; }\n        if (x<0) throw\
    \ std::logic_error(\"Chordal witness\");\n        std::fill(adj.begin(),adj.end(),0);\n\
    \        for (int v : g[x]) adj[v] = 1;\n        V cycle{u};\n        for (int\
    \ v=w;; v=pred[v]) {\n            cycle.push_back(v);\n            if (adj[v])\
    \ break;\n        }\n        cycle.push_back(x);\n        return cycle;\n    }\n\
    \npublic:\n    struct Solution {\n        __int128_t weight = 0;\n        V ids;\n\
    \        std::vector<long long> cover; // multiplicity of each elimination clique\n\
    \    };\n\n    Chordal(int n,const std::vector<std::pair<int,int>>& edges) {\n\
    \        if (n<0) throw std::invalid_argument(\"Chordal size\");\n        if (n>INT_MAX/4)\
    \ throw std::length_error(\"Chordal size\");\n        Graph g(n);\n        for\
    \ (auto [u,v] : edges) {\n            if (u<0 || v<0 || u>=n || v>=n) throw std::out_of_range(\"\
    Chordal endpoint\");\n            if (u!=v) { g[u].push_back(v); g[v].push_back(u);\
    \ }\n        }\n        V mark(n,-1);\n        for (int v=0; v<n; ++v) {\n   \
    \         int k = 0;\n            for (int w : g[v]) if (mark[w]!=v) {\n     \
    \           mark[w] = v;\n                g[v][k++] = w;\n            }\n    \
    \        g[v].resize(k);\n        }\n        // Maximum cardinality search with\
    \ stale entries in lower buckets.\n        Graph bucket(n), children(n), bag(n);\n\
    \        V seq, degree(n), pos(n,-1), parent(n,-1);\n        int best = 0;\n \
    \       for (int i=0; i<n; ++i) bucket[0].push_back(i);\n        for (int i=0;\
    \ i<n; ++i) {\n            while (bucket[best].empty() || pos[bucket[best].back()]>=0)\
    \ {\n                if (bucket[best].empty()) --best;\n                else bucket[best].pop_back();\n\
    \            }\n            int v = bucket[best].back();\n            bucket[best].pop_back();\n\
    \            seq.push_back(v);\n            pos[v] = i;\n            bag[v].push_back(v);\n\
    \            for (int w : g[v]) {\n                if (pos[w]<0) {\n         \
    \           bucket[++degree[w]].push_back(w);\n                    best = std::max(best,degree[w]);\n\
    \                } else {\n                    bag[v].push_back(w);\n        \
    \            if (parent[v]<0 || pos[w]>pos[parent[v]]) parent[v] = w;\n      \
    \          }\n            }\n            if (parent[v]>=0) children[parent[v]].push_back(v);\n\
    \        }\n        // The earlier neighbors of v must lie in the clique of the\n\
    \        // latest such neighbor. Group by that parent for a linear check.\n \
    \       std::fill(mark.begin(),mark.end(),-1);\n        for (int p : seq) {\n\
    \            for (int x : bag[p]) mark[x] = p;\n            for (int v : children[p])\
    \ for (int x : bag[v]) if (x!=v && mark[x]!=p) {\n                hole_ = obstruction(g,seq,pos);\n\
    \                return;\n            }\n        }\n        color_.assign(n,-1);\n\
    \        std::fill(mark.begin(),mark.end(),-1);\n        int largest = -1;\n \
    \       for (int v : seq) {\n            if (largest<0 || bag[v].size()>bag[largest].size())\
    \ largest = v;\n            for (int w : bag[v]) if (w!=v) mark[color_[w]] = v;\n\
    \            int c = 0;\n            while (mark[c]==v) ++c;\n            color_[v]\
    \ = c;\n        }\n        if (largest>=0) clique_ = bag[largest];\n        order_.assign(seq.rbegin(),seq.rend());\n\
    \        parent_ = std::move(parent);\n        bags_ = std::move(bag);\n    }\n\
    \    bool chordal() const { return hole_.empty(); }\n    const V& order() const\
    \ { return order_; }\n    const V& hole() const { return hole_; }\n    const V&\
    \ color() const { return color_; }\n    const V& clique() const { return clique_;\
    \ }\n    const Graph& bags() const { return bags_; }\n    const V& parent() const\
    \ { return parent_; }\n\n    // Raise a clique price only when its first eliminated\
    \ vertex is still\n    // undercovered. In reverse, hit every positive-price clique\
    \ exactly once.\n    Solution independent(const std::vector<long long>& weights)\
    \ const {\n        if (!chordal()) throw std::logic_error(\"Chordal hole\");\n\
    \        if (weights.size()!=order_.size()) throw std::invalid_argument(\"Chordal\
    \ weights\");\n        Solution ans;\n        ans.cover.assign(weights.size(),0);\n\
    \        std::vector<__int128_t> need(weights.begin(),weights.end());\n      \
    \  for (int v : order_) if (need[v]>0) {\n            auto d = static_cast<long\
    \ long>(need[v]);\n            ans.cover[v] = d;\n            for (int w : bags_[v])\
    \ need[w]-=d;\n        }\n        std::vector<unsigned char> used(weights.size());\n\
    \        for (auto it=order_.rbegin(); it!=order_.rend(); ++it) {\n          \
    \  int v = *it;\n            if (!ans.cover[v]) continue;\n            bool hit\
    \ = false;\n            for (int w : bags_[v]) if (used[w]) { hit = true; break;\
    \ }\n            if (!hit) {\n                ans.ids.push_back(v);\n        \
    \        used[v] = 1;\n                ans.weight += weights[v];\n           \
    \ }\n        }\n        return ans;\n    }\n};\n\n} // namespace eez::fast\n#line\
    \ 2 \"tests/chordal.cpp\"\n#include <bit>\n#include <cassert>\n#include <random>\n\
    using eez::fast::Chordal;\nusing E=std::pair<int,int>;\nusing W=__int128_t;\n\n\
    bool induced_cycle_exists(const std::vector<unsigned>& adj){\n unsigned full=(1u<<adj.size())-1;\n\
    \ for(unsigned s=1;s<=full;++s){\n  if(std::popcount(s)<4)continue;\n  bool deg2=true;\n\
    \  for(unsigned a=s;a;a&=a-1)if(std::popcount(adj[std::countr_zero(a)]&s)!=2){deg2=false;break;}\n\
    \  if(!deg2)continue;\n  unsigned seen=s&-s,q=seen;\n  while(q){unsigned v=std::countr_zero(q);q&=q-1;unsigned\
    \ more=(adj[v]&s)&~seen;seen|=more;q|=more;}\n  if(seen==s)return true;\n }\n\
    \ return false;\n}\nvoid test(int n,const std::vector<E>& e,const std::vector<long\
    \ long>& w){\n Chordal g(n,e);std::vector<unsigned> adj(n);\n for(auto [u,v]:e)if(u!=v){adj[u]|=1u<<v;adj[v]|=1u<<u;}\n\
    \ auto near=[&](int a,int b){return bool(adj[a]>>b&1);};\n assert(g.chordal()==!induced_cycle_exists(adj));\n\
    \ if(!g.chordal()){\n  auto h=g.hole();assert(h.size()>=4);\n  unsigned seen=0;\n\
    \  for(int i=0;i<int(h.size());++i){\n   assert(0<=h[i]&&h[i]<n&&!(seen>>h[i]&1));\n\
    \   seen|=1u<<h[i];\n   for(int j=0;j<i;++j)assert(near(h[i],h[j])==(j+1==i||(!j&&i+1==int(h.size()))));\n\
    \  }\n  return;\n }\n const auto& seq=g.order();const auto& bag=g.bags();auto&\
    \ paint=g.color();\n assert(int(seq.size())==n&&int(paint.size())==n);\n unsigned\
    \ suffix=(1u<<n)-1;\n for(int u:seq){\n  assert(0<=u&&u<n&&(suffix>>u&1));suffix^=1u<<u;\n\
    \  unsigned x=suffix&adj[u],b=0;\n  for(int v:bag[u]){assert(!(b>>v&1));b|=1u<<v;}\n\
    \  assert(b==(x|(1u<<u)));\n  for(unsigned y=x;y;y&=y-1)assert((adj[std::countr_zero(y)]&(y&(y-1)))==(y&(y-1)));\n\
    \  int closest=-1;for(int v:seq)if(x>>v&1){closest=v;break;}\n  assert(g.parent()[u]==closest);\n\
    \ }\n int chromatic=0;\n for(int u=0;u<n;++u){\n  assert(paint[u]>=0);chromatic=std::max(chromatic,paint[u]+1);\n\
    \  for(int v=0;v<u;++v)if(near(u,v))assert(paint[u]!=paint[v]);\n }\n assert(chromatic==int(g.clique().size()));\n\
    \ for(int u:g.clique())for(int v:g.clique())if(u!=v)assert(near(u,v));\n auto\
    \ result=g.independent(w);\n unsigned included=0;W got=0,sum=0,opt=0;\n for(int\
    \ u:result.ids){assert(!(included>>u&1)&&!(adj[u]&included));included|=1u<<u;got+=w[u];}\n\
    \ std::vector<W> cover(n);\n for(int i=0;i<n;++i){\n  assert(result.cover[i]>=0);sum+=result.cover[i];\n\
    \  for(int u:bag[i])cover[u]+=result.cover[i];\n }\n for(int i=0;i<n;++i)assert(cover[i]>=w[i]);\n\
    \ for(unsigned s=1;s<(1u<<n);++s){\n  bool ok=true;W x=0;\n  for(unsigned y=s;y;y&=y-1){\n\
    \   int v=std::countr_zero(y);if(adj[v]&s){ok=false;break;}x+=w[v];\n  }\n  if(ok)opt=std::max(opt,x);\n\
    \ }\n assert(got==sum&&sum==result.weight&&result.weight==opt);\n}\nint main(){\n\
    \ test(0,{},{});\n std::vector<E> all;\n for(int u=0;u<6;++u)for(int v=0;v<u;++v)all.emplace_back(u,v);\n\
    \ for(unsigned s=0;s<(1u<<all.size());++s){\n  std::vector<E> e;\n  for(unsigned\
    \ i=0;i<all.size();++i)if(s>>i&1){e.push_back(all[i]);if(i%5==0)e.push_back(all[i]);}\n\
    \  if(s%7==0)e.emplace_back(2,2);\n  test(6,e,{1,LLONG_MAX,-9,5,LLONG_MIN,19});\n\
    \ }\n std::mt19937 rng(82889);\n for(int tc=0;tc<280;++tc){\n  int n=1+rng()%12;\n\
    \  std::vector<E> e;\n  std::vector<long long> w(n);\n  for(int u=0;u<n;++u){\n\
    \   w[u]=int(rng()%100)-20;\n   for(int v=0;v<u;++v)if(rng()%3==0)e.emplace_back(u,v);\n\
    \  }\n  test(n,e,w);\n }\n std::vector<E> cycle;\n const int n=100001;\n for(int\
    \ i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);\n Chordal long_cycle(n,cycle);\n\
    \ assert(!long_cycle.chordal()&&int(long_cycle.hole().size())==n);\n for(int i=0;i<n;++i){int\
    \ x=long_cycle.hole()[i],y=long_cycle.hole()[(i+1)%n];assert(std::abs(x-y)==1||std::abs(x-y)==n-1);}\n\
    \ int rejected=0;\n try{(void)long_cycle.independent({});}catch(const std::logic_error&){++rejected;}\n\
    \ try{(void)Chordal(1,{}).independent({});}catch(const std::invalid_argument&){++rejected;}\n\
    \ try{(void)Chordal(1,{{0,1}});}catch(const std::out_of_range&){++rejected;}\n\
    \ assert(rejected==3);\n}\n"
  code: "#include \"../fast/graph/Chordal.hpp\"\n#include <bit>\n#include <cassert>\n\
    #include <random>\nusing eez::fast::Chordal;\nusing E=std::pair<int,int>;\nusing\
    \ W=__int128_t;\n\nbool induced_cycle_exists(const std::vector<unsigned>& adj){\n\
    \ unsigned full=(1u<<adj.size())-1;\n for(unsigned s=1;s<=full;++s){\n  if(std::popcount(s)<4)continue;\n\
    \  bool deg2=true;\n  for(unsigned a=s;a;a&=a-1)if(std::popcount(adj[std::countr_zero(a)]&s)!=2){deg2=false;break;}\n\
    \  if(!deg2)continue;\n  unsigned seen=s&-s,q=seen;\n  while(q){unsigned v=std::countr_zero(q);q&=q-1;unsigned\
    \ more=(adj[v]&s)&~seen;seen|=more;q|=more;}\n  if(seen==s)return true;\n }\n\
    \ return false;\n}\nvoid test(int n,const std::vector<E>& e,const std::vector<long\
    \ long>& w){\n Chordal g(n,e);std::vector<unsigned> adj(n);\n for(auto [u,v]:e)if(u!=v){adj[u]|=1u<<v;adj[v]|=1u<<u;}\n\
    \ auto near=[&](int a,int b){return bool(adj[a]>>b&1);};\n assert(g.chordal()==!induced_cycle_exists(adj));\n\
    \ if(!g.chordal()){\n  auto h=g.hole();assert(h.size()>=4);\n  unsigned seen=0;\n\
    \  for(int i=0;i<int(h.size());++i){\n   assert(0<=h[i]&&h[i]<n&&!(seen>>h[i]&1));\n\
    \   seen|=1u<<h[i];\n   for(int j=0;j<i;++j)assert(near(h[i],h[j])==(j+1==i||(!j&&i+1==int(h.size()))));\n\
    \  }\n  return;\n }\n const auto& seq=g.order();const auto& bag=g.bags();auto&\
    \ paint=g.color();\n assert(int(seq.size())==n&&int(paint.size())==n);\n unsigned\
    \ suffix=(1u<<n)-1;\n for(int u:seq){\n  assert(0<=u&&u<n&&(suffix>>u&1));suffix^=1u<<u;\n\
    \  unsigned x=suffix&adj[u],b=0;\n  for(int v:bag[u]){assert(!(b>>v&1));b|=1u<<v;}\n\
    \  assert(b==(x|(1u<<u)));\n  for(unsigned y=x;y;y&=y-1)assert((adj[std::countr_zero(y)]&(y&(y-1)))==(y&(y-1)));\n\
    \  int closest=-1;for(int v:seq)if(x>>v&1){closest=v;break;}\n  assert(g.parent()[u]==closest);\n\
    \ }\n int chromatic=0;\n for(int u=0;u<n;++u){\n  assert(paint[u]>=0);chromatic=std::max(chromatic,paint[u]+1);\n\
    \  for(int v=0;v<u;++v)if(near(u,v))assert(paint[u]!=paint[v]);\n }\n assert(chromatic==int(g.clique().size()));\n\
    \ for(int u:g.clique())for(int v:g.clique())if(u!=v)assert(near(u,v));\n auto\
    \ result=g.independent(w);\n unsigned included=0;W got=0,sum=0,opt=0;\n for(int\
    \ u:result.ids){assert(!(included>>u&1)&&!(adj[u]&included));included|=1u<<u;got+=w[u];}\n\
    \ std::vector<W> cover(n);\n for(int i=0;i<n;++i){\n  assert(result.cover[i]>=0);sum+=result.cover[i];\n\
    \  for(int u:bag[i])cover[u]+=result.cover[i];\n }\n for(int i=0;i<n;++i)assert(cover[i]>=w[i]);\n\
    \ for(unsigned s=1;s<(1u<<n);++s){\n  bool ok=true;W x=0;\n  for(unsigned y=s;y;y&=y-1){\n\
    \   int v=std::countr_zero(y);if(adj[v]&s){ok=false;break;}x+=w[v];\n  }\n  if(ok)opt=std::max(opt,x);\n\
    \ }\n assert(got==sum&&sum==result.weight&&result.weight==opt);\n}\nint main(){\n\
    \ test(0,{},{});\n std::vector<E> all;\n for(int u=0;u<6;++u)for(int v=0;v<u;++v)all.emplace_back(u,v);\n\
    \ for(unsigned s=0;s<(1u<<all.size());++s){\n  std::vector<E> e;\n  for(unsigned\
    \ i=0;i<all.size();++i)if(s>>i&1){e.push_back(all[i]);if(i%5==0)e.push_back(all[i]);}\n\
    \  if(s%7==0)e.emplace_back(2,2);\n  test(6,e,{1,LLONG_MAX,-9,5,LLONG_MIN,19});\n\
    \ }\n std::mt19937 rng(82889);\n for(int tc=0;tc<280;++tc){\n  int n=1+rng()%12;\n\
    \  std::vector<E> e;\n  std::vector<long long> w(n);\n  for(int u=0;u<n;++u){\n\
    \   w[u]=int(rng()%100)-20;\n   for(int v=0;v<u;++v)if(rng()%3==0)e.emplace_back(u,v);\n\
    \  }\n  test(n,e,w);\n }\n std::vector<E> cycle;\n const int n=100001;\n for(int\
    \ i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);\n Chordal long_cycle(n,cycle);\n\
    \ assert(!long_cycle.chordal()&&int(long_cycle.hole().size())==n);\n for(int i=0;i<n;++i){int\
    \ x=long_cycle.hole()[i],y=long_cycle.hole()[(i+1)%n];assert(std::abs(x-y)==1||std::abs(x-y)==n-1);}\n\
    \ int rejected=0;\n try{(void)long_cycle.independent({});}catch(const std::logic_error&){++rejected;}\n\
    \ try{(void)Chordal(1,{}).independent({});}catch(const std::invalid_argument&){++rejected;}\n\
    \ try{(void)Chordal(1,{{0,1}});}catch(const std::out_of_range&){++rejected;}\n\
    \ assert(rejected==3);\n}\n"
  dependsOn:
  - fast/graph/Chordal.hpp
  isVerificationFile: false
  path: tests/chordal.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/chordal.cpp
layout: document
redirect_from:
- /library/tests/chordal.cpp
- /library/tests/chordal.cpp.html
title: tests/chordal.cpp
---
