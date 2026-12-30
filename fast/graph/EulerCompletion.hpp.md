---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/MinorIndex.hpp
    title: "\u884C\u30FB\u5217\u524A\u9664\u307E\u305F\u306F\u6210\u5206\u52A0\u7B97\
      \u5F8C\u306E\u5C0F\u884C\u5217\u5F0F\u30FB\u4F59\u56E0\u5B50"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/euler_completion.cpp
    title: tests/euler_completion.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-counting-eulerian-circuits.test.cpp
    title: verify/verify-yosupo-graph/yosupo-counting-eulerian-circuits.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/EulerCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EulerCompletion.hpp
  bundledCode: "#line 2 \"fast/graph/EulerCompletion.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/EulerCompletion.hpp.html\n\
    #line 2 \"fast/linear-algebra/MinorIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/MinorIndex.hpp.html\n\
    #include <climits>\n#include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Static rectangular\
    \ matrix over an exact field. Deletes and additive edits\n// describe independent\
    \ queries in ORIGINAL coordinates, not accumulated edits.\ntemplate<class F>\n\
    class MinorIndex {\n    static_assert(!std::is_same_v<F,bool>, \"use a field type,\
    \ not bool\");\npublic:\n    using Row = std::vector<F>;\n    using Matrix = std::vector<Row>;\n\
    \    struct Edit { int row, col; F delta; };\n\nprivate:\n    // P A C = [ I B\
    \ ; 0 0 ], with C gathering pivot columns then free columns.\n    // Q = C [ I\
    \ -B ; 0 I ]. factor = 1/(det(P) det(Q)).\n    int n_, m_, r_ = 0;\n    Matrix\
    \ p_, reduced_;\n    std::vector<int> pivot_, free_;\n    F factor_ = F(1);\n\n\
    \    static int size_of(std::size_t n) {\n        if (n > INT_MAX/4) throw std::length_error(\"\
    MinorIndex dimension\");\n        return int(n);\n    }\n    static void check(int\
    \ x, int n) {\n        if (x < 0 || x >= n) throw std::out_of_range(\"MinorIndex\
    \ coordinate\");\n    }\n    static int parity(const std::vector<int>& ids, int\
    \ n) {\n        int last = -1, odd = 0;\n        for (int x : ids) {\n       \
    \     check(x,n);\n            if (x <= last) throw std::invalid_argument(\"MinorIndex\
    \ order\");\n            odd ^= x & 1;\n            last = x;\n        }\n   \
    \     return odd ^ ((int(ids.size()) >> 1) & 1); // sum(ids) + binomial(size,2)\n\
    \    }\n    F tail(int i, int h) const {\n        int row = pivot_[i], col = free_[h];\n\
    \        return row < 0 ? F(i == col ? 1 : 0) : F(0)-reduced_[row][col];\n   \
    \ }\n    static F determinant(Matrix& a) {\n        F value(1);\n        int n\
    \ = int(a.size());\n        for (int j=0; j<n; ++j) {\n            int p = j;\n\
    \            while (p<n && a[p][j] == F(0)) ++p;\n            if (p == n) return\
    \ F(0);\n            if (p != j) {\n                std::swap(a[j],a[p]);\n  \
    \              value = F(0)-value;\n            }\n            value = value*a[j][j];\n\
    \            F inv = a[j][j].inv();\n            for (int i=j+1; i<n; ++i) if\
    \ (!(a[i][j] == F(0))) {\n                F t = a[i][j]*inv;\n               \
    \ for (int k=j+1; k<n; ++k) a[i][k] = a[i][k]-t*a[j][k];\n            }\n    \
    \    }\n        return value;\n    }\n\npublic:\n    MinorIndex(int cols, Matrix\
    \ a)\n        : n_(size_of(a.size())), m_(cols), reduced_(std::move(a)) {\n  \
    \      if (m_ < 0) throw std::invalid_argument(\"MinorIndex columns\");\n    \
    \    size_of(m_);\n        for (const auto& row : reduced_)\n            if (row.size()\
    \ != std::size_t(m_)) throw std::invalid_argument(\"MinorIndex shape\");\n   \
    \     pivot_.assign(m_,-1);\n        p_.resize(n_);\n        for (int i=0; i<n_;\
    \ ++i) {\n            p_[i].assign(n_,F(0));\n            p_[i][i] = F(1);\n \
    \       }\n        for (int j=0; j<m_; ++j) {\n            int r = r_, u = r;\n\
    \            while (u<n_ && reduced_[u][j] == F(0)) ++u;\n            if (u ==\
    \ n_) {\n                free_.push_back(j);\n                continue;\n    \
    \        }\n            // The new pivot passes j-r free columns when brought\
    \ to position r.\n            if (((j-r)&1) != (u!=r)) factor_ = F(0)-factor_;\n\
    \            if (u != r) {\n                std::swap(reduced_[r],reduced_[u]);\n\
    \                std::swap(p_[r],p_[u]);\n            }\n            auto& w =\
    \ reduced_[r];\n            factor_ = factor_*w[j];\n            F inv = w[j].inv();\n\
    \            for (int k=j; k<m_; ++k) w[k] = w[k]*inv;\n            for (auto&\
    \ x : p_[r]) x = x*inv;\n            for (int i=0; i<n_; ++i) if (i!=r) {\n  \
    \              auto& v = reduced_[i];\n                F t = v[j];\n         \
    \       if (t == F(0)) continue;\n                for (int k=j; k<m_; ++k) v[k]\
    \ = v[k]-t*w[k];\n                for (int k=0; k<n_; ++k) p_[i][k] = p_[i][k]-t*p_[r][k];\n\
    \            }\n            pivot_[j] = r_++;\n        }\n    }\n\n    int rows()\
    \ const { return n_; }\n    int cols() const { return m_; }\n    int rank() const\
    \ { return r_; }\n\n    // Entry of the adjugate (= cofactor of row j, column\
    \ i).\n    F adjugate(int i, int j) const {\n        if (n_ != m_) throw std::invalid_argument(\"\
    MinorIndex not square\");\n        check(i,n_);\n        check(j,n_);\n      \
    \  if (r_ == n_) return factor_*p_[pivot_[i]][j];\n        if (r_ == n_-1) return\
    \ factor_*tail(i,0)*p_[r_][j];\n        return F(0);\n    }\n\n    // Delete strictly\
    \ increasing X and Y, keeping the remaining index order.\n    F minor(const std::vector<int>&\
    \ X, const std::vector<int>& Y,\n            const std::vector<Edit>& edits =\
    \ {}) const {\n        int odd = parity(X,n_) ^ parity(Y,m_);\n        int a =\
    \ int(X.size()), b = int(Y.size()), k = size_of(edits.size());\n        if (n_-a\
    \ != m_-b) throw std::invalid_argument(\"MinorIndex not square\");\n        for\
    \ (const auto& e : edits) {\n            check(e.row,n_);\n            check(e.col,m_);\n\
    \        }\n        odd ^= (a+b) & m_ & 1;\n        if (n_-r_ > a+k) return F(0);\n\
    \        // Border [ A E_X U ; -E_Y^T 0 0 ; -V 0 I ] with U*V the sparse edits.\n\
    \        // The first r identity pivots leave a small Schur complement.\n    \
    \    int h = n_-r_, w = m_-r_, s = h+b+k;\n        Matrix z(s,Row(s,F(0)));\n\
    \        for (int i=0; i<b+k; ++i) {\n            int y = i<b ? Y[i] : edits[i-b].col;\n\
    \            for (int j=0; j<w; ++j) z[h+i][j] = F(0)-tail(y,j);\n        }\n\
    \        for (int j=0; j<a+k; ++j) {\n            int x = j<a ? X[j] : edits[j-a].row;\n\
    \            F d = j<a ? F(1) : edits[j-a].delta;\n            for (int i=0; i<h;\
    \ ++i) z[i][w+j] = p_[r_+i][x]*d;\n            for (int i=0; i<b+k; ++i) {\n \
    \               int y = i<b ? Y[i] : edits[i-b].col;\n                if (pivot_[y]\
    \ >= 0) z[h+i][w+j] = p_[pivot_[y]][x]*d;\n            }\n            if (j>=a)\
    \ z[h+b+j-a][w+j] = z[h+b+j-a][w+j]+F(1);\n        }\n        F result = factor_*determinant(z);\n\
    \        return odd ? F(0)-result : result;\n    }\n};\n\n} // namespace eez::fast\n\
    #line 4 \"fast/graph/EulerCompletion.hpp\"\n#include <algorithm>\n#line 7 \"fast/graph/EulerCompletion.hpp\"\
    \n#include <optional>\n#line 11 \"fast/graph/EulerCompletion.hpp\"\n\nnamespace\
    \ eez::fast {\n\n// Counts ordered directed Euler trails with distinct edge IDs.\
    \ Each query\n// restricts the same fixed graph, not the result of a previous\
    \ query.\ntemplate<class F>\nclass EulerCompletion {\n    using Index = MinorIndex<F>;\n\
    \    using Matrix = typename Index::Matrix;\n    using Edit = typename Index::Edit;\n\
    \    using Edge = std::pair<int,int>;\n\n    std::vector<Edge> edges_;\n    int\
    \ start_, finish_, r_ = 0;\n    std::vector<int> row_, degree_;\n    std::vector<F>\
    \ fact_, inverse_;\n    int zeros_ = 0;\n    F product_ = F(1), trees_ = F(0);\n\
    \    Matrix lap_;\n    std::optional<Index> index_;\n\n    const Edge& edge(int\
    \ id) const {\n        if (id < 0 || id >= int(edges_.size())) throw std::out_of_range(\"\
    EulerCompletion id\");\n        return edges_[id];\n    }\n    int exponent(int\
    \ u) const {\n        return degree_[u] - (u != finish_ && degree_[u] > 0);\n\
    \    }\n    void replace_factor(int u, int count, F& product, int& zeros) const\
    \ {\n        if (fact_[exponent(u)] == F(0)) --zeros;\n        else product =\
    \ product*inverse_[u];\n        product = product*fact_[count];\n    }\n\n   \
    \ // For long prefixes avoid a Schur complement larger than the original\n   \
    \ // matrix by recomputing its determinant directly.\n    F restricted(const std::vector<Edit>&\
    \ edits) const {\n        if (edits.empty()) return trees_;\n        if (edits.size()\
    \ <= std::size_t(r_))\n            return index_->minor({},{},edits);\n      \
    \  auto a = lap_;\n        for (const auto& e : edits) a[e.row][e.col] = a[e.row][e.col]+e.delta;\n\
    \        return Index(r_,std::move(a)).minor({},{});\n    }\n\npublic:\n    EulerCompletion(int\
    \ n, const std::vector<Edge>& edges, int start, int finish)\n        : start_(start),\
    \ finish_(finish) {\n        if (n <= 0) throw std::invalid_argument(\"EulerCompletion\
    \ size\");\n        if (n > INT_MAX/4 || edges.size() > std::size_t(INT_MAX/4))\n\
    \            throw std::length_error(\"EulerCompletion size\");\n        auto\
    \ check = [n](int v) {\n            if (v < 0 || v >= n) throw std::out_of_range(\"\
    EulerCompletion vertex\");\n        };\n        check(start); check(finish);\n\
    \        edges_ = edges;\n        degree_.assign(n,0);\n        std::vector<int>\
    \ in(n);\n        for (auto [u,v] : edges_) {\n            check(u); check(v);\n\
    \            ++degree_[u]; ++in[v];\n        }\n        row_.assign(n,-1);\n \
    \       for (int u=0; u<n; ++u) {\n            if (degree_[u]-in[u] != (u == start)-(u\
    \ == finish)) return;\n            if (u != finish && degree_[u]) row_[u] = r_++;\n\
    \        }\n\n        // Product with zero factors counted separately. Even when\
    \ total()\n        // vanishes in a small characteristic, a restricted count need\
    \ not.\n        fact_.push_back(F(1));\n        F j(0);\n        const int high\
    \ = *std::max_element(degree_.begin(),degree_.end());\n        for (int i=0; i<high;\
    \ ++i) {\n            j = j+F(1);\n            fact_.push_back(fact_.back()*j);\n\
    \        }\n        for (int u=0; u<n; ++u) {\n            F f = fact_[exponent(u)];\n\
    \            inverse_.push_back(product_);\n            if (f == F(0)) ++zeros_;\n\
    \            else product_ = product_*f;\n        }\n        F back = product_.inv();\n\
    \        for (int u=n-1; u>=0; --u) {\n            F f = fact_[exponent(u)];\n\
    \            if (!(f == F(0))) {\n                inverse_[u] = inverse_[u]*back;\n\
    \                back = back*f;\n            }\n        }\n        lap_.assign(r_,std::vector<F>(r_,F(0)));\n\
    \        for (auto [u,v] : edges_) if (u != finish && u != v) {\n            auto&\
    \ a = lap_[row_[u]];\n            a[row_[u]] = a[row_[u]]+F(1);\n            if\
    \ (v != finish) a[row_[v]] = a[row_[v]]-F(1);\n        }\n        index_.emplace(r_,lap_);\n\
    \        trees_ = index_->minor({},{});\n    }\n\n    F total() const { return\
    \ zeros_ ? F(0) : trees_*product_; }\n\n    // Force one given edge to be the\
    \ last departure from its own tail.\n    F last(int id) const {\n        auto\
    \ [u,v] = edge(id);\n        if (!index_) return F(0);\n        if (u == finish_)\
    \ {\n            int z = zeros_;\n            F p = product_;\n            replace_factor(u,degree_[u]-1,p,z);\n\
    \            return z ? F(0) : p*trees_;\n        }\n        if (u == v || zeros_)\
    \ return F(0);\n        int i = row_[u];\n        F co = index_->adjugate(i,i);\n\
    \        if (v != finish_) co = co-index_->adjugate(row_[v],i);\n        return\
    \ product_*co;\n    }\n\n    // Keep relative order within each tail; ignore cross-tail\
    \ interleaving.\n    F local_prefix(const std::vector<int>& ids) const {\n   \
    \     for (int id : ids) edge(id);\n        if (!index_ || ids.size() > edges_.size())\
    \ return F(0);\n        auto sorted = ids;\n        std::sort(sorted.begin(),sorted.end());\n\
    \        if (std::adjacent_find(sorted.begin(),sorted.end()) != sorted.end())\
    \ return F(0);\n        std::vector<std::pair<int,int>> by_tail;\n        for\
    \ (int i=0; i<int(ids.size()); ++i)\n            by_tail.emplace_back(edges_[ids[i]].first,i);\n\
    \        std::sort(by_tail.begin(),by_tail.end());\n\n        F p = product_;\n\
    \        int z = zeros_;\n        std::vector<Edit> edits;\n        for (int l=0,h;\
    \ l<int(ids.size()); l=h) {\n            int u = by_tail[l].first;\n         \
    \   h = l+1;\n            while (h<int(ids.size()) && by_tail[h].first == u) ++h;\n\
    \            int remaining = degree_[u]-(h-l);\n            if (u == finish_)\
    \ {\n                replace_factor(u,remaining,p,z);\n                continue;\n\
    \            }\n            // With no free positions, keep precisely the last\
    \ forced ID\n            // as an allowed last exit. Otherwise all forced IDs\
    \ are banned.\n            replace_factor(u,std::max(remaining-1,0),p,z);\n  \
    \          int i = row_[u];\n            for (int j=l; j<h-(remaining==0); ++j)\
    \ {\n                int v = edges_[ids[by_tail[j].second]].second;\n        \
    \        if (v == u) continue;\n                edits.push_back({i,i,F(0)-F(1)});\n\
    \                if (v != finish_) edits.push_back({i,row_[v],F(1)});\n      \
    \      }\n        }\n        if (z || p == F(0)) return F(0);\n        return\
    \ p*restricted(edits);\n    }\n\n    F prefix(const std::vector<int>& ids) const\
    \ {\n        bool valid = true;\n        int v = start_;\n        for (int id\
    \ : ids) {\n            auto [s,t] = edge(id);\n            if (s != v) valid\
    \ = false;\n            v = t;\n        }\n        return valid ? local_prefix(ids)\
    \ : F(0);\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EulerCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/EulerCompletion.hpp.html\n#include\
    \ \"../linear-algebra/MinorIndex.hpp\"\n#include <algorithm>\n#include <climits>\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Counts ordered directed Euler\
    \ trails with distinct edge IDs. Each query\n// restricts the same fixed graph,\
    \ not the result of a previous query.\ntemplate<class F>\nclass EulerCompletion\
    \ {\n    using Index = MinorIndex<F>;\n    using Matrix = typename Index::Matrix;\n\
    \    using Edit = typename Index::Edit;\n    using Edge = std::pair<int,int>;\n\
    \n    std::vector<Edge> edges_;\n    int start_, finish_, r_ = 0;\n    std::vector<int>\
    \ row_, degree_;\n    std::vector<F> fact_, inverse_;\n    int zeros_ = 0;\n \
    \   F product_ = F(1), trees_ = F(0);\n    Matrix lap_;\n    std::optional<Index>\
    \ index_;\n\n    const Edge& edge(int id) const {\n        if (id < 0 || id >=\
    \ int(edges_.size())) throw std::out_of_range(\"EulerCompletion id\");\n     \
    \   return edges_[id];\n    }\n    int exponent(int u) const {\n        return\
    \ degree_[u] - (u != finish_ && degree_[u] > 0);\n    }\n    void replace_factor(int\
    \ u, int count, F& product, int& zeros) const {\n        if (fact_[exponent(u)]\
    \ == F(0)) --zeros;\n        else product = product*inverse_[u];\n        product\
    \ = product*fact_[count];\n    }\n\n    // For long prefixes avoid a Schur complement\
    \ larger than the original\n    // matrix by recomputing its determinant directly.\n\
    \    F restricted(const std::vector<Edit>& edits) const {\n        if (edits.empty())\
    \ return trees_;\n        if (edits.size() <= std::size_t(r_))\n            return\
    \ index_->minor({},{},edits);\n        auto a = lap_;\n        for (const auto&\
    \ e : edits) a[e.row][e.col] = a[e.row][e.col]+e.delta;\n        return Index(r_,std::move(a)).minor({},{});\n\
    \    }\n\npublic:\n    EulerCompletion(int n, const std::vector<Edge>& edges,\
    \ int start, int finish)\n        : start_(start), finish_(finish) {\n       \
    \ if (n <= 0) throw std::invalid_argument(\"EulerCompletion size\");\n       \
    \ if (n > INT_MAX/4 || edges.size() > std::size_t(INT_MAX/4))\n            throw\
    \ std::length_error(\"EulerCompletion size\");\n        auto check = [n](int v)\
    \ {\n            if (v < 0 || v >= n) throw std::out_of_range(\"EulerCompletion\
    \ vertex\");\n        };\n        check(start); check(finish);\n        edges_\
    \ = edges;\n        degree_.assign(n,0);\n        std::vector<int> in(n);\n  \
    \      for (auto [u,v] : edges_) {\n            check(u); check(v);\n        \
    \    ++degree_[u]; ++in[v];\n        }\n        row_.assign(n,-1);\n        for\
    \ (int u=0; u<n; ++u) {\n            if (degree_[u]-in[u] != (u == start)-(u ==\
    \ finish)) return;\n            if (u != finish && degree_[u]) row_[u] = r_++;\n\
    \        }\n\n        // Product with zero factors counted separately. Even when\
    \ total()\n        // vanishes in a small characteristic, a restricted count need\
    \ not.\n        fact_.push_back(F(1));\n        F j(0);\n        const int high\
    \ = *std::max_element(degree_.begin(),degree_.end());\n        for (int i=0; i<high;\
    \ ++i) {\n            j = j+F(1);\n            fact_.push_back(fact_.back()*j);\n\
    \        }\n        for (int u=0; u<n; ++u) {\n            F f = fact_[exponent(u)];\n\
    \            inverse_.push_back(product_);\n            if (f == F(0)) ++zeros_;\n\
    \            else product_ = product_*f;\n        }\n        F back = product_.inv();\n\
    \        for (int u=n-1; u>=0; --u) {\n            F f = fact_[exponent(u)];\n\
    \            if (!(f == F(0))) {\n                inverse_[u] = inverse_[u]*back;\n\
    \                back = back*f;\n            }\n        }\n        lap_.assign(r_,std::vector<F>(r_,F(0)));\n\
    \        for (auto [u,v] : edges_) if (u != finish && u != v) {\n            auto&\
    \ a = lap_[row_[u]];\n            a[row_[u]] = a[row_[u]]+F(1);\n            if\
    \ (v != finish) a[row_[v]] = a[row_[v]]-F(1);\n        }\n        index_.emplace(r_,lap_);\n\
    \        trees_ = index_->minor({},{});\n    }\n\n    F total() const { return\
    \ zeros_ ? F(0) : trees_*product_; }\n\n    // Force one given edge to be the\
    \ last departure from its own tail.\n    F last(int id) const {\n        auto\
    \ [u,v] = edge(id);\n        if (!index_) return F(0);\n        if (u == finish_)\
    \ {\n            int z = zeros_;\n            F p = product_;\n            replace_factor(u,degree_[u]-1,p,z);\n\
    \            return z ? F(0) : p*trees_;\n        }\n        if (u == v || zeros_)\
    \ return F(0);\n        int i = row_[u];\n        F co = index_->adjugate(i,i);\n\
    \        if (v != finish_) co = co-index_->adjugate(row_[v],i);\n        return\
    \ product_*co;\n    }\n\n    // Keep relative order within each tail; ignore cross-tail\
    \ interleaving.\n    F local_prefix(const std::vector<int>& ids) const {\n   \
    \     for (int id : ids) edge(id);\n        if (!index_ || ids.size() > edges_.size())\
    \ return F(0);\n        auto sorted = ids;\n        std::sort(sorted.begin(),sorted.end());\n\
    \        if (std::adjacent_find(sorted.begin(),sorted.end()) != sorted.end())\
    \ return F(0);\n        std::vector<std::pair<int,int>> by_tail;\n        for\
    \ (int i=0; i<int(ids.size()); ++i)\n            by_tail.emplace_back(edges_[ids[i]].first,i);\n\
    \        std::sort(by_tail.begin(),by_tail.end());\n\n        F p = product_;\n\
    \        int z = zeros_;\n        std::vector<Edit> edits;\n        for (int l=0,h;\
    \ l<int(ids.size()); l=h) {\n            int u = by_tail[l].first;\n         \
    \   h = l+1;\n            while (h<int(ids.size()) && by_tail[h].first == u) ++h;\n\
    \            int remaining = degree_[u]-(h-l);\n            if (u == finish_)\
    \ {\n                replace_factor(u,remaining,p,z);\n                continue;\n\
    \            }\n            // With no free positions, keep precisely the last\
    \ forced ID\n            // as an allowed last exit. Otherwise all forced IDs\
    \ are banned.\n            replace_factor(u,std::max(remaining-1,0),p,z);\n  \
    \          int i = row_[u];\n            for (int j=l; j<h-(remaining==0); ++j)\
    \ {\n                int v = edges_[ids[by_tail[j].second]].second;\n        \
    \        if (v == u) continue;\n                edits.push_back({i,i,F(0)-F(1)});\n\
    \                if (v != finish_) edits.push_back({i,row_[v],F(1)});\n      \
    \      }\n        }\n        if (z || p == F(0)) return F(0);\n        return\
    \ p*restricted(edits);\n    }\n\n    F prefix(const std::vector<int>& ids) const\
    \ {\n        bool valid = true;\n        int v = start_;\n        for (int id\
    \ : ids) {\n            auto [s,t] = edge(id);\n            if (s != v) valid\
    \ = false;\n            v = t;\n        }\n        return valid ? local_prefix(ids)\
    \ : F(0);\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - fast/linear-algebra/MinorIndex.hpp
  isVerificationFile: false
  path: fast/graph/EulerCompletion.hpp
  requiredBy:
  - tests/euler_completion.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-counting-eulerian-circuits.test.cpp
documentation_of: fast/graph/EulerCompletion.hpp
layout: document
title: "\u5236\u7D04\u4ED8\u304D\u6709\u5411\u30AA\u30A4\u30E9\u30FC\u8DEF\u306E\u88DC\
  \u5B8C\u6570"
---

始点と終点を固定した有向多重グラフで、オイラー路の個数および辺順に条件を付けたときの補完数を求める。各辺は入力 ID で区別し、平行辺とループも数える。頂点列や回転同値類の個数ではなく、固定始点からの辺 ID 列の数え上げ。

## API

`eez::fast::EulerCompletion<F> index(n,edges,start,finish)`。端点は 0-index、辺 ID は入力順、各照会は同じ元グラフに対して独立。

- `total()`: 指定した始点から終点まで、全辺を一度ずつ通る列の個数。`start==finish` なら閉路。辺なしで始終点が一致する場合、空列を 1 通りとする。
- `last(id)`: 指定辺が**その始点頂点からの最後の出発辺**である路を数える。路全体の最後の辺ではない。
- `prefix(ids)`: 路全体の先頭の辺 ID 列を固定する。指定列が始点から連続する歩道でない場合や ID が重複する場合は 0。
- `local_prefix(ids)`: 各頂点から出る辺の列について、その頂点を始点とする指定 ID を出現順に取り出し、局所的な接頭辞とする。異なる始点をもつ ID 間の相対順は指定しない。重複 ID は 0。いずれの接頭辞関数も空配列なら `total()` と同じ。

始終点と各辺の端点、問い合わせ ID が範囲外なら `std::out_of_range`。頂点数は正でなければならず、頂点数と辺数の上限はそれぞれ `INT_MAX/4`。オイラー路を持たない入力は例外ではなく、個数 0。型は厳密な体（`F(0)`, `F(1)`, 等値、加減乗算、非零元の `.inv()`）とし、素数法などを使う。合成数法や浮動小数点は対象外。

```cpp
#include "fast/graph/EulerCompletion.hpp"
#include "fast/math/modint998.hpp"
#include <cassert>
int main(){
    std::vector<std::pair<int,int>> edges = { {0,1}, {1,0}, {0,1}, {1,0} };
    eez::fast::EulerCompletion<modint998> f(2,edges,0,0);
    assert(f.total()==modint998(4));
    assert(f.prefix({0})==modint998(2));
    assert(f.local_prefix({1,0})==modint998(1));
    assert(f.last(1)==modint998(2));
}
```

## 仕組みと計算量

次数差が始終点の条件を満たすとき、各頂点の出辺を通る順に並べる。終点以外の使用頂点の最終出発辺は、終点に向かう有向全域木を成す。逆に、各頂点の出辺順の最後がこの有向木なら、始点から次の未使用辺を使う手順は全辺を使って終点で止まる。途中で止まると未使用辺がある頂点から最後の出発辺を辿って終点に到達し、次数条件と矛盾する。よって行列木定理で最後の辺の選び方を数え、残りの出辺位置の階乗を掛ける。ループは局所順序に含まれるが、根へ向かう木の辺にはならない。

終点以外で未固定の出辺が残るなら、局所接頭辞の辺はすべて木の候補から除く。出辺順をすべて固定した頂点では、最後に指定した ID だけが木の候補になる。終点には木の制約がなく、固定しなかった辺の順を数える。全体の接頭辞は始点から連続していれば、各頂点のキューの先頭を固定するだけで辺列が一意に再現される。

[MinorIndex](https://28q.github.io/eezCPLibrary/fast/linear-algebra/MinorIndex.hpp.html) で終点を除いたラプラシアンを前処理する。制約で候補から除く辺は、対応する対角を −1、終点以外への列を +1 とする高々二成分の変更になる。非終点の `last` はその行を指定辺だけで作った行に取り替えるので、行列式の行に関する線形性から二つ以下の余因子で得られる。終点の `last` は階乗だけを変える。

小標数で前処理の階乗積が 0 でも、接頭辞を固定すると未固定部分の階乗が非零になることがある。0 の因子個数と非零因子の積を別々に保持し、逆元は非零因子にしか使わない。次数や木の条件を満たす路があっても体の中で個数が 0 になるため、結果を存在判定には使えない。

頂点 $$n$$、辺 $$m$$、行列のサイズ $$r$$ として構築 $$O(n+m+r^3)$$、保存 $$O(n+m+r^2)$$。`total`・`last` は $$O(1)$$。接頭辞長を $$q$$、ラプラシアンへの変更成分数を $$k\le 2q$$ とすると、照会は $$O(q\log q+\min(k,r)^3)$$ 時間、作業領域 $$O(q+\min(k,r)^2)$$。変更が大きい場合、元の行列をコピーして直接消去する。全体の接頭辞が長いときには残った辺だけで新しいグラフを作る方が速いことがある。接頭辞長が1以下の照会は定数時間・領域。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353、3 試行中央値。ループを含む複数巡回の有向グラフで、独立に制約を適用したラプラシアンの直接消去と比較。250 頂点・約 3,734 辺・短い全体／局所接頭辞 40 問は、構築 0.127 秒＋照会 0.425 ms、直接消去 0.939 秒。500 頂点・約 7,480 辺・16 問は 1.11 秒＋4.26 ms 対 3.26 秒。500 頂点で `last` 20 万件を一括測定すると 4.73 ms（別途構築 1.06 秒、別の 16 件を全件直接消去と照合。直接法計 3.25 秒）。

16 頂点・一問では索引構築 29.1 µs＋照会 5.23 µs 対、直接 7.59 µs。500 頂点で末尾 5〜34 辺だけを残す全体接頭辞 8 問は、索引構築を除いても 76.3 ms 対、残存グラフから直接数える 0.398 ms。250 頂点でほぼすべて固定する局所接頭辞 12 問も、構築を除いて 31.2 ms 対、直接の制約付き消去 1.33 ms。少数・長い照会にはこの索引が有利とは限らない。

[Library Checker: Counting Eulerian Circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits) の公式 16 ケースをローカル照合。公式のアダプターは閉路の最初の辺を ID 0 に固定する場合のみ。任意の始終点、小標数、局所順序、最後の出発辺は独立テストで確認する。
