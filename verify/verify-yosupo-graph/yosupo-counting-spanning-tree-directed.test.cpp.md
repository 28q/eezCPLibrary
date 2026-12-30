---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/graph/ForestPartition.hpp
    title: "\u6839\u4ED8\u304D\u5168\u57DF\u68EE\u306E\u91CD\u307F\u7A4D\u548C\uFF08\
      \u6307\u5B9A\u8FBA\u306E\u5FC5\u9808\u30FB\u7981\u6B62\u30FB\u91CD\u307F\u7F6E\
      \u63DB\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/MinorIndex.hpp
    title: "\u884C\u30FB\u5217\u524A\u9664\u307E\u305F\u306F\u6210\u5206\u52A0\u7B97\
      \u5F8C\u306E\u5C0F\u884C\u5217\u5F0F\u30FB\u4F59\u56E0\u5B50"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/counting_spanning_tree_directed
    links:
    - https://judge.yosupo.jp/problem/counting_spanning_tree_directed
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/counting_spanning_tree_directed\"\
    \n#define DIRECTED\n#line 2 \"fast/graph/ForestPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/ForestPartition.hpp.html\n\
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
    \        return answer;\n    }\n};\n\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#line\
    \ 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n#line\
    \ 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#include <span>\n#line\
    \ 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\nusing\
    \ u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 5 \"verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp\"\
    \n#include <iostream>\nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int\
    \ n,m;std::cin>>n>>m;\n using Z=eez::daily::ntt998::mint;using D=eez::fast::ForestPartition<Z>;\n\
    \ std::vector<D::Edge> e;auto mode=D::Mode::undirected;\n#ifdef DIRECTED\n int\
    \ r;std::cin>>r;mode=D::Mode::directed;\n auto map=[&](int v){return v==r?n-1:v==n-1?r:v;};\n\
    #endif\n for(int i=0;i<m;++i){int a,b;std::cin>>a>>b;\n#ifdef DIRECTED\n e.push_back({map(b),map(a),Z(1)});\n\
    #else\n e.push_back({a,b,Z(1)});\n#endif\n }\n D d(n-1,e,mode,0);std::cout<<d.total().val()<<'\\\
    n';}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/counting_spanning_tree_directed\"\
    \n#define DIRECTED\n#include \"../../fast/graph/ForestPartition.hpp\"\n#include\
    \ \"../../daily/convolution/ntt998.hpp\"\n#include <iostream>\nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int\
    \ n,m;std::cin>>n>>m;\n using Z=eez::daily::ntt998::mint;using D=eez::fast::ForestPartition<Z>;\n\
    \ std::vector<D::Edge> e;auto mode=D::Mode::undirected;\n#ifdef DIRECTED\n int\
    \ r;std::cin>>r;mode=D::Mode::directed;\n auto map=[&](int v){return v==r?n-1:v==n-1?r:v;};\n\
    #endif\n for(int i=0;i<m;++i){int a,b;std::cin>>a>>b;\n#ifdef DIRECTED\n e.push_back({map(b),map(a),Z(1)});\n\
    #else\n e.push_back({a,b,Z(1)});\n#endif\n }\n D d(n-1,e,mode,0);std::cout<<d.total().val()<<'\\\
    n';}\n"
  dependsOn:
  - fast/graph/ForestPartition.hpp
  - fast/linear-algebra/MinorIndex.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-counting-spanning-tree-directed.test.cpp
---
