---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  - icon: ':warning:'
    path: daily/tree/NearestActiveTreeVertex.hpp
    title: "\u68EE\u4E0A\u306E\u6700\u5BC4\u308A\u6709\u52B9\u9802\u70B9"
  - icon: ':warning:'
    path: fast/tree/IncrementalNearestTreeVertex.hpp
    title: "\u68EE\u3067\u306E\u9802\u70B9\u306E\u6709\u52B9\u5316\u3068\u6700\u5BC4\
      \u308A\u6709\u52B9\u9802\u70B9\u306E\u691C\u7D22\uFF08\u8FFD\u52A0\u306E\u307F\
      \uFF09"
  - icon: ':warning:'
    path: fast/tree/LinearVertexDecomposition.hpp
    title: "\u90E8\u5206\u6728\u30B5\u30A4\u30BA\u306E XOR \u306B\u3088\u308B\u7DDA\
      \u5F62\u6642\u9593\u306E\u9802\u70B9\u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/tree/IncrementalNearestTreeVertex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/IncrementalNearestTreeVertex.hpp.html\n\
    #line 2 \"fast/tree/LinearVertexDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/LinearVertexDecomposition.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \nnamespace vertex_decomposition_detail {\n// A preorder with contiguous subtrees,\
    \ shared with the constant-time LCA index.\nstruct Forest {\n    std::vector<int>\
    \ parent, order;\n    Forest(int n, std::span<const std::pair<int,int>> edges)\
    \ {\n        if (n < 0 || edges.size() > std::size_t(n ? n-1 : 0))\n         \
    \   throw std::invalid_argument(\"expected a forest\");\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (auto [u,v] : edges) {\n            if (u < 0 || v < 0 ||\
    \ u >= n || v >= n)\n                throw std::out_of_range(\"forest endpoint\"\
    );\n            g[u].push_back(v);\n            g[v].push_back(u);\n        }\n\
    \        parent.assign(n,-2);\n        order.reserve(n);\n        std::vector<int>\
    \ stack;\n        for (int r=0; r<n; ++r) if (parent[r] == -2) {\n           \
    \ stack.push_back(r);\n            parent[r] = -1;\n            while (!stack.empty())\
    \ {\n                int u = stack.back();\n                stack.pop_back();\n\
    \                order.push_back(u);\n                for (int v : g[u]) if (v\
    \ != parent[u]) {\n                    if (parent[v] != -2) throw std::invalid_argument(\"\
    cycle in forest\");\n                    parent[v] = u;\n                    stack.push_back(v);\n\
    \                }\n            }\n        }\n    }\n};\n\n// https://www.luogu.com.cn/article/2mnmg3kj\n\
    struct Ranking {\n    std::vector<int> up, key;\n\nprivate:\n\n    // Merge the\
    \ two upward paths, leaving the untouched tail in place.\n    void link(int x,\
    \ int y) {\n        int first;\n        int* tail = &first;\n        while (x\
    \ != -1 && y != -1) {\n            if (key[x] > key[y]) std::swap(x,y);\n    \
    \        *tail = x;\n            tail = &up[x];\n            x = *tail;\n    \
    \    }\n        *tail = (x == -1 ? y : x);\n    }\n\npublic:\n    explicit Ranking(const\
    \ Forest& f) : up(f.order.size(),-1), key(f.order.size()) {\n        std::vector<int>\
    \ size(f.order.size(),1);\n        for (auto it=f.order.rbegin(); it!=f.order.rend();\
    \ ++it) {\n            int u=*it, p=f.parent[u];\n            key[u] ^= size[u];\n\
    \            if (p != -1) {\n                size[p] += size[u];\n           \
    \     key[p] ^= size[u];\n            }\n        }\n        // Priorities are\
    \ fixed before any edge is added.\n        for (int v : f.order) if (f.parent[v]\
    \ != -1) link(v,f.parent[v]);\n    }\n};\n} // namespace vertex_decomposition_detail\n\
    \n// Vertex ranking by subtree-size carries. The separators need not be centroids.\n\
    class LinearVertexDecomposition {\n    vertex_decomposition_detail::Ranking rank_;\n\
    \    std::vector<int> roots_;\n    std::vector<std::vector<int>> children_;\n\n\
    public:\n    LinearVertexDecomposition(int n, std::span<const std::pair<int,int>>\
    \ edges)\n        : rank_(vertex_decomposition_detail::Forest(n,edges)), children_(n)\
    \ {\n        for (int v=0; v<n; ++v) {\n            if (parent(v) == -1) roots_.push_back(v);\n\
    \            else children_[parent(v)].push_back(v);\n        }\n    }\n\n   \
    \ int size() const { return int(rank_.up.size()); }\n    int parent(int v) const\
    \ { return rank_.up.at(v); }\n    int priority(int v) const { return rank_.key.at(v);\
    \ }\n    int level(int v) const { return std::bit_width(unsigned(priority(v)))-1;\
    \ }\n    int get_root() const { return roots_.empty() ? -1 : roots_.front(); }\n\
    \    const std::vector<int>& roots() const { return roots_; }\n    const std::vector<std::vector<int>>&\
    \ get() const { return children_; }\n};\n\n} // namespace eez::fast\n#line 4 \"\
    fast/tree/IncrementalNearestTreeVertex.hpp\"\n#include <cstdint>\n#include <optional>\n\
    \nnamespace eez::fast {\n\nclass IncrementalNearestTreeVertex {\npublic:\n   \
    \ struct Hit { int vertex; std::int64_t distance; };\n\nprivate:\n    using Forest\
    \ = vertex_decomposition_detail::Forest;\n    // Schieber-Vishkin LCA on the original\
    \ forest. Each strip consists of\n    // vertices with the same inlabel. Only\
    \ same-component pairs are queried.\n    std::vector<int> parent_, depth_, head_,\
    \ up_;\n    std::vector<unsigned> label_, mask_;\n    std::vector<std::pair<int,int>>\
    \ best_;\n    std::vector<bool> active_;\n\n    static unsigned low(unsigned x)\
    \ { return x & -x; }\n\n    // The first vertex of the common strip encountered\
    \ when climbing from v.\n    int enter(int v, unsigned strip) const {\n      \
    \  if (low(label_[v]) == strip) return v;\n        unsigned child = std::bit_floor(mask_[v]\
    \ & (strip-1));\n        unsigned id = (label_[v] & -(child << 1)) | child;\n\
    \        return parent_[head_[id]];\n    }\n    int distance(int u, int v) const\
    \ {\n        unsigned split = std::bit_floor(label_[u] ^ label_[v]);\n       \
    \ unsigned strip = low(mask_[u] & mask_[v] & (split ? -split : ~0u));\n      \
    \  int a = enter(u,strip), b = enter(v,strip);\n        int d = std::min(depth_[a],depth_[b]);\n\
    \        return (depth_[u]-d) + (depth_[v]-d);\n    }\n\n    explicit IncrementalNearestTreeVertex(Forest\
    \ f)\n        : depth_(f.order.size()), head_(f.order.size()+1),\n          label_(f.order.size()),\
    \ mask_(f.order.size()),\n          best_(f.order.size(),{int(f.order.size()),-1}),\
    \ active_(f.order.size()) {\n        up_ = vertex_decomposition_detail::Ranking(f).up;\n\
    \        parent_ = std::move(f.parent);\n        unsigned timer = 0;\n       \
    \ for (int v : f.order) label_[v] = ++timer;\n        // In each subtree select\
    \ the preorder number with largest lowbit.\n        for (auto it=f.order.rbegin();\
    \ it!=f.order.rend(); ++it) {\n            int v=*it, p=parent_[v];\n        \
    \    head_[label_[v]] = v;\n            if (p != -1 && low(label_[v]) > low(label_[p]))\
    \ label_[p] = label_[v];\n        }\n        for (int v : f.order) {\n       \
    \     int p = parent_[v];\n            if (p != -1) {\n                depth_[v]\
    \ = depth_[p]+1;\n                mask_[v] = mask_[p];\n            }\n      \
    \      mask_[v] |= low(label_[v]);\n        }\n    }\n\npublic:\n    IncrementalNearestTreeVertex(int\
    \ n, std::span<const std::pair<int,int>> edges)\n        : IncrementalNearestTreeVertex(Forest(n,edges))\
    \ {}\n\n    bool active(int v) const { return active_.at(v); }\n    bool activate(int\
    \ v) {\n        if (active(v)) return false;\n        active_[v] = true;\n   \
    \     for (int c=v; c!=-1; c=up_[c])\n            best_[c] = std::min(best_[c],std::pair{distance(v,c),v});\n\
    \        return true;\n    }\n    std::optional<Hit> nearest(int v) const {\n\
    \        if (active(v)) return Hit{v,0};\n        std::optional<Hit> ans;\n  \
    \      for (int c=v; c!=-1; c=up_[c]) {\n            auto [d,w] = best_[c];\n\
    \            if (w == -1) continue;\n            std::int64_t cost = std::int64_t(d)\
    \ + distance(v,c);\n            if (!ans || cost < ans->distance || (cost == ans->distance\
    \ && w < ans->vertex))\n                ans = Hit{w,cost};\n        }\n      \
    \  return ans;\n    }\n};\n\n} // namespace eez::fast\n#line 2 \"daily/tree/NearestActiveTreeVertex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #line 8 \"daily/tree/CentroidDecomposition.hpp\"\n\nnamespace eez::daily {\n\n\
    // Unweighted forest. dist[v][i] is the original-tree distance to the\n// centroid\
    \ ancestor at depth i (if distances were requested).\nstruct CentroidDecomposition\
    \ {\n    std::vector<int> parent, level;\n    std::vector<std::vector<int>> dist;\n\
    \n    CentroidDecomposition(int n, std::span<const std::pair<int,int>> edges,\n\
    \                          bool store_distances = false) {\n        if (n < 0\
    \ || edges.size() > (n ? std::size_t(n - 1) : 0))\n            throw std::invalid_argument(\"\
    expected a forest\");\n        std::vector<std::vector<int>> adj(n);\n       \
    \ for (auto [u, v] : edges) {\n            if (u < 0 || v < 0 || u >= n || v >=\
    \ n) throw std::out_of_range(\"forest endpoint\");\n            adj[u].push_back(v);\
    \ adj[v].push_back(u);\n        }\n        parent.assign(n, -1); level.assign(n,\
    \ -1);\n        if (store_distances) dist.resize(n);\n        std::vector<int>\
    \ tree_parent(n), sub(n), seen(n, -1), order;\n        std::vector<std::pair<int,int>>\
    \ todo;\n        int epoch = 0;\n        for (int root = 0; root < n; ++root)\
    \ if (level[root] < 0) {\n            todo.emplace_back(root, -1);\n         \
    \   while (!todo.empty()) {\n                auto [s, p] = todo.back(); todo.pop_back();\n\
    \                order.assign(1, s); tree_parent[s] = -1; seen[s] = epoch;\n \
    \               for (std::size_t k = 0; k < order.size(); ++k) {\n           \
    \         int u = order[k]; sub[u] = 1;\n                    for (int v : adj[u])\
    \ if (level[v] < 0 && v != tree_parent[u]) {\n                        if (seen[v]\
    \ == epoch) throw std::invalid_argument(\"forest has a cycle\");\n           \
    \             seen[v] = epoch; tree_parent[v] = u; order.push_back(v);\n     \
    \               }\n                }\n                ++epoch;\n             \
    \   const int count = int(order.size());\n                // Follow the only child\
    \ whose subtree exceeds half, if it exists.\n                int c = s;\n    \
    \            for (auto it = order.rbegin(); it != order.rend(); ++it) {\n    \
    \                int u = *it;\n                    if (tree_parent[u] >= 0) sub[tree_parent[u]]\
    \ += sub[u];\n                    if (sub[u] > count / 2 && c == s) c = u;\n \
    \               }\n                parent[c] = p; level[c] = p == -1 ? 0 : level[p]\
    \ + 1;\n                if (store_distances) {\n                    order.assign(1,\
    \ c); tree_parent[c] = -1; dist[c].push_back(0);\n                    for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                        int u = order[k];\n\
    \                        for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"daily/tree/NearestActiveTreeVertex.hpp\"\
    \n#include <set>\n#line 12 \"daily/tree/NearestActiveTreeVertex.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct NearestActiveTreeHit { int vertex; std::int64_t distance;\
    \ };\n\nclass NearestActiveTreeVertex {\n    CentroidDecomposition tree_;\n  \
    \  std::vector<std::set<std::pair<int,int>>> available_;\n    std::vector<bool>\
    \ active_;\n\n    void check(int v) const {\n        if (v<0 || static_cast<std::size_t>(v)>=active_.size())\
    \ throw std::out_of_range(\"active tree vertex\");\n    }\n\npublic:\n    NearestActiveTreeVertex(int\
    \ n,std::span<const std::pair<int,int>> edges)\n        :tree_(n,edges,true),available_(n),active_(n)\
    \ {}\n    bool active(int v) const { check(v); return active_[v]; }\n    bool\
    \ set_active(int v,bool value=true) {\n        check(v);\n        if (active_[v]==value)\
    \ return false;\n        active_[v]=value;\n        for (int c=v;c!=-1;c=tree_.parent[c])\
    \ {\n            const std::pair key{tree_.dist[v][tree_.level[c]],v};\n     \
    \       if (value) available_[c].insert(key);\n            else available_[c].erase(key);\n\
    \        }\n        return true;\n    }\n    std::optional<NearestActiveTreeHit>\
    \ nearest(int v) const {\n        check(v);\n        std::optional<std::pair<std::int64_t,int>>\
    \ best;\n        for (int c=v;c!=-1;c=tree_.parent[c]) if (!available_[c].empty())\
    \ {\n            const auto [d,w]=*available_[c].begin();\n            const std::pair\
    \ candidate{std::int64_t(d)+tree_.dist[v][tree_.level[c]],w};\n            if\
    \ (!best || candidate<*best) best=candidate;\n        }\n        if (!best) return\
    \ std::nullopt;\n        return NearestActiveTreeHit{best->second,best->first};\n\
    \    }\n};\n}  // namespace eez::daily\n#line 3 \"tests/linear_vertex_decomposition.cpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n\nusing namespace\
    \ std;\nusing eez::fast::LinearVertexDecomposition;\nusing eez::fast::IncrementalNearestTreeVertex;\n\
    using Edges = vector<pair<int,int>>;\n\ntemplate<class Error, class F> void rejects(F\
    \ f) {\n    try { f(); } catch (const Error&) { return; }\n    assert(false);\n\
    }\n\nvoid check(int n, const Edges& edges, mt19937& rng) {\n    LinearVertexDecomposition\
    \ t(n,edges);\n    IncrementalNearestTreeVertex x(n,edges);\n    eez::daily::NearestActiveTreeVertex\
    \ ref(n,edges);\n    assert(t.size()==n && t.roots().size()==size_t(n)-edges.size());\n\
    \    assert(t.get_root()==(n ? t.roots().front() : -1));\n    vector<vector<int>>\
    \ g(n), dist(n,vector<int>(n,-1));\n    for (auto [a,b] : edges) { g[a].push_back(b);\
    \ g[b].push_back(a); }\n    vector<int> seen(n);\n    for (int r : t.roots())\
    \ { assert(t.parent(r)==-1); ++seen[r]; }\n    for (int u=0; u<n; ++u) {\n   \
    \     for (int v : t.get()[u]) {\n            ++seen[v];\n            assert(t.parent(v)==u\
    \ && t.level(u)>t.level(v));\n        }\n        assert(t.priority(u)%2==1 &&\
    \ t.level(u)<int(bit_width(unsigned(n))));\n        assert(!x.active(u) && !x.nearest(u));\n\
    \        vector<int> q{u}, peak(n,-1);\n        dist[u][u]=0;\n        peak[u]=u;\n\
    \        for (size_t i=0; i<q.size(); ++i) {\n            int v=q[i];\n      \
    \      // Check the maximum rank on every path against the decomposition LCA.\n\
    \            int a=u,b=v;\n            while (a!=b) {\n                assert(a!=-1\
    \ && b!=-1);\n                if (t.level(a)<t.level(b)) a=t.parent(a);\n    \
    \            else b=t.parent(b);\n            }\n            assert(a==peak[v]);\n\
    \            for (int w : g[v]) if (dist[u][w]<0) {\n                dist[u][w]=dist[u][v]+1;\n\
    \                assert(t.level(w)!=t.level(peak[v]));\n                peak[w]=t.level(w)>t.level(peak[v])\
    \ ? w : peak[v];\n                q.push_back(w);\n            }\n        }\n\
    \    }\n    for (int count : seen) assert(count==1);\n    vector<int> order(n);\n\
    \    iota(order.begin(),order.end(),0);\n    shuffle(order.begin(),order.end(),rng);\n\
    \    vector<int> on;\n    for (int u : order) {\n        assert(x.activate(u)\
    \ && x.active(u) && !x.activate(u));\n        ref.set_active(u);\n        on.push_back(u);\n\
    \        for (int v=0; v<n; ++v) {\n            pair<int,int> best{n,-1};\n  \
    \          for (int w : on) if (dist[v][w]>=0) best=min(best,pair{dist[v][w],w});\n\
    \            auto hit=x.nearest(v);\n            auto other=ref.nearest(v);\n\
    \            assert(bool(hit)==(best.second!=-1) && bool(hit)==bool(other));\n\
    \            if (hit) {\n                assert(hit->vertex==best.second && hit->distance==best.first);\n\
    \                assert(hit->vertex==other->vertex && hit->distance==other->distance);\n\
    \            }\n        }\n    }\n}\n\nint main() {\n    mt19937 rng(812345);\n\
    \    check(0,{},rng);\n    check(1,{},rng);\n    for (int n=2; n<=7; ++n) {\n\
    \        int total=1;\n        for (int i=2; i<n; ++i) total*=n;\n        for\
    \ (int code=0; code<total; ++code) {\n            int x=code;\n            vector<int>\
    \ degree(n,1), seq;\n            for (int i=2; i<n; ++i) {\n                seq.push_back(x%n);\n\
    \                ++degree[x%n];\n                x/=n;\n            }\n      \
    \      seq.push_back(n-1);\n            Edges edges;\n            for (int v :\
    \ seq) {\n                int u=int(find(degree.begin(),degree.end(),1)-degree.begin());\n\
    \                edges.emplace_back(u,v);\n                --degree[u]; --degree[v];\n\
    \            }\n            check(n,edges,rng);\n        }\n    }\n    for (int\
    \ run=0; run<500; ++run) {\n        int n=2+rng()%75;\n        Edges e;\n    \
    \    for (int i=1; i<n; ++i) if (run%2 || rng()%5) e.emplace_back(i,rng()%i);\n\
    \        shuffle(e.begin(),e.end(),rng);\n        check(n,e,rng);\n    }\n   \
    \ rejects<invalid_argument>([]{ LinearVertexDecomposition t(-1,{}); });\n    for\
    \ (Edges e : vector<Edges>{{{0,0}},{{0,1},{1,0}},{{0,1},{1,2},{2,0}}}) {\n   \
    \     rejects<invalid_argument>([&]{ IncrementalNearestTreeVertex t(4,e); });\n\
    \    }\n    rejects<out_of_range>([]{ LinearVertexDecomposition t(3,Edges{{0,3}});\
    \ });\n    rejects<out_of_range>([]{ IncrementalNearestTreeVertex(1,{}).activate(-1);\
    \ });\n    rejects<out_of_range>([]{ IncrementalNearestTreeVertex(0,{}).nearest(0);\
    \ });\n    for (int star : {0,1}) {\n        constexpr int n=200001;\n       \
    \ Edges e;\n        for (int i=1; i<n; ++i) e.emplace_back(i,star ? 0 : i-1);\n\
    \        IncrementalNearestTreeVertex t(n,e);\n        t.activate(n-1);\n    \
    \    assert(t.nearest(0)->distance==(star ? 1 : n-1));\n        t.activate(0);\n\
    \        auto h=t.nearest(n/2);\n        assert(h && h->vertex==0 && h->distance==(star\
    \ ? 1 : n/2));\n    }\n}\n"
  code: "#include \"../fast/tree/IncrementalNearestTreeVertex.hpp\"\n#include \"../daily/tree/NearestActiveTreeVertex.hpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n\nusing namespace\
    \ std;\nusing eez::fast::LinearVertexDecomposition;\nusing eez::fast::IncrementalNearestTreeVertex;\n\
    using Edges = vector<pair<int,int>>;\n\ntemplate<class Error, class F> void rejects(F\
    \ f) {\n    try { f(); } catch (const Error&) { return; }\n    assert(false);\n\
    }\n\nvoid check(int n, const Edges& edges, mt19937& rng) {\n    LinearVertexDecomposition\
    \ t(n,edges);\n    IncrementalNearestTreeVertex x(n,edges);\n    eez::daily::NearestActiveTreeVertex\
    \ ref(n,edges);\n    assert(t.size()==n && t.roots().size()==size_t(n)-edges.size());\n\
    \    assert(t.get_root()==(n ? t.roots().front() : -1));\n    vector<vector<int>>\
    \ g(n), dist(n,vector<int>(n,-1));\n    for (auto [a,b] : edges) { g[a].push_back(b);\
    \ g[b].push_back(a); }\n    vector<int> seen(n);\n    for (int r : t.roots())\
    \ { assert(t.parent(r)==-1); ++seen[r]; }\n    for (int u=0; u<n; ++u) {\n   \
    \     for (int v : t.get()[u]) {\n            ++seen[v];\n            assert(t.parent(v)==u\
    \ && t.level(u)>t.level(v));\n        }\n        assert(t.priority(u)%2==1 &&\
    \ t.level(u)<int(bit_width(unsigned(n))));\n        assert(!x.active(u) && !x.nearest(u));\n\
    \        vector<int> q{u}, peak(n,-1);\n        dist[u][u]=0;\n        peak[u]=u;\n\
    \        for (size_t i=0; i<q.size(); ++i) {\n            int v=q[i];\n      \
    \      // Check the maximum rank on every path against the decomposition LCA.\n\
    \            int a=u,b=v;\n            while (a!=b) {\n                assert(a!=-1\
    \ && b!=-1);\n                if (t.level(a)<t.level(b)) a=t.parent(a);\n    \
    \            else b=t.parent(b);\n            }\n            assert(a==peak[v]);\n\
    \            for (int w : g[v]) if (dist[u][w]<0) {\n                dist[u][w]=dist[u][v]+1;\n\
    \                assert(t.level(w)!=t.level(peak[v]));\n                peak[w]=t.level(w)>t.level(peak[v])\
    \ ? w : peak[v];\n                q.push_back(w);\n            }\n        }\n\
    \    }\n    for (int count : seen) assert(count==1);\n    vector<int> order(n);\n\
    \    iota(order.begin(),order.end(),0);\n    shuffle(order.begin(),order.end(),rng);\n\
    \    vector<int> on;\n    for (int u : order) {\n        assert(x.activate(u)\
    \ && x.active(u) && !x.activate(u));\n        ref.set_active(u);\n        on.push_back(u);\n\
    \        for (int v=0; v<n; ++v) {\n            pair<int,int> best{n,-1};\n  \
    \          for (int w : on) if (dist[v][w]>=0) best=min(best,pair{dist[v][w],w});\n\
    \            auto hit=x.nearest(v);\n            auto other=ref.nearest(v);\n\
    \            assert(bool(hit)==(best.second!=-1) && bool(hit)==bool(other));\n\
    \            if (hit) {\n                assert(hit->vertex==best.second && hit->distance==best.first);\n\
    \                assert(hit->vertex==other->vertex && hit->distance==other->distance);\n\
    \            }\n        }\n    }\n}\n\nint main() {\n    mt19937 rng(812345);\n\
    \    check(0,{},rng);\n    check(1,{},rng);\n    for (int n=2; n<=7; ++n) {\n\
    \        int total=1;\n        for (int i=2; i<n; ++i) total*=n;\n        for\
    \ (int code=0; code<total; ++code) {\n            int x=code;\n            vector<int>\
    \ degree(n,1), seq;\n            for (int i=2; i<n; ++i) {\n                seq.push_back(x%n);\n\
    \                ++degree[x%n];\n                x/=n;\n            }\n      \
    \      seq.push_back(n-1);\n            Edges edges;\n            for (int v :\
    \ seq) {\n                int u=int(find(degree.begin(),degree.end(),1)-degree.begin());\n\
    \                edges.emplace_back(u,v);\n                --degree[u]; --degree[v];\n\
    \            }\n            check(n,edges,rng);\n        }\n    }\n    for (int\
    \ run=0; run<500; ++run) {\n        int n=2+rng()%75;\n        Edges e;\n    \
    \    for (int i=1; i<n; ++i) if (run%2 || rng()%5) e.emplace_back(i,rng()%i);\n\
    \        shuffle(e.begin(),e.end(),rng);\n        check(n,e,rng);\n    }\n   \
    \ rejects<invalid_argument>([]{ LinearVertexDecomposition t(-1,{}); });\n    for\
    \ (Edges e : vector<Edges>{{{0,0}},{{0,1},{1,0}},{{0,1},{1,2},{2,0}}}) {\n   \
    \     rejects<invalid_argument>([&]{ IncrementalNearestTreeVertex t(4,e); });\n\
    \    }\n    rejects<out_of_range>([]{ LinearVertexDecomposition t(3,Edges{{0,3}});\
    \ });\n    rejects<out_of_range>([]{ IncrementalNearestTreeVertex(1,{}).activate(-1);\
    \ });\n    rejects<out_of_range>([]{ IncrementalNearestTreeVertex(0,{}).nearest(0);\
    \ });\n    for (int star : {0,1}) {\n        constexpr int n=200001;\n       \
    \ Edges e;\n        for (int i=1; i<n; ++i) e.emplace_back(i,star ? 0 : i-1);\n\
    \        IncrementalNearestTreeVertex t(n,e);\n        t.activate(n-1);\n    \
    \    assert(t.nearest(0)->distance==(star ? 1 : n-1));\n        t.activate(0);\n\
    \        auto h=t.nearest(n/2);\n        assert(h && h->vertex==0 && h->distance==(star\
    \ ? 1 : n/2));\n    }\n}\n"
  dependsOn:
  - fast/tree/IncrementalNearestTreeVertex.hpp
  - fast/tree/LinearVertexDecomposition.hpp
  - daily/tree/NearestActiveTreeVertex.hpp
  - daily/tree/CentroidDecomposition.hpp
  isVerificationFile: false
  path: tests/linear_vertex_decomposition.cpp
  requiredBy: []
  timestamp: '2026-12-30 14:00:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/linear_vertex_decomposition.cpp
layout: document
redirect_from:
- /library/tests/linear_vertex_decomposition.cpp
- /library/tests/linear_vertex_decomposition.cpp.html
title: tests/linear_vertex_decomposition.cpp
---
