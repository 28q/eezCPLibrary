---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/EulerCompletion.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u6709\u5411\u30AA\u30A4\u30E9\u30FC\u8DEF\u306E\
      \u88DC\u5B8C\u6570"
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
    \ : F(0);\n    }\n};\n\n} // namespace eez::fast\n#line 2 \"tests/euler_completion.cpp\"\
    \n#include <cassert>\n#include <map>\n#include <numeric>\n#include <random>\n\
    #line 7 \"tests/euler_completion.cpp\"\nusing E=std::pair<int,int>;\ntemplate<int\
    \ P>\nstruct F{\n int v;\n explicit F(int x):v((x%P+P)%P){}\n bool operator==(const\
    \ F&)const=default;\n F operator+(F o)const{return F(v+o.v);}\n F operator-(F\
    \ o)const{return F(v-o.v);}\n F operator*(F o)const{return F(v*o.v);}\n F inv()const{\n\
    \  assert(v);\n  for(int i=1;i<P;++i)if(i*v%P==1)return F(i);\n  throw std::logic_error(\"\
    not a prime field\");\n }\n};\ntemplate<int P>void oracle(int seed){\n std::mt19937\
    \ rng(seed);\n for(int tc=0;tc<520;++tc){\n  int n=1+rng()%4,m=rng()%9,s=rng()%n,t=rng()%n;\n\
    \  std::vector<E> e;\n  if(tc%2==0){\n   int v=s;for(int i=0;i<m;++i){int u=rng()%n;e.emplace_back(v,u);v=u;}\n\
    \   t=v;std::shuffle(e.begin(),e.end(),rng);\n  }else{\n   for(int i=0;i<m;++i)e.emplace_back(rng()%n,rng()%n);\n\
    \  }\n  eez::fast::EulerCompletion<F<P>> f(n,e,s,t);\n  std::vector<std::vector<int>>\
    \ tours;\n  std::vector<int> route;\n  auto go=[&](auto&& self,int v,int used)->void{\n\
    \   if(int(route.size())==m){if(v==t)tours.push_back(route);return;}\n   for(int\
    \ j=0;j<m;++j)if(!(used>>j&1)&&e[j].first==v){route.push_back(j);self(self,e[j].second,used|(1<<j));route.pop_back();}\n\
    \  };\n  go(go,s,0);\n  assert(f.total()==F<P>(tours.size()));\n  for(int i=0;i<m;++i){\n\
    \   int count=0;\n   for(auto& path:tours){\n    for(auto it=path.rbegin();it!=path.rend();++it)if(e[*it].first==e[i].first){\n\
    \     count+=*it==i;break;\n    }\n   }\n   assert(f.last(i)==F<P>(count));\n\
    \  }\n  for(int q=0;q<12;++q){\n   int len=rng()%(m+1);std::vector<int> p;\n \
    \  if(!tours.empty()&&q%3==0){\n    const auto& route0=tours[rng()%tours.size()];\n\
    \    p.assign(route0.begin(),route0.begin()+len);\n   }else{\n    std::vector<int>\
    \ perm(m);std::iota(perm.begin(),perm.end(),0);std::shuffle(perm.begin(),perm.end(),rng);\n\
    \    p.assign(perm.begin(),perm.begin()+len);\n    if(q%4==0&&p.size()>1)p.back()=p.front();\n\
    \   }\n   int global=0,local=0;\n   std::vector<std::vector<int>> pref(n);\n \
    \  for(int j:p)pref[e[j].first].push_back(j);\n   for(auto& path:tours){\n   \
    \ global+=std::equal(p.begin(),p.end(),path.begin());\n    std::vector<int> slot(n);bool\
    \ match=true;\n    for(int j:path){int u=e[j].first;if(slot[u]<int(pref[u].size())&&pref[u][slot[u]++]!=j)match=false;}\n\
    \    for(int u=0;u<n;++u)match=match&&slot[u]==int(pref[u].size());\n    local+=match;\n\
    \   }\n   assert(f.prefix(p)==F<P>(global)&&f.local_prefix(p)==F<P>(local));\n\
    \  }\n }\n}\nint main(){\n oracle<2>(2891);oracle<3>(2892);oracle<101>(2893);\n\
    \ eez::fast::EulerCompletion<F<2>> loops(1,{{0,0},{0,0},{0,0}},0,0);\n assert(loops.total()==F<2>(0)&&loops.prefix({1,0})==F<2>(1)&&loops.local_prefix({1,0})==F<2>(1));\n\
    \ eez::fast::EulerCompletion<F<2>> blank(2,{},0,0);\n assert(blank.total()==F<2>(1)&&blank.prefix({})==F<2>(1));\n\
    \ eez::fast::EulerCompletion<F<2>> bad(2,{},0,1);\n assert(bad.total()==F<2>(0));\n\
    \ int caught=0;\n try{(void)loops.last(3);}catch(const std::out_of_range&){++caught;}\n\
    \ try{(void)blank.prefix({0});}catch(const std::out_of_range&){++caught;}\n try{(void)eez::fast::EulerCompletion<F<2>>(0,{},0,0);}catch(const\
    \ std::invalid_argument&){++caught;}\n assert(caught==3);\n}\n"
  code: "#include \"../fast/graph/EulerCompletion.hpp\"\n#include <cassert>\n#include\
    \ <map>\n#include <numeric>\n#include <random>\n#include <vector>\nusing E=std::pair<int,int>;\n\
    template<int P>\nstruct F{\n int v;\n explicit F(int x):v((x%P+P)%P){}\n bool\
    \ operator==(const F&)const=default;\n F operator+(F o)const{return F(v+o.v);}\n\
    \ F operator-(F o)const{return F(v-o.v);}\n F operator*(F o)const{return F(v*o.v);}\n\
    \ F inv()const{\n  assert(v);\n  for(int i=1;i<P;++i)if(i*v%P==1)return F(i);\n\
    \  throw std::logic_error(\"not a prime field\");\n }\n};\ntemplate<int P>void\
    \ oracle(int seed){\n std::mt19937 rng(seed);\n for(int tc=0;tc<520;++tc){\n \
    \ int n=1+rng()%4,m=rng()%9,s=rng()%n,t=rng()%n;\n  std::vector<E> e;\n  if(tc%2==0){\n\
    \   int v=s;for(int i=0;i<m;++i){int u=rng()%n;e.emplace_back(v,u);v=u;}\n   t=v;std::shuffle(e.begin(),e.end(),rng);\n\
    \  }else{\n   for(int i=0;i<m;++i)e.emplace_back(rng()%n,rng()%n);\n  }\n  eez::fast::EulerCompletion<F<P>>\
    \ f(n,e,s,t);\n  std::vector<std::vector<int>> tours;\n  std::vector<int> route;\n\
    \  auto go=[&](auto&& self,int v,int used)->void{\n   if(int(route.size())==m){if(v==t)tours.push_back(route);return;}\n\
    \   for(int j=0;j<m;++j)if(!(used>>j&1)&&e[j].first==v){route.push_back(j);self(self,e[j].second,used|(1<<j));route.pop_back();}\n\
    \  };\n  go(go,s,0);\n  assert(f.total()==F<P>(tours.size()));\n  for(int i=0;i<m;++i){\n\
    \   int count=0;\n   for(auto& path:tours){\n    for(auto it=path.rbegin();it!=path.rend();++it)if(e[*it].first==e[i].first){\n\
    \     count+=*it==i;break;\n    }\n   }\n   assert(f.last(i)==F<P>(count));\n\
    \  }\n  for(int q=0;q<12;++q){\n   int len=rng()%(m+1);std::vector<int> p;\n \
    \  if(!tours.empty()&&q%3==0){\n    const auto& route0=tours[rng()%tours.size()];\n\
    \    p.assign(route0.begin(),route0.begin()+len);\n   }else{\n    std::vector<int>\
    \ perm(m);std::iota(perm.begin(),perm.end(),0);std::shuffle(perm.begin(),perm.end(),rng);\n\
    \    p.assign(perm.begin(),perm.begin()+len);\n    if(q%4==0&&p.size()>1)p.back()=p.front();\n\
    \   }\n   int global=0,local=0;\n   std::vector<std::vector<int>> pref(n);\n \
    \  for(int j:p)pref[e[j].first].push_back(j);\n   for(auto& path:tours){\n   \
    \ global+=std::equal(p.begin(),p.end(),path.begin());\n    std::vector<int> slot(n);bool\
    \ match=true;\n    for(int j:path){int u=e[j].first;if(slot[u]<int(pref[u].size())&&pref[u][slot[u]++]!=j)match=false;}\n\
    \    for(int u=0;u<n;++u)match=match&&slot[u]==int(pref[u].size());\n    local+=match;\n\
    \   }\n   assert(f.prefix(p)==F<P>(global)&&f.local_prefix(p)==F<P>(local));\n\
    \  }\n }\n}\nint main(){\n oracle<2>(2891);oracle<3>(2892);oracle<101>(2893);\n\
    \ eez::fast::EulerCompletion<F<2>> loops(1,{{0,0},{0,0},{0,0}},0,0);\n assert(loops.total()==F<2>(0)&&loops.prefix({1,0})==F<2>(1)&&loops.local_prefix({1,0})==F<2>(1));\n\
    \ eez::fast::EulerCompletion<F<2>> blank(2,{},0,0);\n assert(blank.total()==F<2>(1)&&blank.prefix({})==F<2>(1));\n\
    \ eez::fast::EulerCompletion<F<2>> bad(2,{},0,1);\n assert(bad.total()==F<2>(0));\n\
    \ int caught=0;\n try{(void)loops.last(3);}catch(const std::out_of_range&){++caught;}\n\
    \ try{(void)blank.prefix({0});}catch(const std::out_of_range&){++caught;}\n try{(void)eez::fast::EulerCompletion<F<2>>(0,{},0,0);}catch(const\
    \ std::invalid_argument&){++caught;}\n assert(caught==3);\n}\n"
  dependsOn:
  - fast/graph/EulerCompletion.hpp
  - fast/linear-algebra/MinorIndex.hpp
  isVerificationFile: false
  path: tests/euler_completion.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/euler_completion.cpp
layout: document
redirect_from:
- /library/tests/euler_completion.cpp
- /library/tests/euler_completion.cpp.html
title: tests/euler_completion.cpp
---
