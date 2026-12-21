---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/HubDAG.hpp
    title: "\u30CF\u30D6\u3092\u901A\u308B\u8FBA\u3060\u3051\u66F4\u65B0\u3067\u304D\
      \u308B DAG \u306E\u7D4C\u8DEF\u91CD\u307F\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/HubDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/HubDAG.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n// Path sums in\
    \ a fixed forward DAG with updates touching a designated set of hubs.\n// Products\
    \ are ordered along the path. No commutativity of mul or division.\ntemplate<class\
    \ Ring>\nclass HubDAG {\npublic:\n    using T = typename Ring::value_type;\n \
    \   struct Edge { int from, to; T weight; };\n\nprivate:\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"use an integer or wrapper for GF(2)\");\n    using V = std::vector<T>;\n\
    \    using M = std::vector<V>;\n    Ring op;\n    T zero, one;\n    int n, f,\
    \ k;\n    std::vector<int> hub, fixed;\n    M p, pt, in, out, enter, leave, direct,\
    \ transfer;\n\n    void check(int v) const {\n        if (v < 0 || v >= n) throw\
    \ std::out_of_range(\"HubDAG: vertex\");\n    }\n    int center(int v) const {\n\
    \        check(v);\n        if (hub[v] < 0) throw std::invalid_argument(\"HubDAG:\
    \ not a hub\");\n        return hub[v];\n    }\n    void accum(T& z, const T&\
    \ a, const T& b) const {\n        z = op.add(z, op.mul(a, b));\n    }\n\npublic:\n\
    \    // Only edges between non-hubs are passed in the constructor.\n    // Repeated\
    \ edges add their weights. Other edges are initially absent.\n    HubDAG(int vertices,\
    \ std::vector<int> hubs, const std::vector<Edge>& backbone, Ring policy)\n   \
    \     : op(std::move(policy)), zero(op.zero()), one(op.one()), n(vertices), f(0),\
    \ k(0) {\n        if (n < 0 || hubs.size() > std::size_t(n)) throw std::invalid_argument(\"\
    HubDAG: dimensions\");\n        hub.assign(n,-1);\n        fixed.assign(n,-1);\n\
    \        std::sort(hubs.begin(), hubs.end());\n        for (int v : hubs) {\n\
    \            check(v);\n            if (hub[v] >= 0) throw std::invalid_argument(\"\
    HubDAG: duplicate hub\");\n            hub[v] = k++;\n        }\n        for (int\
    \ i = 0; i < n; ++i) if (hub[i] < 0) fixed[i] = f++;\n        std::vector<std::vector<std::pair<int,T>>>\
    \ next(f);\n        for (const auto& e : backbone) {\n            check(e.from);\n\
    \            check(e.to);\n            if (e.from >= e.to || hub[e.from] >= 0\
    \ || hub[e.to] >= 0)\n                throw std::invalid_argument(\"HubDAG: invalid\
    \ fixed edge\");\n            next[fixed[e.from]].emplace_back(fixed[e.to], e.weight);\n\
    \        }\n        // P: path sums without any hub. Store both triangular orientations\n\
    \        // to stream a whole row or column during a single edge assignment.\n\
    \        p.resize(f);\n        pt.resize(f);\n        for (int a = f; a-- > 0;)\
    \ {\n            p[a].assign(f - a, zero);\n            p[a][0] = one;\n     \
    \       for (const auto& [b,w] : next[a])\n                for (int t = b; t <\
    \ f; ++t) accum(p[a][t-a], w, p[b][t-b]);\n            pt[a].assign(a+1, zero);\n\
    \            for (int b = a; b < f; ++b) pt[b][a] = p[a][b-a];\n        }\n  \
    \      if (k) {\n            in = out = enter = leave = M(k,V(f,zero));\n    \
    \        direct = transfer = M(k,V(k,zero));\n        }\n    }\n\n    // For fixed->hub\
    \ edges V and hub->fixed edges U, maintain\n    // enter=P*V, leave=U*P and transfer=direct+U*P*V.\n\
    \    void set_edge(int u, int v, T weight) {\n        check(u);\n        check(v);\n\
    \        const int a = hub[u], b = hub[v];\n        if (u >= v || (a < 0 && b\
    \ < 0)) throw std::invalid_argument(\"HubDAG: immutable or backward edge\");\n\
    \        if (a < 0) {\n            const int i = fixed[u];\n            const\
    \ T delta = op.sub(weight, in[b][i]);\n            in[b][i] = std::move(weight);\n\
    \            for (int t = 0; t <= i; ++t) accum(enter[b][t], pt[i][t], delta);\n\
    \            for (int h = 0; h < b; ++h) accum(transfer[h][b], leave[h][i], delta);\n\
    \        } else if (b < 0) {\n            const int i = fixed[v];\n          \
    \  const T delta = op.sub(weight, out[a][i]);\n            out[a][i] = std::move(weight);\n\
    \            for (int t = i; t < f; ++t) accum(leave[a][t], delta, p[i][t-i]);\n\
    \            for (int h = a+1; h < k; ++h) accum(transfer[a][h], delta, enter[h][i]);\n\
    \        } else {\n            transfer[a][b] = op.add(transfer[a][b], op.sub(weight,\
    \ direct[a][b]));\n            direct[a][b] = std::move(weight);\n        }\n\
    \    }\n    void erase_edge(int u, int v) { set_edge(u,v,zero); }\n    void clear_in(int\
    \ v) {\n        const int i = center(v);\n        std::fill(in[i].begin(),in[i].end(),zero);\n\
    \        std::fill(enter[i].begin(),enter[i].end(),zero);\n        for (int a=0;\
    \ a<i; ++a) direct[a][i] = transfer[a][i] = zero;\n    }\n    void clear_out(int\
    \ v) {\n        const int i = center(v);\n        std::fill(out[i].begin(),out[i].end(),zero);\n\
    \        std::fill(leave[i].begin(),leave[i].end(),zero);\n        std::fill(direct[i].begin(),direct[i].end(),zero);\n\
    \        std::fill(transfer[i].begin(),transfer[i].end(),zero);\n    }\n    void\
    \ clear_incident(int v) { clear_in(v); clear_out(v); }\n\n    T path(int u, int\
    \ v) const {\n        check(u);\n        check(v);\n        if (u >= v) return\
    \ u == v ? one : zero;\n        const int a = hub[u], b = hub[v], i = fixed[u],\
    \ j = fixed[v];\n        T ans = a < 0 && b < 0 ? p[i][j-i] : zero;\n        V\
    \ dp(k,zero);\n        if (a >= 0) dp[a] = one;\n        else for (int h=0; h<k;\
    \ ++h) dp[h] = enter[h][i];\n        for (int h=0; h<k; ++h) {\n            if\
    \ (h == b) return dp[h];\n            if (b < 0) accum(ans,dp[h],leave[h][j]);\n\
    \            for (int t=h+1; t<k; ++t) accum(dp[t],dp[h],transfer[h][t]);\n  \
    \      }\n        return ans;\n    }\n};\n} // namespace eez::fast\n#line 2 \"\
    tests/hub_dag.cpp\"\n#include <array>\n#include <cassert>\n#include <map>\n#include\
    \ <random>\n\nusing eez::fast::HubDAG;\n\nstruct Mod {\n    using value_type =\
    \ int;\n    int mod;\n    int zero() const { return 0; }\n    int one() const\
    \ { return 1; }\n    int add(int a, int b) const { return (a+b)%mod; }\n    int\
    \ sub(int a, int b) const { return (a-b+mod)%mod; }\n    int mul(int a, int b)\
    \ const { return (a*b)%mod; }\n    int random(std::mt19937& rng) const { return\
    \ rng()%mod; }\n};\n\nstruct Matrix {\n    using value_type = std::array<int,4>;\n\
    \    using T = value_type;\n    T zero() const { return {0,0,0,0}; }\n    T one()\
    \ const { return {1,0,0,1}; }\n    T add(T a, T b) const {\n        for (int i=0;i<4;++i)\
    \ a[i]=(a[i]+b[i])%7;\n        return a;\n    }\n    T sub(T a, T b) const {\n\
    \        for (int i=0;i<4;++i) a[i]=(a[i]-b[i]+7)%7;\n        return a;\n    }\n\
    \    T mul(T a, T b) const {\n        T c{};\n        for (int i=0;i<2;++i) for\
    \ (int j=0;j<2;++j) for (int k=0;k<2;++k)\n            c[2*i+j]=(c[2*i+j]+a[2*i+k]*b[2*k+j])%7;\n\
    \        return c;\n    }\n    T random(std::mt19937& rng) const {\n        T\
    \ a;\n        for (int& x:a) x=rng()%7;\n        return a;\n    }\n};\n\ntemplate<class\
    \ Ring>\nvoid check(Ring op) {\n    using G = HubDAG<Ring>;\n    using T = typename\
    \ G::T;\n    std::mt19937 rng(991500);\n    for (int trial=0;trial<600;++trial)\
    \ {\n        const int n=1+rng()%11;\n        std::vector<bool> is_hub(n);\n \
    \       std::vector<int> hubs;\n        for (int i=0;i<n;++i) {\n            is_hub[i]\
    \ = trial%5==0 || (trial%5!=1 && rng()%3==0);\n            if (is_hub[i]) hubs.push_back(i);\n\
    \        }\n        std::shuffle(hubs.begin(),hubs.end(),rng);\n        std::vector<typename\
    \ G::Edge> backbone;\n        std::map<std::pair<int,int>,T> graph;\n        for\
    \ (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (!is_hub[u] && !is_hub[v] && rng()%2)\
    \ {\n            T sum=op.zero();\n            for (unsigned j=1+rng()%3;j>0;--j)\
    \ {\n                T w=op.random(rng);\n                backbone.push_back({u,v,w});\n\
    \                sum=op.add(sum,w);\n            }\n            graph.emplace(std::pair{u,v},sum);\n\
    \        }\n        std::shuffle(backbone.begin(),backbone.end(),rng);\n     \
    \   G g(n,hubs,backbone,op);\n        auto compare=[&] {\n            for (int\
    \ u=0;u<n;++u) {\n                std::vector<T> f(n,op.zero());\n           \
    \     f[u]=op.one();\n                // The map is ordered by source. Retain\
    \ an independent static\n                // and mutable model of the entire graph\
    \ without cached transfers.\n                for (auto [edge,w]:graph) {\n   \
    \                 auto [x,y]=edge;\n                    f[y]=op.add(f[y],op.mul(f[x],w));\n\
    \                }\n                for (int v=0;v<n;++v) assert(g.path(u,v)==f[v]);\n\
    \            }\n        };\n        compare();\n        for (int q=0;q<36;++q)\
    \ {\n            int u=rng()%n,v=rng()%n;\n            if (u>v) std::swap(u,v);\n\
    \            unsigned type=rng()%5;\n            if (type<3 && !hubs.empty())\
    \ {\n                const int h=hubs[rng()%hubs.size()];\n                if\
    \ (type==0) g.clear_in(h);\n                if (type==1) g.clear_out(h);\n   \
    \             if (type==2) g.clear_incident(h);\n                std::erase_if(graph,[&](const\
    \ auto& p) {\n                    return (type!=0 && p.first.first==h) || (type!=1\
    \ && p.first.second==h);\n                });\n            } else if (u<v && (is_hub[u]\
    \ || is_hub[v])) {\n                if (type==3) {\n                    g.erase_edge(u,v);\n\
    \                    graph.erase({u,v});\n                } else {\n         \
    \           const auto val=op.random(rng);\n                    g.set_edge(u,v,val);\n\
    \                    graph.insert_or_assign(std::pair{u,v},val);\n           \
    \     }\n            }\n            compare();\n        }\n    }\n}\n\nint main()\
    \ {\n    check(Mod{29});\n    check(Matrix{});\n\n    const Matrix op;\n    using\
    \ G = HubDAG<Matrix>;\n    const Matrix::T a{0,1,0,0}, b{0,0,1,0};\n    assert(op.mul(a,b)!=op.mul(b,a));\n\
    \    G chain(5,{1,3},{{2,4,a},{0,2,b},{0,2,b}},op);\n    assert(chain.path(0,4)==op.mul(op.add(b,b),a));\n\
    \    chain.set_edge(0,1,a);\n    chain.set_edge(1,2,b);\n    chain.set_edge(2,3,op.one());\n\
    \    chain.set_edge(3,4,op.one());\n    assert(chain.path(0,3)==op.add(op.add(b,b),op.mul(a,b)));\n\
    \    chain.set_edge(1,3,op.one());\n    const auto into_2=op.add(op.add(b,b),op.mul(a,b));\n\
    \    const auto into_3=op.add(a,into_2);\n    assert(chain.path(0,3)==into_3);\n\
    \    assert(chain.path(0,4)==op.add(op.mul(into_2,a),into_3));\n    chain.clear_out(3);\n\
    \    assert(chain.path(0,3)==into_3);\n    assert(chain.path(0,4)==op.mul(into_2,a));\n\
    \    chain.clear_in(3);\n    assert(chain.path(0,3)==op.zero());\n    assert(chain.path(0,4)==op.mul(op.add(op.add(b,b),op.mul(a,b)),a));\n\
    \n    auto rejects = [](auto f) {\n        try { f(); } catch (const std::logic_error&)\
    \ { return; }\n        assert(false);\n    };\n    HubDAG empty(0,{}, {},Mod{29});\n\
    \    rejects([&] { empty.path(0,0); });\n    rejects([] { HubDAG bad(-1,{}, {},Mod{29});\
    \ });\n    rejects([] { HubDAG bad(3,{1,1}, {},Mod{29}); });\n    rejects([] {\
    \ HubDAG bad(3,{4}, {},Mod{29}); });\n    rejects([] { HubDAG bad(3,{1}, {{2,0,1}},Mod{29});\
    \ });\n    rejects([] { HubDAG bad(3,{1}, {{0,1,1}},Mod{29}); });\n    rejects([]\
    \ { HubDAG bad(3,{1}, {{1,2,1}},Mod{29}); });\n    rejects([] { HubDAG bad(3,{1},\
    \ {{0,3,1}},Mod{29}); });\n    rejects([&] { chain.set_edge(0,2,a); });\n    rejects([&]\
    \ { chain.set_edge(1,1,a); });\n    rejects([&] { chain.set_edge(3,1,a); });\n\
    \    rejects([&] { chain.set_edge(-1,1,a); });\n    rejects([&] { chain.clear_incident(2);\
    \ });\n}\n"
  code: "#include \"../fast/dp/HubDAG.hpp\"\n#include <array>\n#include <cassert>\n\
    #include <map>\n#include <random>\n\nusing eez::fast::HubDAG;\n\nstruct Mod {\n\
    \    using value_type = int;\n    int mod;\n    int zero() const { return 0; }\n\
    \    int one() const { return 1; }\n    int add(int a, int b) const { return (a+b)%mod;\
    \ }\n    int sub(int a, int b) const { return (a-b+mod)%mod; }\n    int mul(int\
    \ a, int b) const { return (a*b)%mod; }\n    int random(std::mt19937& rng) const\
    \ { return rng()%mod; }\n};\n\nstruct Matrix {\n    using value_type = std::array<int,4>;\n\
    \    using T = value_type;\n    T zero() const { return {0,0,0,0}; }\n    T one()\
    \ const { return {1,0,0,1}; }\n    T add(T a, T b) const {\n        for (int i=0;i<4;++i)\
    \ a[i]=(a[i]+b[i])%7;\n        return a;\n    }\n    T sub(T a, T b) const {\n\
    \        for (int i=0;i<4;++i) a[i]=(a[i]-b[i]+7)%7;\n        return a;\n    }\n\
    \    T mul(T a, T b) const {\n        T c{};\n        for (int i=0;i<2;++i) for\
    \ (int j=0;j<2;++j) for (int k=0;k<2;++k)\n            c[2*i+j]=(c[2*i+j]+a[2*i+k]*b[2*k+j])%7;\n\
    \        return c;\n    }\n    T random(std::mt19937& rng) const {\n        T\
    \ a;\n        for (int& x:a) x=rng()%7;\n        return a;\n    }\n};\n\ntemplate<class\
    \ Ring>\nvoid check(Ring op) {\n    using G = HubDAG<Ring>;\n    using T = typename\
    \ G::T;\n    std::mt19937 rng(991500);\n    for (int trial=0;trial<600;++trial)\
    \ {\n        const int n=1+rng()%11;\n        std::vector<bool> is_hub(n);\n \
    \       std::vector<int> hubs;\n        for (int i=0;i<n;++i) {\n            is_hub[i]\
    \ = trial%5==0 || (trial%5!=1 && rng()%3==0);\n            if (is_hub[i]) hubs.push_back(i);\n\
    \        }\n        std::shuffle(hubs.begin(),hubs.end(),rng);\n        std::vector<typename\
    \ G::Edge> backbone;\n        std::map<std::pair<int,int>,T> graph;\n        for\
    \ (int u=0;u<n;++u) for (int v=u+1;v<n;++v) if (!is_hub[u] && !is_hub[v] && rng()%2)\
    \ {\n            T sum=op.zero();\n            for (unsigned j=1+rng()%3;j>0;--j)\
    \ {\n                T w=op.random(rng);\n                backbone.push_back({u,v,w});\n\
    \                sum=op.add(sum,w);\n            }\n            graph.emplace(std::pair{u,v},sum);\n\
    \        }\n        std::shuffle(backbone.begin(),backbone.end(),rng);\n     \
    \   G g(n,hubs,backbone,op);\n        auto compare=[&] {\n            for (int\
    \ u=0;u<n;++u) {\n                std::vector<T> f(n,op.zero());\n           \
    \     f[u]=op.one();\n                // The map is ordered by source. Retain\
    \ an independent static\n                // and mutable model of the entire graph\
    \ without cached transfers.\n                for (auto [edge,w]:graph) {\n   \
    \                 auto [x,y]=edge;\n                    f[y]=op.add(f[y],op.mul(f[x],w));\n\
    \                }\n                for (int v=0;v<n;++v) assert(g.path(u,v)==f[v]);\n\
    \            }\n        };\n        compare();\n        for (int q=0;q<36;++q)\
    \ {\n            int u=rng()%n,v=rng()%n;\n            if (u>v) std::swap(u,v);\n\
    \            unsigned type=rng()%5;\n            if (type<3 && !hubs.empty())\
    \ {\n                const int h=hubs[rng()%hubs.size()];\n                if\
    \ (type==0) g.clear_in(h);\n                if (type==1) g.clear_out(h);\n   \
    \             if (type==2) g.clear_incident(h);\n                std::erase_if(graph,[&](const\
    \ auto& p) {\n                    return (type!=0 && p.first.first==h) || (type!=1\
    \ && p.first.second==h);\n                });\n            } else if (u<v && (is_hub[u]\
    \ || is_hub[v])) {\n                if (type==3) {\n                    g.erase_edge(u,v);\n\
    \                    graph.erase({u,v});\n                } else {\n         \
    \           const auto val=op.random(rng);\n                    g.set_edge(u,v,val);\n\
    \                    graph.insert_or_assign(std::pair{u,v},val);\n           \
    \     }\n            }\n            compare();\n        }\n    }\n}\n\nint main()\
    \ {\n    check(Mod{29});\n    check(Matrix{});\n\n    const Matrix op;\n    using\
    \ G = HubDAG<Matrix>;\n    const Matrix::T a{0,1,0,0}, b{0,0,1,0};\n    assert(op.mul(a,b)!=op.mul(b,a));\n\
    \    G chain(5,{1,3},{{2,4,a},{0,2,b},{0,2,b}},op);\n    assert(chain.path(0,4)==op.mul(op.add(b,b),a));\n\
    \    chain.set_edge(0,1,a);\n    chain.set_edge(1,2,b);\n    chain.set_edge(2,3,op.one());\n\
    \    chain.set_edge(3,4,op.one());\n    assert(chain.path(0,3)==op.add(op.add(b,b),op.mul(a,b)));\n\
    \    chain.set_edge(1,3,op.one());\n    const auto into_2=op.add(op.add(b,b),op.mul(a,b));\n\
    \    const auto into_3=op.add(a,into_2);\n    assert(chain.path(0,3)==into_3);\n\
    \    assert(chain.path(0,4)==op.add(op.mul(into_2,a),into_3));\n    chain.clear_out(3);\n\
    \    assert(chain.path(0,3)==into_3);\n    assert(chain.path(0,4)==op.mul(into_2,a));\n\
    \    chain.clear_in(3);\n    assert(chain.path(0,3)==op.zero());\n    assert(chain.path(0,4)==op.mul(op.add(op.add(b,b),op.mul(a,b)),a));\n\
    \n    auto rejects = [](auto f) {\n        try { f(); } catch (const std::logic_error&)\
    \ { return; }\n        assert(false);\n    };\n    HubDAG empty(0,{}, {},Mod{29});\n\
    \    rejects([&] { empty.path(0,0); });\n    rejects([] { HubDAG bad(-1,{}, {},Mod{29});\
    \ });\n    rejects([] { HubDAG bad(3,{1,1}, {},Mod{29}); });\n    rejects([] {\
    \ HubDAG bad(3,{4}, {},Mod{29}); });\n    rejects([] { HubDAG bad(3,{1}, {{2,0,1}},Mod{29});\
    \ });\n    rejects([] { HubDAG bad(3,{1}, {{0,1,1}},Mod{29}); });\n    rejects([]\
    \ { HubDAG bad(3,{1}, {{1,2,1}},Mod{29}); });\n    rejects([] { HubDAG bad(3,{1},\
    \ {{0,3,1}},Mod{29}); });\n    rejects([&] { chain.set_edge(0,2,a); });\n    rejects([&]\
    \ { chain.set_edge(1,1,a); });\n    rejects([&] { chain.set_edge(3,1,a); });\n\
    \    rejects([&] { chain.set_edge(-1,1,a); });\n    rejects([&] { chain.clear_incident(2);\
    \ });\n}\n"
  dependsOn:
  - fast/dp/HubDAG.hpp
  isVerificationFile: false
  path: tests/hub_dag.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/hub_dag.cpp
layout: document
redirect_from:
- /library/tests/hub_dag.cpp
- /library/tests/hub_dag.cpp.html
title: tests/hub_dag.cpp
---
