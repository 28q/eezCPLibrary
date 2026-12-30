---
data:
  _extendedDependsOn:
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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \        return answer;\n    }\n};\n\n} // namespace eez::fast\n#line 3 \"tests/forest_partition.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    template<int P>struct F{\n int a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F\
    \ y)const{return a+y.a;} F operator-(F y)const{return a-y.a;} F operator*(F y)const{return\
    \ a*y.a;} bool operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int\
    \ i=1;i<P;++i)if(a*i%P==1)return i;std::abort();}\n};\ntemplate<int P>void test(std::mt19937&\
    \ g){\n using Z=F<P>;using D=eez::fast::ForestPartition<Z>;using Edge=typename\
    \ D::Edge;using Change=typename D::Change;\n for(int trial=0;trial<2500;++trial){\n\
    \  int n=g()%6,m=g()%13; bool dir=trial%2;\n  std::vector<Edge> e;for(int i=0;i<m;++i)e.push_back({int(g()%(n+1)),int(g()%(n+1)),Z(g()%P)});\n\
    \  D d(n,e,dir?D::Mode::directed:D::Mode::undirected);\n  std::vector<int> masks;\n\
    \  for(int mask=0;mask<(1<<m);++mask)if(__builtin_popcount(unsigned(mask))==n){\n\
    \   std::vector<int> p(n+1,-1);\n   auto root=[&](int x){while(p[x]>=0)x=p[x];return\
    \ x;};\n   bool ok=true;\n   for(int i=0;i<m&&ok;++i)if(mask>>i&1){auto [u,v,w]=e[i];(void)w;if(dir){if(u==n||p[u]>=0)ok=false;else\
    \ p[u]=v;}else{u=root(u);v=root(v);if(u==v)ok=false;else p[u]=v;}}\n   if(dir)for(int\
    \ i=0;i<n&&ok;++i){int x=i,k=0;while(x>=0&&x!=n&&k<=n)x=p[x],++k;ok=x==n;}\n \
    \  if(ok)masks.push_back(mask);\n  }\n  auto sum=[&](int keep,int drop,int ban,const\
    \ std::vector<Z>& w){\n   Z a(0);for(int mask:masks)if((mask&keep)==keep&&!(mask&ban)){Z\
    \ z(1);for(int j=0;j<m;++j)if((mask>>j&1)&&!(drop>>j&1))z=z*w[j];a=a+z;}return\
    \ a;\n  };\n  std::vector<Z>w; for(auto z:e)w.push_back(z.weight);\n  assert(d.total()==sum(0,0,0,w));\n\
    \  for(int j=0;j<m;++j)assert(d.derivative(j)==sum(1<<j,1<<j,0,w));\n  for(int\
    \ i=0;i<14;++i){\n   std::vector<int>a,b;int required=0,ban=0;std::vector<Change>\
    \ ch;auto w2=w;\n   for(int j=0;j<m;++j){if(g()%6==0){a.push_back(j);required|=1<<j;}if(g()%6==0){b.push_back(j);ban|=1<<j;}if(g()%5==0){w2[j]=Z(g()%P);ch.push_back({j,w2[j]});}}\n\
    \   assert(d.mixed(a,ch)==sum(required,required,0,w2));\n   if(!a.empty()){a.push_back(a.front());assert(d.mixed(a,ch)==Z(0));}\n\
    \   if(!b.empty())b.push_back(b.front());\n   assert(d.constrained(a,b)==sum(required,0,ban,w));\n\
    \  }\n }\n}\nvoid boundaries(){\n using D=eez::fast::ForestPartition<F<3>>;using\
    \ Z=F<3>;\n auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n\
    \ D empty(0,{{0,0,Z(2)}});assert(empty.total()==Z(1)&&empty.derivative(0)==Z(0)&&empty.mixed({0})==Z(0));\n\
    \ D d(2,{{0,1,Z(2)},{1,2,Z(2)},{0,2,Z(0)}},D::Mode::directed,0);\n assert(d.total()==Z(1)&&d.derivative(0)==Z(2)&&d.derivative(2)==Z(2));\n\
    \ assert(d.mixed({0,1,2})==Z(0)&&d.constrained({0},{0})==Z(0));\n fail.operator()<std::length_error>([&]{d.mixed({0});});\n\
    \ fail.operator()<std::out_of_range>([&]{d.derivative(-1);});\n fail.operator()<std::invalid_argument>([&]{d.mixed({0,0},{{1,Z(1)},{1,Z(2)}});});\n\
    \ fail.operator()<std::invalid_argument>([]{D d(1,{},static_cast<D::Mode>(100));});\n\
    \ fail.operator()<std::invalid_argument>([]{D d(1,{},D::Mode::directed,2);});\n\
    \ fail.operator()<std::out_of_range>([]{D d(1,{{1,2,Z(0)}});});\n}\nint main(){boundaries();std::mt19937\
    \ g(740481);test<2>(g);test<3>(g);test<11>(g);std::cout<<\"passed\\n\";}\n"
  code: "#include \"../fast/graph/ForestPartition.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <set>\ntemplate<int\
    \ P>struct F{\n int a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F y)const{return\
    \ a+y.a;} F operator-(F y)const{return a-y.a;} F operator*(F y)const{return a*y.a;}\
    \ bool operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int i=1;i<P;++i)if(a*i%P==1)return\
    \ i;std::abort();}\n};\ntemplate<int P>void test(std::mt19937& g){\n using Z=F<P>;using\
    \ D=eez::fast::ForestPartition<Z>;using Edge=typename D::Edge;using Change=typename\
    \ D::Change;\n for(int trial=0;trial<2500;++trial){\n  int n=g()%6,m=g()%13; bool\
    \ dir=trial%2;\n  std::vector<Edge> e;for(int i=0;i<m;++i)e.push_back({int(g()%(n+1)),int(g()%(n+1)),Z(g()%P)});\n\
    \  D d(n,e,dir?D::Mode::directed:D::Mode::undirected);\n  std::vector<int> masks;\n\
    \  for(int mask=0;mask<(1<<m);++mask)if(__builtin_popcount(unsigned(mask))==n){\n\
    \   std::vector<int> p(n+1,-1);\n   auto root=[&](int x){while(p[x]>=0)x=p[x];return\
    \ x;};\n   bool ok=true;\n   for(int i=0;i<m&&ok;++i)if(mask>>i&1){auto [u,v,w]=e[i];(void)w;if(dir){if(u==n||p[u]>=0)ok=false;else\
    \ p[u]=v;}else{u=root(u);v=root(v);if(u==v)ok=false;else p[u]=v;}}\n   if(dir)for(int\
    \ i=0;i<n&&ok;++i){int x=i,k=0;while(x>=0&&x!=n&&k<=n)x=p[x],++k;ok=x==n;}\n \
    \  if(ok)masks.push_back(mask);\n  }\n  auto sum=[&](int keep,int drop,int ban,const\
    \ std::vector<Z>& w){\n   Z a(0);for(int mask:masks)if((mask&keep)==keep&&!(mask&ban)){Z\
    \ z(1);for(int j=0;j<m;++j)if((mask>>j&1)&&!(drop>>j&1))z=z*w[j];a=a+z;}return\
    \ a;\n  };\n  std::vector<Z>w; for(auto z:e)w.push_back(z.weight);\n  assert(d.total()==sum(0,0,0,w));\n\
    \  for(int j=0;j<m;++j)assert(d.derivative(j)==sum(1<<j,1<<j,0,w));\n  for(int\
    \ i=0;i<14;++i){\n   std::vector<int>a,b;int required=0,ban=0;std::vector<Change>\
    \ ch;auto w2=w;\n   for(int j=0;j<m;++j){if(g()%6==0){a.push_back(j);required|=1<<j;}if(g()%6==0){b.push_back(j);ban|=1<<j;}if(g()%5==0){w2[j]=Z(g()%P);ch.push_back({j,w2[j]});}}\n\
    \   assert(d.mixed(a,ch)==sum(required,required,0,w2));\n   if(!a.empty()){a.push_back(a.front());assert(d.mixed(a,ch)==Z(0));}\n\
    \   if(!b.empty())b.push_back(b.front());\n   assert(d.constrained(a,b)==sum(required,0,ban,w));\n\
    \  }\n }\n}\nvoid boundaries(){\n using D=eez::fast::ForestPartition<F<3>>;using\
    \ Z=F<3>;\n auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n\
    \ D empty(0,{{0,0,Z(2)}});assert(empty.total()==Z(1)&&empty.derivative(0)==Z(0)&&empty.mixed({0})==Z(0));\n\
    \ D d(2,{{0,1,Z(2)},{1,2,Z(2)},{0,2,Z(0)}},D::Mode::directed,0);\n assert(d.total()==Z(1)&&d.derivative(0)==Z(2)&&d.derivative(2)==Z(2));\n\
    \ assert(d.mixed({0,1,2})==Z(0)&&d.constrained({0},{0})==Z(0));\n fail.operator()<std::length_error>([&]{d.mixed({0});});\n\
    \ fail.operator()<std::out_of_range>([&]{d.derivative(-1);});\n fail.operator()<std::invalid_argument>([&]{d.mixed({0,0},{{1,Z(1)},{1,Z(2)}});});\n\
    \ fail.operator()<std::invalid_argument>([]{D d(1,{},static_cast<D::Mode>(100));});\n\
    \ fail.operator()<std::invalid_argument>([]{D d(1,{},D::Mode::directed,2);});\n\
    \ fail.operator()<std::out_of_range>([]{D d(1,{{1,2,Z(0)}});});\n}\nint main(){boundaries();std::mt19937\
    \ g(740481);test<2>(g);test<3>(g);test<11>(g);std::cout<<\"passed\\n\";}\n"
  dependsOn:
  - fast/graph/ForestPartition.hpp
  - fast/linear-algebra/MinorIndex.hpp
  isVerificationFile: false
  path: tests/forest_partition.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/forest_partition.cpp
layout: document
redirect_from:
- /library/tests/forest_partition.cpp
- /library/tests/forest_partition.cpp.html
title: tests/forest_partition.cpp
---
