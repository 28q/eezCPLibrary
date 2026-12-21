---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CombinationIndex.hpp
    title: "\u56FA\u5B9A\u500B\u6570\u306E\u7D44\u5408\u305B\u306E\u9806\u4F4D\u3068\
      \u9006\u5F15\u304D"
  - icon: ':warning:'
    path: daily/linear-algebra/LowRankFactorization.hpp
    title: "\u4F4E\u30E9\u30F3\u30AF\u5206\u89E3\u3068\u72EC\u7ACB\u306A\u5217"
  - icon: ':warning:'
    path: daily/linear-algebra/PolynomialMatrixDeterminant.hpp
    title: "\u591A\u9805\u5F0F\u884C\u5217\u306E\u884C\u5217\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/SquarefreeCount.hpp
    title: "\u5E73\u65B9\u56E0\u5B50\u3092\u6301\u305F\u306A\u3044\u6574\u6570\u306E\
      \u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/SternBrocotPath.hpp
    title: "Stern\u2013Brocot \u6728\u306E\u5727\u7E2E\u30D1\u30B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/PolynomialMatrixDeterminant.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/PolynomialMatrixDeterminant.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Entry polynomials\
    \ and the determinant have coefficients in ascending order.\ntemplate<class T,class\
    \ Inverse>\nstd::vector<T> polynomial_matrix_determinant(\n    const std::vector<std::vector<std::vector<T>>>&\
    \ a,const T& zero,\n    const T& one,Inverse inv) {\n    const auto n=a.size();\n\
    \    if(!n)return {one};\n    if(n>std::numeric_limits<std::size_t>::max()/n)\n\
    \        throw std::length_error(\"polynomial determinant matrix too large\");\n\
    \    std::vector<std::size_t> rows(n),cols(n);\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(a[i].size()!=n)throw std::invalid_argument(\"polynomial determinant\
    \ needs a square matrix\");\n        for(std::size_t j=0;j<n;++j){\n         \
    \   auto count=a[i][j].size();\n            while(count&&a[i][j][count-1]==zero)--count;\n\
    \            rows[i]=std::max(rows[i],count);\n            cols[j]=std::max(cols[j],count);\n\
    \        }\n    }\n    if(std::find(rows.begin(),rows.end(),0)!=rows.end()||\n\
    \       std::find(cols.begin(),cols.end(),0)!=cols.end())return {};\n    const\
    \ auto bound=[](const auto& lens){\n        std::size_t s=0;\n        for(auto\
    \ k:lens){\n            if(k-1>=std::numeric_limits<std::size_t>::max()-s)\n \
    \               throw std::length_error(\"polynomial determinant degree overflow\"\
    );\n            s+=k-1;\n        }\n        return s;\n    };\n    const auto\
    \ d=std::min(bound(rows),bound(cols));\n    std::vector<T> sample(d+1,zero),inv_integer(d+1,zero),\
    \ work(n*n,zero);\n    T point=zero;\n    for(std::size_t k=0;k<=d;++k,point=point+one){\n\
    \        if(k){\n            if(point==zero)throw std::invalid_argument(\"determinant\
    \ interpolation nodes repeat\");\n            inv_integer[k]=inv(point);\n   \
    \     }\n        for(std::size_t i=0;i<n;++i)\n            for(std::size_t j=0;j<n;++j){\n\
    \                T s=zero;\n                for(auto t=a[i][j].size();t-- >0;)s=s*point+a[i][j][t];\n\
    \                work[i*n+j]=s;\n            }\n        T determinant=one;\n \
    \       for(std::size_t j=0;j<n;++j){\n            auto i=j;\n            while(i<n&&work[i*n+j]==zero)++i;\n\
    \            if(i==n){determinant=zero;break;}\n            if(i!=j){\n      \
    \          for(auto c=j;c<n;++c)std::swap(work[j*n+c],work[i*n+c]);\n        \
    \        determinant=zero-determinant;\n            }\n            const auto\
    \ pivot=work[j*n+j];\n            determinant=determinant*pivot;\n           \
    \ if(j+1==n)break;\n            const T r=inv(pivot);\n            for(auto row=j+1;row<n;++row){\n\
    \                const T t=work[row*n+j]*r;\n                if(t==zero)continue;\n\
    \                for(auto c=j+1;c<n;++c)work[row*n+c]=work[row*n+c]-t*work[j*n+c];\n\
    \            }\n        }\n        sample[k]=determinant;\n    }\n    // Newton\
    \ forward basis: binom(x,k+1)=binom(x,k)*(x-k)/(k+1).\n    std::vector<T> out(d+1,zero),basis{one};\n\
    \    T k_ring=zero;\n    for(std::size_t k=0;k<=d;++k,k_ring=k_ring+one){\n  \
    \      for(std::size_t i=0;i<=k;++i)out[i]=out[i]+sample[0]*basis[i];\n      \
    \  if(k==d)break;\n        for(std::size_t i=0;i<d-k;++i)sample[i]=sample[i+1]-sample[i];\n\
    \        basis.push_back(zero);\n        for(std::size_t i=basis.size();i-- >0;)\n\
    \            basis[i]=((i?basis[i-1]:zero)-k_ring*basis[i])*inv_integer[k+1];\n\
    \    }\n    while(!out.empty()&&out.back()==zero)out.pop_back();\n    return out;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/linear-algebra/LowRankFactorization.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LowRankFactorization.hpp.html\n\
    #line 7 \"daily/linear-algebra/LowRankFactorization.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct LowRankFactorization {\n    std::vector<std::size_t>\
    \ columns; // Independent original column indices.\n    std::vector<std::vector<T>>\
    \ left,right; // A=left*right.\n};\n\ntemplate<class T,class Inverse>\nLowRankFactorization<T>\
    \ low_rank_factorization(\n    const std::vector<std::vector<T>>& a,std::size_t\
    \ columns,\n    const T& zero,const T& one,Inverse inv) {\n    const auto rows=a.size();\n\
    \    for(const auto& row:a)if(row.size()!=columns)throw std::invalid_argument(\"\
    low-rank matrix shape\");\n    LowRankFactorization<T> out;\n    out.left.resize(rows);\n\
    \    std::vector<std::vector<T>> basis(rows),repr(rows);\n    std::vector<T> v(rows,zero);\n\
    \    for(std::size_t j=0;j<columns;++j){\n        for(std::size_t i=0;i<rows;++i)v[i]=a[i][j];\n\
    \        std::vector<T> coefficients(out.columns.size(),zero);\n        std::size_t\
    \ k=0;\n        for(;k<rows;++k){\n            if(v[k]==zero)continue;\n     \
    \       if(basis[k].empty())break;\n            const T scale=v[k];\n        \
    \    for(auto i=k;i<rows;++i)v[i]=v[i]-scale*basis[k][i];\n            for(std::size_t\
    \ i=0;i<repr[k].size();++i)\n                coefficients[i]=coefficients[i]+scale*repr[k][i];\n\
    \        }\n        if(k==rows){\n            for(std::size_t i=0;i<coefficients.size();++i)out.right[i][j]=coefficients[i];\n\
    \            continue;\n        }\n        const T z=inv(v[k]);\n        basis[k].assign(rows,zero);\n\
    \        for(auto i=k;i<rows;++i)basis[k][i]=z*v[i];\n        repr[k]=std::move(coefficients);\n\
    \        for(auto& x:repr[k])x=zero-z*x;\n        repr[k].push_back(z);\n    \
    \    out.columns.push_back(j);\n        out.right.emplace_back(columns,zero)[j]=one;\n\
    \        for(std::size_t i=0;i<rows;++i)out.left[i].push_back(a[i][j]);\n    }\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/math/SquarefreeCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/SquarefreeCount.hpp.html\n\
    #line 2 \"daily/math/IntegerKthRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\
    \n#include <bit>\n#include <cstdint>\n#line 7 \"daily/math/IntegerKthRoot.hpp\"\
    \n\nnamespace eez::daily {\n\ninline constexpr std::uint64_t integer_kth_root(std::uint64_t\
    \ x, unsigned k) {\n    if (!k) throw std::invalid_argument(\"zero root exponent\"\
    );\n    if (k == 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n\
    \    if (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n   \
    \     std::uint64_t p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n     \
    \       if (p > x / a) return false;\n            p *= a;\n        }\n       \
    \ return true;\n    };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits\
    \ - 1) / k + 1);\n    while (hi - lo > 1) {\n        const auto m = lo + (hi -\
    \ lo) / 2;\n        (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  //\
    \ namespace eez::daily\n#line 8 \"daily/math/SquarefreeCount.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Count positive squarefree integers up to n, with O(n^(2/5))\
    \ dense storage.\ninline std::uint64_t squarefree_count(std::uint64_t n) {\n \
    \   using U=std::uint64_t;\n    using I=std::int64_t;\n    if(n>1'000'000'000'000'000'000ULL)throw\
    \ std::out_of_range(\"squarefree count limit\");\n    if(!n)return 0;\n    const\
    \ U groups=integer_kth_root(n,5),limit=integer_kth_root(n/groups,2);\n    std::vector<std::int8_t>\
    \ mu(limit+1,-2);\n    std::vector<std::uint32_t> primes;\n    mu[1]=1;\n    for(U\
    \ i=2;i<=limit;++i){\n        if(mu[i]==-2){mu[i]=-1;primes.push_back(static_cast<std::uint32_t>(i));}\n\
    \        for(U p:primes){\n            if(p>limit/i)break;\n            if(i%p==0){mu[i*p]=0;break;}\n\
    \            mu[i*p]=-mu[i];\n        }\n    }\n    std::vector<std::int32_t>\
    \ prefix(limit+1);\n    I ans=0;\n    for(U i=1;i<=limit;++i){\n        prefix[i]=prefix[i-1]+mu[i];\n\
    \        if(mu[i])ans+=I(mu[i])*I(n/(i*i));\n    }\n    std::vector<I> tail(groups);\n\
    \    for(U i=groups;i-- >1;){\n        const U x=integer_kth_root(n/i,2);\n  \
    \      I m=1;\n        for(U j=2;j<=x;){\n            const U q=x/j,r=x/q;\n \
    \           // floor(x_i/j) = x_(i*j*j); this index is below groups\n        \
    \    // exactly when we need a value beyond the precomputed prefix.\n        \
    \    m-=I(r-j+1)*(q<=limit?prefix[q]:tail[i*j*j]);\n            j=r+1;\n     \
    \   }\n        tail[i]=m;\n        ans+=m-prefix[limit];\n    }\n    return U(ans);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/SternBrocotPath.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/SternBrocotPath.hpp.html\n#line\
    \ 7 \"daily/math/SternBrocotPath.hpp\"\n#include <optional>\n#include <span>\n\
    #line 12 \"daily/math/SternBrocotPath.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ SternBrocotFraction {\n    std::uint64_t numerator,denominator;\n    friend\
    \ bool operator==(const SternBrocotFraction&,const SternBrocotFraction&)=default;\n\
    };\nstruct SternBrocotRun {\n    bool right;\n    std::uint64_t count;\n    friend\
    \ bool operator==(const SternBrocotRun&,const SternBrocotRun&)=default;\n};\n\n\
    inline std::vector<SternBrocotRun> stern_brocot_encode(std::uint64_t a,std::uint64_t\
    \ b) {\n    if(!a||!b)throw std::invalid_argument(\"Stern-Brocot needs positive\
    \ numerator and denominator\");\n    std::vector<SternBrocotRun> path;\n    while(a!=b){\n\
    \        if(a>b){const auto t=(a-1)/b;path.push_back({true,t});a-=t*b;}\n    \
    \    else {const auto t=(b-1)/a;path.push_back({false,t});b-=t*a;}\n    }\n  \
    \  return path;\n}\n\nnamespace stern_brocot_detail {\ninline void validate(std::span<const\
    \ SternBrocotRun> path) {\n    for(std::size_t i=0;i<path.size();++i)\n      \
    \  if(!path[i].count||(i&&path[i-1].right==path[i].right))\n            throw\
    \ std::invalid_argument(\"noncanonical Stern-Brocot path\");\n}\ninline std::uint64_t\
    \ mul_add(std::uint64_t into,std::uint64_t src,std::uint64_t count) {\n    if(src&&count>(std::numeric_limits<std::uint64_t>::max()-into)/src)\n\
    \        throw std::overflow_error(\"Stern-Brocot fraction exceeds uint64_t\"\
    );\n    return into+src*count;\n}\n}\n\ninline std::pair<SternBrocotFraction,SternBrocotFraction>\
    \ stern_brocot_bounds(\n    std::span<const SternBrocotRun> path) {\n    stern_brocot_detail::validate(path);\n\
    \    SternBrocotFraction low{0,1},high{1,0};\n    for(const auto [right,k]:path){\n\
    \        auto& into=right?low:high;\n        const auto src=right?high:low;\n\
    \        into.numerator=stern_brocot_detail::mul_add(into.numerator,src.numerator,k);\n\
    \        into.denominator=stern_brocot_detail::mul_add(into.denominator,src.denominator,k);\n\
    \    }\n    return {low,high};\n}\ninline SternBrocotFraction stern_brocot_decode(std::span<const\
    \ SternBrocotRun> path) {\n    const auto [low,high]=stern_brocot_bounds(path);\n\
    \    return {stern_brocot_detail::mul_add(low.numerator,high.numerator,1),\n \
    \           stern_brocot_detail::mul_add(low.denominator,high.denominator,1)};\n\
    }\ninline std::vector<SternBrocotRun> stern_brocot_common_prefix(\n    std::span<const\
    \ SternBrocotRun> a,std::span<const SternBrocotRun> b) {\n    stern_brocot_detail::validate(a);stern_brocot_detail::validate(b);\n\
    \    std::vector<SternBrocotRun> out;\n    for(std::size_t i=0;i<std::min(a.size(),b.size())&&a[i].right==b[i].right;++i){\n\
    \        out.push_back({a[i].right,std::min(a[i].count,b[i].count)});\n      \
    \  if(a[i].count!=b[i].count)break;\n    }\n    return out;\n}\ninline std::optional<std::vector<SternBrocotRun>>\
    \ stern_brocot_ancestor_path(\n    std::span<const SternBrocotRun> path,std::uint64_t\
    \ depth) {\n    stern_brocot_detail::validate(path);\n    std::vector<SternBrocotRun>\
    \ out;\n    for(const auto [right,k]:path){\n        if(!depth)break;\n      \
    \  const auto used=std::min(depth,k);\n        out.push_back({right,used});\n\
    \        depth-=used;\n    }\n    if(depth)return std::nullopt;\n    return out;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CombinationIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationIndex.hpp.html\n\
    #line 7 \"daily/algorithm/CombinationIndex.hpp\"\n#include <numeric>\n#line 12\
    \ \"daily/algorithm/CombinationIndex.hpp\"\n\nnamespace eez::daily {\n\ninline\
    \ std::optional<std::uint64_t> bounded_binomial_count(\n    std::uint64_t n,std::uint64_t\
    \ k,std::uint64_t cap=std::numeric_limits<std::uint64_t>::max()) {\n    using\
    \ U=std::uint64_t;\n    if(k>n)return U{0};\n    if(!cap)return std::nullopt;\n\
    \    k=std::min(k,n-k);\n    U v=1;\n    for(U i=1;i<=k;++i){\n        const U\
    \ top=n-k+i,g=std::gcd(top,i);\n        // After common factors are removed, validity\
    \ of the binomial recurrence\n        // implies that i/g divides the previous\
    \ coefficient exactly.\n        v/=i/g;\n        if(v>cap/(top/g))return std::nullopt;\n\
    \        v*=top/g;\n    }\n    return v;\n}\n\ninline std::optional<std::uint64_t>\
    \ colex_combination_rank(\n    std::uint64_t n,std::span<const std::uint64_t>\
    \ a) {\n    using U=std::uint64_t;\n    U rank=0;\n    bool overflow=false;\n\
    \    for(std::size_t i=0;i<a.size();++i){\n        if(a[i]>=n||(i&&a[i-1]>=a[i]))throw\
    \ std::invalid_argument(\"combination must be sorted and distinct\");\n      \
    \  if(overflow)continue;\n        const auto term=bounded_binomial_count(a[i],i+1,std::numeric_limits<U>::max()-rank);\n\
    \        if(!term)overflow=true;\n        else rank+=*term;\n    }\n    return\
    \ overflow?std::nullopt:std::optional<U>(rank);\n}\ninline std::optional<std::vector<std::uint64_t>>\
    \ colex_combination_unrank(\n    std::uint64_t n,std::uint64_t k,std::uint64_t\
    \ rank) {\n    using U=std::uint64_t;\n    if(bounded_binomial_count(n,k,rank))return\
    \ std::nullopt;\n    if(k>std::vector<U>().max_size())throw std::length_error(\"\
    combination output too large\");\n    std::vector<U> ans(static_cast<std::size_t>(k));\n\
    \    for(U i=k;i>0;--i){\n        U l=i-1,r=n-1;\n        while(l<r){\n      \
    \      const U mid=l+(r-l+1)/2;\n            if(bounded_binomial_count(mid,i,rank))l=mid;\n\
    \            else r=mid-1;\n        }\n        rank-=*bounded_binomial_count(l,i,rank);\n\
    \        ans[i-1]=l;\n        n=l;\n    }\n    return ans;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 9 \"tests/daily_polynomial_and_count_indices.cpp\"\
    \n#include <cassert>\n#line 13 \"tests/daily_polynomial_and_count_indices.cpp\"\
    \n#include <random>\n#include <string>\n#line 16 \"tests/daily_polynomial_and_count_indices.cpp\"\
    \n\nusing namespace eez::daily;\nusing F=ModInt<101>;\nusing P=std::vector<F>;\n\
    using U=std::uint64_t;\n\nP mul(const P& a,const P& b) {\n    if(a.empty()||b.empty())return\
    \ {};\n    P ans(a.size()+b.size()-1);\n    for(std::size_t i=0;i<a.size();++i)\n\
    \        for(std::size_t j=0;j<b.size();++j)ans[i+j]+=a[i]*b[j];\n    return ans;\n\
    }\nP brute_det(const std::vector<std::vector<P>>& a) {\n    std::vector<unsigned>\
    \ p(a.size());\n    std::iota(p.begin(),p.end(),0);\n    P ans;\n    do{\n   \
    \     P v{1};unsigned parity=0;\n        for(std::size_t i=0;i<a.size();++i){\n\
    \            v=mul(v,a[i][p[i]]);\n            for(std::size_t j=0;j<i;++j)parity^=p[j]>p[i];\n\
    \        }\n        if(ans.size()<v.size())ans.resize(v.size());\n        for(std::size_t\
    \ j=0;j<v.size();++j)ans[j]+=parity?-v[j]:v[j];\n    }while(std::next_permutation(p.begin(),p.end()));\n\
    \    while(!ans.empty()&&ans.back()==F{0})ans.pop_back();\n    return ans;\n}\n\
    void determinants(std::mt19937_64& rng) {\n    for(unsigned t=0;t<2200;++t){\n\
    \        const auto n=rng()%6;\n        std::vector<std::vector<P>> a(n,std::vector<P>(n));\n\
    \        for(auto& row:a)for(auto& p:row){\n            p.resize(rng()%6);\n \
    \           for(auto& v:p)v=rng()%101;\n        }\n        if(n>=2&&t%7==0)a[1]=a[0];\n\
    \        auto d=polynomial_matrix_determinant(a,F{0},F{1},[](F x){return x.inv();});\n\
    \        assert(d==brute_det(a));\n    }\n}\n\nvoid low_rank(std::mt19937_64&\
    \ rng) {\n    for(unsigned t=0;t<1700;++t){\n        const auto n=rng()%6,m=rng()%6;\n\
    \        const unsigned r=t%6;\n        std::vector<std::vector<F>> a(n,std::vector<F>(m));\n\
    \        for(auto& row:a)for(auto& x:row)x=rng()%101;\n        if(r<std::min(n,m)){\n\
    \            std::vector<std::vector<F>> u(n,std::vector<F>(r)),v(r,std::vector<F>(m));\n\
    \            for(auto& row:u)for(auto& x:row)x=rng()%11;\n            for(auto&\
    \ row:v)for(auto& x:row)x=rng()%11;\n            for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ j=0;j<m;++j){\n                a[i][j]=0;\n                for(std::size_t k=0;k<r;++k)a[i][j]+=u[i][k]*v[k][j];\n\
    \            }\n        }\n        const auto f=low_rank_factorization(a,m,F{0},F{1},[](F\
    \ x){return x.inv();});\n        const auto rank=f.columns.size();\n        assert(f.left.size()==n&&f.right.size()==rank&&std::is_sorted(f.columns.begin(),f.columns.end()));\n\
    \        for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<m;++j){\n         \
    \   F x{0};\n            for(std::size_t k=0;k<rank;++k)x+=f.left[i][k]*f.right[k][j];\n\
    \            assert(x==a[i][j]);\n        }\n        for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ k=0;k<rank;++k)\n            assert(f.left[i][k]==a[i][f.columns[k]]);\n   \
    \     bool independent=!rank;\n        for(unsigned mask=0;mask<(1u<<n);++mask)if(std::popcount(mask)==int(rank)){\n\
    \            std::vector<std::vector<P>> b;\n            for(std::size_t i=0;i<n;++i)if((mask>>i)&1){\n\
    \                auto& z=b.emplace_back();\n                for(std::size_t j=0;j<rank;++j)z.push_back(P{f.left[i][j]});\n\
    \            }\n            if(!brute_det(b).empty())independent=true;\n     \
    \   }\n        assert(independent);\n    }\n}\n\nvoid squarefree(std::mt19937_64&\
    \ rng){\n    const U n=2'000'000;\n    std::vector<bool> sieve(n+1,true);\n  \
    \  for(U p=2;p*p<=n;++p)for(U j=p*p;j<=n;j+=p*p)sieve[j]=false;\n    std::vector<U>\
    \ pref(n+1);\n    for(U i=1;i<=n;++i)pref[i]=pref[i-1]+sieve[i];\n    for(unsigned\
    \ i=0;i<1300;++i){auto x=rng()%(n+1);assert(squarefree_count(x)==pref[x]);}\n\
    \    for(U i=0;i<1750;++i)assert(squarefree_count(i)==pref[i]);\n    const U n2=100'000'000'000ULL;\n\
    \    // Standard direct Mobius inversion oracle, independent of the Mertens cache.\n\
    \    std::vector<int> sign(316228,1);\n    std::vector<bool> composite(sign.size());\n\
    \    for(std::size_t i=2;i<sign.size();++i)if(!composite[i]){\n        for(std::size_t\
    \ j=i;j<sign.size();j+=i){sign[j]=-sign[j];composite[j]=true;}\n        if(i<=(sign.size()-1)/i)for(std::size_t\
    \ j=i*i;j<sign.size();j+=i*i)sign[j]=0;\n    }\n    std::int64_t answer=0;\n \
    \   for(U i=1;i*i<=n2;++i)answer+=std::int64_t(sign[i])*std::int64_t(n2/(i*i));\n\
    \    assert(squarefree_count(n2)==U(answer));\n}\n\nstd::string expanded(std::span<const\
    \ SternBrocotRun> p) {\n    std::string s;\n    for(auto e:p)s.append(e.count,e.right?'R':'L');\n\
    \    return s;\n}\nstd::pair<SternBrocotFraction,SternBrocotFraction> brute_interval(const\
    \ std::string& s) {\n    SternBrocotFraction l{0,1},r{1,0};\n    for(char c:s){\n\
    \        SternBrocotFraction next{l.numerator+r.numerator,l.denominator+r.denominator};\n\
    \        (c=='R'?l:r)=next;\n    }\n    return {l,r};\n}\nvoid stern(std::mt19937_64&\
    \ rng) {\n    for(unsigned t=0;t<5200;++t){\n        std::string a,b;\n      \
    \  for(unsigned n=rng()%14;n;--n)a.push_back(rng()%2?'L':'R');\n        for(unsigned\
    \ n=rng()%14;n;--n)b.push_back(rng()%2?'L':'R');\n        const auto [l,r]=brute_interval(a);\n\
    \        auto p=stern_brocot_encode(l.numerator+r.numerator,l.denominator+r.denominator);\n\
    \        assert(expanded(p)==a&&stern_brocot_bounds(p)==brute_interval(a));\n\
    \        const auto f=stern_brocot_decode(p);\n        assert(f.numerator==l.numerator+r.numerator&&f.denominator==l.denominator+r.denominator);\n\
    \        const auto [lb,rb]=brute_interval(b);\n        auto q=stern_brocot_encode(lb.numerator+rb.numerator,lb.denominator+rb.denominator);\n\
    \        auto marks=std::mismatch(a.begin(),a.end(),b.begin(),b.end());\n    \
    \    assert(expanded(stern_brocot_common_prefix(p,q))==std::string(a.begin(),marks.first));\n\
    \        for(std::size_t k=0;k<=a.size();++k) assert(expanded(*stern_brocot_ancestor_path(p,k))==a.substr(0,k));\n\
    \        assert(!stern_brocot_ancestor_path(p,a.size()+1));\n    }\n    const\
    \ U max=std::numeric_limits<U>::max();\n    const auto p=stern_brocot_encode(max,1);\n\
    \    assert((stern_brocot_decode(p)==SternBrocotFraction{max,1}));\n    assert((stern_brocot_decode(stern_brocot_encode(1,max))==SternBrocotFraction{1,max}));\n\
    \    const std::vector<SternBrocotRun> bad{SternBrocotRun{true,max}};\n    bool\
    \ caught=false;\n    try{stern_brocot_decode(bad);}catch(const std::overflow_error&){caught=true;}\n\
    \    assert(caught);\n}\nvoid combinations() {\n    for(unsigned n=0;n<=14;++n){\n\
    \        std::vector<U> counts(n+1);\n        for(unsigned mask=0;mask<(1u<<n);++mask){\n\
    \            std::vector<U> a;\n            for(unsigned i=0;i<n;++i)if((mask>>i)&1)a.push_back(i);\n\
    \            auto& next=counts[a.size()];\n            assert(colex_combination_rank(n,a)==next);\n\
    \            assert(colex_combination_unrank(n,a.size(),next)==a);\n         \
    \   ++next;\n        }\n        for(unsigned k=0;k<=n;++k){\n            assert(bounded_binomial_count(n,k)==counts[k]);\n\
    \            assert(!colex_combination_unrank(n,k,counts[k]));\n        }\n  \
    \  }\n    const U max=std::numeric_limits<U>::max();\n    assert(bounded_binomial_count(max,1)==max);\n\
    \    assert(!bounded_binomial_count(max,2));\n    assert(!bounded_binomial_count(max,max-4));\n\
    \    assert(bounded_binomial_count(66,33)==7219428434016265740ULL);\n    assert(!bounded_binomial_count(68,34));\n\
    \    const auto a=colex_combination_unrank(max,22,max);\n    assert(a&&colex_combination_rank(max,*a)==max);\n\
    }\nint main() {\n    std::mt19937_64 rng(500202);\n    determinants(rng);low_rank(rng);squarefree(rng);stern(rng);combinations();\n\
    }\n"
  code: "#include \"../daily/linear-algebra/PolynomialMatrixDeterminant.hpp\"\n#include\
    \ \"../daily/linear-algebra/LowRankFactorization.hpp\"\n#include \"../daily/math/SquarefreeCount.hpp\"\
    \n#include \"../daily/math/SternBrocotPath.hpp\"\n#include \"../daily/algorithm/CombinationIndex.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <bit>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <string>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using F=ModInt<101>;\nusing P=std::vector<F>;\nusing U=std::uint64_t;\n\nP mul(const\
    \ P& a,const P& b) {\n    if(a.empty()||b.empty())return {};\n    P ans(a.size()+b.size()-1);\n\
    \    for(std::size_t i=0;i<a.size();++i)\n        for(std::size_t j=0;j<b.size();++j)ans[i+j]+=a[i]*b[j];\n\
    \    return ans;\n}\nP brute_det(const std::vector<std::vector<P>>& a) {\n   \
    \ std::vector<unsigned> p(a.size());\n    std::iota(p.begin(),p.end(),0);\n  \
    \  P ans;\n    do{\n        P v{1};unsigned parity=0;\n        for(std::size_t\
    \ i=0;i<a.size();++i){\n            v=mul(v,a[i][p[i]]);\n            for(std::size_t\
    \ j=0;j<i;++j)parity^=p[j]>p[i];\n        }\n        if(ans.size()<v.size())ans.resize(v.size());\n\
    \        for(std::size_t j=0;j<v.size();++j)ans[j]+=parity?-v[j]:v[j];\n    }while(std::next_permutation(p.begin(),p.end()));\n\
    \    while(!ans.empty()&&ans.back()==F{0})ans.pop_back();\n    return ans;\n}\n\
    void determinants(std::mt19937_64& rng) {\n    for(unsigned t=0;t<2200;++t){\n\
    \        const auto n=rng()%6;\n        std::vector<std::vector<P>> a(n,std::vector<P>(n));\n\
    \        for(auto& row:a)for(auto& p:row){\n            p.resize(rng()%6);\n \
    \           for(auto& v:p)v=rng()%101;\n        }\n        if(n>=2&&t%7==0)a[1]=a[0];\n\
    \        auto d=polynomial_matrix_determinant(a,F{0},F{1},[](F x){return x.inv();});\n\
    \        assert(d==brute_det(a));\n    }\n}\n\nvoid low_rank(std::mt19937_64&\
    \ rng) {\n    for(unsigned t=0;t<1700;++t){\n        const auto n=rng()%6,m=rng()%6;\n\
    \        const unsigned r=t%6;\n        std::vector<std::vector<F>> a(n,std::vector<F>(m));\n\
    \        for(auto& row:a)for(auto& x:row)x=rng()%101;\n        if(r<std::min(n,m)){\n\
    \            std::vector<std::vector<F>> u(n,std::vector<F>(r)),v(r,std::vector<F>(m));\n\
    \            for(auto& row:u)for(auto& x:row)x=rng()%11;\n            for(auto&\
    \ row:v)for(auto& x:row)x=rng()%11;\n            for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ j=0;j<m;++j){\n                a[i][j]=0;\n                for(std::size_t k=0;k<r;++k)a[i][j]+=u[i][k]*v[k][j];\n\
    \            }\n        }\n        const auto f=low_rank_factorization(a,m,F{0},F{1},[](F\
    \ x){return x.inv();});\n        const auto rank=f.columns.size();\n        assert(f.left.size()==n&&f.right.size()==rank&&std::is_sorted(f.columns.begin(),f.columns.end()));\n\
    \        for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<m;++j){\n         \
    \   F x{0};\n            for(std::size_t k=0;k<rank;++k)x+=f.left[i][k]*f.right[k][j];\n\
    \            assert(x==a[i][j]);\n        }\n        for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ k=0;k<rank;++k)\n            assert(f.left[i][k]==a[i][f.columns[k]]);\n   \
    \     bool independent=!rank;\n        for(unsigned mask=0;mask<(1u<<n);++mask)if(std::popcount(mask)==int(rank)){\n\
    \            std::vector<std::vector<P>> b;\n            for(std::size_t i=0;i<n;++i)if((mask>>i)&1){\n\
    \                auto& z=b.emplace_back();\n                for(std::size_t j=0;j<rank;++j)z.push_back(P{f.left[i][j]});\n\
    \            }\n            if(!brute_det(b).empty())independent=true;\n     \
    \   }\n        assert(independent);\n    }\n}\n\nvoid squarefree(std::mt19937_64&\
    \ rng){\n    const U n=2'000'000;\n    std::vector<bool> sieve(n+1,true);\n  \
    \  for(U p=2;p*p<=n;++p)for(U j=p*p;j<=n;j+=p*p)sieve[j]=false;\n    std::vector<U>\
    \ pref(n+1);\n    for(U i=1;i<=n;++i)pref[i]=pref[i-1]+sieve[i];\n    for(unsigned\
    \ i=0;i<1300;++i){auto x=rng()%(n+1);assert(squarefree_count(x)==pref[x]);}\n\
    \    for(U i=0;i<1750;++i)assert(squarefree_count(i)==pref[i]);\n    const U n2=100'000'000'000ULL;\n\
    \    // Standard direct Mobius inversion oracle, independent of the Mertens cache.\n\
    \    std::vector<int> sign(316228,1);\n    std::vector<bool> composite(sign.size());\n\
    \    for(std::size_t i=2;i<sign.size();++i)if(!composite[i]){\n        for(std::size_t\
    \ j=i;j<sign.size();j+=i){sign[j]=-sign[j];composite[j]=true;}\n        if(i<=(sign.size()-1)/i)for(std::size_t\
    \ j=i*i;j<sign.size();j+=i*i)sign[j]=0;\n    }\n    std::int64_t answer=0;\n \
    \   for(U i=1;i*i<=n2;++i)answer+=std::int64_t(sign[i])*std::int64_t(n2/(i*i));\n\
    \    assert(squarefree_count(n2)==U(answer));\n}\n\nstd::string expanded(std::span<const\
    \ SternBrocotRun> p) {\n    std::string s;\n    for(auto e:p)s.append(e.count,e.right?'R':'L');\n\
    \    return s;\n}\nstd::pair<SternBrocotFraction,SternBrocotFraction> brute_interval(const\
    \ std::string& s) {\n    SternBrocotFraction l{0,1},r{1,0};\n    for(char c:s){\n\
    \        SternBrocotFraction next{l.numerator+r.numerator,l.denominator+r.denominator};\n\
    \        (c=='R'?l:r)=next;\n    }\n    return {l,r};\n}\nvoid stern(std::mt19937_64&\
    \ rng) {\n    for(unsigned t=0;t<5200;++t){\n        std::string a,b;\n      \
    \  for(unsigned n=rng()%14;n;--n)a.push_back(rng()%2?'L':'R');\n        for(unsigned\
    \ n=rng()%14;n;--n)b.push_back(rng()%2?'L':'R');\n        const auto [l,r]=brute_interval(a);\n\
    \        auto p=stern_brocot_encode(l.numerator+r.numerator,l.denominator+r.denominator);\n\
    \        assert(expanded(p)==a&&stern_brocot_bounds(p)==brute_interval(a));\n\
    \        const auto f=stern_brocot_decode(p);\n        assert(f.numerator==l.numerator+r.numerator&&f.denominator==l.denominator+r.denominator);\n\
    \        const auto [lb,rb]=brute_interval(b);\n        auto q=stern_brocot_encode(lb.numerator+rb.numerator,lb.denominator+rb.denominator);\n\
    \        auto marks=std::mismatch(a.begin(),a.end(),b.begin(),b.end());\n    \
    \    assert(expanded(stern_brocot_common_prefix(p,q))==std::string(a.begin(),marks.first));\n\
    \        for(std::size_t k=0;k<=a.size();++k) assert(expanded(*stern_brocot_ancestor_path(p,k))==a.substr(0,k));\n\
    \        assert(!stern_brocot_ancestor_path(p,a.size()+1));\n    }\n    const\
    \ U max=std::numeric_limits<U>::max();\n    const auto p=stern_brocot_encode(max,1);\n\
    \    assert((stern_brocot_decode(p)==SternBrocotFraction{max,1}));\n    assert((stern_brocot_decode(stern_brocot_encode(1,max))==SternBrocotFraction{1,max}));\n\
    \    const std::vector<SternBrocotRun> bad{SternBrocotRun{true,max}};\n    bool\
    \ caught=false;\n    try{stern_brocot_decode(bad);}catch(const std::overflow_error&){caught=true;}\n\
    \    assert(caught);\n}\nvoid combinations() {\n    for(unsigned n=0;n<=14;++n){\n\
    \        std::vector<U> counts(n+1);\n        for(unsigned mask=0;mask<(1u<<n);++mask){\n\
    \            std::vector<U> a;\n            for(unsigned i=0;i<n;++i)if((mask>>i)&1)a.push_back(i);\n\
    \            auto& next=counts[a.size()];\n            assert(colex_combination_rank(n,a)==next);\n\
    \            assert(colex_combination_unrank(n,a.size(),next)==a);\n         \
    \   ++next;\n        }\n        for(unsigned k=0;k<=n;++k){\n            assert(bounded_binomial_count(n,k)==counts[k]);\n\
    \            assert(!colex_combination_unrank(n,k,counts[k]));\n        }\n  \
    \  }\n    const U max=std::numeric_limits<U>::max();\n    assert(bounded_binomial_count(max,1)==max);\n\
    \    assert(!bounded_binomial_count(max,2));\n    assert(!bounded_binomial_count(max,max-4));\n\
    \    assert(bounded_binomial_count(66,33)==7219428434016265740ULL);\n    assert(!bounded_binomial_count(68,34));\n\
    \    const auto a=colex_combination_unrank(max,22,max);\n    assert(a&&colex_combination_rank(max,*a)==max);\n\
    }\nint main() {\n    std::mt19937_64 rng(500202);\n    determinants(rng);low_rank(rng);squarefree(rng);stern(rng);combinations();\n\
    }\n"
  dependsOn:
  - daily/linear-algebra/PolynomialMatrixDeterminant.hpp
  - daily/linear-algebra/LowRankFactorization.hpp
  - daily/math/SquarefreeCount.hpp
  - daily/math/IntegerKthRoot.hpp
  - daily/math/SternBrocotPath.hpp
  - daily/algorithm/CombinationIndex.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_polynomial_and_count_indices.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_polynomial_and_count_indices.cpp
layout: document
redirect_from:
- /library/tests/daily_polynomial_and_count_indices.cpp
- /library/tests/daily_polynomial_and_count_indices.cpp.html
title: tests/daily_polynomial_and_count_indices.cpp
---
