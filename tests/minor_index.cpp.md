---
data:
  _extendedDependsOn:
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
  bundledCode: "#line 2 \"fast/linear-algebra/MinorIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/MinorIndex.hpp.html\n\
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
    #line 2 \"tests/minor_index.cpp\"\n\n#include <algorithm>\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n\ntemplate<int P>\nstruct Field {\n   \
    \ int v;\n    explicit Field(int a): v((a%P+P)%P) {}\n    bool operator==(const\
    \ Field&) const=default;\n    Field operator+(Field x)const{return Field(v+x.v);}\n\
    \    Field operator-(Field x)const{return Field(v-x.v);}\n    Field operator*(Field\
    \ x)const{return Field(v*x.v);}\n    Field inv()const{\n        assert(v);\n \
    \       for(int z=1;z<P;++z)if(z*v%P==1)return Field(z);\n        throw std::logic_error(\"\
    not a field\");\n    }\n};\n\ntemplate<int P>\nvoid run(int seed){\n    using\
    \ F=Field<P>;\n    using I=eez::fast::MinorIndex<F>;\n    std::mt19937 rng(seed);\n\
    \    for(int tc=0;tc<700;++tc) {\n        int n=rng()%8, m=rng()%8;\n        typename\
    \ I::Matrix a(n,typename I::Row(m,F(0)));\n        for(auto&r:a)for(auto&v:r)v=F(int(rng()%P));\n\
    \        if(n>1 && tc%3==0)a.back()=a[0];\n        I s(m,a);\n        auto oracle=[&](std::vector<int>\
    \ x,std::vector<int> y,\n                        const std::vector<typename I::Edit>&\
    \ e) {\n            auto t=a;\n            for(auto [i,j,c]:e)t[i][j]=t[i][j]+c;\n\
    \            std::vector<int> r,c;\n            for(int i=0;i<n;++i)if(!std::binary_search(x.begin(),x.end(),i))r.push_back(i);\n\
    \            for(int j=0;j<m;++j)if(!std::binary_search(y.begin(),y.end(),j))c.push_back(j);\n\
    \            int size=r.size();assert(r.size()==c.size());\n            F z(0);\n\
    \            std::vector<int> p(size);std::iota(p.begin(),p.end(),0);\n      \
    \      do {\n                F val(1);int inv=0;\n                for(int i=0;i<size;++i){\n\
    \                    for(int j=0;j<i;++j)inv^=p[j]>p[i];\n                   \
    \ val=val*t[r[i]][c[p[i]]];\n                }\n                z=inv?z-val:z+val;\n\
    \            }while(std::next_permutation(p.begin(),p.end()));\n            return\
    \ z;\n        };\n        if(n==m)for(int i=0;i<n;++i)for(int j=0;j<n;++j){\n\
    \            auto expected=oracle({j},{i},{});\n            assert(s.adjugate(i,j)==((i+j)%2?F(0)-expected:expected));\n\
    \        }\n        auto del=[&](int l,int count) {\n            std::vector<int>\
    \ v(l);std::iota(v.begin(),v.end(),0);\n            std::shuffle(v.begin(),v.end(),rng);v.resize(count);\n\
    \            std::sort(v.begin(),v.end());return v;\n        };\n        for(int\
    \ q=0;q<9;++q) {\n            int k=rng()%(std::min(n,m)+1);auto x=del(n,n-k),y=del(m,m-k);\n\
    \            std::vector<typename I::Edit> e;\n            if(n && m)for(int num=rng()%9;num--;)\n\
    \                e.push_back({int(rng()%n),int(rng()%m),F(int(rng()%P))});\n \
    \           assert(s.minor(x,y,e)==oracle(x,y,e));\n        }\n    }\n}\nint main(){\n\
    \    run<2>(2236);run<5>(3163);run<101>(7243);\n    using F=Field<5>;using I=eez::fast::MinorIndex<F>;\n\
    \    I a(2,I::Matrix(2,I::Row(2,F(0))));\n    assert(a.rank()==0 && a.minor({},\
    \ {})==F(0) && a.adjugate(1,1)==F(0));\n    assert(a.minor({}, {},{{0,0,F(1)},{1,1,F(1)}})==F(1));\n\
    \    assert(a.minor({0,1},{0,1},{{0,0,F(4)}})==F(1));\n    assert(I(0,{}).minor({},{})==F(1));\n\
    \    assert(I(3,{}).minor({},{0,1,2})==F(1));\n    assert(I(1,{{F(0)}}).adjugate(0,0)==F(1));\n\
    \    int bad=0;\n    try { (void)a.minor({1,0},{0,1}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)a.minor({0,0},{0,1}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)a.minor({1},{}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)I(3,{{F(1)}}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)I(2,{}).adjugate(1,1); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)a.minor({}, {},{{2,1,F(2)}}); } catch(const std::out_of_range&)\
    \ {++bad;}\n    assert(bad==6);\n}\n"
  code: "#include \"../fast/linear-algebra/MinorIndex.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <numeric>\n#include <random>\n\ntemplate<int P>\n\
    struct Field {\n    int v;\n    explicit Field(int a): v((a%P+P)%P) {}\n    bool\
    \ operator==(const Field&) const=default;\n    Field operator+(Field x)const{return\
    \ Field(v+x.v);}\n    Field operator-(Field x)const{return Field(v-x.v);}\n  \
    \  Field operator*(Field x)const{return Field(v*x.v);}\n    Field inv()const{\n\
    \        assert(v);\n        for(int z=1;z<P;++z)if(z*v%P==1)return Field(z);\n\
    \        throw std::logic_error(\"not a field\");\n    }\n};\n\ntemplate<int P>\n\
    void run(int seed){\n    using F=Field<P>;\n    using I=eez::fast::MinorIndex<F>;\n\
    \    std::mt19937 rng(seed);\n    for(int tc=0;tc<700;++tc) {\n        int n=rng()%8,\
    \ m=rng()%8;\n        typename I::Matrix a(n,typename I::Row(m,F(0)));\n     \
    \   for(auto&r:a)for(auto&v:r)v=F(int(rng()%P));\n        if(n>1 && tc%3==0)a.back()=a[0];\n\
    \        I s(m,a);\n        auto oracle=[&](std::vector<int> x,std::vector<int>\
    \ y,\n                        const std::vector<typename I::Edit>& e) {\n    \
    \        auto t=a;\n            for(auto [i,j,c]:e)t[i][j]=t[i][j]+c;\n      \
    \      std::vector<int> r,c;\n            for(int i=0;i<n;++i)if(!std::binary_search(x.begin(),x.end(),i))r.push_back(i);\n\
    \            for(int j=0;j<m;++j)if(!std::binary_search(y.begin(),y.end(),j))c.push_back(j);\n\
    \            int size=r.size();assert(r.size()==c.size());\n            F z(0);\n\
    \            std::vector<int> p(size);std::iota(p.begin(),p.end(),0);\n      \
    \      do {\n                F val(1);int inv=0;\n                for(int i=0;i<size;++i){\n\
    \                    for(int j=0;j<i;++j)inv^=p[j]>p[i];\n                   \
    \ val=val*t[r[i]][c[p[i]]];\n                }\n                z=inv?z-val:z+val;\n\
    \            }while(std::next_permutation(p.begin(),p.end()));\n            return\
    \ z;\n        };\n        if(n==m)for(int i=0;i<n;++i)for(int j=0;j<n;++j){\n\
    \            auto expected=oracle({j},{i},{});\n            assert(s.adjugate(i,j)==((i+j)%2?F(0)-expected:expected));\n\
    \        }\n        auto del=[&](int l,int count) {\n            std::vector<int>\
    \ v(l);std::iota(v.begin(),v.end(),0);\n            std::shuffle(v.begin(),v.end(),rng);v.resize(count);\n\
    \            std::sort(v.begin(),v.end());return v;\n        };\n        for(int\
    \ q=0;q<9;++q) {\n            int k=rng()%(std::min(n,m)+1);auto x=del(n,n-k),y=del(m,m-k);\n\
    \            std::vector<typename I::Edit> e;\n            if(n && m)for(int num=rng()%9;num--;)\n\
    \                e.push_back({int(rng()%n),int(rng()%m),F(int(rng()%P))});\n \
    \           assert(s.minor(x,y,e)==oracle(x,y,e));\n        }\n    }\n}\nint main(){\n\
    \    run<2>(2236);run<5>(3163);run<101>(7243);\n    using F=Field<5>;using I=eez::fast::MinorIndex<F>;\n\
    \    I a(2,I::Matrix(2,I::Row(2,F(0))));\n    assert(a.rank()==0 && a.minor({},\
    \ {})==F(0) && a.adjugate(1,1)==F(0));\n    assert(a.minor({}, {},{{0,0,F(1)},{1,1,F(1)}})==F(1));\n\
    \    assert(a.minor({0,1},{0,1},{{0,0,F(4)}})==F(1));\n    assert(I(0,{}).minor({},{})==F(1));\n\
    \    assert(I(3,{}).minor({},{0,1,2})==F(1));\n    assert(I(1,{{F(0)}}).adjugate(0,0)==F(1));\n\
    \    int bad=0;\n    try { (void)a.minor({1,0},{0,1}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)a.minor({0,0},{0,1}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)a.minor({1},{}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)I(3,{{F(1)}}); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)I(2,{}).adjugate(1,1); } catch(const std::invalid_argument&)\
    \ {++bad;}\n    try { (void)a.minor({}, {},{{2,1,F(2)}}); } catch(const std::out_of_range&)\
    \ {++bad;}\n    assert(bad==6);\n}\n"
  dependsOn:
  - fast/linear-algebra/MinorIndex.hpp
  isVerificationFile: false
  path: tests/minor_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/minor_index.cpp
layout: document
redirect_from:
- /library/tests/minor_index.cpp
- /library/tests/minor_index.cpp.html
title: tests/minor_index.cpp
---
