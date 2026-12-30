---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/MinorIndex.hpp
    title: "\u884C\u30FB\u5217\u524A\u9664\u307E\u305F\u306F\u6210\u5206\u52A0\u7B97\
      \u5F8C\u306E\u5C0F\u884C\u5217\u5F0F\u30FB\u4F59\u56E0\u5B50"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/forest_partition.cpp
    title: tests/forest_partition.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
    title: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-undirected.test.cpp
    title: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-undirected.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/ForestPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ForestPartition.hpp
  bundledCode: "#line 2 \"fast/graph/ForestPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/ForestPartition.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n#line 2 \"fast/linear-algebra/MinorIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/MinorIndex.hpp.html\n\
    #line 6 \"fast/linear-algebra/MinorIndex.hpp\"\n#include <type_traits>\n#line\
    \ 9 \"fast/linear-algebra/MinorIndex.hpp\"\n\nnamespace eez::fast {\n\n// Static\
    \ rectangular matrix over an exact field. Deletes and additive edits\n// describe\
    \ independent queries in ORIGINAL coordinates, not accumulated edits.\ntemplate<class\
    \ F>\nclass MinorIndex {\n    static_assert(!std::is_same_v<F,bool>, \"use a field\
    \ type, not bool\");\npublic:\n    using Row = std::vector<F>;\n    using Matrix\
    \ = std::vector<Row>;\n    struct Edit { int row, col; F delta; };\n\nprivate:\n\
    \    // P A C = [ I B ; 0 0 ], with C gathering pivot columns then free columns.\n\
    \    // Q = C [ I -B ; 0 I ]. factor = 1/(det(P) det(Q)).\n    int n_, m_, r_\
    \ = 0;\n    Matrix p_, reduced_;\n    std::vector<int> pivot_, free_;\n    F factor_\
    \ = F(1);\n\n    static int size_of(std::size_t n) {\n        if (n > INT_MAX/4)\
    \ throw std::length_error(\"MinorIndex dimension\");\n        return int(n);\n\
    \    }\n    static void check(int x, int n) {\n        if (x < 0 || x >= n) throw\
    \ std::out_of_range(\"MinorIndex coordinate\");\n    }\n    static int parity(const\
    \ std::vector<int>& ids, int n) {\n        int last = -1, odd = 0;\n        for\
    \ (int x : ids) {\n            check(x,n);\n            if (x <= last) throw std::invalid_argument(\"\
    MinorIndex order\");\n            odd ^= x & 1;\n            last = x;\n     \
    \   }\n        return odd ^ ((int(ids.size()) >> 1) & 1); // sum(ids) + binomial(size,2)\n\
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
    #line 10 \"fast/graph/ForestPartition.hpp\"\n\nnamespace eez::fast {\n\n// Real\
    \ vertices 0,...,n-1; n is an external sink. Weighted rooted forests\n// are spanning\
    \ trees after joining the roots to the sink. Directed edges\n// point TOWARD the\
    \ sink. Query IDs always refer to the original edge list.\ntemplate<class F>\n\
    class ForestPartition {\npublic:\n    enum class Mode { directed, undirected };\n\
    \    struct Edge { int u, v; F weight; };\n    struct Change { int id; F weight;\
    \ };\n\nprivate:\n    using Index = MinorIndex<F>;\n    using Edit = typename\
    \ Index::Edit;\n    int n_, cap_;\n    Mode mode_;\n    std::vector<Edge> edges_;\n\
    \    Index index_;\n\n    static int capacity(int n, int k) {\n        if (n<0\
    \ || k < -1 || k>n) throw std::invalid_argument(\"ForestPartition dimension\"\
    );\n        if (k==-1) k=n;\n        if (n>INT_MAX/4-k) throw std::length_error(\"\
    ForestPartition dimension\");\n        return k;\n    }\n    const Edge& edge(int\
    \ i) const {\n        if (i<0 || i>=int(edges_.size())) throw std::out_of_range(\"\
    ForestPartition ID\");\n        return edges_[i];\n    }\n    bool active(const\
    \ Edge& e) const {\n        return e.u!=e.v && (mode_==Mode::undirected || e.u!=n_);\n\
    \    }\n    // M=sum_i weight_i a_i b_i^T; e_n=0,\n    // b_i=e_u-e_v, a_i=e_u\
    \ (directed) or b_i (undirected).\n    template<class Visit>\n    void entries(const\
    \ Edge& e, F w, Visit put) const {\n        if (!active(e)) return;\n        if\
    \ (e.u!=n_) {\n            put(e.u,e.u,w);\n            if (e.v!=n_) put(e.u,e.v,F(0)-w);\n\
    \        }\n        if (mode_==Mode::undirected && e.v!=n_) {\n            put(e.v,e.v,w);\n\
    \            if (e.u!=n_) put(e.v,e.u,F(0)-w);\n        }\n    }\n    typename\
    \ Index::Matrix matrix() const {\n        if (mode_!=Mode::directed && mode_!=Mode::undirected)\n\
    \            throw std::invalid_argument(\"ForestPartition mode\");\n        if\
    \ (edges_.size()>INT_MAX) throw std::length_error(\"ForestPartition edges\");\n\
    \        for (const auto& e : edges_)\n            if (e.u<0 || e.u>n_ || e.v<0\
    \ || e.v>n_)\n                throw std::out_of_range(\"ForestPartition vertex\"\
    );\n        int s=n_+cap_;\n        typename Index::Matrix a(s,typename Index::Row(s,F(0)));\n\
    \        for (int i=n_;i<s;++i) a[i][i]=F(1);\n        for (const auto& e : edges_)\n\
    \            entries(e,e.weight,[&](int i,int j,F x){ a[i][j]=a[i][j]+x; });\n\
    \        return a;\n    }\n    // Use the first k dormant rows/columns of diag(M,I).\
    \ The border\n    // [ M A ; -B^T 0 ] selects the squarefree coefficient of all\
    \ k IDs.\n    F evaluate(const std::vector<int>& need,const std::vector<Change>&\
    \ changes) const {\n        if (need.size()>std::size_t(n_)) return F(0);\n  \
    \      if (need.size()>std::size_t(cap_)) throw std::length_error(\"ForestPartition\
    \ border\");\n        if (need.size()>(INT_MAX/4)/5 || changes.size()>(INT_MAX/4-5*need.size())/4)\n\
    \            throw std::length_error(\"ForestPartition edits\");\n        if (std::size_t(n_+cap_-index_.rank())>need.size()+changes.size())\
    \ return F(0);\n        std::vector<Edit> edits;\n        auto add=[&](int i,int\
    \ j,F x){ edits.push_back({i,j,x}); };\n        const F pos(1), neg=F(0)-pos;\n\
    \        int z=n_;\n        for (int id : need) {\n            const auto& e=edges_[id];\n\
    \            if (!active(e)) return F(0);\n            add(z,z,neg);\n       \
    \     if (e.u!=n_) { add(e.u,z,pos); add(z,e.u,neg); }\n            if (e.v!=n_)\
    \ {\n                if (mode_==Mode::undirected) add(e.v,z,neg);\n          \
    \      add(z,e.v,pos);\n            }\n            ++z;\n        }\n        for\
    \ (const auto& c : changes) {\n            const auto& e=edges_[c.id];\n     \
    \       entries(e,c.weight-e.weight,add);\n        }\n        return index_.minor({},\
    \ {}, edits);\n    }\n    bool normalize(std::vector<int>& ids) const {\n    \
    \    for (int id : ids) edge(id);\n        std::sort(ids.begin(),ids.end());\n\
    \        auto end=std::unique(ids.begin(),ids.end());\n        bool distinct=end==ids.end();\n\
    \        ids.erase(end,ids.end());\n        return distinct;\n    }\n\npublic:\n\
    \    // capacity=-1 reserves n simultaneous required IDs. Use 0 if only\n    //\
    \ totals, single derivatives and weight substitutions are needed.\n    ForestPartition(int\
    \ n, std::vector<Edge> edges, Mode mode=Mode::directed, int capacity_limit=-1)\n\
    \        : n_(n), cap_(capacity(n,capacity_limit)), mode_(mode), edges_(std::move(edges)),\n\
    \          index_(n_+cap_,matrix()) {}\n\n    F total() const { return index_.minor({},{});\
    \ }\n\n    // Single formal partial derivative, even if the base partition is\
    \ zero.\n    F derivative(int id) const {\n        const auto& e=edge(id);\n \
    \       F result(0);\n        entries(e,F(1),[&](int i,int j,F sign){\n      \
    \      result=result+sign*index_.adjugate(j,i);\n        });\n        return result;\n\
    \    }\n\n    // Independent absolute weight substitutions, then take the indicated\n\
    \    // mixed partial (omit all required factors). Repeated partials are zero.\n\
    \    F mixed(std::vector<int> required, const std::vector<Change>& changes={})\
    \ const {\n        std::vector<int> ids;\n        for (const auto& c : changes)\
    \ ids.push_back(c.id);\n        if (!normalize(ids)) throw std::invalid_argument(\"\
    ForestPartition repeated change\");\n        if (!normalize(required)) return\
    \ F(0);\n        return evaluate(required,changes);\n    }\n\n    // Both lists\
    \ are sets. An ID in both makes the answer zero.\n    F constrained(std::vector<int>\
    \ required,std::vector<int> forbidden={}) const {\n        normalize(required);\n\
    \        normalize(forbidden);\n        std::vector<Change> changes;\n       \
    \ for (int i : forbidden) {\n            if (std::binary_search(required.begin(),required.end(),i))\
    \ return F(0);\n            changes.push_back({i,F(0)});\n        }\n        F\
    \ answer=evaluate(required,changes);\n        for (int i : required) answer=answer*edges_[i].weight;\n\
    \        return answer;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ForestPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/ForestPartition.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n#include \"../linear-algebra/MinorIndex.hpp\"\
    \n\nnamespace eez::fast {\n\n// Real vertices 0,...,n-1; n is an external sink.\
    \ Weighted rooted forests\n// are spanning trees after joining the roots to the\
    \ sink. Directed edges\n// point TOWARD the sink. Query IDs always refer to the\
    \ original edge list.\ntemplate<class F>\nclass ForestPartition {\npublic:\n \
    \   enum class Mode { directed, undirected };\n    struct Edge { int u, v; F weight;\
    \ };\n    struct Change { int id; F weight; };\n\nprivate:\n    using Index =\
    \ MinorIndex<F>;\n    using Edit = typename Index::Edit;\n    int n_, cap_;\n\
    \    Mode mode_;\n    std::vector<Edge> edges_;\n    Index index_;\n\n    static\
    \ int capacity(int n, int k) {\n        if (n<0 || k < -1 || k>n) throw std::invalid_argument(\"\
    ForestPartition dimension\");\n        if (k==-1) k=n;\n        if (n>INT_MAX/4-k)\
    \ throw std::length_error(\"ForestPartition dimension\");\n        return k;\n\
    \    }\n    const Edge& edge(int i) const {\n        if (i<0 || i>=int(edges_.size()))\
    \ throw std::out_of_range(\"ForestPartition ID\");\n        return edges_[i];\n\
    \    }\n    bool active(const Edge& e) const {\n        return e.u!=e.v && (mode_==Mode::undirected\
    \ || e.u!=n_);\n    }\n    // M=sum_i weight_i a_i b_i^T; e_n=0,\n    // b_i=e_u-e_v,\
    \ a_i=e_u (directed) or b_i (undirected).\n    template<class Visit>\n    void\
    \ entries(const Edge& e, F w, Visit put) const {\n        if (!active(e)) return;\n\
    \        if (e.u!=n_) {\n            put(e.u,e.u,w);\n            if (e.v!=n_)\
    \ put(e.u,e.v,F(0)-w);\n        }\n        if (mode_==Mode::undirected && e.v!=n_)\
    \ {\n            put(e.v,e.v,w);\n            if (e.u!=n_) put(e.v,e.u,F(0)-w);\n\
    \        }\n    }\n    typename Index::Matrix matrix() const {\n        if (mode_!=Mode::directed\
    \ && mode_!=Mode::undirected)\n            throw std::invalid_argument(\"ForestPartition\
    \ mode\");\n        if (edges_.size()>INT_MAX) throw std::length_error(\"ForestPartition\
    \ edges\");\n        for (const auto& e : edges_)\n            if (e.u<0 || e.u>n_\
    \ || e.v<0 || e.v>n_)\n                throw std::out_of_range(\"ForestPartition\
    \ vertex\");\n        int s=n_+cap_;\n        typename Index::Matrix a(s,typename\
    \ Index::Row(s,F(0)));\n        for (int i=n_;i<s;++i) a[i][i]=F(1);\n       \
    \ for (const auto& e : edges_)\n            entries(e,e.weight,[&](int i,int j,F\
    \ x){ a[i][j]=a[i][j]+x; });\n        return a;\n    }\n    // Use the first k\
    \ dormant rows/columns of diag(M,I). The border\n    // [ M A ; -B^T 0 ] selects\
    \ the squarefree coefficient of all k IDs.\n    F evaluate(const std::vector<int>&\
    \ need,const std::vector<Change>& changes) const {\n        if (need.size()>std::size_t(n_))\
    \ return F(0);\n        if (need.size()>std::size_t(cap_)) throw std::length_error(\"\
    ForestPartition border\");\n        if (need.size()>(INT_MAX/4)/5 || changes.size()>(INT_MAX/4-5*need.size())/4)\n\
    \            throw std::length_error(\"ForestPartition edits\");\n        if (std::size_t(n_+cap_-index_.rank())>need.size()+changes.size())\
    \ return F(0);\n        std::vector<Edit> edits;\n        auto add=[&](int i,int\
    \ j,F x){ edits.push_back({i,j,x}); };\n        const F pos(1), neg=F(0)-pos;\n\
    \        int z=n_;\n        for (int id : need) {\n            const auto& e=edges_[id];\n\
    \            if (!active(e)) return F(0);\n            add(z,z,neg);\n       \
    \     if (e.u!=n_) { add(e.u,z,pos); add(z,e.u,neg); }\n            if (e.v!=n_)\
    \ {\n                if (mode_==Mode::undirected) add(e.v,z,neg);\n          \
    \      add(z,e.v,pos);\n            }\n            ++z;\n        }\n        for\
    \ (const auto& c : changes) {\n            const auto& e=edges_[c.id];\n     \
    \       entries(e,c.weight-e.weight,add);\n        }\n        return index_.minor({},\
    \ {}, edits);\n    }\n    bool normalize(std::vector<int>& ids) const {\n    \
    \    for (int id : ids) edge(id);\n        std::sort(ids.begin(),ids.end());\n\
    \        auto end=std::unique(ids.begin(),ids.end());\n        bool distinct=end==ids.end();\n\
    \        ids.erase(end,ids.end());\n        return distinct;\n    }\n\npublic:\n\
    \    // capacity=-1 reserves n simultaneous required IDs. Use 0 if only\n    //\
    \ totals, single derivatives and weight substitutions are needed.\n    ForestPartition(int\
    \ n, std::vector<Edge> edges, Mode mode=Mode::directed, int capacity_limit=-1)\n\
    \        : n_(n), cap_(capacity(n,capacity_limit)), mode_(mode), edges_(std::move(edges)),\n\
    \          index_(n_+cap_,matrix()) {}\n\n    F total() const { return index_.minor({},{});\
    \ }\n\n    // Single formal partial derivative, even if the base partition is\
    \ zero.\n    F derivative(int id) const {\n        const auto& e=edge(id);\n \
    \       F result(0);\n        entries(e,F(1),[&](int i,int j,F sign){\n      \
    \      result=result+sign*index_.adjugate(j,i);\n        });\n        return result;\n\
    \    }\n\n    // Independent absolute weight substitutions, then take the indicated\n\
    \    // mixed partial (omit all required factors). Repeated partials are zero.\n\
    \    F mixed(std::vector<int> required, const std::vector<Change>& changes={})\
    \ const {\n        std::vector<int> ids;\n        for (const auto& c : changes)\
    \ ids.push_back(c.id);\n        if (!normalize(ids)) throw std::invalid_argument(\"\
    ForestPartition repeated change\");\n        if (!normalize(required)) return\
    \ F(0);\n        return evaluate(required,changes);\n    }\n\n    // Both lists\
    \ are sets. An ID in both makes the answer zero.\n    F constrained(std::vector<int>\
    \ required,std::vector<int> forbidden={}) const {\n        normalize(required);\n\
    \        normalize(forbidden);\n        std::vector<Change> changes;\n       \
    \ for (int i : forbidden) {\n            if (std::binary_search(required.begin(),required.end(),i))\
    \ return F(0);\n            changes.push_back({i,F(0)});\n        }\n        F\
    \ answer=evaluate(required,changes);\n        for (int i : required) answer=answer*edges_[i].weight;\n\
    \        return answer;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - fast/linear-algebra/MinorIndex.hpp
  isVerificationFile: false
  path: fast/graph/ForestPartition.hpp
  requiredBy:
  - tests/forest_partition.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
  - verify/verify-yosupo-graph/yosupo-counting-spanning-tree-undirected.test.cpp
documentation_of: fast/graph/ForestPartition.hpp
layout: document
title: "\u6839\u4ED8\u304D\u5168\u57DF\u68EE\u306E\u91CD\u307F\u7A4D\u548C\uFF08\u6307\
  \u5B9A\u8FBA\u306E\u5FC5\u9808\u30FB\u7981\u6B62\u30FB\u91CD\u307F\u7F6E\u63DB\uFF09"
---

根ごとの重みを外部頂点への辺で表し、根付き森の重み積和を求める。固定グラフに対して、少数の辺の必須・禁止・重み置換を繰り返し問い合わせる。各更新は独立で、元のグラフは変わらない。

## API

`eez::fast::ForestPartition<F>(n,edges,mode=Mode::directed,capacity=-1)`。実頂点は $0,\ldots,n-1$、外部シンクは $n$。 `Edge{u,v,weight}` の ID は入力順、平行辺は別 ID。自己ループと、有向モードのシンク発の辺は無視する。

- `Mode::directed`：全ての実頂点が出辺を 1 本選び、辿ると必ずシンクに達する。根からシンクへの辺の重みで根を重み付けする。向きは**シンクへ向かう**。
- `Mode::undirected`：シンクを含む全域木。シンクを除いた森の各成分は、シンクにつながる根辺をちょうど 1 本持つ。
- `total()`：全構造の重み積和。 `derivative(id)`：その辺を含む構造だけを集計して辺自身の因子を**省く**。重み 0 の辺でも定義され、除算は使わない。
- `mixed(required,changes={})`：全必須辺を含む構造の重み積和から必須辺の各因子を省く。 `Change{id,weight}` は**重みそのものを置き換える**（加算差分・絶対値演算ではない）。必須辺自身の置換は結果に影響しない。必須 ID の反復は 0、重複した置換 ID は `std::invalid_argument`。
- `constrained(required,forbidden={})`：各リストを集合として扱い、必須辺の元の重みも含める。両集合に現れる辺があれば 0。
- `capacity` は予約する必須辺数（−1 は $n$、他は $[0,n]$）。必須辺が $n$ より多ければ 0。そうでなく予約数を超えた場合は `std::length_error`。ID・頂点範囲違反は `std::out_of_range`。$n+\mathrm{capacity}\le\texttt{INT_MAX}/4$ は表現上限で、実用は行列サイズに依存。capacity=0 でも derivative は使える。
- `F` は正確な体で 0・1、四則（非零元の `.inv()`）、等値比較を持つ型。零因子がある環や浮動小数点の近似判定は不可。固定構造は既存の `MinorIndex.hpp` に依存する。

```cpp
#include "fast/graph/ForestPartition.hpp"
#include <cassert>
struct Bit {
    int v;
    Bit(int x) : v(x&1) {}
    Bit operator+(Bit b) const { return v^b.v; }
    Bit operator-(Bit b) const { return *this+b; }
    Bit operator*(Bit b) const { return v&b.v; }
    bool operator==(Bit b) const { return v==b.v; }
    Bit inv() const { assert(v); return *this; }
};
int main(){
    using G=eez::fast::ForestPartition<Bit>;
    G g(2, { {0,1,1}, {1,2,1}, {0,2,0} }, G::Mode::directed,1);
    assert(g.total()==Bit(1));
    assert(g.derivative(2)==Bit(1));
    assert(g.constrained({2})==Bit(0));
}
```

## 原理と計算量

シンク成分を除いた単位列 $e_v$（$e_n=0$）を使い、$b_i=e_u-e_v$、有向では $a_i=e_u$、無向では $a_i=b_i$ と置く。 $M=\sum_i w_i a_i b_i^T$。Cauchy–Binet で異なる $n$ 辺を選ぶ項に展開すると、閉路や根に達しない選択は退化する。有向では各実頂点の出辺選択が一つずつでシンクに到達する場合にだけ非零で、積の符号は 1。無向では全域木の場合に接続行列の行列式の二乗が 1。従って $\det M$ が求める積和。

必須辺の列を $U=(a_i)$、$V=(b_i)$ として $\det(M+U\operatorname{diag}(z_i)V^T)$ の全 $z_i$ を含む係数は、境界行列 $$\left[\begin{smallmatrix}M&U\\-V^T&0\end{smallmatrix}\right]$$ の行列式。形式変数の分数体上では右下を $\operatorname{diag}(z_i)^{-1}$ にした Schur 補行列式から得られ、列を $z_i$ 倍すれば対角は 1 になり、全 $z_i$ を選ぶ係数だけが右下 0 の境界行列を残す。多項式恒等式なので $M$ が特異でも成り立つ。必須辺の元の重みは同じ rank-one 方向にあり、係数はその値に依存しない。置換 $c$ 本による rank 増加は高々 $c$、 $k$ 本の境界を足した結果の rank は高々 $\mathrm{rank}(M)+c+2k$。よって欠損 $n-\mathrm{rank}(M)>c+k$ なら答えは 0。

$s=n+\mathrm{capacity}$。構築 $O(s^3+m)$ 時間・ $O(s^2+m)$ 領域、総和と辺 1 本の感度は $O(1)$。高々 $5k+4c$ 個の成分編集を既存の小行列式索引へ渡すので、問い合わせは $O((k+c+1)^3)$ に、重複を含む入力リスト長 $L$ の ID 整列 $O(L\log(L+1))$ が加わる。編集個数の上界 $5k+4c$ が INT_MAX/4 を超える入力は length_error、追加領域 $O((k+c+1)^2)$。必須辺が少なければ予約を小さくすると前処理が軽い。

## 検証・計測

独立 7,500 例と 105,000 問い合わせで、零重み・符号相殺・特異行列などを照合。Library Checker の Counting Spanning Tree の有向・無向各 22 件は、元の単位重みの総数だけをローカルで検証した。ジャッジ提出はしていない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。200 頂点有向・300 問い合わせで構築 38.8 ms＋索引 1.90 ms 対、毎回再構築 2.03 秒。175 頂点無向・250 問い合わせで 37.7 ms＋3.63 ms 対 1.98 秒。相殺で元が特異な 180 頂点・250 問い合わせでは 32.7 ms＋1.40 ms 対 1.24 秒。一方、有向 200 頂点で一度なら構築 42.0 ms 対再構築 6.73 ms、単純な三角形行列のチェーン 350 頂点・80 問い合わせでも再構築 14.3 ms が構築 44.5 ms より速い。ピーク約 3 MiB（比較用領域含む）。
