---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/fps/PolynomialPseudoDivision.hpp
    title: "\u591A\u9805\u5F0F\u306E\u64EC\u9664\u7B97"
  - icon: ':warning:'
    path: daily/fps/PolynomialResultant.hpp
    title: "\u591A\u9805\u5F0F\u306E\u7D42\u7D50\u5F0F"
  - icon: ':warning:'
    path: daily/linear-algebra/SparseMatrix.hpp
    title: "\u758E\u884C\u5217\u306E\u5727\u7E2E\u3068\u30D9\u30AF\u30C8\u30EB\u7A4D"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/QuotientIntervals.hpp
    title: "\u6574\u6570\u9664\u7B97\u306E\u5546\u304C\u4E00\u5B9A\u306A\u533A\u9593"
  - icon: ':warning:'
    path: daily/math/RationalReconstruction.hpp
    title: "\u5270\u4F59\u304B\u3089\u306E\u6709\u7406\u6570\u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/RationalReconstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalReconstruction.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct ReconstructedFraction {\n    std::int64_t numerator;\n\
    \    std::uint64_t denominator;\n};\n\n// Unique reduced a/b with |a|<=A, 1<=b<=B\
    \ and a == residue*b (mod m).\n// Requires 2*A*B < m, and 1<=m<=INT64_MAX.\ninline\
    \ std::optional<ReconstructedFraction> reconstruct_rational(\n    std::uint64_t\
    \ residue, std::uint64_t m, std::uint64_t A, std::uint64_t B) {\n    using U =\
    \ std::uint64_t;\n    using I = std::int64_t;\n    if (!m || m > U(INT64_MAX)\
    \ || !B || A > (m-1)/2/B)\n        throw std::invalid_argument(\"rational reconstruction\
    \ requires 2*A*B < m\");\n    U old=m, r=residue%m;\n    I previous=0, t=1;\n\
    \    while (r>A) {\n        const U q=old/r;\n        const U remainder=old%r;\n\
    \        // Coefficients alternate signs and their magnitudes grow to at most\
    \ m.\n        const I next=previous-I(q)*t;\n        old=r; r=remainder;\n   \
    \     previous=t; t=next;\n    }\n    const U b=t<0 ? U(-t) : U(t);\n    if (!b\
    \ || b>B || std::gcd(r,b)!=1) return std::nullopt;\n    return ReconstructedFraction{t<0\
    \ ? -I(r) : I(r), b};\n}\n\n} // namespace eez::daily\n#line 2 \"daily/math/QuotientIntervals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/QuotientIntervals.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/math/QuotientIntervals.hpp\"\n#include <limits>\n\
    #line 7 \"daily/math/QuotientIntervals.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ QuotientInterval {\n    std::uint64_t first, last, quotient; // Closed interval.\n\
    };\n\ntemplate<class Visit>\nvoid for_each_quotient_interval(std::uint64_t n,\
    \ std::uint64_t first,\n                                 std::uint64_t last, Visit\
    \ visit, bool reverse=false) {\n    using U=std::uint64_t;\n    if (!first) throw\
    \ std::invalid_argument(\"quotient intervals need positive denominators\");\n\
    \    if (first>last) return;\n    if (reverse) {\n        for (U r=last;;) {\n\
    \            const U q=n/r;\n            const U start = q == std::numeric_limits<U>::max()\
    \ ? 1 : n/(q+1)+1;\n            const U l=std::max(first,start);\n           \
    \ visit(QuotientInterval{l,r,q});\n            if (l==first) break;\n        \
    \    r=l-1;\n        }\n    } else {\n        for (U l=first;;) {\n          \
    \  const U q=n/l;\n            const U r=q ? std::min(last,n/q) : last;\n    \
    \        visit(QuotientInterval{l,r,q});\n            if (r==last) break;\n  \
    \          l=r+1;\n        }\n    }\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/linear-algebra/SparseMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SparseMatrix.hpp.html\n\
    #line 4 \"daily/linear-algebra/SparseMatrix.hpp\"\n#include <cstddef>\n#line 7\
    \ \"daily/linear-algebra/SparseMatrix.hpp\"\n#include <tuple>\n#include <span>\n\
    #line 10 \"daily/linear-algebra/SparseMatrix.hpp\"\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass SparseMatrix\
    \ {\npublic:\n    struct Entry { std::size_t row, col; T value; };\n    struct\
    \ Cell { std::size_t col; T value; };\nprivate:\n    std::size_t cols_;\n    std::vector<std::size_t>\
    \ offsets_;\n    std::vector<Cell> cells_;\n    static std::size_t offset_count(std::size_t\
    \ rows) {\n        if(rows==std::numeric_limits<std::size_t>::max())\n       \
    \     throw std::length_error(\"CSR row offsets overflow\");\n        return rows+1;\n\
    \    }\n    SparseMatrix(std::size_t rows,std::size_t cols)\n        : cols_(cols),offsets_(offset_count(rows))\
    \ {}\npublic:\n    // Duplicate coordinates are folded in input order; explicit\
    \ zeros may remain.\n    template<class Add>\n    SparseMatrix(std::size_t rows,std::size_t\
    \ cols,std::vector<Entry> entries,Add add)\n        : SparseMatrix(rows,cols)\
    \ {\n        for(const auto& e:entries)\n            if(e.row>=rows||e.col>=cols)\
    \ throw std::out_of_range(\"CSR entry\");\n        std::vector<std::size_t> order(entries.size());\n\
    \        std::iota(order.begin(),order.end(),std::size_t{0});\n        std::sort(order.begin(),order.end(),[&](std::size_t\
    \ i,std::size_t j){\n            return std::tuple{entries[i].row,entries[i].col,i}<\n\
    \                   std::tuple{entries[j].row,entries[j].col,j};\n        });\n\
    \        std::size_t i=0;\n        for(std::size_t r=0;r<rows;++r){\n        \
    \    while(i<order.size()&&entries[order[i]].row==r){\n                auto& e=entries[order[i]];\n\
    \                auto j=i+1;\n                while(j<order.size()&&entries[order[j]].row==r&&entries[order[j]].col==e.col){\n\
    \                    e.value=add(e.value,entries[order[j]].value);\n         \
    \           ++j;\n                }\n                cells_.push_back({e.col,std::move(e.value)});\n\
    \                i=j;\n            }\n            offsets_[r+1]=cells_.size();\n\
    \        }\n    }\n    std::size_t rows() const { return offsets_.size()-1; }\n\
    \    std::size_t cols() const { return cols_; }\n    std::size_t stored() const\
    \ { return cells_.size(); }\n    std::span<const Cell> row(std::size_t r) const\
    \ {\n        if(r>=rows()) throw std::out_of_range(\"CSR row\");\n        return\
    \ std::span<const Cell>(cells_).subspan(offsets_[r],offsets_[r+1]-offsets_[r]);\n\
    \    }\n    SparseMatrix transpose() const {\n        SparseMatrix t(cols_,rows());\n\
    \        for(const auto& cell:cells_) ++t.offsets_[cell.col+1];\n        for(std::size_t\
    \ i=1;i<t.offsets_.size();++i) t.offsets_[i]+=t.offsets_[i-1];\n        auto next=t.offsets_;\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> permutation(cells_.size());\n\
    \        for(std::size_t i=0;i<rows();++i)\n            for(std::size_t k=offsets_[i];k<offsets_[i+1];++k)\n\
    \                permutation[next[cells_[k].col]++]={i,k};\n        t.cells_.reserve(cells_.size());\n\
    \        for(const auto& [i,k]:permutation) t.cells_.push_back({i,cells_[k].value});\n\
    \        return t;\n    }\n    template<class Add,class Mul>\n    std::vector<T>\
    \ multiply(std::span<const T> x,const T& zero,Add add,Mul mul) const {\n     \
    \   if(x.size()!=cols_) throw std::invalid_argument(\"CSR vector shape\");\n \
    \       std::vector<T> result(rows(),zero);\n        for(std::size_t i=0;i<rows();++i)\n\
    \            for(const auto& [j,v]:row(i)) result[i]=add(result[i],mul(v,x[j]));\n\
    \        return result;\n    }\n    template<class Add,class Mul>\n    std::vector<T>\
    \ left_multiply(std::span<const T> x,const T& zero,Add add,Mul mul) const {\n\
    \        if(x.size()!=rows()) throw std::invalid_argument(\"CSR vector shape\"\
    );\n        std::vector<T> result(cols_,zero);\n        for(std::size_t i=0;i<rows();++i)\n\
    \            for(const auto& [j,v]:row(i)) result[j]=add(result[j],mul(x[i],v));\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/fps/PolynomialPseudoDivision.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPseudoDivision.hpp.html\n\
    #line 7 \"daily/fps/PolynomialPseudoDivision.hpp\"\n\nnamespace eez::daily {\n\
    \ntemplate<class T>\nstruct PolynomialPseudoDivision {\n    T scale;\n    std::vector<T>\
    \ quotient, remainder;\n};\n\n// Computes scale*A = B*quotient + remainder without\
    \ dividing by lead(B).\n// Coefficients ascend, trailing zero coefficients are\
    \ removed.\ntemplate<class T>\nPolynomialPseudoDivision<T> polynomial_pseudo_divide(\n\
    \    std::vector<T> a,std::vector<T> b,const T& zero,const T& one) {\n    const\
    \ auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero) p.pop_back(); };\n\
    \    trim(a); trim(b);\n    if(b.empty()) throw std::invalid_argument(\"zero polynomial\
    \ divisor\");\n    if(a.size()<b.size()) return {one,{},std::move(a)};\n    const\
    \ auto count=a.size()-b.size()+1;\n    const T lead=b.back();\n    T scale=one;\n\
    \    std::vector<T> q(count,zero);\n    for(std::size_t i=count;i-- >0;){\n  \
    \      const T c=a.back();\n        scale=scale*lead;\n        for(std::size_t\
    \ j=i+1;j<count;++j) q[j]=q[j]*lead;\n        q[i]=c;\n        for(auto& x:a)\
    \ x=x*lead;\n        for(std::size_t j=0;j<b.size();++j) a[i+j]=a[i+j]-c*b[j];\n\
    \        a.pop_back();\n    }\n    trim(q); trim(a);\n    return {scale,std::move(q),std::move(a)};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/fps/PolynomialResultant.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/PolynomialResultant.hpp.html\n\
    #line 6 \"daily/fps/PolynomialResultant.hpp\"\n\nnamespace eez::daily {\n\n//\
    \ Sylvester resultant over an exact field, using classical Euclidean reductions.\n\
    // Zero input polynomial gives zero. Nonzero constants against constants give\
    \ one.\ntemplate<class T,class Inverse>\nT polynomial_resultant(std::vector<T>\
    \ a,std::vector<T> b,const T& zero,\n                        const T& one,Inverse\
    \ inverse) {\n    const auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero)\
    \ p.pop_back(); };\n    const auto power=[&](T x,std::size_t k){\n        T result=one;\n\
    \        while(k) {\n            if(k&1) result=result*x;\n            k>>=1;\n\
    \            if(k) x=x*x;\n        }\n        return result;\n    };\n    trim(a);\
    \ trim(b);\n    if(a.empty()||b.empty()) return zero;\n    T result=one;\n   \
    \ if(a.size()<b.size()){\n        if((a.size()%2==0)&&(b.size()%2==0)) result=zero-result;\n\
    \        a.swap(b);\n    }\n    while (b.size()>1) {\n        const auto m=a.size()-1,n=b.size()-1;\n\
    \        const T lead=b.back(), z=inverse(lead);\n        for(std::size_t k=m-n+1;k--\
    \ >0;){\n            const T c=a[k+n]*z;\n            for(std::size_t j=0;j<n;++j)\
    \ a[k+j]=a[k+j]-c*b[j];\n            a.pop_back();\n        }\n        trim(a);\n\
    \        if(a.empty()) return zero;\n        if((m&1)&&(n&1)) result=zero-result;\n\
    \        result=result*power(lead,m-(a.size()-1));\n        a.swap(b);\n    }\n\
    \    return result*power(b[0],a.size()-1);\n}\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 8 \"tests/daily_sparse_and_polynomial.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 13 \"tests/daily_sparse_and_polynomial.cpp\"\
    \n#include <random>\n#line 15 \"tests/daily_sparse_and_polynomial.cpp\"\n\nusing\
    \ namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\nvoid\
    \ fractions() {\n    for(I m=1;m<=75;++m) for(I A=0;A<=8;++A) for(I B=1;B<=9;++B)\
    \ if(2*A*B<m) {\n        for(I r=0;r<m;++r) {\n            auto x=reconstruct_rational(r,m,A,B);\n\
    \            bool found=false;\n            for(I a=-A;a<=A;++a) for(I b=1;b<=B;++b)\n\
    \                if(std::gcd(a,b)==1&&(a-r*b)%m==0) {\n                    assert(!found);\n\
    \                    found=true;\n                    assert(x&&x->numerator==a&&x->denominator==U(b));\n\
    \                }\n            assert(x.has_value()==found);\n        }\n   \
    \ }\n    constexpr U m=std::numeric_limits<I>::max(), b=2'000'000'001;\n    auto\
    \ inv=modular_inverse(I(b),I(m));\n    assert(inv);\n    auto x=reconstruct_rational(m-U(*inv),m,2,b);\n\
    \    assert(x&&x->numerator==-1&&x->denominator==b);\n    auto y=reconstruct_rational(m-1,m,1,1);\n\
    \    assert(y&&y->numerator==-1&&y->denominator==1);\n    assert(!reconstruct_rational(1,m,0,m));\n\
    \    assert(reconstruct_rational(0,1,0,1)->numerator==0);\n}\n\nvoid quotients(std::mt19937_64&\
    \ rng) {\n    auto check=[](U n,U a,U b,bool enumerate){\n        std::vector<QuotientInterval>\
    \ f,r;\n        for_each_quotient_interval(n,a,b,[&](auto s){f.push_back(s);});\n\
    \        for_each_quotient_interval(n,a,b,[&](auto s){r.push_back(s);},true);\n\
    \        assert(f.size()==r.size());\n        std::reverse(r.begin(),r.end());\n\
    \        if(a>b) { assert(f.empty()); return; }\n        assert(!f.empty()&&f.front().first==a&&f.back().last==b);\n\
    \        for (std::size_t i=0;i<f.size();++i) {\n            const auto [u,v,q]=f[i];\n\
    \            assert(u<=v&&q==n/u&&q==n/v);\n            assert(r[i].first==u&&r[i].last==v&&r[i].quotient==q);\n\
    \            if(i) assert(f[i-1].last+1==u&&f[i-1].quotient>q);\n            if(enumerate)\
    \ for(U j=u;;++j){assert(n/j==q);if(j==v)break;}\n        }\n    };\n    for(U\
    \ t=0;t<2500;++t) check(rng()%4000,1+rng()%120,1+rng()%140,true);\n    const U\
    \ max=std::numeric_limits<U>::max();\n    check(max,1,3000,true);check(max,max-3000,max,true);check(0,1,max,false);\n\
    \    check(max-1,max-20,max,true);check(max,16777216,16779022,true);\n}\n\nstruct\
    \ Cell {\n    std::array<int,4> e;\n    explicit Cell(int x):e{x,0,0,x}{}\n  \
    \  explicit Cell(std::array<int,4> a):e(a){}\n    friend bool operator==(const\
    \ Cell&,const Cell&)=default;\n};\nCell add(Cell a,Cell b) {\n    for(unsigned\
    \ i=0;i<4;++i) a.e[i]=(a.e[i]+b.e[i])%7;\n    return a;\n}\nCell mul(Cell a,Cell\
    \ b) {\n    std::array<int,4> t{};\n    for(unsigned i=0;i<2;++i) for(unsigned\
    \ j=0;j<2;++j)\n        for(unsigned k=0;k<2;++k) t[2*i+j]=(t[2*i+j]+a.e[2*i+k]*b.e[2*k+j])%7;\n\
    \    return Cell(t);\n}\nvoid sparse(std::mt19937_64& rng) {\n    const auto gen=[&]\
    \ {return Cell{{int(rng()%7),int(rng()%7),int(rng()%7),int(rng()%7)}};};\n   \
    \ for(unsigned t=0;t<1200;++t) {\n        const unsigned n=rng()%12,m=rng()%12;\n\
    \        std::vector<SparseMatrix<Cell>::Entry> e;\n        std::vector<Cell>\
    \ a(n*m,Cell{0}),x(n,Cell{0}),y(m,Cell{0});\n        for(unsigned k=0;n&&m&&k<50;++k){\n\
    \            unsigned i=rng()%n,j=rng()%m;\n            auto v=gen(); e.push_back({i,j,v});\
    \ a[i*m+j]=add(a[i*m+j],v);\n        }\n        for(auto& v:x)v=gen();\n     \
    \   for(auto& v:y)v=gen();\n        SparseMatrix<Cell> s(n,m,e,add);\n       \
    \ auto trans=s.transpose();\n        assert(trans.rows()==m&&trans.cols()==n&&s.stored()==trans.stored());\n\
    \        std::vector<Cell> l(m,Cell{0}),r(n,Cell{0}),rev(m,Cell{0});\n       \
    \ for(unsigned i=0;i<n;++i) for(unsigned j=0;j<m;++j){\n            l[j]=add(l[j],mul(x[i],a[i*m+j]));\n\
    \            r[i]=add(r[i],mul(a[i*m+j],y[j]));\n            rev[j]=add(rev[j],mul(a[i*m+j],x[i]));\n\
    \        }\n        assert(s.multiply(y,Cell{0},add,mul)==r);\n        assert(s.left_multiply(x,Cell{0},add,mul)==l);\n\
    \        assert(trans.multiply(x,Cell{0},add,mul)==rev);\n    }\n}\ntemplate<class\
    \ T>\nvoid trim(std::vector<T>& a) {while(!a.empty()&&a.back()==T{0}) a.pop_back();}\n\
    \nvoid pseudo(std::mt19937_64& rng) {\n    using Z=ModInt<8>;\n    for(unsigned\
    \ t=0;t<2500;++t){\n        std::vector<Z> a(rng()%35),b(1+rng()%35);\n      \
    \  for(auto& v:a)v=rng()%8;\n        for(auto& v:b)v=rng()%8;\n        trim(a);trim(b);\n\
    \        if(b.empty()) b={2};\n        auto p=polynomial_pseudo_divide(a,b,Z{0},Z{1});\n\
    \        assert(p.remainder.size()<b.size());\n        const auto k=a.size()>=b.size()\
    \ ? a.size()-b.size()+1 : 0;\n        assert(p.scale==b.back().pow(k));\n    \
    \    auto check=p.remainder;\n        if(!p.quotient.empty()){\n            check.resize(p.quotient.size()+b.size()-1);\n\
    \            for(unsigned i=0;i<p.quotient.size();++i) for(unsigned j=0;j<b.size();++j)\n\
    \                check[i+j]+=p.quotient[i]*b[j];\n        }\n        for(auto&\
    \ v:a)v*=p.scale;\n        trim(a);trim(check);assert(a==check);\n    }\n}\n\n\
    using F=ModInt<101>;\nF brute_res(const std::vector<F>& a,const std::vector<F>&\
    \ b) {\n    if(a.empty()||b.empty()) return 0;\n    const auto m=a.size()-1,n=b.size()-1,d=m+n;\n\
    \    std::vector<F> mat(d*d,0);\n    for(std::size_t i=0;i<n;++i)\n        for(std::size_t\
    \ j=0;j<=m;++j) mat[i*d+i+j]=a[m-j];\n    for(std::size_t i=0;i<m;++i)\n     \
    \   for(std::size_t j=0;j<=n;++j) mat[(i+n)*d+i+j]=b[n-j];\n    std::vector<std::size_t>\
    \ p(d);\n    std::iota(p.begin(),p.end(),0);\n    F det=0;\n    do {\n       \
    \ F term=1;unsigned parity=0;\n        for(std::size_t i=0;i<d;++i){\n       \
    \     term*=mat[i*d+p[i]];\n            for(std::size_t j=0;j<i;++j) parity^=p[j]>p[i];\n\
    \            if(term==F{0}) break;\n        }\n        det+=parity ? -term : term;\n\
    \    } while(std::next_permutation(p.begin(),p.end()));\n    return det;\n}\n\
    void resultant(std::mt19937_64& rng) {\n    for(unsigned t=0;t<2000;++t) {\n \
    \       std::vector<F> a(rng()%5),b(rng()%5);\n        for(auto& v:a) v=rng()%8;\n\
    \        for(auto& v:b) v=rng()%8;\n        trim(a);trim(b);\n        assert(polynomial_resultant(a,b,F{0},F{1},[](F\
    \ x){return x.inv();})==brute_res(a,b));\n    }\n    assert(polynomial_resultant(std::vector<F>{-7,1},std::vector<F>{-7,1},F{0},F{1},\n\
    \                               [](F x){return x.inv();})==F{0});\n}\nint main()\
    \ {\n    std::mt19937_64 rng(20020261219ULL);\n    fractions();quotients(rng);sparse(rng);pseudo(rng);resultant(rng);\n\
    }\n"
  code: "#include \"../daily/math/RationalReconstruction.hpp\"\n#include \"../daily/math/QuotientIntervals.hpp\"\
    \n#include \"../daily/linear-algebra/SparseMatrix.hpp\"\n#include \"../daily/fps/PolynomialPseudoDivision.hpp\"\
    \n#include \"../daily/fps/PolynomialResultant.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n#include <vector>\n\n\
    using namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\n\
    void fractions() {\n    for(I m=1;m<=75;++m) for(I A=0;A<=8;++A) for(I B=1;B<=9;++B)\
    \ if(2*A*B<m) {\n        for(I r=0;r<m;++r) {\n            auto x=reconstruct_rational(r,m,A,B);\n\
    \            bool found=false;\n            for(I a=-A;a<=A;++a) for(I b=1;b<=B;++b)\n\
    \                if(std::gcd(a,b)==1&&(a-r*b)%m==0) {\n                    assert(!found);\n\
    \                    found=true;\n                    assert(x&&x->numerator==a&&x->denominator==U(b));\n\
    \                }\n            assert(x.has_value()==found);\n        }\n   \
    \ }\n    constexpr U m=std::numeric_limits<I>::max(), b=2'000'000'001;\n    auto\
    \ inv=modular_inverse(I(b),I(m));\n    assert(inv);\n    auto x=reconstruct_rational(m-U(*inv),m,2,b);\n\
    \    assert(x&&x->numerator==-1&&x->denominator==b);\n    auto y=reconstruct_rational(m-1,m,1,1);\n\
    \    assert(y&&y->numerator==-1&&y->denominator==1);\n    assert(!reconstruct_rational(1,m,0,m));\n\
    \    assert(reconstruct_rational(0,1,0,1)->numerator==0);\n}\n\nvoid quotients(std::mt19937_64&\
    \ rng) {\n    auto check=[](U n,U a,U b,bool enumerate){\n        std::vector<QuotientInterval>\
    \ f,r;\n        for_each_quotient_interval(n,a,b,[&](auto s){f.push_back(s);});\n\
    \        for_each_quotient_interval(n,a,b,[&](auto s){r.push_back(s);},true);\n\
    \        assert(f.size()==r.size());\n        std::reverse(r.begin(),r.end());\n\
    \        if(a>b) { assert(f.empty()); return; }\n        assert(!f.empty()&&f.front().first==a&&f.back().last==b);\n\
    \        for (std::size_t i=0;i<f.size();++i) {\n            const auto [u,v,q]=f[i];\n\
    \            assert(u<=v&&q==n/u&&q==n/v);\n            assert(r[i].first==u&&r[i].last==v&&r[i].quotient==q);\n\
    \            if(i) assert(f[i-1].last+1==u&&f[i-1].quotient>q);\n            if(enumerate)\
    \ for(U j=u;;++j){assert(n/j==q);if(j==v)break;}\n        }\n    };\n    for(U\
    \ t=0;t<2500;++t) check(rng()%4000,1+rng()%120,1+rng()%140,true);\n    const U\
    \ max=std::numeric_limits<U>::max();\n    check(max,1,3000,true);check(max,max-3000,max,true);check(0,1,max,false);\n\
    \    check(max-1,max-20,max,true);check(max,16777216,16779022,true);\n}\n\nstruct\
    \ Cell {\n    std::array<int,4> e;\n    explicit Cell(int x):e{x,0,0,x}{}\n  \
    \  explicit Cell(std::array<int,4> a):e(a){}\n    friend bool operator==(const\
    \ Cell&,const Cell&)=default;\n};\nCell add(Cell a,Cell b) {\n    for(unsigned\
    \ i=0;i<4;++i) a.e[i]=(a.e[i]+b.e[i])%7;\n    return a;\n}\nCell mul(Cell a,Cell\
    \ b) {\n    std::array<int,4> t{};\n    for(unsigned i=0;i<2;++i) for(unsigned\
    \ j=0;j<2;++j)\n        for(unsigned k=0;k<2;++k) t[2*i+j]=(t[2*i+j]+a.e[2*i+k]*b.e[2*k+j])%7;\n\
    \    return Cell(t);\n}\nvoid sparse(std::mt19937_64& rng) {\n    const auto gen=[&]\
    \ {return Cell{{int(rng()%7),int(rng()%7),int(rng()%7),int(rng()%7)}};};\n   \
    \ for(unsigned t=0;t<1200;++t) {\n        const unsigned n=rng()%12,m=rng()%12;\n\
    \        std::vector<SparseMatrix<Cell>::Entry> e;\n        std::vector<Cell>\
    \ a(n*m,Cell{0}),x(n,Cell{0}),y(m,Cell{0});\n        for(unsigned k=0;n&&m&&k<50;++k){\n\
    \            unsigned i=rng()%n,j=rng()%m;\n            auto v=gen(); e.push_back({i,j,v});\
    \ a[i*m+j]=add(a[i*m+j],v);\n        }\n        for(auto& v:x)v=gen();\n     \
    \   for(auto& v:y)v=gen();\n        SparseMatrix<Cell> s(n,m,e,add);\n       \
    \ auto trans=s.transpose();\n        assert(trans.rows()==m&&trans.cols()==n&&s.stored()==trans.stored());\n\
    \        std::vector<Cell> l(m,Cell{0}),r(n,Cell{0}),rev(m,Cell{0});\n       \
    \ for(unsigned i=0;i<n;++i) for(unsigned j=0;j<m;++j){\n            l[j]=add(l[j],mul(x[i],a[i*m+j]));\n\
    \            r[i]=add(r[i],mul(a[i*m+j],y[j]));\n            rev[j]=add(rev[j],mul(a[i*m+j],x[i]));\n\
    \        }\n        assert(s.multiply(y,Cell{0},add,mul)==r);\n        assert(s.left_multiply(x,Cell{0},add,mul)==l);\n\
    \        assert(trans.multiply(x,Cell{0},add,mul)==rev);\n    }\n}\ntemplate<class\
    \ T>\nvoid trim(std::vector<T>& a) {while(!a.empty()&&a.back()==T{0}) a.pop_back();}\n\
    \nvoid pseudo(std::mt19937_64& rng) {\n    using Z=ModInt<8>;\n    for(unsigned\
    \ t=0;t<2500;++t){\n        std::vector<Z> a(rng()%35),b(1+rng()%35);\n      \
    \  for(auto& v:a)v=rng()%8;\n        for(auto& v:b)v=rng()%8;\n        trim(a);trim(b);\n\
    \        if(b.empty()) b={2};\n        auto p=polynomial_pseudo_divide(a,b,Z{0},Z{1});\n\
    \        assert(p.remainder.size()<b.size());\n        const auto k=a.size()>=b.size()\
    \ ? a.size()-b.size()+1 : 0;\n        assert(p.scale==b.back().pow(k));\n    \
    \    auto check=p.remainder;\n        if(!p.quotient.empty()){\n            check.resize(p.quotient.size()+b.size()-1);\n\
    \            for(unsigned i=0;i<p.quotient.size();++i) for(unsigned j=0;j<b.size();++j)\n\
    \                check[i+j]+=p.quotient[i]*b[j];\n        }\n        for(auto&\
    \ v:a)v*=p.scale;\n        trim(a);trim(check);assert(a==check);\n    }\n}\n\n\
    using F=ModInt<101>;\nF brute_res(const std::vector<F>& a,const std::vector<F>&\
    \ b) {\n    if(a.empty()||b.empty()) return 0;\n    const auto m=a.size()-1,n=b.size()-1,d=m+n;\n\
    \    std::vector<F> mat(d*d,0);\n    for(std::size_t i=0;i<n;++i)\n        for(std::size_t\
    \ j=0;j<=m;++j) mat[i*d+i+j]=a[m-j];\n    for(std::size_t i=0;i<m;++i)\n     \
    \   for(std::size_t j=0;j<=n;++j) mat[(i+n)*d+i+j]=b[n-j];\n    std::vector<std::size_t>\
    \ p(d);\n    std::iota(p.begin(),p.end(),0);\n    F det=0;\n    do {\n       \
    \ F term=1;unsigned parity=0;\n        for(std::size_t i=0;i<d;++i){\n       \
    \     term*=mat[i*d+p[i]];\n            for(std::size_t j=0;j<i;++j) parity^=p[j]>p[i];\n\
    \            if(term==F{0}) break;\n        }\n        det+=parity ? -term : term;\n\
    \    } while(std::next_permutation(p.begin(),p.end()));\n    return det;\n}\n\
    void resultant(std::mt19937_64& rng) {\n    for(unsigned t=0;t<2000;++t) {\n \
    \       std::vector<F> a(rng()%5),b(rng()%5);\n        for(auto& v:a) v=rng()%8;\n\
    \        for(auto& v:b) v=rng()%8;\n        trim(a);trim(b);\n        assert(polynomial_resultant(a,b,F{0},F{1},[](F\
    \ x){return x.inv();})==brute_res(a,b));\n    }\n    assert(polynomial_resultant(std::vector<F>{-7,1},std::vector<F>{-7,1},F{0},F{1},\n\
    \                               [](F x){return x.inv();})==F{0});\n}\nint main()\
    \ {\n    std::mt19937_64 rng(20020261219ULL);\n    fractions();quotients(rng);sparse(rng);pseudo(rng);resultant(rng);\n\
    }\n"
  dependsOn:
  - daily/math/RationalReconstruction.hpp
  - daily/math/QuotientIntervals.hpp
  - daily/linear-algebra/SparseMatrix.hpp
  - daily/fps/PolynomialPseudoDivision.hpp
  - daily/fps/PolynomialResultant.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_sparse_and_polynomial.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sparse_and_polynomial.cpp
layout: document
redirect_from:
- /library/tests/daily_sparse_and_polynomial.cpp
- /library/tests/daily_sparse_and_polynomial.cpp.html
title: tests/daily_sparse_and_polynomial.cpp
---
