---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/RankOneMatrix.hpp
    title: "\u30E9\u30F3\u30AF 1 \u66F4\u65B0\u4ED8\u304D\u884C\u5217\u306E\u968E\u6570\
      \u30FB\u884C\u5217\u5F0F\u30FB\u9023\u7ACB\u65B9\u7A0B\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/linear-algebra/RankOneMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/RankOneMatrix.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Over a commutative field F. The characteristic may be two.\n// Invariants:\
    \ L A R^T = diag(I_rank, 0), factor = 1 / (det L det R).\ntemplate<class F>\n\
    class RankOneMatrix {\n    static_assert(!std::is_same_v<F, bool>, \"use an exact\
    \ field type, not bool\");\npublic:\n    using Row = std::vector<F>;\n    using\
    \ Matrix = std::vector<Row>;\n\nprivate:\n    int n, r = 0;\n    Matrix L, R;\n\
    \    F factor = F(1);\n\n    static int checked(std::size_t z) {\n        if (z\
    \ > std::size_t(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    matrix dimension too large\");\n        return static_cast<int>(z);\n    }\n \
    \   void check(int i) const {\n        if (i < 0 || i >= n) throw std::out_of_range(\"\
    matrix index\");\n    }\n    void check(const Row& v) const {\n        if (v.size()\
    \ != std::size_t(n)) throw std::invalid_argument(\"matrix dimension mismatch\"\
    );\n    }\n    static void scale(Row& a, F c) {\n        for (auto& v : a) v =\
    \ v*c;\n    }\n    void subtract(Row& a, const Row& b, F c) const {\n        if\
    \ (c == F(0)) return;\n        for (int i = 0; i < n; ++i) a[i] = a[i]-c*b[i];\n\
    \    }\n    Row times(const Matrix& a, const Row& b) const {\n        Row x(n,F(0));\n\
    \        for (int i = 0; i < n; ++i)\n            for (int j = 0; j < n; ++j)\
    \ x[i] = x[i]+a[i][j]*b[j];\n        return x;\n    }\n    int nonzero(const Row&\
    \ a, int i) const {\n        while (i < n && a[i] == F(0)) ++i;\n        return\
    \ i;\n    }\n    void swap_pivot(Matrix& A, int t) {\n        if (t == r) return;\n\
    \        std::swap(A[r],A[t]);\n        factor = F(0)-factor;\n    }\n    // Given\
    \ x[t] != 0 in the zero tail, isolate x*y^T on row t.\n    void isolate(Matrix&\
    \ A, const Row& x, int t, int start) {\n        factor = factor*x[t];\n      \
    \  scale(A[t],x[t].inv());\n        for (int i = start; i < n; ++i) if (i != t)\
    \ subtract(A[i],A[t],x[i]);\n    }\n    void update(const Row& x, const Row& y)\
    \ {\n        const int a = nonzero(x,r), b = nonzero(y,r);\n        if (a < n)\
    \ {\n            isolate(L,x,a,0);\n            for (int i = 0; i < r; ++i) subtract(L[a],L[i],y[i]);\n\
    \            if (b < n) {\n                isolate(R,y,b,r);\n               \
    \ swap_pivot(L,a);\n                swap_pivot(R,b);\n                ++r;\n \
    \           }\n            return;\n        }\n        if (b < n) {\n        \
    \    isolate(R,y,b,0);\n            for (int i = 0; i < r; ++i) subtract(R[b],R[i],x[i]);\n\
    \            return;\n        }\n        // Both vectors are supported on the\
    \ leading identity block.\n        const int h = nonzero(x,0);\n        if (h\
    \ == n) return;\n        F d(1);\n        for (int i = 0; i < r; ++i) d = d+y[i]*x[i];\n\
    \        if (!(d == F(0))) {\n            // Left multiplication by I - x*y^T\
    \ / d restores the identity.\n            Row z(n,F(0));\n            for (int\
    \ i = 0; i < r; ++i) subtract(z,L[i],F(0)-y[i]);\n            const F inv = d.inv();\n\
    \            for (int i = 0; i < r; ++i) subtract(L[i],z,x[i]*inv);\n        \
    \    factor = factor*d;\n            return;\n        }\n        // Singular transition.\
    \ Conjugate the head so x becomes e_h.\n        // The modified diagonal entry\
    \ is then 1 + y^T*x = 0.\n        scale(L[h],x[h].inv());\n        scale(R[h],x[h]);\n\
    \        for (int i = 0; i < r; ++i) if (i != h) {\n            subtract(L[i],L[h],x[i]);\n\
    \            subtract(R[h],R[i],F(0)-x[i]);\n        }\n        for (int i = 0;\
    \ i < r; ++i) if (i != h) subtract(L[h],L[i],y[i]);\n        --r;\n        swap_pivot(L,h);\n\
    \        swap_pivot(R,h);\n    }\n\npublic:\n    explicit RankOneMatrix(int size)\
    \ : n(size) {\n        if (n < 0) throw std::invalid_argument(\"negative dimension\"\
    );\n        L.assign(n,Row(n,F(0)));\n        for (int i = 0; i < n; ++i) L[i][i]\
    \ = F(1);\n        R = L;\n    }\n    explicit RankOneMatrix(const Matrix& A)\
    \ : RankOneMatrix(checked(A.size())) {\n        for (const auto& row : A) check(row);\n\
    \        for (int i = 0; i < n; ++i) {\n            Row x(n,F(0));\n         \
    \   for (int t = 0; t < n; ++t) x[t] = L[t][i];\n            update(x,times(R,A[i]));\n\
    \        }\n    }\n    int rank() const { return r; }\n    F determinant() const\
    \ { return r == n ? factor : F(0); }\n    void add(int i, int j, F delta) {\n\
    \        check(i);\n        check(j);\n        if (delta == F(0)) return;\n  \
    \      Row x(n,F(0)), y(n,F(0));\n        for (int t = 0; t < n; ++t) {\n    \
    \        x[t] = L[t][i]*delta;\n            y[t] = R[t][j];\n        }\n     \
    \   update(x,y);\n    }\n    void add_outer(const Row& u, const Row& v) {\n  \
    \      check(u);\n        check(v);\n        update(times(L,u),times(R,v));\n\
    \    }\n    std::optional<Row> solve(const Row& b) const {\n        check(b);\n\
    \        const auto y = times(L,b);\n        if (nonzero(y,r) != n) return std::nullopt;\n\
    \        Row x(n,F(0));\n        for (int i = 0; i < r; ++i) subtract(x,R[i],F(0)-y[i]);\n\
    \        return x;\n    }\n    std::optional<Row> kernel_vector() const {\n  \
    \      if (r == n) return std::nullopt;\n        return R[r];\n    }\n    std::optional<F>\
    \ inverse_entry(int i, int j) const {\n        check(i);\n        check(j);\n\
    \        if (r != n) return std::nullopt;\n        F value(0);\n        for (int\
    \ t = 0; t < n; ++t) value = value+R[t][i]*L[t][j];\n        return value;\n \
    \   }\n};\n} // namespace eez::fast\n#line 2 \"tests/rank_one_matrix.cpp\"\n#include\
    \ <cassert>\n#include <random>\n\nusing eez::fast::RankOneMatrix;\n\ntemplate<int\
    \ P>\nstruct Mint {\n    int x;\n    explicit Mint(int a) : x((a%P+P)%P) {}\n\
    \    Mint operator+(Mint b) const {return Mint(x+b.x);}\n    Mint operator-(Mint\
    \ b) const {return Mint(x-b.x);}\n    Mint operator*(Mint b) const {return Mint(x*b.x);}\n\
    \    bool operator==(const Mint&) const = default;\n    Mint inv() const {\n \
    \       assert(x);\n        for(int i=1;i<P;++i) if(x*i%P==1) return Mint(i);\n\
    \        assert(false);\n        return Mint(0);\n    }\n};\n\ntemplate<class\
    \ F>\nstd::pair<int,F> eliminate(std::vector<std::vector<F>> a) {\n    const int\
    \ n=a.size(), m=n?a.front().size():0;\n    int r=0;\n    F det(1);\n    for(int\
    \ j=0;j<m && r<n;++j) {\n        int i=r;\n        while(i<n && a[i][j]==F(0))++i;\n\
    \        if(i==n)continue;\n        if(i!=r){std::swap(a[i],a[r]);det=F(0)-det;}\n\
    \        const F pivot=a[r][j], inv=pivot.inv();\n        det=det*pivot;\n   \
    \     for(int i=r+1;i<n;++i) {\n            const F factor=a[i][j]*inv;\n    \
    \        for(int k=j;k<m;++k)a[i][k]=a[i][k]-factor*a[r][k];\n        }\n    \
    \    ++r;\n    }\n    return {r,r==n?det:F(0)};\n}\n\ntemplate<class F>\nstd::vector<F>\
    \ times(const std::vector<std::vector<F>>& a, const std::vector<F>& u) {\n   \
    \ std::vector<F> result(a.size(),F(0));\n    for(std::size_t i=0;i<a.size();++i)\n\
    \        for(std::size_t j=0;j<u.size();++j)\n            result[i]=result[i]+a[i][j]*u[j];\n\
    \    return result;\n}\n\ntemplate<int P>\nvoid check() {\n    using F=Mint<P>;\n\
    \    using M=RankOneMatrix<F>;\n    using Row=typename M::Row;\n    using Matrix=typename\
    \ M::Matrix;\n    std::mt19937 rng(536812+P);\n    M empty(0);\n    assert(empty.rank()==0\
    \ && empty.determinant()==F(1) && !empty.kernel_vector());\n    assert(empty.solve({})==Row());\n\
    \n    for(int trial=0;trial<360;++trial) {\n        const int n=1+rng()%8;\n \
    \       Matrix a(n,Row(n,F(0)));\n        if(trial%3==0) for(auto& row:a) for(auto&\
    \ x:row)x=F(rng()%P);\n        M dyn(a);\n        for(int t=0;t<36;++t) {\n  \
    \          auto [rank,det]=eliminate(a);\n            assert(dyn.rank()==rank\
    \ && dyn.determinant()==det);\n            const auto kernel=dyn.kernel_vector();\n\
    \            const Row zero(n,F(0));\n            assert(kernel.has_value()==(rank<n));\n\
    \            if(kernel)assert(*kernel!=zero && times(a,*kernel)==zero);\n\n  \
    \          Row b(n,F(0));\n            if(t%2==0)for(auto& x:b)x=F(rng()%P);\n\
    \            else {\n                Row u(n,F(0));\n                for(auto&\
    \ x:u)x=F(rng()%P);\n                b=times(a,u);\n            }\n          \
    \  Matrix augmented=a;\n            for(int i=0;i<n;++i)augmented[i].push_back(b[i]);\n\
    \            const auto x=dyn.solve(b);\n            assert(x.has_value()==(eliminate(augmented).first==rank));\n\
    \            if(x)assert(times(a,*x)==b);\n\n            const int col=rng()%n;\n\
    \            if(rank==n) {\n                Row inv_column;\n                for(int\
    \ i=0;i<n;++i)inv_column.push_back(*dyn.inverse_entry(i,col));\n             \
    \   Row unit(n,F(0));\n                unit[col]=F(1);\n                assert(times(a,inv_column)==unit);\n\
    \            } else assert(!dyn.inverse_entry(0,col));\n\n            if(t%3==0)\
    \ {\n                Row u(n,F(0)),v(n,F(0));\n                for(auto& x:u)x=F(rng()%P);\n\
    \                for(auto& x:v)x=F(rng()%P);\n                dyn.add_outer(u,v);\n\
    \                for(int i=0;i<n;++i)for(int j=0;j<n;++j)a[i][j]=a[i][j]+u[i]*v[j];\n\
    \            } else {\n                const int i=rng()%n,j=rng()%n;\n      \
    \          const F d(rng()%P);\n                a[i][j]=a[i][j]+d;\n         \
    \       dyn.add(i,j,d);\n            }\n        }\n    }\n\n    M singular(3);\n\
    \    for (int i=0;i<3;++i) singular.add(i,i,F(1));\n    for (int t=0;t<30;++t)\
    \ {\n        const int i=t%3;\n        singular.add(i,i,F(-1));\n        assert(singular.rank()==2\
    \ && singular.determinant()==F(0));\n        singular.add(i,i,F(1));\n       \
    \ assert(singular.rank()==3 && singular.determinant()==F(1));\n    }\n    singular.add_outer(Row{F(0),F(1),F(1)},Row{F(1),F(0),F(-1)});\n\
    \    assert(singular.rank()==2 && !singular.inverse_entry(1,1));\n}\n\nint main()\
    \ {\n    check<2>();\n    check<3>();\n    check<7>();\n    check<13>();\n   \
    \ using F=Mint<5>;\n    using M=RankOneMatrix<F>;\n    M a(1);\n    try { M bad(-1);\
    \ assert(false); } catch(const std::invalid_argument&) {}\n    try { M bad(M::Matrix{{F(1),F(2)}});\
    \ assert(false); } catch(const std::invalid_argument&) {}\n    try { a.add_outer({F(1)},{});\
    \ assert(false); } catch(const std::invalid_argument&) {}\n    try { a.solve({});\
    \ assert(false); } catch(const std::invalid_argument&) {}\n    try { a.add(0,1,F(1));\
    \ assert(false); } catch(const std::out_of_range&) {}\n    try { a.inverse_entry(-1,0);\
    \ assert(false); } catch(const std::out_of_range&) {}\n}\n"
  code: "#include \"../fast/linear-algebra/RankOneMatrix.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing eez::fast::RankOneMatrix;\n\ntemplate<int P>\nstruct\
    \ Mint {\n    int x;\n    explicit Mint(int a) : x((a%P+P)%P) {}\n    Mint operator+(Mint\
    \ b) const {return Mint(x+b.x);}\n    Mint operator-(Mint b) const {return Mint(x-b.x);}\n\
    \    Mint operator*(Mint b) const {return Mint(x*b.x);}\n    bool operator==(const\
    \ Mint&) const = default;\n    Mint inv() const {\n        assert(x);\n      \
    \  for(int i=1;i<P;++i) if(x*i%P==1) return Mint(i);\n        assert(false);\n\
    \        return Mint(0);\n    }\n};\n\ntemplate<class F>\nstd::pair<int,F> eliminate(std::vector<std::vector<F>>\
    \ a) {\n    const int n=a.size(), m=n?a.front().size():0;\n    int r=0;\n    F\
    \ det(1);\n    for(int j=0;j<m && r<n;++j) {\n        int i=r;\n        while(i<n\
    \ && a[i][j]==F(0))++i;\n        if(i==n)continue;\n        if(i!=r){std::swap(a[i],a[r]);det=F(0)-det;}\n\
    \        const F pivot=a[r][j], inv=pivot.inv();\n        det=det*pivot;\n   \
    \     for(int i=r+1;i<n;++i) {\n            const F factor=a[i][j]*inv;\n    \
    \        for(int k=j;k<m;++k)a[i][k]=a[i][k]-factor*a[r][k];\n        }\n    \
    \    ++r;\n    }\n    return {r,r==n?det:F(0)};\n}\n\ntemplate<class F>\nstd::vector<F>\
    \ times(const std::vector<std::vector<F>>& a, const std::vector<F>& u) {\n   \
    \ std::vector<F> result(a.size(),F(0));\n    for(std::size_t i=0;i<a.size();++i)\n\
    \        for(std::size_t j=0;j<u.size();++j)\n            result[i]=result[i]+a[i][j]*u[j];\n\
    \    return result;\n}\n\ntemplate<int P>\nvoid check() {\n    using F=Mint<P>;\n\
    \    using M=RankOneMatrix<F>;\n    using Row=typename M::Row;\n    using Matrix=typename\
    \ M::Matrix;\n    std::mt19937 rng(536812+P);\n    M empty(0);\n    assert(empty.rank()==0\
    \ && empty.determinant()==F(1) && !empty.kernel_vector());\n    assert(empty.solve({})==Row());\n\
    \n    for(int trial=0;trial<360;++trial) {\n        const int n=1+rng()%8;\n \
    \       Matrix a(n,Row(n,F(0)));\n        if(trial%3==0) for(auto& row:a) for(auto&\
    \ x:row)x=F(rng()%P);\n        M dyn(a);\n        for(int t=0;t<36;++t) {\n  \
    \          auto [rank,det]=eliminate(a);\n            assert(dyn.rank()==rank\
    \ && dyn.determinant()==det);\n            const auto kernel=dyn.kernel_vector();\n\
    \            const Row zero(n,F(0));\n            assert(kernel.has_value()==(rank<n));\n\
    \            if(kernel)assert(*kernel!=zero && times(a,*kernel)==zero);\n\n  \
    \          Row b(n,F(0));\n            if(t%2==0)for(auto& x:b)x=F(rng()%P);\n\
    \            else {\n                Row u(n,F(0));\n                for(auto&\
    \ x:u)x=F(rng()%P);\n                b=times(a,u);\n            }\n          \
    \  Matrix augmented=a;\n            for(int i=0;i<n;++i)augmented[i].push_back(b[i]);\n\
    \            const auto x=dyn.solve(b);\n            assert(x.has_value()==(eliminate(augmented).first==rank));\n\
    \            if(x)assert(times(a,*x)==b);\n\n            const int col=rng()%n;\n\
    \            if(rank==n) {\n                Row inv_column;\n                for(int\
    \ i=0;i<n;++i)inv_column.push_back(*dyn.inverse_entry(i,col));\n             \
    \   Row unit(n,F(0));\n                unit[col]=F(1);\n                assert(times(a,inv_column)==unit);\n\
    \            } else assert(!dyn.inverse_entry(0,col));\n\n            if(t%3==0)\
    \ {\n                Row u(n,F(0)),v(n,F(0));\n                for(auto& x:u)x=F(rng()%P);\n\
    \                for(auto& x:v)x=F(rng()%P);\n                dyn.add_outer(u,v);\n\
    \                for(int i=0;i<n;++i)for(int j=0;j<n;++j)a[i][j]=a[i][j]+u[i]*v[j];\n\
    \            } else {\n                const int i=rng()%n,j=rng()%n;\n      \
    \          const F d(rng()%P);\n                a[i][j]=a[i][j]+d;\n         \
    \       dyn.add(i,j,d);\n            }\n        }\n    }\n\n    M singular(3);\n\
    \    for (int i=0;i<3;++i) singular.add(i,i,F(1));\n    for (int t=0;t<30;++t)\
    \ {\n        const int i=t%3;\n        singular.add(i,i,F(-1));\n        assert(singular.rank()==2\
    \ && singular.determinant()==F(0));\n        singular.add(i,i,F(1));\n       \
    \ assert(singular.rank()==3 && singular.determinant()==F(1));\n    }\n    singular.add_outer(Row{F(0),F(1),F(1)},Row{F(1),F(0),F(-1)});\n\
    \    assert(singular.rank()==2 && !singular.inverse_entry(1,1));\n}\n\nint main()\
    \ {\n    check<2>();\n    check<3>();\n    check<7>();\n    check<13>();\n   \
    \ using F=Mint<5>;\n    using M=RankOneMatrix<F>;\n    M a(1);\n    try { M bad(-1);\
    \ assert(false); } catch(const std::invalid_argument&) {}\n    try { M bad(M::Matrix{{F(1),F(2)}});\
    \ assert(false); } catch(const std::invalid_argument&) {}\n    try { a.add_outer({F(1)},{});\
    \ assert(false); } catch(const std::invalid_argument&) {}\n    try { a.solve({});\
    \ assert(false); } catch(const std::invalid_argument&) {}\n    try { a.add(0,1,F(1));\
    \ assert(false); } catch(const std::out_of_range&) {}\n    try { a.inverse_entry(-1,0);\
    \ assert(false); } catch(const std::out_of_range&) {}\n}\n"
  dependsOn:
  - fast/linear-algebra/RankOneMatrix.hpp
  isVerificationFile: false
  path: tests/rank_one_matrix.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/rank_one_matrix.cpp
layout: document
redirect_from:
- /library/tests/rank_one_matrix.cpp
- /library/tests/rank_one_matrix.cpp.html
title: tests/rank_one_matrix.cpp
---
