---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BellmanFord.hpp
    title: "\u8CA0\u8FBA\u3092\u542B\u3080\u5358\u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/graph/BridgeAugmentation.hpp
    title: "\u6700\u5C11\u672C\u6570\u306E\u8FBA\u3067\u6A4B\u3092\u89E3\u6D88"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  - icon: ':warning:'
    path: daily/graph/NegativeCycle.hpp
    title: "\u8CA0\u9589\u8DEF\u306E\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/graph/StrongOrientation.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u5F37\u9023\u7D50\u306A\u5411\u304D\
      \u4ED8\u3051"
  - icon: ':warning:'
    path: daily/tree/BinaryTreeReconstruction.hpp
    title: "\u8D70\u67FB\u9806\u304B\u3089\u4E8C\u5206\u6728\u3092\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  - icon: ':warning:'
    path: daily/tree/TreePathIntersection.hpp
    title: "\u6728\u306E\u4E8C\u3064\u306E\u30D1\u30B9\u306E\u5171\u901A\u90E8\u5206"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BridgeAugmentation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BridgeAugmentation.hpp.html\n\
    #line 2 \"daily/graph/Lowlink.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct Lowlink\
    \ {\n    struct Bridge { int from_component, to_component; std::size_t edge_id;\
    \ };\n    std::vector<int> order, low, component;\n    std::vector<bool> articulation,\
    \ is_bridge;\n    std::vector<std::vector<int>> groups;\n    std::vector<Bridge>\
    \ bridge_forest;\n\n    Lowlink(int n, std::span<const std::pair<int, int>> edges)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n\
    \        using Size = std::size_t;\n        const Size no_edge = edges.size();\n\
    \        std::vector<std::vector<Size>> adj(n);\n        for (Size i = 0; i <\
    \ edges.size(); ++i) {\n            auto [u, v] = edges[i];\n            if (u\
    \ < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"lowlink vertex\"\
    );\n            adj[u].push_back(i); adj[v].push_back(i);\n        }\n       \
    \ const auto other = [&](int v, Size i) {\n            auto [a, b] = edges[i];\n\
    \            return v == a ? b : a;\n        };\n        order.assign(n, -1);\
    \ low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/graph/BridgeAugmentation.hpp\"\
    \n\nnamespace eez::daily {\n\n// Connected input. Added edges may be parallel\
    \ to previous input edges.\ninline std::vector<std::pair<int,int>> augment_bridges(\n\
    \    int n,std::span<const std::pair<int,int>> edges) {\n    const Lowlink cut(n,edges);\n\
    \    if (!n) return {};\n    const int k=static_cast<int>(cut.groups.size());\n\
    \    if (cut.bridge_forest.size()+1!=cut.groups.size())\n        throw std::invalid_argument(\"\
    bridge augmentation requires a connected graph\");\n    if (k==1) return {};\n\
    \    std::vector<std::vector<int>> adj(k);\n    for (auto [u,v,id]:cut.bridge_forest)\
    \ {\n        (void)id;\n        adj[u].push_back(v); adj[v].push_back(u);\n  \
    \  }\n    std::vector<int> leaf;\n    std::vector<std::pair<int,int>> stack{{0,-1}};\n\
    \    while (!stack.empty()) {\n        const auto [u,p]=stack.back(); stack.pop_back();\n\
    \        if (adj[u].size()==1) leaf.push_back(cut.groups[u].front());\n      \
    \  for (int v:adj[u]) if (v!=p) stack.emplace_back(v,u);\n    }\n    if (leaf.size()%2)\
    \ leaf.push_back(leaf.front());\n    const auto half=leaf.size()/2;\n    std::vector<std::pair<int,int>>\
    \ out;\n    for (std::size_t i=0;i<half;++i) out.emplace_back(leaf[i],leaf[i+half]);\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/graph/NegativeCycle.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/NegativeCycle.hpp.html\n#line\
    \ 2 \"daily/graph/BellmanFord.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html\n\
    #line 5 \"daily/graph/BellmanFord.hpp\"\n#include <limits>\n#line 9 \"daily/graph/BellmanFord.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct BellmanFordEdge { int from, to; long long\
    \ cost; };\n\nstruct BellmanFordResult {\n    enum class State { unreachable,\
    \ finite, negative_infinity };\n    int source;\n    std::vector<State> state;\n\
    \    std::vector<long long> distance;\n    std::vector<int> parent;\n    std::vector<std::size_t>\
    \ parent_edge;\n\n    // Empty for a nonfinite target or the empty path to the\
    \ source.\n    std::vector<std::size_t> edge_path(int target) const {\n      \
    \  if (state.at(target) != State::finite) return {};\n        std::vector<std::size_t>\
    \ p;\n        for (int v = target; v != source; v = parent[v]) p.push_back(parent_edge[v]);\n\
    \        std::reverse(p.begin(), p.end());\n        return p;\n    }\n};\n\ninline\
    \ BellmanFordResult bellman_ford(int n, std::span<const BellmanFordEdge> edges,\
    \ int source) {\n    using State = BellmanFordResult::State;\n    if (n < 0 ||\
    \ source < 0 || source >= n) throw std::invalid_argument(\"invalid graph size\
    \ or source\");\n    const auto check = [&](int v) {\n        if (v < 0 || v >=\
    \ n) throw std::out_of_range(\"Bellman-Ford vertex\");\n    };\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (auto [u, v, w] : edges) {\n        check(u); check(v);\n \
    \       adj[u].push_back(v);\n    }\n    BellmanFordResult res{source, std::vector<State>(n),\
    \ std::vector<long long>(n),\n                          std::vector<int>(n, -1),\
    \ std::vector<std::size_t>(n, edges.size())};\n    res.state[source] = State::finite;\n\
    \    std::vector<int> affected;\n    for (int k = 0; k < n; ++k) {\n        bool\
    \ changed = false;\n        for (std::size_t i = 0; i < edges.size(); ++i) {\n\
    \            auto [u, v, w] = edges[i];\n            if (res.state[u] != State::finite\
    \ || res.state[v] == State::negative_infinity) continue;\n            auto d =\
    \ res.distance[u];\n            if ((w > 0 && d > std::numeric_limits<long long>::max()\
    \ - w) ||\n                (w < 0 && d < std::numeric_limits<long long>::min()\
    \ - w))\n                throw std::overflow_error(\"Bellman-Ford relaxation overflow\"\
    );\n            d += w;\n            if (res.state[v] == State::unreachable ||\
    \ d < res.distance[v]) {\n                changed = true;\n                if\
    \ (k == n - 1) {\n                    // Mark on enqueue, including during this\
    \ scan, so a\n                    // vertex with many relaxable incoming edges\
    \ is visited once.\n                    res.state[v] = State::negative_infinity;\n\
    \                    affected.push_back(v);\n                } else {\n      \
    \              res.state[v] = State::finite;\n                    res.distance[v]\
    \ = d; res.parent[v] = u; res.parent_edge[v] = i;\n                }\n       \
    \     }\n        }\n        if (!changed) return res;\n    }\n    for (std::size_t\
    \ i = 0; i < affected.size(); ++i)\n        for (int v : adj[affected[i]])\n \
    \           if (res.state[v] != State::negative_infinity) {\n                res.state[v]\
    \ = State::negative_infinity;\n                affected.push_back(v);\n      \
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n#line 7 \"daily/graph/NegativeCycle.hpp\"\
    \n#include <optional>\n#line 11 \"daily/graph/NegativeCycle.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct NegativeCycleWitness {\n    std::vector<int> vertices;\
    \ // Closed: vertices.front() == vertices.back().\n    std::vector<std::size_t>\
    \ edges;\n};\n\n// All vertices are initially reachable from a virtual source\
    \ at cost zero.\ninline std::optional<NegativeCycleWitness> find_negative_cycle(\n\
    \    int n,std::span<const BellmanFordEdge> edges) {\n    using Size=std::size_t;\n\
    \    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    for (auto\
    \ [u,v,w]:edges) {\n        (void)w;\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"negative cycle vertex\");\n    }\n    if (!n) return\
    \ std::nullopt;\n    std::vector<long long> dist(n,0);\n    std::vector<Size>\
    \ prev(n,edges.size());\n    int last=-1;\n    for (int round=0;round<n;++round)\
    \ {\n        last=-1;\n        for (Size i=0;i<edges.size();++i) {\n         \
    \   const auto [u,v,w]=edges[i];\n            if (w>0 && dist[u]>std::numeric_limits<long\
    \ long>::max()-w) continue;\n            if (w<0 && dist[u]<std::numeric_limits<long\
    \ long>::min()-w)\n                throw std::overflow_error(\"negative cycle\
    \ relaxation overflow\");\n            const auto x=dist[u]+w;\n            if\
    \ (x<dist[v]) { dist[v]=x; prev[v]=i; last=v; }\n        }\n        if (last==-1)\
    \ return std::nullopt;\n    }\n    for (int i=0;i<n;++i) last=edges[prev[last]].from;\n\
    \    const int start=last;\n    NegativeCycleWitness out{{start},{}};\n    do\
    \ {\n        const auto e=prev[last];\n        last=edges[e].from;\n        out.edges.push_back(e);\
    \ out.vertices.push_back(last);\n    } while (last!=start);\n    std::reverse(out.edges.begin(),out.edges.end());\n\
    \    std::reverse(out.vertices.begin(),out.vertices.end());\n    return out;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/graph/StrongOrientation.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/StrongOrientation.hpp.html\n\
    #line 9 \"daily/graph/StrongOrientation.hpp\"\n\nnamespace eez::daily {\n\n//\
    \ The output at index i is an orientation of input edge i.\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ strong_orientation(\n    int n,std::span<const std::pair<int,int>> edges) {\n\
    \    using Id=std::size_t;\n    Lowlink cut(n,edges);\n    if (cut.groups.size()>1)\
    \ return std::nullopt; // bridge or disconnected\n    std::vector<std::pair<int,int>>\
    \ out(edges.size());\n    if (!n) return out;\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for (Id i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];\n\
    \        adj[u].push_back(i); adj[v].push_back(i);\n    }\n    std::vector<bool>\
    \ seen(n),used(edges.size());\n    std::vector<std::pair<int,Id>> stack{{0,0}};\n\
    \    seen[0]=true;\n    while (!stack.empty()) {\n        auto& [u,k]=stack.back();\n\
    \        if (k==adj[u].size()) { stack.pop_back(); continue; }\n        const\
    \ auto id=adj[u][k++];\n        if (used[id]) continue;\n        used[id]=true;\n\
    \        const auto [a,b]=edges[id];\n        const int v=u==a ? b : a;\n    \
    \    out[id]={u,v};\n        if (!seen[v]) { seen[v]=true; stack.emplace_back(v,0);\
    \ }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/tree/BinaryTreeReconstruction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/BinaryTreeReconstruction.hpp.html\n\
    #line 4 \"daily/tree/BinaryTreeReconstruction.hpp\"\n#include <functional>\n#line\
    \ 6 \"daily/tree/BinaryTreeReconstruction.hpp\"\n#include <map>\n#line 11 \"daily/tree/BinaryTreeReconstruction.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class BinaryTreeOrder { preorder, postorder\
    \ };\n\nstruct BinaryTreeShape {\n    int root = -1;\n    std::vector<int> left,\
    \ right;  // All indices are positions in inorder.\n};\n\ntemplate<class T,class\
    \ Compare=std::less<T>>\nstd::optional<BinaryTreeShape> reconstruct_binary_tree(\n\
    \    std::span<const T> inorder, std::span<const T> order,\n    BinaryTreeOrder\
    \ kind=BinaryTreeOrder::preorder, Compare comp={}) {\n    using Size=std::size_t;\n\
    \    if (inorder.size()!=order.size()) return std::nullopt;\n    if (inorder.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many tree vertices\");\n    const int n=static_cast<int>(inorder.size());\n\
    \    std::map<T,int,Compare> index(comp);\n    for (int i=0; i<n; ++i) if (!index.emplace(inorder[i],i).second)\
    \ return std::nullopt;\n    BinaryTreeShape out{-1,std::vector<int>(n,-1),std::vector<int>(n,-1)};\n\
    \    if (!n) return out;\n    struct Frame { int l,r,parent; bool right; };\n\
    \    std::vector<Frame> stack{{0,n,-1,false}};\n    const bool pre=kind==BinaryTreeOrder::preorder;\n\
    \    int used=0;\n    while (!stack.empty()) {\n        const auto [l,r,p,right]=stack.back();\n\
    \        stack.pop_back();\n        const auto it=index.find(order[pre ? used\
    \ : n-1-used]);\n        ++used;\n        if (it==index.end() || it->second<l\
    \ || it->second>=r) return std::nullopt;\n        const int v=it->second;\n  \
    \      if (p==-1) out.root=v;\n        else (right ? out.right : out.left)[p]=v;\n\
    \        const auto left=[&] { if (l<v) stack.push_back({l,v,v,false}); };\n \
    \       const auto right_subtree=[&] { if (v+1<r) stack.push_back({v+1,r,v,true});\
    \ };\n        if (pre) { right_subtree(); left(); }\n        else { left(); right_subtree();\
    \ }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/tree/OfflineLCA.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#line\
    \ 9 \"daily/tree/OfflineLCA.hpp\"\n\nnamespace eez::daily {\n\n// Parent -1 denotes\
    \ a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/tree/TreePathIntersection.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathIntersection.hpp.html\n\
    #line 2 \"daily/tree/TreePathLift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n\
    #line 4 \"daily/tree/TreePathLift.hpp\"\n#include <bit>\n#line 11 \"daily/tree/TreePathLift.hpp\"\
    \n\nnamespace eez::daily {\n\n// Binary lifting with an independently labelled\
    \ value in each edge direction.\ntemplate<class T,class Op>\nclass TreePathLift\
    \ {\npublic:\n    struct Edge { int a,b; T a_to_b,b_to_a; };\n\nprivate:\n   \
    \ T one_;\n    Op op_;\n    std::vector<int> component_,depth_;\n    std::vector<std::vector<int>>\
    \ up_;\n    std::vector<std::vector<T>> asc_,desc_;\n\n    void check(int v) const\
    \ {\n        if (v<0 || std::size_t(v)>=depth_.size()) throw std::out_of_range(\"\
    tree lifting vertex\");\n    }\n\npublic:\n    TreePathLift(int n,std::span<const\
    \ Edge> edges,T one,Op op,std::span<const int> preferred_roots={})\n        :one_(std::move(one)),op_(std::move(op))\
    \ {\n        using Id=std::size_t;\n        if (n<0) throw std::invalid_argument(\"\
    negative forest size\");\n        const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));\n\
    \        component_.assign(n,-1); depth_.assign(n,0);\n        up_.assign(levels,std::vector<int>(n));\n\
    \        asc_.assign(levels,std::vector<T>(n,one_));\n        desc_.assign(levels,std::vector<T>(n,one_));\n\
    \        std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            int a=edges[i].a,b=edges[i].b;\n            check(a); check(b);\n\
    \            adj[a].push_back(i); adj[b].push_back(i);\n        }\n        std::vector<Id>\
    \ incoming(n,edges.size());\n        std::vector<int> queue;\n        const auto\
    \ visit=[&](int root) {\n            if (component_[root]!=-1) return;\n     \
    \       queue.clear(); queue.push_back(root);\n            component_[root]=up_[0][root]=root;\n\
    \            for (Id i=0;i<queue.size();++i) {\n                int u=queue[i];\n\
    \                for (Id j:adj[u]) {\n                    if (j==incoming[u])\
    \ continue;\n                    const auto& e=edges[j];\n                   \
    \ bool forward=e.a==u;\n                    int v=forward ? e.b:e.a;\n       \
    \             if (component_[v]!=-1) throw std::invalid_argument(\"tree lifting\
    \ input is not a forest\");\n                    component_[v]=root; up_[0][v]=u;\
    \ depth_[v]=depth_[u]+1;\n                    asc_[0][v]=forward ? e.b_to_a:e.a_to_b;\n\
    \                    desc_[0][v]=forward ? e.a_to_b:e.b_to_a;\n              \
    \      incoming[v]=j;\n                    queue.push_back(v);\n             \
    \   }\n            }\n        };\n        for (int root:preferred_roots) { check(root);\
    \ visit(root); }\n        for (int root=0;root<n;++root) visit(root);\n      \
    \  for (int k=1;k<levels;++k) for (int v=0;v<n;++v) {\n            int middle=up_[k-1][v];\n\
    \            up_[k][v]=up_[k-1][middle];\n            asc_[k][v]=op_(asc_[k-1][v],asc_[k-1][middle]);\n\
    \            desc_[k][v]=op_(desc_[k-1][middle],desc_[k-1][v]);\n        }\n \
    \   }\n\n    int depth(int v) const { check(v); return depth_[v]; }\n    int root(int\
    \ v) const { check(v); return component_[v]; }\n    int ancestor(int v,int k)\
    \ const {\n        check(v);\n        if (k<0) throw std::invalid_argument(\"\
    negative tree ancestor distance\");\n        if (k>depth_[v]) return -1;\n   \
    \     for (int i=0;k;++i,k>>=1) if (k&1) v=up_[i][v];\n        return v;\n   \
    \ }\n    int lca(int a,int b) const {\n        check(a); check(b);\n        if\
    \ (component_[a]!=component_[b]) return -1;\n        if (depth_[a]<depth_[b])\
    \ std::swap(a,b);\n        a=ancestor(a,depth_[a]-depth_[b]);\n        if (a==b)\
    \ return a;\n        for (int k=int(up_.size());k-->0;) if (up_[k][a]!=up_[k][b])\
    \ {\n            a=up_[k][a]; b=up_[k][b];\n        }\n        return up_[0][a];\n\
    \    }\n    int kth_on_path(int a,int b,int k) const {\n        if (k<0) throw\
    \ std::invalid_argument(\"negative path position\");\n        int w=lca(a,b);\n\
    \        if (w<0) return -1;\n        int x=depth_[a]-depth_[w],y=depth_[b]-depth_[w];\n\
    \        if (k>x+y) return -1;\n        return k<=x ? ancestor(a,k):ancestor(b,x+y-k);\n\
    \    }\n    std::optional<T> fold_up(int v,int k) const {\n        check(v);\n\
    \        if (k<0) throw std::invalid_argument(\"negative tree ancestor distance\"\
    );\n        if (k>depth_[v]) return std::nullopt;\n        T acc=one_;\n     \
    \   for (int i=0;k;++i,k>>=1) if (k&1) { acc=op_(acc,asc_[i][v]); v=up_[i][v];\
    \ }\n        return acc;\n    }\n    std::optional<T> fold(int a,int b) const\
    \ {\n        int w=lca(a,b);\n        if (w<0) return std::nullopt;\n        T\
    \ left=*fold_up(a,depth_[a]-depth_[w]),right=one_;\n        for (int i=0,k=depth_[b]-depth_[w];k;++i,k>>=1)\
    \ if (k&1) {\n            right=op_(desc_[i][b],right); b=up_[i][b];\n       \
    \ }\n        return op_(left,right);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 4 \"daily/tree/TreePathIntersection.hpp\"\n#include <array>\n#include <cstdint>\n\
    #line 8 \"daily/tree/TreePathIntersection.hpp\"\n\nnamespace eez::daily {\n\n\
    // Endpoints are ordered along a -> b. A common singleton is returned twice.\n\
    template<class T,class Op>\nstd::optional<std::pair<int,int>> tree_path_intersection(\n\
    \    const TreePathLift<T,Op>& tree,int a,int b,int c,int d) {\n    const int\
    \ r=tree.root(a);\n    if (r!=tree.root(b) || r!=tree.root(c) || r!=tree.root(d))\
    \ return std::nullopt;\n    auto dist=[&](int x,int y) {\n        return std::int64_t(tree.depth(x))+tree.depth(y)-2LL*tree.depth(tree.lca(x,y));\n\
    \    };\n    const auto ab=dist(a,b),cd=dist(c,d);\n    std::array<int,10> candidate{a,b,c,d};\n\
    \    int k=4;\n    for (int i=0;i<4;++i)\n        for (int j=i+1;j<4;++j) candidate[k++]=tree.lca(candidate[i],candidate[j]);\n\
    \    int from=-1,to=-1;\n    std::int64_t lo=0,hi=0;\n    for (int v:candidate)\
    \ {\n        const auto av=dist(a,v);\n        if (av+dist(v,b)!=ab || dist(c,v)+dist(v,d)!=cd)\
    \ continue;\n        if (from==-1 || av<lo) { from=v; lo=av; }\n        if (to==-1\
    \ || av>hi) { to=v; hi=av; }\n    }\n    if (from==-1) return std::nullopt;\n\
    \    return std::pair{from,to};\n}\n}  // namespace eez::daily\n#line 7 \"tests/daily_graph_witnesses.cpp\"\
    \n\n#line 9 \"tests/daily_graph_witnesses.cpp\"\n#include <cassert>\n#line 12\
    \ \"tests/daily_graph_witnesses.cpp\"\n#include <numeric>\n#include <random>\n\
    \nusing P=std::pair<int,int>;\nusing namespace eez::daily;\n\nstatic bool reachable_all(int\
    \ n,const std::vector<P>& edges,int s,bool undirected,int omit=-1) {\n    std::vector<int>\
    \ q{s};\n    std::vector<bool> done(n);\n    done[s]=true;\n    for (std::size_t\
    \ i=0;i<q.size();++i)\n        for (int j=0;j<int(edges.size());++j) if (j!=omit)\
    \ {\n            auto [a,b]=edges[j];\n            if (undirected && b==q[i])\
    \ std::swap(a,b);\n            if (a==q[i] && !done[b]) { done[b]=true; q.push_back(b);\
    \ }\n        }\n    return int(q.size())==n;\n}\n\nstatic int brute_lca(const\
    \ std::vector<int>& parent,int a,int b) {\n    std::vector<bool> seen(parent.size());\n\
    \    for (;a!=-1;a=parent[a]) seen[a]=true;\n    for (;b!=-1;b=parent[b]) if (seen[b])\
    \ return b;\n    return -1;\n}\n\nstatic std::vector<int> path(const std::vector<int>&\
    \ parent,int a,int b) {\n    const int r=brute_lca(parent,a,b);\n    if (r==-1)\
    \ return {};\n    std::vector<int> out{r},x;\n    for (;a!=r;a=parent[a]) x.push_back(a);\n\
    \    out.insert(out.begin(),x.begin(),x.end());\n    x.clear();\n    for (;b!=r;b=parent[b])\
    \ x.push_back(b);\n    out.insert(out.end(),x.rbegin(),x.rend());\n    return\
    \ out;\n}\n\nint main() {\n    std::mt19937 rng(51093);\n    auto r=[&](int n)\
    \ { return int(rng()%unsigned(n)); };\n    for (int rep=0;rep<2200;++rep) {\n\
    \        const int n=1+r(10);\n        std::vector<P> es;\n        for (int m=r(26);m--;\
    \ ) es.emplace_back(r(n),r(n));\n        const bool connected=reachable_all(n,es,0,true);\n\
    \        bool bridgefree=connected;\n        std::vector<bool> bridge(es.size());\n\
    \        if (connected) for (int i=0;i<int(es.size());++i)\n            if (!reachable_all(n,es,0,true,i))\
    \ bridge[i]=true,bridgefree=false;\n        auto ori=strong_orientation(n,es);\n\
    \        assert(bool(ori)==bridgefree);\n        if (ori) {\n            assert(ori->size()==es.size());\n\
    \            for (int i=0;i<int(es.size());++i) {\n                const auto\
    \ [a,b]=es[i];\n                assert(((*ori)[i]==P{a,b} || (*ori)[i]==P{b,a}));\n\
    \            }\n            for (int i=0;i<n;++i) assert(reachable_all(n,*ori,i,false));\n\
    \        }\n        if (!connected) {\n            try { (void)augment_bridges(n,es);\
    \ assert(false); }\n            catch (const std::invalid_argument&) {}\n    \
    \        continue;\n        }\n        auto add=augment_bridges(n,es);\n     \
    \   std::vector<int> comp(n,-1);\n        int count=0;\n        for (int v=0;v<n;++v)\
    \ if (comp[v]==-1) {\n            std::vector<int> q{v}; comp[v]=count;\n    \
    \        for (std::size_t i=0;i<q.size();++i)\n                for (int j=0;j<int(es.size());++j)\
    \ if (!bridge[j]) {\n                    auto [a,b]=es[j]; if (b==q[i]) std::swap(a,b);\n\
    \                    if (a==q[i] && comp[b]==-1) { comp[b]=count; q.push_back(b);\
    \ }\n                }\n            ++count;\n        }\n        std::vector<int>\
    \ degree(count);\n        for (int i=0;i<int(es.size());++i) if (bridge[i]) {\n\
    \            ++degree[comp[es[i].first]]; ++degree[comp[es[i].second]];\n    \
    \    }\n        std::size_t leaves=std::count(degree.begin(),degree.end(),1);\n\
    \        assert(add.size()==(leaves+1)/2);\n        es.insert(es.end(),add.begin(),add.end());\n\
    \        for (int i=0;i<int(es.size());++i) assert(reachable_all(n,es,0,true,i));\n\
    \    }\n    for (int rep=0;rep<2000;++rep) {\n        const int n=1+r(8);\n  \
    \      std::vector<BellmanFordEdge> es;\n        std::vector<std::vector<long\
    \ long>> dist(n,std::vector<long long>(n,1LL<<40));\n        for (int i=0;i<n;++i)\
    \ dist[i][i]=0;\n        for (int m=r(36);m--; ) {\n            const int a=r(n),b=r(n),w=r(31)-15;\n\
    \            es.push_back({a,b,w});\n            dist[a][b]=std::min(dist[a][b],static_cast<long\
    \ long>(w));\n        }\n        for (int k=0;k<n;++k)\n            for (int a=0;a<n;++a)\n\
    \                for (int b=0;b<n;++b) dist[a][b]=std::min(dist[a][b],dist[a][k]+dist[k][b]);\n\
    \        bool negative=false;\n        for (int i=0;i<n;++i) negative|=dist[i][i]<0;\n\
    \        auto cycle=find_negative_cycle(n,es);\n        assert(bool(cycle)==negative);\n\
    \        if (cycle) {\n            assert(!cycle->edges.empty() && cycle->vertices.size()==cycle->edges.size()+1);\n\
    \            assert(cycle->vertices.front()==cycle->vertices.back());\n      \
    \      long long weight=0;\n            std::vector<bool> seen(n);\n         \
    \   for (std::size_t i=0;i<cycle->edges.size();++i) {\n                const auto\
    \ [a,b,w]=es.at(cycle->edges[i]);\n                assert(a==cycle->vertices[i]\
    \ && b==cycle->vertices[i+1]);\n                assert(!seen[a]); seen[a]=true;\
    \ weight+=w;\n            }\n            assert(weight<0);\n        }\n    }\n\
    \    for (int rep=0;rep<1900;++rep) {\n        const int n=1+r(55);\n        std::vector<int>\
    \ parent(n,-1), perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n    \
    \    std::shuffle(perm.begin(),perm.end(),rng);\n        std::vector<TreePathLift<int,std::plus<int>>::Edge>\
    \ es;\n        for (int i=1;i<n;++i) if (r(7)) {\n            const int u=perm[i],v=perm[r(i)];\n\
    \            parent[u]=v; es.push_back({v,u,0,0});\n        }\n        const TreePathLift<int,std::plus<int>>\
    \ tree(n,es,0,{});\n        std::vector<P> qs;\n        for (int i=0;i<40;++i)\
    \ qs.emplace_back(r(n),r(n));\n        const auto ans=offline_lca(parent,qs);\n\
    \        for (int i=0;i<int(qs.size());++i) {\n            const auto [a,b]=qs[i];\n\
    \            const int c=r(n),d=r(n);\n            auto x=path(parent,a,b),y=path(parent,c,d);\n\
    \            std::vector<int> common;\n            for (int v:x) if (std::find(y.begin(),y.end(),v)!=y.end())\
    \ common.push_back(v);\n            const auto got=tree_path_intersection(tree,a,b,c,d);\n\
    \            assert(bool(got)==!common.empty());\n            if (got) assert((*got==P{common.front(),common.back()}));\n\
    \            assert(ans[i]==brute_lca(parent,a,b));\n        }\n    }\n    for\
    \ (int rep=0;rep<1500;++rep) {\n        const int n=1+r(100);\n        std::vector<int>\
    \ left(n,-1),right(n,-1),order,pre,post;\n        std::vector<P> slots{{0,0},{0,1}};\n\
    \        for (int i=1;i<n;++i) {\n            const int pos=r(int(slots.size()));\n\
    \            const auto [p,side]=slots[pos];\n            slots[pos]=slots.back();\
    \ slots.pop_back();\n            (side ? right : left)[p]=i;\n            slots.emplace_back(i,0);\
    \ slots.emplace_back(i,1);\n        }\n        auto traverse=[&](auto&& self,int\
    \ v)->void {\n            if (v==-1) return;\n            pre.push_back(v); self(self,left[v]);\
    \ order.push_back(v);\n            self(self,right[v]); post.push_back(v);\n \
    \       };\n        traverse(traverse,0);\n        for (auto kind:{BinaryTreeOrder::preorder,BinaryTreeOrder::postorder})\
    \ {\n            auto result=reconstruct_binary_tree<int>(order,kind==BinaryTreeOrder::preorder\
    \ ? pre : post,kind);\n            assert(result && order[result->root]==0);\n\
    \            for (int i=0;i<n;++i) {\n                const int v=order[i];\n\
    \                assert(left[v]==(result->left[i]<0 ? -1 : order[result->left[i]]));\n\
    \                assert(right[v]==(result->right[i]<0 ? -1 : order[result->right[i]]));\n\
    \            }\n        }\n    }\n    const std::vector<int> bad_parent{1,0};\n\
    \    try { (void)offline_lca(bad_parent,{}); assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n    const std::vector<int> inorder{0,1,2},bad_pre{1,2,0},same{1,1,2};\n\
    \    assert(!reconstruct_binary_tree<int>(inorder,bad_pre));\n    assert(!reconstruct_binary_tree<int>(same,same));\n\
    \    assert(strong_orientation(0,{})->empty() && augment_bridges(0,{}).empty());\n\
    \    assert(!find_negative_cycle(0,{}));\n    const std::vector<BellmanFordEdge>\
    \ low{{0,0,std::numeric_limits<long long>::min()}};\n    assert(find_negative_cycle(1,low)->edges.size()==1);\n\
    \    const int big=200000;\n    std::vector<int> parent(big); std::iota(parent.begin(),parent.end(),-1);\n\
    \    const std::vector<P> qs{{big-1,big/2},{big-1,big-1}};\n    assert((offline_lca(parent,qs)==std::vector<int>{big/2,big-1}));\n\
    \    std::vector<int> vertices(big); std::iota(vertices.begin(),vertices.end(),0);\n\
    \    assert(reconstruct_binary_tree<int>(vertices,vertices)->right[big-2]==big-1);\n\
    \    std::vector<P> chain;\n    for (int i=1;i<big;++i) chain.emplace_back(i-1,i);\n\
    \    assert((augment_bridges(big,chain)==std::vector<P>{{0,big-1}}));\n    chain.emplace_back(0,big-1);\n\
    \    assert(strong_orientation(big,chain)->size()==chain.size());\n}\n"
  code: "#include \"../daily/graph/BridgeAugmentation.hpp\"\n#include \"../daily/graph/NegativeCycle.hpp\"\
    \n#include \"../daily/graph/StrongOrientation.hpp\"\n#include \"../daily/tree/BinaryTreeReconstruction.hpp\"\
    \n#include \"../daily/tree/OfflineLCA.hpp\"\n#include \"../daily/tree/TreePathIntersection.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <functional>\n#include\
    \ <limits>\n#include <numeric>\n#include <random>\n\nusing P=std::pair<int,int>;\n\
    using namespace eez::daily;\n\nstatic bool reachable_all(int n,const std::vector<P>&\
    \ edges,int s,bool undirected,int omit=-1) {\n    std::vector<int> q{s};\n   \
    \ std::vector<bool> done(n);\n    done[s]=true;\n    for (std::size_t i=0;i<q.size();++i)\n\
    \        for (int j=0;j<int(edges.size());++j) if (j!=omit) {\n            auto\
    \ [a,b]=edges[j];\n            if (undirected && b==q[i]) std::swap(a,b);\n  \
    \          if (a==q[i] && !done[b]) { done[b]=true; q.push_back(b); }\n      \
    \  }\n    return int(q.size())==n;\n}\n\nstatic int brute_lca(const std::vector<int>&\
    \ parent,int a,int b) {\n    std::vector<bool> seen(parent.size());\n    for (;a!=-1;a=parent[a])\
    \ seen[a]=true;\n    for (;b!=-1;b=parent[b]) if (seen[b]) return b;\n    return\
    \ -1;\n}\n\nstatic std::vector<int> path(const std::vector<int>& parent,int a,int\
    \ b) {\n    const int r=brute_lca(parent,a,b);\n    if (r==-1) return {};\n  \
    \  std::vector<int> out{r},x;\n    for (;a!=r;a=parent[a]) x.push_back(a);\n \
    \   out.insert(out.begin(),x.begin(),x.end());\n    x.clear();\n    for (;b!=r;b=parent[b])\
    \ x.push_back(b);\n    out.insert(out.end(),x.rbegin(),x.rend());\n    return\
    \ out;\n}\n\nint main() {\n    std::mt19937 rng(51093);\n    auto r=[&](int n)\
    \ { return int(rng()%unsigned(n)); };\n    for (int rep=0;rep<2200;++rep) {\n\
    \        const int n=1+r(10);\n        std::vector<P> es;\n        for (int m=r(26);m--;\
    \ ) es.emplace_back(r(n),r(n));\n        const bool connected=reachable_all(n,es,0,true);\n\
    \        bool bridgefree=connected;\n        std::vector<bool> bridge(es.size());\n\
    \        if (connected) for (int i=0;i<int(es.size());++i)\n            if (!reachable_all(n,es,0,true,i))\
    \ bridge[i]=true,bridgefree=false;\n        auto ori=strong_orientation(n,es);\n\
    \        assert(bool(ori)==bridgefree);\n        if (ori) {\n            assert(ori->size()==es.size());\n\
    \            for (int i=0;i<int(es.size());++i) {\n                const auto\
    \ [a,b]=es[i];\n                assert(((*ori)[i]==P{a,b} || (*ori)[i]==P{b,a}));\n\
    \            }\n            for (int i=0;i<n;++i) assert(reachable_all(n,*ori,i,false));\n\
    \        }\n        if (!connected) {\n            try { (void)augment_bridges(n,es);\
    \ assert(false); }\n            catch (const std::invalid_argument&) {}\n    \
    \        continue;\n        }\n        auto add=augment_bridges(n,es);\n     \
    \   std::vector<int> comp(n,-1);\n        int count=0;\n        for (int v=0;v<n;++v)\
    \ if (comp[v]==-1) {\n            std::vector<int> q{v}; comp[v]=count;\n    \
    \        for (std::size_t i=0;i<q.size();++i)\n                for (int j=0;j<int(es.size());++j)\
    \ if (!bridge[j]) {\n                    auto [a,b]=es[j]; if (b==q[i]) std::swap(a,b);\n\
    \                    if (a==q[i] && comp[b]==-1) { comp[b]=count; q.push_back(b);\
    \ }\n                }\n            ++count;\n        }\n        std::vector<int>\
    \ degree(count);\n        for (int i=0;i<int(es.size());++i) if (bridge[i]) {\n\
    \            ++degree[comp[es[i].first]]; ++degree[comp[es[i].second]];\n    \
    \    }\n        std::size_t leaves=std::count(degree.begin(),degree.end(),1);\n\
    \        assert(add.size()==(leaves+1)/2);\n        es.insert(es.end(),add.begin(),add.end());\n\
    \        for (int i=0;i<int(es.size());++i) assert(reachable_all(n,es,0,true,i));\n\
    \    }\n    for (int rep=0;rep<2000;++rep) {\n        const int n=1+r(8);\n  \
    \      std::vector<BellmanFordEdge> es;\n        std::vector<std::vector<long\
    \ long>> dist(n,std::vector<long long>(n,1LL<<40));\n        for (int i=0;i<n;++i)\
    \ dist[i][i]=0;\n        for (int m=r(36);m--; ) {\n            const int a=r(n),b=r(n),w=r(31)-15;\n\
    \            es.push_back({a,b,w});\n            dist[a][b]=std::min(dist[a][b],static_cast<long\
    \ long>(w));\n        }\n        for (int k=0;k<n;++k)\n            for (int a=0;a<n;++a)\n\
    \                for (int b=0;b<n;++b) dist[a][b]=std::min(dist[a][b],dist[a][k]+dist[k][b]);\n\
    \        bool negative=false;\n        for (int i=0;i<n;++i) negative|=dist[i][i]<0;\n\
    \        auto cycle=find_negative_cycle(n,es);\n        assert(bool(cycle)==negative);\n\
    \        if (cycle) {\n            assert(!cycle->edges.empty() && cycle->vertices.size()==cycle->edges.size()+1);\n\
    \            assert(cycle->vertices.front()==cycle->vertices.back());\n      \
    \      long long weight=0;\n            std::vector<bool> seen(n);\n         \
    \   for (std::size_t i=0;i<cycle->edges.size();++i) {\n                const auto\
    \ [a,b,w]=es.at(cycle->edges[i]);\n                assert(a==cycle->vertices[i]\
    \ && b==cycle->vertices[i+1]);\n                assert(!seen[a]); seen[a]=true;\
    \ weight+=w;\n            }\n            assert(weight<0);\n        }\n    }\n\
    \    for (int rep=0;rep<1900;++rep) {\n        const int n=1+r(55);\n        std::vector<int>\
    \ parent(n,-1), perm(n);\n        std::iota(perm.begin(),perm.end(),0);\n    \
    \    std::shuffle(perm.begin(),perm.end(),rng);\n        std::vector<TreePathLift<int,std::plus<int>>::Edge>\
    \ es;\n        for (int i=1;i<n;++i) if (r(7)) {\n            const int u=perm[i],v=perm[r(i)];\n\
    \            parent[u]=v; es.push_back({v,u,0,0});\n        }\n        const TreePathLift<int,std::plus<int>>\
    \ tree(n,es,0,{});\n        std::vector<P> qs;\n        for (int i=0;i<40;++i)\
    \ qs.emplace_back(r(n),r(n));\n        const auto ans=offline_lca(parent,qs);\n\
    \        for (int i=0;i<int(qs.size());++i) {\n            const auto [a,b]=qs[i];\n\
    \            const int c=r(n),d=r(n);\n            auto x=path(parent,a,b),y=path(parent,c,d);\n\
    \            std::vector<int> common;\n            for (int v:x) if (std::find(y.begin(),y.end(),v)!=y.end())\
    \ common.push_back(v);\n            const auto got=tree_path_intersection(tree,a,b,c,d);\n\
    \            assert(bool(got)==!common.empty());\n            if (got) assert((*got==P{common.front(),common.back()}));\n\
    \            assert(ans[i]==brute_lca(parent,a,b));\n        }\n    }\n    for\
    \ (int rep=0;rep<1500;++rep) {\n        const int n=1+r(100);\n        std::vector<int>\
    \ left(n,-1),right(n,-1),order,pre,post;\n        std::vector<P> slots{{0,0},{0,1}};\n\
    \        for (int i=1;i<n;++i) {\n            const int pos=r(int(slots.size()));\n\
    \            const auto [p,side]=slots[pos];\n            slots[pos]=slots.back();\
    \ slots.pop_back();\n            (side ? right : left)[p]=i;\n            slots.emplace_back(i,0);\
    \ slots.emplace_back(i,1);\n        }\n        auto traverse=[&](auto&& self,int\
    \ v)->void {\n            if (v==-1) return;\n            pre.push_back(v); self(self,left[v]);\
    \ order.push_back(v);\n            self(self,right[v]); post.push_back(v);\n \
    \       };\n        traverse(traverse,0);\n        for (auto kind:{BinaryTreeOrder::preorder,BinaryTreeOrder::postorder})\
    \ {\n            auto result=reconstruct_binary_tree<int>(order,kind==BinaryTreeOrder::preorder\
    \ ? pre : post,kind);\n            assert(result && order[result->root]==0);\n\
    \            for (int i=0;i<n;++i) {\n                const int v=order[i];\n\
    \                assert(left[v]==(result->left[i]<0 ? -1 : order[result->left[i]]));\n\
    \                assert(right[v]==(result->right[i]<0 ? -1 : order[result->right[i]]));\n\
    \            }\n        }\n    }\n    const std::vector<int> bad_parent{1,0};\n\
    \    try { (void)offline_lca(bad_parent,{}); assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n    const std::vector<int> inorder{0,1,2},bad_pre{1,2,0},same{1,1,2};\n\
    \    assert(!reconstruct_binary_tree<int>(inorder,bad_pre));\n    assert(!reconstruct_binary_tree<int>(same,same));\n\
    \    assert(strong_orientation(0,{})->empty() && augment_bridges(0,{}).empty());\n\
    \    assert(!find_negative_cycle(0,{}));\n    const std::vector<BellmanFordEdge>\
    \ low{{0,0,std::numeric_limits<long long>::min()}};\n    assert(find_negative_cycle(1,low)->edges.size()==1);\n\
    \    const int big=200000;\n    std::vector<int> parent(big); std::iota(parent.begin(),parent.end(),-1);\n\
    \    const std::vector<P> qs{{big-1,big/2},{big-1,big-1}};\n    assert((offline_lca(parent,qs)==std::vector<int>{big/2,big-1}));\n\
    \    std::vector<int> vertices(big); std::iota(vertices.begin(),vertices.end(),0);\n\
    \    assert(reconstruct_binary_tree<int>(vertices,vertices)->right[big-2]==big-1);\n\
    \    std::vector<P> chain;\n    for (int i=1;i<big;++i) chain.emplace_back(i-1,i);\n\
    \    assert((augment_bridges(big,chain)==std::vector<P>{{0,big-1}}));\n    chain.emplace_back(0,big-1);\n\
    \    assert(strong_orientation(big,chain)->size()==chain.size());\n}\n"
  dependsOn:
  - daily/graph/BridgeAugmentation.hpp
  - daily/graph/Lowlink.hpp
  - daily/graph/NegativeCycle.hpp
  - daily/graph/BellmanFord.hpp
  - daily/graph/StrongOrientation.hpp
  - daily/tree/BinaryTreeReconstruction.hpp
  - daily/tree/OfflineLCA.hpp
  - daily/tree/TreePathIntersection.hpp
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: tests/daily_graph_witnesses.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_graph_witnesses.cpp
layout: document
redirect_from:
- /library/tests/daily_graph_witnesses.cpp
- /library/tests/daily_graph_witnesses.cpp.html
title: tests/daily_graph_witnesses.cpp
---
