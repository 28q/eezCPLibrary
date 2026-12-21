---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/tree/ForestTypes.hpp
    title: "\u8272\u4ED8\u304D\u68EE\u306E\u540C\u578B\u5206\u985E\u30FB\u81EA\u5DF1\
      \u540C\u578B\u6570\u3068\u5BFE\u5FDC\u5199\u50CF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/tree/ForestTypes.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/ForestTypes.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <map>\n\
    #include <optional>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Compare type IDs only for one\
    \ method on the same instance.\n// Counts are automorphism group sizes modulo\
    \ mod (including composite mod).\nclass ForestTypes {\npublic:\n    struct Info\
    \ { int type; std::uint32_t count; };\nprivate:\n    using U = std::uint32_t;\n\
    \    using Label = std::pair<int,int>;\n    using List = std::vector<int>;\n \
    \   int n_, types_;\n    U mod_;\n    List parent_;\n    std::vector<List> children_;\n\
    \    std::vector<Info> sub_, pinned_, free_;\n\n    U mul(U x, U y) const { return\
    \ std::uint64_t(x) * y % mod_; }\n    void check(int x) const {\n        if (x\
    \ < 0 || x >= n_) throw std::out_of_range(\"ForestTypes: vertex\");\n    }\n\n\
    \    List orient() {\n        int m = int(parent_.size());\n        List order;\n\
    \        order.reserve(m);\n        children_.clear();\n        children_.resize(m);\n\
    \        for (int i = 0; i < m; ++i) {\n            if (parent_[i] < 0) order.push_back(i);\n\
    \            else children_[parent_[i]].push_back(i);\n        }\n        for\
    \ (int i = 0; i < int(order.size()); ++i)\n            for (int u : children_[order[i]])\
    \ order.push_back(u);\n        if (int(order.size()) != m) throw std::invalid_argument(\"\
    ForestTypes: cycle\");\n        return order;\n    }\n\n    // For two centroids\
    \ the virtual root records the original edge color.\n    int classify(const List&\
    \ order, const List& color, const List& edge,\n                 std::vector<Info>&\
    \ info) {\n        using Key = std::tuple<bool,int,std::vector<Label>>;\n    \
    \    std::map<Key,int> classes;\n        info.resize(order.size());\n        auto\
    \ label = [&](int x) { return Label{edge[x], info[x].type}; };\n        for (auto\
    \ it = order.rbegin(); it != order.rend(); ++it) {\n            int v = *it;\n\
    \            List& c = children_[v];\n            std::sort(c.begin(), c.end(),\
    \ [&](int a, int b) {\n                return std::pair{label(a), a} < std::pair{label(b),\
    \ b};\n            });\n            std::vector<Label> parts;\n            parts.reserve(c.size());\n\
    \            U ways = 1 % mod_, same = 0;\n            for (int u : c) {\n   \
    \             if (parts.empty() || parts.back() != label(u)) same = 0;\n     \
    \           ways = mul(ways, mul(++same, info[u].count));\n                parts.push_back(label(u));\n\
    \            }\n            auto pos = classes.try_emplace(Key{v >= n_, color[v],\
    \ std::move(parts)},\n                                           int(classes.size())).first;\n\
    \            info[v] = {pos->second, ways};\n        }\n        return int(classes.size());\n\
    \    }\n\n    void center(const List& order, List& color, List& edge) {\n    \
    \    List size(n_, 1), roots;\n        for (auto i = order.rbegin(); i != order.rend();\
    \ ++i) {\n            if (parent_[*i] >= 0) size[parent_[*i]] += size[*i];\n \
    \           else roots.push_back(*i);\n        }\n        // Walk down the unique\
    \ strictly-heavy side from each given root.\n        for (int root : roots) {\n\
    \            int v = root, twin = -1;\n            for (;;) {\n              \
    \  int next = -1;\n                for (int x : children_[v]) {\n            \
    \        if (2 * size[x] > size[root]) next = x;\n                    if (2 *\
    \ size[x] == size[root]) twin = x;\n                }\n                if (next\
    \ < 0) break;\n                v = next;\n            }\n            int p = -1,\
    \ w = 0, x = v;\n            while (x >= 0) {\n                int y = parent_[x];\n\
    \                std::swap(w, edge[x]);\n                parent_[x] = p;\n   \
    \             p = x;\n                x = y;\n            }\n            if (twin\
    \ >= 0) {\n                parent_[v] = parent_[twin] = int(parent_.size());\n\
    \                color.push_back(edge[twin]);\n                edge[twin] = 0;\n\
    \                parent_.push_back(-1);\n                edge.push_back(0);\n\
    \            }\n        }\n    }\n\n    // Pinned types follow the unique path\
    \ from a centroid root. Compute\n    // stabilizers without dividing by the possibly\
    \ nonunit orbit size.\n    void pin(const List& order, const List& edge, const\
    \ std::vector<Info>& shape) {\n        std::map<std::tuple<int,int,int>,int> orbit;\n\
    \        pinned_.resize(order.size());\n        free_.resize(order.size());\n\
    \        U one = 1 % mod_;\n        std::vector<U> outside(order.size(), one),\
    \ prefix;\n        for (int v : order) {\n            int p = parent_[v];\n  \
    \          free_[v] = p < 0 ? shape[v] : free_[p];\n            auto key = std::tuple{p\
    \ < 0 ? -1 : pinned_[p].type, edge[v], shape[v].type};\n            int id = orbit.try_emplace(key,\
    \ int(orbit.size())).first->second;\n            pinned_[v] = {id, mul(outside[v],\
    \ shape[v].count)};\n            const List& c = children_[v];\n            auto\
    \ same = [&](int a, int b) {\n                return edge[a] == edge[b] && shape[a].type\
    \ == shape[b].type;\n            };\n            int d = int(c.size());\n    \
    \        prefix.resize(d + 1);\n            prefix[0] = outside[v];\n        \
    \    U rank = 0;\n            for (int i = 0; i < d; ++i) {\n                if\
    \ (i == 0 || !same(c[i - 1], c[i])) rank = 0;\n                prefix[i + 1] =\
    \ mul(prefix[i], mul(++rank, shape[c[i]].count));\n            }\n           \
    \ // Omitting the last factor of a group of k leaves (k-1)!.\n            U suffix\
    \ = one;\n            for (int r = d; r > 0;) {\n                int l = r - 1;\n\
    \                while (l && same(c[l - 1], c[r - 1])) --l;\n                U\
    \ out = mul(prefix[r - 1], suffix);\n                for (int i = l; i < r; ++i)\
    \ {\n                    outside[c[i]] = out;\n                    suffix = mul(suffix,\
    \ mul(U(i - l + 1), shape[c[i]].count));\n                }\n                r\
    \ = l;\n            }\n        }\n    }\n\npublic:\n    // parent[v] = -1 at roots;\
    \ their incoming edge colors are ignored.\n    ForestTypes(List parent, List color,\
    \ List edge, U mod)\n        : mod_(mod), parent_(std::move(parent)) {\n     \
    \   if (parent_.size() != color.size() || color.size() != edge.size() || !mod)\n\
    \            throw std::invalid_argument(\"ForestTypes: shape or modulus\");\n\
    \        if (color.size() > INT_MAX / 2) throw std::length_error(\"ForestTypes:\
    \ size\");\n        n_ = int(color.size());\n        for (int p : parent_) if\
    \ (p != -1) check(p);\n        List order = orient();\n        types_ = classify(order,\
    \ color, edge, sub_);\n        center(order, color, edge);\n        order = orient();\n\
    \        std::vector<Info> shape;\n        classify(order, color, edge, shape);\n\
    \        pin(order, edge, shape);\n    }\n\n    int subtree_types() const { return\
    \ types_; }\n    Info subtree(int v) const { check(v); return sub_[v]; }\n   \
    \ Info rooted(int v) const { check(v); return pinned_[v]; }\n    Info component(int\
    \ v) const { check(v); return free_[v]; }\n\n    // Witness for isomorphism of\
    \ entire components, mapping u to v.\n    // All positions outside the source\
    \ component are -1.\n    std::optional<List> mapping(int u, int v) const {\n \
    \       if (rooted(u).type != rooted(v).type) return std::nullopt;\n        List\
    \ ans(n_, -1), a(parent_.size(), -1), b(parent_.size(), -1);\n        auto mark\
    \ = [&](int x, List& next) {\n            while (parent_[x] >= 0) {\n        \
    \        next[parent_[x]] = x;\n                x = parent_[x];\n            }\n\
    \            return x;\n        };\n        std::vector<Label> jobs;\n       \
    \ jobs.emplace_back(mark(u, a), mark(v, b));\n        while (!jobs.empty()) {\n\
    \            auto [x,y] = jobs.back();\n            jobs.pop_back();\n       \
    \     if (x < n_) ans[x] = y;\n            const List& l = children_[x];\n   \
    \         const List& r = children_[y];\n            int d = int(l.size()), s\
    \ = -1, t = -1;\n            if (a[x] >= 0) {\n                for (int i = 0;\
    \ i < d; ++i) {\n                    if (l[i] == a[x]) s = i;\n              \
    \      if (r[i] == b[y]) t = i;\n                }\n            }\n          \
    \  for (int i = 0; i < d; ++i)\n                jobs.emplace_back(l[i], r[i ==\
    \ s ? t : i == t ? s : i]);\n        }\n        return ans;\n    }\n};\n} // namespace\
    \ eez::fast\n#line 3 \"tests/forest_types.cpp\"\n#include <cassert>\n#include\
    \ <numeric>\n#include <random>\n#line 7 \"tests/forest_types.cpp\"\n\nusing V=std::vector<int>;\n\
    using D=eez::fast::ForestTypes;\nint iso(const V& x,V y,const V& vertex,const\
    \ std::vector<V>& edge,int u=-1,int v=-1){\n    if(x.size()!=y.size())return 0;\n\
    \    int ans=0;\n    do{\n        int n=int(x.size()),ok=1;\n        for(int i=0;i<n&&ok;++i){\n\
    \            if(vertex[x[i]]!=vertex[y[i]]||(x[i]==u&&y[i]!=v)){ok=0;break;}\n\
    \            for(int j=0;j<i&&ok;++j)if(edge[x[i]][x[j]]!=edge[y[i]][y[j]])ok=0;\n\
    \        }\n        ans+=ok;\n    }while(std::next_permutation(y.begin(),y.end()));\n\
    \    return ans;\n}\nint main(){\n    std::mt19937 rng(630974);\n    constexpr\
    \ int mod=12;\n    for(int t=0;t<440;++t){\n        int n=1+rng()%7;\n       \
    \ V perm(n),p(n,-1),c(n),e(n),root(n);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        std::shuffle(perm.begin(),perm.end(),rng);\n        std::vector<V> edges(n,V(n,0));\n\
    \        for(int i=0;i<n;++i){\n            int x=perm[i];\n            c[x]=t%2?int(rng()%3)-1:0;\n\
    \            e[x]=t%3?int(rng()%2)-4:-4;\n            if(i&&rng()%5){\n      \
    \          int y=p[x]=perm[rng()%i];root[x]=root[y];\n                edges[x][y]=edges[y][x]=e[x];\n\
    \            }else root[x]=x;\n        }\n        D d(p,c,e,t%5?mod:1);\n    \
    \    std::vector<V>s(n),f(n);\n        for(int v=0;v<n;++v)\n            for(int\
    \ j=0;j<n;++j){\n                if(root[j]==root[v])f[v].push_back(j);\n    \
    \            for(int x=j;x>=0;x=p[x])if(x==v){s[v].push_back(j);break;}\n    \
    \        }\n        V types;\n        for(int u=0;u<n;++u){\n            auto\
    \ a=d.subtree(u),b=d.rooted(u),g=d.component(u);\n            types.push_back(a.type);\n\
    \            auto m=t%5?mod:1;\n            assert(a.count==unsigned(iso(s[u],s[u],c,edges,u,u)%m));\n\
    \            assert(b.count==unsigned(iso(f[u],f[u],c,edges,u,u)%m));\n      \
    \      assert(g.count==unsigned(iso(f[u],f[u],c,edges)%m));\n            for(int\
    \ v=u;v<n;++v){\n                assert((a.type==d.subtree(v).type)==(iso(s[u],s[v],c,edges,u,v)>0));\n\
    \                bool pinned=iso(f[u],f[v],c,edges,u,v)>0;\n                assert((b.type==d.rooted(v).type)==pinned);\n\
    \                assert((g.type==d.component(v).type)==(iso(f[u],f[v],c,edges)>0));\n\
    \                auto map=d.mapping(u,v);\n                assert(bool(map)==pinned);\n\
    \                if(!map)continue;\n                auto y=*map;\n           \
    \     assert(y[u]==v);\n                V ids;\n                for(int i=0;i<n;++i)if(root[i]==root[u]){\n\
    \                    assert(y[i]>=0&&y[i]<n&&c[i]==c[y[i]]);\n               \
    \     ids.push_back(y[i]);\n                    for(int j=0;j<i;++j)if(root[j]==root[u])assert(edges[i][j]==edges[y[i]][y[j]]);\n\
    \                }else assert(y[i]==-1);\n                std::sort(ids.begin(),ids.end());\n\
    \                assert(ids==f[v]);\n            }\n        }\n        std::sort(types.begin(),types.end());\n\
    \        assert(d.subtree_types()==int(std::unique(types.begin(),types.end())-types.begin()));\n\
    \    }\n    D empty({}, {}, {}, 1);\n    assert(empty.subtree_types()==0);\n \
    \   bool threw=false;\n    try{D bad({1,0},{0,0},{0,0},11);}catch(const std::invalid_argument&){threw=true;}\n\
    \    assert(threw);\n    threw=false;\n    try{D bad({},{},{},0);}catch(const\
    \ std::invalid_argument&){threw=true;}\n    assert(threw);\n    threw=false;\n\
    \    try{empty.rooted(0);}catch(const std::out_of_range&){threw=true;}\n    assert(threw);\n\
    \    constexpr int n=120000;\n    V p(n),w(n);std::iota(p.begin(),p.end(),-1);\n\
    \    D line(p,w,w,6);\n    assert(line.component(0).count==2&&line.rooted(0).count==1);\n\
    \    auto r=line.mapping(0,n-1);\n    assert(r&&r->size()==p.size());\n    for(int\
    \ v=0;v<n;++v)assert((*r)[v]==n-1-v);\n}\n"
  code: "#include \"../fast/tree/ForestTypes.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <utility>\n\nusing\
    \ V=std::vector<int>;\nusing D=eez::fast::ForestTypes;\nint iso(const V& x,V y,const\
    \ V& vertex,const std::vector<V>& edge,int u=-1,int v=-1){\n    if(x.size()!=y.size())return\
    \ 0;\n    int ans=0;\n    do{\n        int n=int(x.size()),ok=1;\n        for(int\
    \ i=0;i<n&&ok;++i){\n            if(vertex[x[i]]!=vertex[y[i]]||(x[i]==u&&y[i]!=v)){ok=0;break;}\n\
    \            for(int j=0;j<i&&ok;++j)if(edge[x[i]][x[j]]!=edge[y[i]][y[j]])ok=0;\n\
    \        }\n        ans+=ok;\n    }while(std::next_permutation(y.begin(),y.end()));\n\
    \    return ans;\n}\nint main(){\n    std::mt19937 rng(630974);\n    constexpr\
    \ int mod=12;\n    for(int t=0;t<440;++t){\n        int n=1+rng()%7;\n       \
    \ V perm(n),p(n,-1),c(n),e(n),root(n);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        std::shuffle(perm.begin(),perm.end(),rng);\n        std::vector<V> edges(n,V(n,0));\n\
    \        for(int i=0;i<n;++i){\n            int x=perm[i];\n            c[x]=t%2?int(rng()%3)-1:0;\n\
    \            e[x]=t%3?int(rng()%2)-4:-4;\n            if(i&&rng()%5){\n      \
    \          int y=p[x]=perm[rng()%i];root[x]=root[y];\n                edges[x][y]=edges[y][x]=e[x];\n\
    \            }else root[x]=x;\n        }\n        D d(p,c,e,t%5?mod:1);\n    \
    \    std::vector<V>s(n),f(n);\n        for(int v=0;v<n;++v)\n            for(int\
    \ j=0;j<n;++j){\n                if(root[j]==root[v])f[v].push_back(j);\n    \
    \            for(int x=j;x>=0;x=p[x])if(x==v){s[v].push_back(j);break;}\n    \
    \        }\n        V types;\n        for(int u=0;u<n;++u){\n            auto\
    \ a=d.subtree(u),b=d.rooted(u),g=d.component(u);\n            types.push_back(a.type);\n\
    \            auto m=t%5?mod:1;\n            assert(a.count==unsigned(iso(s[u],s[u],c,edges,u,u)%m));\n\
    \            assert(b.count==unsigned(iso(f[u],f[u],c,edges,u,u)%m));\n      \
    \      assert(g.count==unsigned(iso(f[u],f[u],c,edges)%m));\n            for(int\
    \ v=u;v<n;++v){\n                assert((a.type==d.subtree(v).type)==(iso(s[u],s[v],c,edges,u,v)>0));\n\
    \                bool pinned=iso(f[u],f[v],c,edges,u,v)>0;\n                assert((b.type==d.rooted(v).type)==pinned);\n\
    \                assert((g.type==d.component(v).type)==(iso(f[u],f[v],c,edges)>0));\n\
    \                auto map=d.mapping(u,v);\n                assert(bool(map)==pinned);\n\
    \                if(!map)continue;\n                auto y=*map;\n           \
    \     assert(y[u]==v);\n                V ids;\n                for(int i=0;i<n;++i)if(root[i]==root[u]){\n\
    \                    assert(y[i]>=0&&y[i]<n&&c[i]==c[y[i]]);\n               \
    \     ids.push_back(y[i]);\n                    for(int j=0;j<i;++j)if(root[j]==root[u])assert(edges[i][j]==edges[y[i]][y[j]]);\n\
    \                }else assert(y[i]==-1);\n                std::sort(ids.begin(),ids.end());\n\
    \                assert(ids==f[v]);\n            }\n        }\n        std::sort(types.begin(),types.end());\n\
    \        assert(d.subtree_types()==int(std::unique(types.begin(),types.end())-types.begin()));\n\
    \    }\n    D empty({}, {}, {}, 1);\n    assert(empty.subtree_types()==0);\n \
    \   bool threw=false;\n    try{D bad({1,0},{0,0},{0,0},11);}catch(const std::invalid_argument&){threw=true;}\n\
    \    assert(threw);\n    threw=false;\n    try{D bad({},{},{},0);}catch(const\
    \ std::invalid_argument&){threw=true;}\n    assert(threw);\n    threw=false;\n\
    \    try{empty.rooted(0);}catch(const std::out_of_range&){threw=true;}\n    assert(threw);\n\
    \    constexpr int n=120000;\n    V p(n),w(n);std::iota(p.begin(),p.end(),-1);\n\
    \    D line(p,w,w,6);\n    assert(line.component(0).count==2&&line.rooted(0).count==1);\n\
    \    auto r=line.mapping(0,n-1);\n    assert(r&&r->size()==p.size());\n    for(int\
    \ v=0;v<n;++v)assert((*r)[v]==n-1-v);\n}\n"
  dependsOn:
  - fast/tree/ForestTypes.hpp
  isVerificationFile: false
  path: tests/forest_types.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/forest_types.cpp
layout: document
redirect_from:
- /library/tests/forest_types.cpp
- /library/tests/forest_types.cpp.html
title: tests/forest_types.cpp
---
