---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/clique_circuit.cpp
    title: tests/clique_circuit.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-enumerate-cliques.test.cpp
    title: verify/verify-yosupo-graph/yosupo-enumerate-cliques.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/CliqueCircuit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CliqueCircuit.hpp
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
    \    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CliqueCircuit.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/CliqueCircuit.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <functional>\n#include <map>\n#include <optional>\n#include\
    \ <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::fast {\n\n// A decomposable arithmetic circuit for all nonempty cliques.\n\
    // The graph is undirected; loops and repeated edges have no effect.\nclass CliqueCircuit\
    \ {\npublic:\n    using Count = unsigned __int128;\n    template<class T>\n  \
    \  struct Profile { T total; std::vector<T> gradient; };\n\nprivate:\n    using\
    \ Mask = std::uint64_t;\n    enum Kind { input, sum, attach, join };\n    struct\
    \ Gate { int a,b; Kind kind; };\n    static constexpr Count cap = Count(1)<<64;\n\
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
    \    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/CliqueCircuit.hpp
  requiredBy:
  - tests/clique_circuit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-enumerate-cliques.test.cpp
documentation_of: fast/graph/CliqueCircuit.hpp
layout: document
title: "\u5168\u975E\u7A7A\u30AF\u30EA\u30FC\u30AF\u306E\u9802\u70B9\u91CD\u307F\u7A4D\
  \u548C\u30FB\u5F62\u5F0F\u5FAE\u5206\u30FB\u9806\u4F4D\u5217\u6319"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 固定した無向グラフと頂点の重み w[v] が与えられます。

### 求めるもの

- 各非空クリーク C の積 ∏(v∈C) w[v] を、全 C について足します。各頂点の形式微分は、その頂点をクリークの積から外して足した値です。

## 制約（適用条件）

- 縮退度は最大 64。構築した回路は一般に指数的で、節点数に上限があります。
- kth は回路順で、クリークを頂点列の辞書順に並べた順位ではありません。

## API

- `eez::fast::CliqueCircuit(int n, const std::vector<std::pair<int,int>>& edges, std::size_t limit=2'000'000)`。頂点は $[0,n)$。自己ループを無視、平行辺・逆向きに重複した辺を統合する。負の頂点数は `std::invalid_argument`、範囲外端点は `std::out_of_range`。
- `degeneracy()` は縮退度（最小次数から除く順の最大残存次数）、`nodes()` は**入力頂点を含む**回路節点数。縮退度 64 まで（65 以上は `std::length_error`）。節点数が `min(limit,INT_MAX)` を越えても同例外。たとえば完全グラフの 65 頂点は縮退度 64 で有効、66 頂点は無効。
- `count()` は非空クリーク数を $2^{64}$ で打ち切った `unsigned __int128`。正確に $2^{64}$ かそれ以上かは区別しない。
- `kth(std::uint64_t k)` は 0 始まりの回路順。頂点 ID を昇順にして返すが、クリーク同士の順序は辞書順ではない。件数以上の順位は `std::nullopt`。打ち切り件数に達した場合は `UINT64_MAX` を含む全ての渡せる順位が有効。
- `profile(weights,ops)` は `{total,gradient}`。 `total` は各非空クリークの重み積の和、`gradient[v]` は $v$ を含むクリークで $v$ 自身だけを除いた積の和（形式微分）。単頂点の積の微分は 1。 `weights` 長が $n$ でなければ `std::invalid_argument`。空グラフなら件数 0、重み和 0、感度配列は空。
- `ops.zero(),one(),add(x,y),mul(x,y)` が const 呼び出しできる可換半環。減算・割り算・正の重みは不要。コピー可能な値型を使い、必要なら剰余環などで中間値を表す。0 重みの感度も未定義にならない。

```cpp
#include "fast/graph/CliqueCircuit.hpp"
#include <cassert>
#include <vector>

struct Int {
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a,int b) const { return a+b; }
    int mul(int a,int b) const { return a*b; }
};
int main() {
    eez::fast::CliqueCircuit g(3, { {0,1}, {1,2} });
    assert(g.count()==5 && !g.kth(5));
    auto p=g.profile(std::vector<int>{2,0,3},Int{});
    assert(p.total==5 && p.gradient[1]==6);
}
```

## 原理

縮退順で最初の頂点 $v$ を選べば、クリークの残りは $v$ の前向き隣接集合上のクリークまたは空。これで重複なく分割する。幅 $k\le64$ の隣接集合を 64 ビットマスクで表し、各部分集合の回路を局所的にメモ化する。異なる連結成分なら和、補グラフの別成分なら全ての交差辺が存在するため「左のみ・右のみ・左右の積」の分割。どちらでも分けられない場合は、選んだ頂点を含まない族と、含むので隣接集合に制限した族に分岐する。

順位は和で左カテゴリの後に右、頂点付加では単頂点の次に付加先の順位、完全結合では左のみ、右のみ、左右混合の順。混合順位は両単独カテゴリの件数を引き、残りを右の件数で割った商と余りが左右の順位になる。打ち切られたカテゴリが現れると、その後のカテゴリへの順位はそもそも渡せないので、打ち切り後でも商・余りが必要な場合の判定は正確。両件数が $2^{64}$ 未満なら和＋積は $2^{128}-1$ 以下。

頂点付加 $A(1+B)$ の微分は $(1+B,A)$、完全結合 $A+B+AB$ は $(1+B,1+A)$。前向きに値、後ろ向きに寄与を積和すれば、除算や重みの逆元はいらない。

## 計算量

縮退度を $k$、作られた回路節点数を $G$、順位照会の出力頂点数を $\ell$ とします。

- 構築：$O((n+m)\log(n+m+2) + nk^2 + G(k+\log(G+1)))$ 時間、$O(n+m+G)$ 空間。
- 回路の格納と `profile` 1 回の時間・領域：$O(G)$。
- `kth`：$O(\ell(k+\log(n+1))+\ell\log(\ell+1))$。復号後に頂点を整列します。

一般に $G$ は $k$ に対して指数的です。節点上限も確認してください。

## 検証・計測

独立 4,050 例でクリーク列挙・重み付き和と形式微分、零重み、順位、64/65 頂点での打ち切りなどを照合。Library Checker の Enumerate Cliques 23 件は重み付き和だけをローカルで検証した（感度・順位は独立検証。オンライン提出はしていない）。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シードの中央値。ランダム 20 頂点（辺確率 70%）で重み 100 組は構築 0.057 ms＋評価 0.249 ms、実クリークを先に全て列挙して再利用する方法は 0.150 ms＋7.67 ms。65 頂点完全グラフ 100 成分では 220,999 ノード、件数打ち切り、30 組評価 0.118 s、構造専用の閉形式なら 0.00185 s。完全多部グラフや三角形のないグラフも専用計算が有利。20 万頂点のパス 4 組は構築 0.059 s＋評価 0.0126 s、辺・頂点だけの直接集約は 0.00556 s、ピーク約 35 MiB（検証含む）。
