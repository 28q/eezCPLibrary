---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/cutwidth_dag.cpp
    title: tests/cutwidth_dag.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/CutwidthDAG.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/CutwidthDAG.hpp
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
    \ }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/CutwidthDAG.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/CutwidthDAG.hpp.html\n#include <algorithm>\n\
    #include <cstddef>\n#include <climits>\n#include <map>\n#include <set>\n#include\
    \ <type_traits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Dynamic forward arcs, fixed vertex order. The cut\
    \ after i counts every\n// active u->v with u <= i < v, including parallel and\
    \ zero-weight arcs.\n// S::mul is ordered; S::add is commutative. Use exact, nonthrowing\
    \ policies.\ntemplate<class S>\nclass CutwidthDAG {\npublic:\n    using value_type\
    \ = std::remove_cvref_t<decltype(std::declval<const S&>().zero())>;\n    using\
    \ T = value_type;\n    struct Edge { int id, u, v; T value; };\nprivate:\n   \
    \ using List = std::vector<int>;\n    using Values = std::vector<T>;\n    struct\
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
    \ }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/CutwidthDAG.hpp
  requiredBy:
  - tests/cutwidth_dag.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/CutwidthDAG.hpp
layout: document
title: "\u30AB\u30C3\u30C8\u5E45\u5236\u9650\u4ED8\u304D\u52D5\u7684 DAG \u306E\u7D4C\
  \u8DEF\u91CD\u307F\u7A4D\u548C"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 頂点の固定順序、重み付きの前向き辺、辺 ID ごとの追加・削除・重み変更が与えられる。

### 求めるもの

- 指定した始点・終点を結ぶパスの重み積和、または各開始値を反映した終点の DP 値を求める。

## 制約（適用条件）

- 各切れ目 i をまたぐ辺 u ≤ i < v が K 本以下。辺が飛ぶ距離には上限を置きません。
- 平行辺は別々に数え、加法単位元の重みを持つ辺も幅を消費する。個数を数えるには、数え上げ用の半環で辺・頂点の重みをすべて乗法単位元にする。

## API

`eez::fast::CutwidthDAG<S>(int n,int k,const std::vector<Edge>& edges={},S ops={})`。 `Edge{id,u,v,value}` の ID は任意の符号付き `int`、重複不可。頂点 ID は $[0,n)$、全辺 $u<v$。幅の許容値 $0\le k\le4096$、 $0\le n\le2^{26}$。実用上のサイズはメモリと幅に強く依存する。

`S` は const 呼び出し可能な `zero(),one(),add(x,y),mul(x,y)` を持つ半環。加法は可換、乗法は非可換でもよい。値型は `zero()` の返り値から決まり、コピー・代入可能で、等値比較や既定構築は不要。演算や値のコピーは例外を投げず、全ての中間値を表せるものを使う。グラフを見て任意の callback を実行する DP ではなく、半環上のパス積を折り畳む。

- `insert(e)`、`insert_many(edges)`：単独または明示した辺列を挿入。後者はバッチ全体を事前に検査し、ID・頂点・幅の違反なら一部も挿入しない。メモリ割り当てなどの例外について同じ保証はない。
- `erase(id)`：存在すれば削除して true、なければ false。削除した ID は再利用できる。 `set_edge(id,x)`：辺は変えずに重みを置換。重みを零にしても削除にはならない。
- `clear_in(v)`、`clear_out(v)`、`clear_incident(v)`：該当する全辺を実際に 1 本ずつ消し、消した本数を返す。
- `set_vertex(v,x)`、`set_seed(v,x)`：頂点の重み・開始値の置換。初期値はそれぞれ積の単位元・和の単位元。 `width()` は現在の幅。
- `paths(s,t)`：各パスの `vertex[s]*edge*vertex*...*vertex[t]` を左から順に掛けて全パスで加算。 `s==t` なら `vertex[s]`、 `s>t` とパスがない場合は零。
- `dp(t)`：$s\le t$ の全開始について `seed[s]*paths(s,t)` を加算。 `paths` は seed を使わない。
- 空グラフは構築でき、`width()` は0。ただし頂点を指定する照会はできない。負のサイズ・非前向き辺・重複 ID は `std::invalid_argument`。頂点範囲外・存在しない辺の重み設定は `std::out_of_range`。サイズ上限・幅超過・バッチサイズ超過は `std::length_error`。

```cpp
#include "fast/dp/CutwidthDAG.hpp"
#include <algorithm>
#include <cassert>

struct MaxPlus {
    static int zero() { return -1000000; }
    static int one() { return 0; }
    static int add(int x,int y) { return std::max(x,y); }
    static int mul(int x,int y) { return x==zero()||y==zero()?zero():x+y; }
};

int main() {
    eez::fast::CutwidthDAG<MaxPlus> d(4,2);
    d.insert_many({ {0,0,1,0}, {1,1,2,0}, {2,2,3,0}, {3,0,3,8} });
    d.set_seed(0,0);
    assert(d.dp(3)==8 && d.paths(1,3)==0);
    d.erase(3);
    assert(d.dp(3)==0);
}
```

| 要求 | API / 制約 |
| --- | --- |
| 任意の始点 $s$ から $t$、開始値付き DP | `paths(s,t)` と `dp(t)`。開始値は `set_seed`、固定始点側は seed を無視 |
| 任意の前向き単辺の追加・削除・重み変更 | `insert(e)` / `erase(id)` / `set_edge(id,x)`。追加には重複しない ID を使い、幅の上限以内に収める |
| 頂点に入る・出る・接する全辺の削除 | `clear_in(v)` / `clear_out(v)` / `clear_incident(v)`。該当数だけ実際に削除 |
| 辺集合をまとめて追加 | `insert_many` に最大 `INT_MAX` 本を明示。暗黙ラミナー集合は不可。幅・ID 違反はバッチ全体を拒否 |
| 頂点ごとに任意のコールバックを呼ぶ | 不可。与えた半環の順序付き積と和によるパス DP のみ |

## 原理と計算量

区間ごとに、先頭からの単位入力・区間内の seed・外から入る辺を行に持ち、区間末尾・外へ出る辺を列に持つ伝達表を作る。左右を併合するとき、左から右へ進むパスは左右をまたぐ辺を**ちょうど 1 本**使うため、その辺の ID を使って左の寄与と右への伝達を積和する。左で既に掛けた辺の重みは右で再び掛けない。区間全体を飛び越す辺にはその区間に端点がなく、表に入れず読み出し中の待機列に保持する。端点が変わる区間だけを更新する。

幅の検査は各頂点での出次数−入次数の差分を用いる。この列の区間和と最大接頭辞和を持てば、1 辺追加の区間における最大カット本数が分かる。バッチでは新しい端点のソート順に追加負荷一定の区間を掃引し、どの区間でも幅を越えないと分かってから辺を置き、影響を受ける節点をそれぞれ 1 回だけ再計算する。

$q=k+1$、現在の辺数を $m$ とする。以下は $n\ge1$ での、演算・値のコピーが定数時間の場合の上界。辺の整列は $m\le1$ なら定数時間。以下の木の処理は $n\ge2$ の場合を指し、$n=1$ では高々 1 節点を処理する。空グラフの構築は定数時間。

| 操作 | 計算量 |
| --- | --- |
| 構築 | $O(nq^3+m\log m)$ 時間、$O(nq^2+m)$ 空間 |
| 単独の辺編集 | $O(q^3\log n+\log m)$（辺ID管理は $m\le1$ なら定数時間、連続領域の再割当ては償却） |
| 頂点重み・開始値の変更 | $O(q^3\log n)$ |
| パス・DP 照会 | $O(q^2\log n)$ |
| 現在の幅の取得 | $O(1)$ |

$n\ge2$ での空でない $b$ 辺のバッチは保守的に $O(b\log(m+b)+bq^3\log n)$。$m+b=1$ なら、辺IDの管理は定数時間で第2項に含まれる。空のバッチは定数時間。一括削除は実際に削除した辺の本数分です。挿入・削除で表の容量が縮むことは保証しません。

## 検証・計測

独立な直接 DP との照合で通常操作 315,000 件とバッチ関連 45,000 件を検証。非可換行列、零重みの平行辺、幅拒否後の状態、飛び越し、入力順・seed の違いを含む。完全に同じ公開ジャッジ問題は確認していない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、計 3 シードの中央値。10,000 頂点、幅 4、長さが少なくとも $n/2$ の長辺を入れ替える 10,000 クエリは構築 8.75 ms＋編集 59.2 ms＋読み出し 11.5 ms、直接 DP 217 ms。10 万頂点・幅 4・4 万クエリは約 0.534 s（構築含む）・約 68 MiB、直接照合は 100 クエリの標本のみで、全件の直接比較の時間ではない。一方、幅 32・2,000 頂点・3,000 クエリでは約 38.9 ms 対直接約 10.1 ms。幅 1 の固定チェーンは Fenwick 木が約 11 ms、こちらは編集・読み出し約 0.75 s。最大ジャンプ 3 に固定した 10 万頂点・6 万クエリの同一列では、構築を別にした処理が 1.65 s 対既存の BoundedJumpDAGDP (B=32) の 0.261 s。頂点数 12 の試行でも直接 DP が有利だった。
