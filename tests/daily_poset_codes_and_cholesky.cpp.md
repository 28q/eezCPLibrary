---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/CholeskyFactor.hpp
    title: "Cholesky \u5206\u89E3\u3068\u968E\u6570 1 \u66F4\u65B0"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/math/PosetZetaPlan.hpp
    title: "\u534A\u9806\u5E8F\u306E Zeta\u30FBM\xF6bius \u5909\u63DB"
  - icon: ':warning:'
    path: daily/math/UnlabeledTreeCounts.hpp
    title: "\u30E9\u30D9\u30EB\u306A\u3057\u6728\u306E\u9802\u70B9\u6570\u5225\u306E\
      \u500B\u6570"
  - icon: ':warning:'
    path: daily/optimization/LengthLimitedPrefixCode.hpp
    title: "\u9577\u3055\u5236\u9650\u4ED8\u304D\u6700\u9069\u4E8C\u9032\u63A5\u982D\
      \u7B26\u53F7"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/CholeskyFactor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/CholeskyFactor.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass CholeskyFactor\
    \ {\n    using R=long double;\n    std::vector<std::vector<R>> l_;\n\npublic:\n\
    \    // Symmetric positive definite finite matrix. Pivot tolerance is after max-entry\
    \ scaling.\n    explicit CholeskyFactor(const std::vector<std::vector<R>>& a,R\
    \ pivot_tolerance=0) : l_(a.size()) {\n        if(!(pivot_tolerance>=0 && pivot_tolerance<1))\
    \ throw std::invalid_argument(\"invalid Cholesky tolerance\");\n        const\
    \ auto n=a.size();\n        if(!n) return;\n        R scale=0;\n        for(const\
    \ auto& row:a) {\n            if(row.size()!=n) throw std::invalid_argument(\"\
    Cholesky matrix must be square\");\n            for(auto x:row) {\n          \
    \      if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite Cholesky\
    \ matrix\");\n                scale=std::max(scale,std::abs(x));\n           \
    \ }\n        }\n        if(!scale) throw std::domain_error(\"Cholesky matrix must\
    \ be positive definite\");\n        for(std::size_t i=0;i<n;++i) {\n         \
    \   l_[i].resize(i+1);\n            for(std::size_t j=0;j<=i;++j) {\n        \
    \        if(a[i][j]!=a[j][i]) throw std::invalid_argument(\"Cholesky matrix must\
    \ be symmetric\");\n                auto v=a[i][j]/scale;\n                for(std::size_t\
    \ k=0;k<j;++k) v=std::fma(-l_[i][k],l_[j][k],v);\n                if(i==j && !(v>pivot_tolerance))\
    \ throw std::domain_error(\"nonpositive Cholesky pivot\");\n                l_[i][j]=i==j?std::sqrt(v):v/l_[j][j];\n\
    \                if(!std::isfinite(l_[i][j])) throw std::overflow_error(\"Cholesky\
    \ factor overflows\");\n            }\n        }\n        const auto factor=std::sqrt(scale);\n\
    \        for(auto& row:l_) for(auto& v:row) v*=factor;\n        for(std::size_t\
    \ i=0;i<n;++i) if(!(l_[i][i]>0)) throw std::underflow_error(\"Cholesky pivot underflows\"\
    );\n    }\n\n    std::size_t size() const { return l_.size(); }\n    const std::vector<std::vector<R>>&\
    \ lower() const { return l_; }\n\n    R log_determinant() const {\n        R out=0;\n\
    \        for(std::size_t i=0;i<size();++i) out+=2*std::log(l_[i][i]);\n      \
    \  return out;\n    }\n\n    std::vector<R> solve(std::span<const R> rhs) const\
    \ {\n        const auto n=size();\n        if(rhs.size()!=n) throw std::invalid_argument(\"\
    Cholesky RHS length mismatch\");\n        std::vector<R> x(rhs.begin(),rhs.end());\n\
    \        for(auto v:x) if(!std::isfinite(v)) throw std::invalid_argument(\"nonfinite\
    \ Cholesky RHS\");\n        for(std::size_t i=0;i<n;++i) {\n            for(std::size_t\
    \ j=0;j<i;++j) x[i]=std::fma(-l_[i][j],x[j],x[i]);\n            x[i]/=l_[i][i];\n\
    \            if(!std::isfinite(x[i])) throw std::overflow_error(\"Cholesky solution\
    \ overflows\");\n        }\n        for(auto i=n;i-- >0;) {\n            for(auto\
    \ j=i+1;j<n;++j) x[i]=std::fma(-l_[j][i],x[j],x[i]);\n            x[i]/=l_[i][i];\n\
    \            if(!std::isfinite(x[i])) throw std::overflow_error(\"Cholesky solution\
    \ overflows\");\n        }\n        return x;\n    }\n\n    // Apply A +/- vv^T\
    \ in O(n^2). On failed factorization, this object is unchanged.\n    bool rank_one_change(std::span<const\
    \ R> v,bool downdate=false) {\n        const auto n=size();\n        if(v.size()!=n)\
    \ throw std::invalid_argument(\"Cholesky update length mismatch\");\n        std::vector<R>\
    \ x(v.begin(),v.end());\n        for(auto y:x) if(!std::isfinite(y)) throw std::invalid_argument(\"\
    nonfinite Cholesky update\");\n        auto lower=l_;\n        for(std::size_t\
    \ k=0;k<n;++k) {\n            const auto diag=lower[k][k],s=x[k]/diag;\n     \
    \       R c=0,r=0;\n            if(downdate) {\n                const auto t=std::abs(s);\n\
    \                if(!(t<1)) return false;\n                c=std::sqrt((1-t)*(1+t));\n\
    \                r=diag*c;\n            } else {\n                r=std::hypot(diag,x[k]);\n\
    \                c=r/diag;\n            }\n            if(!(r>0 && c>0 && std::isfinite(r)\
    \ && std::isfinite(c))) return false;\n            lower[k][k]=r;\n          \
    \  for(auto i=k+1;i<n;++i) {\n                lower[i][k]=std::fma(downdate?-s:s,x[i],lower[i][k])/c;\n\
    \                x[i]=std::fma(-s,lower[i][k],c*x[i]);\n                if(!std::isfinite(lower[i][k])\
    \ || !std::isfinite(x[i])) return false;\n            }\n        }\n        l_.swap(lower);\n\
    \        return true;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2\
    \ \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\n\
    inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I =\
    \ std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n    if\
    \ (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PosetZetaPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PosetZetaPlan.hpp.html\n#include\
    \ <bit>\n#line 9 \"daily/math/PosetZetaPlan.hpp\"\n\nnamespace eez::daily {\n\n\
    class PosetZetaPlan {\n    using I=std::size_t;\n    using U=std::uint64_t;\n\
    \    std::vector<std::vector<U>> later_;\n\n    template<class Visit>\n    void\
    \ for_each_successor(I i,Visit&& visit) const {\n        for(I k=0;k<later_[i].size();++k)\n\
    \            for(auto w=later_[i][k];w;w&=w-1) visit(64*k+std::countr_zero(w));\n\
    \    }\n\n    template<class T>\n    std::vector<T> copy(std::span<const T> f)\
    \ const {\n        if(f.size()!=later_.size()) throw std::invalid_argument(\"\
    poset value table length mismatch\");\n        return {f.begin(),f.end()};\n \
    \   }\n\npublic:\n    // Input is topologically numbered; edges i -> j require\
    \ i < j.\n    explicit PosetZetaPlan(const std::vector<std::vector<I>>& edges)\n\
    \        : later_(edges.size(),std::vector<U>(edges.size()/64+(edges.size()%64!=0)))\
    \ {\n        const auto n=edges.size();\n        for(auto i=n;i-- >0;) for(auto\
    \ j:edges[i]) {\n            if(j<=i || j>=n) throw std::invalid_argument(\"poset\
    \ edges must be topologically ordered\");\n            later_[i][j/64]|=U{1}<<(j%64);\n\
    \            for(I k=0;k<later_[i].size();++k) later_[i][k]|=later_[j][k];\n \
    \       }\n    }\n\n    bool less(I i,I j) const {\n        if(i>=later_.size()\
    \ || j>=later_.size()) throw std::out_of_range(\"poset element index\");\n   \
    \     return ((later_[i][j/64]>>(j%64))&1)!=0;\n    }\n\n    template<class T>\n\
    \    std::vector<T> lower_zeta(std::span<const T> f) const {\n        auto out=copy(f);\n\
    \        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I j){\
    \ out[j]=out[j]+f[i]; });\n        return out;\n    }\n\n    template<class T>\n\
    \    std::vector<T> lower_mobius(std::span<const T> f) const {\n        auto out=copy(f);\n\
    \        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I j){\
    \ out[j]=out[j]-out[i]; });\n        return out;\n    }\n\n    template<class\
    \ T>\n    std::vector<T> upper_zeta(std::span<const T> f) const {\n        auto\
    \ out=copy(f);\n        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I\
    \ j){ out[i]=out[i]+f[j]; });\n        return out;\n    }\n\n    template<class\
    \ T>\n    std::vector<T> upper_mobius(std::span<const T> f) const {\n        auto\
    \ out=copy(f);\n        for(auto i=out.size();i-- >0;)\n            for_each_successor(i,[&](I\
    \ j){ out[i]=out[i]-out[j]; });\n        return out;\n    }\n};\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/math/UnlabeledTreeCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/UnlabeledTreeCounts.hpp.html\n\
    #line 6 \"daily/math/UnlabeledTreeCounts.hpp\"\n#include <utility>\n#line 8 \"\
    daily/math/UnlabeledTreeCounts.hpp\"\n\nnamespace eez::daily {\ntemplate<class\
    \ T>\nstruct UnlabeledTreeCounts { std::vector<T> rooted,unrooted; };\n\n// Counts\
    \ unlabeled, unordered, nonempty trees by size. Divisions are exact or in a field.\n\
    template<class T>\nUnlabeledTreeCounts<T> unlabeled_tree_counts(std::size_t n)\
    \ {\n    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    tree count table too large\");\n    const auto divide=[](const T& x,const T& d)\
    \ {\n        if(d==T{0}) throw std::domain_error(\"invalid tree count denominator\"\
    );\n        const T q=[&] {\n            if constexpr(requires { d.inv(); }) return\
    \ x*d.inv();\n            else return x/d;\n        }();\n        if(!(q*d==x))\
    \ throw std::domain_error(\"tree count requires exact division\");\n        return\
    \ q;\n    };\n    UnlabeledTreeCounts<T> out{std::vector<T>(n+1,T{0}),std::vector<T>(n+1,T{0})};\n\
    \    if(!n) return out;\n    auto& t=out.rooted;\n    std::vector<T> b(n+1,T{0});\n\
    \    t[1]=T{1};\n    for(std::size_t i=1;i<=n;++i) {\n        if(i>1) {\n    \
    \        T s{0};\n            for(std::size_t k=1;k<i;++k) s=s+b[k]*t[i-k];\n\
    \            t[i]=divide(s,static_cast<T>(i-1));\n        }\n        const auto\
    \ w=static_cast<T>(i)*t[i];\n        for(auto j=i;;j+=i) {\n            b[j]=b[j]+w;\n\
    \            if(n-j<i) break;\n        }\n    }\n    for(std::size_t i=1;i<=n;++i)\
    \ {\n        auto count=t[i];\n        for(std::size_t a=1;a<i-a;++a) count=count-t[a]*t[i-a];\n\
    \        if(i%2==0) {\n            const auto s=t[i/2];\n            count=count-divide(s*(s-T{1}),T{2});\n\
    \        }\n        out.unrooted[i]=count;\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/optimization/LengthLimitedPrefixCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/LengthLimitedPrefixCode.hpp.html\n\
    #line 7 \"daily/optimization/LengthLimitedPrefixCode.hpp\"\n#include <iterator>\n\
    #line 9 \"daily/optimization/LengthLimitedPrefixCode.hpp\"\n#include <numeric>\n\
    #line 13 \"daily/optimization/LengthLimitedPrefixCode.hpp\"\n#include <type_traits>\n\
    #line 15 \"daily/optimization/LengthLimitedPrefixCode.hpp\"\n\nnamespace eez::daily\
    \ {\ntemplate<class T>\nstruct LengthLimitedPrefixCode { std::vector<std::size_t>\
    \ lengths;T weighted_length; };\n\n// Binary package-merge. Returns nullopt when\
    \ the maximum length is infeasible.\ntemplate<class T>\nstd::optional<LengthLimitedPrefixCode<T>>\
    \ length_limited_prefix_code(\n    std::span<const T> weights,std::size_t max_length)\
    \ {\n    using I=std::size_t;\n    const auto n=weights.size();\n    for(const\
    \ auto& w:weights) {\n        if(w<T{0}) throw std::invalid_argument(\"prefix\
    \ code weights must be nonnegative\");\n        if constexpr(std::is_floating_point_v<T>)\n\
    \            if(!std::isfinite(w)) throw std::invalid_argument(\"nonfinite prefix\
    \ code weight\");\n    }\n    LengthLimitedPrefixCode<T> out{std::vector<I>(n,0),T{0}};\n\
    \    if(n<=1) return out;\n    if(max_length<static_cast<I>(std::bit_width(n-1)))\
    \ return std::nullopt;\n    if(n>std::numeric_limits<I>::max()/2) throw std::length_error(\"\
    prefix code alphabet too large\");\n    const auto add=[](const T& a,const T&\
    \ b) {\n        if constexpr(std::is_integral_v<T>)\n            if(a>std::numeric_limits<T>::max()-b)\
    \ throw std::overflow_error(\"prefix code weight overflows\");\n        const\
    \ T x=a+b;\n        if constexpr(std::is_floating_point_v<T>)\n            if(!std::isfinite(x))\
    \ throw std::overflow_error(\"prefix code weight overflows\");\n        return\
    \ x;\n    };\n    struct Node { T weight;I left,right; };\n    std::vector<Node>\
    \ nodes;\n    for(const auto& w:weights) nodes.push_back({w,0,0});\n    std::vector<I>\
    \ leaves(n);\n    std::iota(leaves.begin(),leaves.end(),I{0});\n    const auto\
    \ less=[&](I a,I b) {\n        if(nodes[a].weight<nodes[b].weight) return true;\n\
    \        if(nodes[b].weight<nodes[a].weight) return false;\n        return a<b;\n\
    \    };\n    std::sort(leaves.begin(),leaves.end(),less);\n    auto list=leaves;\n\
    \    const auto depth=std::min(max_length,n-1);\n    for(I d=1;d<depth;++d) {\n\
    \        std::vector<I> packages;\n        packages.reserve(list.size()/2);\n\
    \        for(I i=0;i+1<list.size();i+=2) {\n            const auto a=list[i],b=list[i+1];\n\
    \            packages.push_back(nodes.size());\n            const auto w=add(nodes[a].weight,nodes[b].weight);\n\
    \            nodes.push_back({w,a,b});\n        }\n        list.clear();\n   \
    \     std::merge(leaves.begin(),leaves.end(),packages.begin(),packages.end(),\n\
    \                   std::back_inserter(list),less);\n    }\n    if(list.size()<2*n-2)\
    \ throw std::logic_error(\"incomplete prefix-code package list\");\n    list.resize(2*n-2);\n\
    \    while(!list.empty()) {\n        const auto x=list.back();list.pop_back();\n\
    \        if(x<n) {\n            ++out.lengths[x];\n            out.weighted_length=add(out.weighted_length,weights[x]);\n\
    \        } else {\n            list.push_back(nodes[x].left);list.push_back(nodes[x].right);\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line 6 \"\
    tests/daily_poset_codes_and_cholesky.cpp\"\n\n#line 8 \"tests/daily_poset_codes_and_cholesky.cpp\"\
    \n#include <cassert>\n#line 15 \"tests/daily_poset_codes_and_cholesky.cpp\"\n\
    #include <queue>\n#include <random>\n#include <set>\n#include <string>\n#line\
    \ 20 \"tests/daily_poset_codes_and_cholesky.cpp\"\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nusing I=std::size_t;\nusing R=long double;\nusing V=std::vector<R>;\n\
    using M=std::vector<V>;\n\nint main() {\n    std::mt19937_64 rng(124585);\n  \
    \  for(int it=0;it<1600;++it) {\n        const I n=rng()%10,depth=rng()%8;\n \
    \       std::vector<U> w(n);\n        for(auto& x:w) x=rng()%17;\n        const\
    \ auto got=length_limited_prefix_code<U>(w,depth);\n        auto sorted=w;\n \
    \       std::sort(sorted.rbegin(),sorted.rend());\n        auto want=std::numeric_limits<U>::max();\n\
    \        const auto dfs=[&](auto&& self,I i,I first,U cap,U cost)->void {\n  \
    \          if(i==n) { want=std::min(want,cost);return; }\n            for(I d=first;d<=depth;++d)\
    \ {\n                const auto width=U{1}<<(depth-d);\n                if(width<=cap)\
    \ self(self,i+1,d,cap-width,cost+d*sorted[i]);\n            }\n        };\n  \
    \      if(n<=1) want=0;\n        else dfs(dfs,0,1,U{1}<<depth,0);\n        assert(bool(got)==(want!=std::numeric_limits<U>::max()));\n\
    \        if(got) {\n            assert(got->weighted_length==want);\n        \
    \    U cost=0,used=0;\n            for(I i=0;i<n;++i) {\n                const\
    \ auto d=got->lengths[i];\n                assert(d<=depth && (d>0 || n<=1));\n\
    \                cost+=w[i]*d;used+=U{1}<<(depth-d);\n            }\n        \
    \    assert(cost==want && used<=(U{1}<<depth));\n        }\n    }\n    for(int\
    \ it=0;it<25;++it) {\n        std::vector<U> weights(250);\n        std::priority_queue<U,std::vector<U>,std::greater<U>>\
    \ heap;\n        for(auto& w:weights) { w=rng()%9999;heap.push(w); }\n       \
    \ U huffman=0;\n        while(heap.size()>1) {\n            const U a=heap.top();heap.pop();\n\
    \            const U b=heap.top();heap.pop();\n            heap.push(a+b);huffman+=a+b;\n\
    \        }\n        assert(length_limited_prefix_code<U>(weights,250)->weighted_length==huffman);\n\
    \    }\n\n    for(int it=0;it<750;++it) {\n        const I n=rng()%45;\n     \
    \   using F=ModInt<8>;\n        std::vector<F> f(n),lo(n),up(n);\n        std::vector<std::vector<I>>\
    \ edges(n);\n        std::vector<std::vector<bool>> closure(n,std::vector<bool>(n));\n\
    \        for(I i=0;i<n;++i) {\n            f[i]=F(rng());\n            closure[i][i]=true;\n\
    \            for(I j=i+1;j<n;++j) if(rng()%8==0) {\n                edges[i].push_back(j);\n\
    \                if(rng()%3==0) edges[i].push_back(j);\n                closure[i][j]=true;\n\
    \            }\n        }\n        for(I k=0;k<n;++k) for(I i=0;i<n;++i) for(I\
    \ j=0;j<n;++j)\n            closure[i][j]=closure[i][j] || (closure[i][k] && closure[k][j]);\n\
    \        const PosetZetaPlan plan(edges);\n        for(I i=0;i<n;++i) for(I j=0;j<n;++j)\
    \ {\n            assert(plan.less(i,j)==(i!=j && closure[i][j]));\n          \
    \  if(closure[i][j]) { lo[j]+=f[i];up[i]+=f[j]; }\n        }\n        assert(plan.lower_zeta<F>(f)==lo\
    \ && plan.lower_mobius<F>(lo)==f);\n        assert(plan.upper_zeta<F>(f)==up &&\
    \ plan.upper_mobius<F>(up)==f);\n    }\n    {\n        std::vector<std::vector<I>>\
    \ edges(193);\n        for(I i=0;i+1<edges.size();++i) edges[i].push_back(i+1);\n\
    \        const PosetZetaPlan plan(edges);\n        const auto z=plan.upper_zeta<int>(std::vector<int>(193,1));\n\
    \        for(I i=0;i<193;++i) assert(z[i]==static_cast<int>(193-i));\n    }\n\n\
    \    {\n        const auto counts=unlabeled_tree_counts<U>(22);\n        const\
    \ auto mod=unlabeled_tree_counts<ModInt<101>>(22);\n        for(I i=0;i<=22;++i)\
    \ {\n            assert(mod.rooted[i]==ModInt<101>(counts.rooted[i]));\n     \
    \       assert(mod.unrooted[i]==ModInt<101>(counts.unrooted[i]));\n        }\n\
    \        for(I n=1;n<=7;++n) {\n            U pmax=1;\n            for(I i=2;i<n;++i)\
    \ pmax*=n;\n            std::set<std::string> rooted,unrooted;\n            for(U\
    \ code=0;code<pmax;++code) {\n                std::vector<I> deg(n,1),prufer(n>1?n-2:0);\n\
    \                U q=code;\n                for(auto& v:prufer) { v=q%n;q/=n;++deg[v];\
    \ }\n                std::vector<std::vector<I>> g(n);\n                for(auto\
    \ v:prufer) {\n                    const auto x=static_cast<I>(std::find(deg.begin(),deg.end(),I{1})-deg.begin());\n\
    \                    g[x].push_back(v);g[v].push_back(x);--deg[x];--deg[v];\n\
    \                }\n                if(n>1) {\n                    I a=n,b=n;\n\
    \                    for(I i=0;i<n;++i) if(deg[i]==1) { if(a==n) a=i;else b=i;\
    \ }\n                    assert(a<n && b<n);\n                    g[a].push_back(b);g[b].push_back(a);\n\
    \                }\n                const auto key=[&](auto&& self,I v,I p)->std::string\
    \ {\n                    std::vector<std::string> children;\n                \
    \    for(auto x:g[v]) if(x!=p) children.push_back(self(self,x,v));\n         \
    \           std::sort(children.begin(),children.end());\n                    std::string\
    \ s=\"(\";\n                    for(const auto& x:children) s+=x;\n          \
    \          return s+\")\";\n                };\n                std::string best;\n\
    \                for(I root=0;root<n;++root) {\n                    const auto\
    \ s=key(key,root,n);\n                    rooted.insert(s);\n                \
    \    if(best.empty() || s<best) best=s;\n                }\n                unrooted.insert(best);\n\
    \            }\n            assert(counts.rooted[n]==rooted.size() && counts.unrooted[n]==unrooted.size());\n\
    \        }\n        assert(counts.rooted[10]==719 && counts.unrooted[10]==106);\n\
    \    }\n\n    const auto check=[](const CholeskyFactor& c,const M& a) {\n    \
    \    const auto& l=c.lower();\n        for(I i=0;i<c.size();++i) for(I j=0;j<c.size();++j)\
    \ {\n            R v=0;\n            for(I k=0;k<=std::min(i,j);++k) v+=l[i][k]*l[j][k];\n\
    \            assert(std::abs(v-a[i][j])<1e-10L);\n        }\n    };\n    for(int\
    \ it=0;it<700;++it) {\n        const I n=1+rng()%15;\n        M z(n,V(n)),a=z;\n\
    \        V rhs(n),v(n),x(n);\n        for(auto& row:z) for(auto& z0:row) z0=static_cast<int>(rng()%9)-4;\n\
    \        for(I i=0;i<n;++i) {\n            x[i]=static_cast<int>(rng()%17)-8;\n\
    \            v[i]=static_cast<int>(rng()%13)-6;\n            for(I j=0;j<n;++j)\
    \ a[i][j]=std::inner_product(z[i].begin(),z[i].end(),z[j].begin(),R(i==j?n:0));\n\
    \        }\n        CholeskyFactor c(a);\n        check(c,a);\n        for(I i=0;i<n;++i)\
    \ rhs[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),R(0));\n       \
    \ const auto s=c.solve(rhs);\n        for(I i=0;i<n;++i) assert(std::abs(x[i]-s[i])<1e-11L);\n\
    \        auto update=a;\n        for(I i=0;i<n;++i) for(I j=0;j<n;++j) update[i][j]+=v[i]*v[j];\n\
    \        assert(c.rank_one_change(v));check(c,update);\n        assert(c.rank_one_change(v,true));check(c,a);\n\
    \        const auto before=c.lower();\n        for(I i=0;i<n;++i) v[i]=2*before[i][0];\n\
    \        assert(!c.rank_one_change(v,true) && c.lower()==before);\n    }\n   \
    \ {\n        const CholeskyFactor c({ {4,0},{0,9} });\n        assert(std::abs(c.log_determinant()-std::log(36.0L))<1e-15L);\n\
    \        bool reject=false;\n        try { (void)CholeskyFactor({ {1,2},{2,1}\
    \ }); }\n        catch(const std::domain_error&) { reject=true; }\n        assert(reject);\n\
    \    }\n}\n"
  code: "#include \"../daily/linear-algebra/CholeskyFactor.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include \"../daily/math/PosetZetaPlan.hpp\"\n#include \"../daily/math/UnlabeledTreeCounts.hpp\"\
    \n#include \"../daily/optimization/LengthLimitedPrefixCode.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <queue>\n\
    #include <random>\n#include <set>\n#include <string>\n#include <vector>\n\nusing\
    \ namespace eez::daily;\nusing U=std::uint64_t;\nusing I=std::size_t;\nusing R=long\
    \ double;\nusing V=std::vector<R>;\nusing M=std::vector<V>;\n\nint main() {\n\
    \    std::mt19937_64 rng(124585);\n    for(int it=0;it<1600;++it) {\n        const\
    \ I n=rng()%10,depth=rng()%8;\n        std::vector<U> w(n);\n        for(auto&\
    \ x:w) x=rng()%17;\n        const auto got=length_limited_prefix_code<U>(w,depth);\n\
    \        auto sorted=w;\n        std::sort(sorted.rbegin(),sorted.rend());\n \
    \       auto want=std::numeric_limits<U>::max();\n        const auto dfs=[&](auto&&\
    \ self,I i,I first,U cap,U cost)->void {\n            if(i==n) { want=std::min(want,cost);return;\
    \ }\n            for(I d=first;d<=depth;++d) {\n                const auto width=U{1}<<(depth-d);\n\
    \                if(width<=cap) self(self,i+1,d,cap-width,cost+d*sorted[i]);\n\
    \            }\n        };\n        if(n<=1) want=0;\n        else dfs(dfs,0,1,U{1}<<depth,0);\n\
    \        assert(bool(got)==(want!=std::numeric_limits<U>::max()));\n        if(got)\
    \ {\n            assert(got->weighted_length==want);\n            U cost=0,used=0;\n\
    \            for(I i=0;i<n;++i) {\n                const auto d=got->lengths[i];\n\
    \                assert(d<=depth && (d>0 || n<=1));\n                cost+=w[i]*d;used+=U{1}<<(depth-d);\n\
    \            }\n            assert(cost==want && used<=(U{1}<<depth));\n     \
    \   }\n    }\n    for(int it=0;it<25;++it) {\n        std::vector<U> weights(250);\n\
    \        std::priority_queue<U,std::vector<U>,std::greater<U>> heap;\n       \
    \ for(auto& w:weights) { w=rng()%9999;heap.push(w); }\n        U huffman=0;\n\
    \        while(heap.size()>1) {\n            const U a=heap.top();heap.pop();\n\
    \            const U b=heap.top();heap.pop();\n            heap.push(a+b);huffman+=a+b;\n\
    \        }\n        assert(length_limited_prefix_code<U>(weights,250)->weighted_length==huffman);\n\
    \    }\n\n    for(int it=0;it<750;++it) {\n        const I n=rng()%45;\n     \
    \   using F=ModInt<8>;\n        std::vector<F> f(n),lo(n),up(n);\n        std::vector<std::vector<I>>\
    \ edges(n);\n        std::vector<std::vector<bool>> closure(n,std::vector<bool>(n));\n\
    \        for(I i=0;i<n;++i) {\n            f[i]=F(rng());\n            closure[i][i]=true;\n\
    \            for(I j=i+1;j<n;++j) if(rng()%8==0) {\n                edges[i].push_back(j);\n\
    \                if(rng()%3==0) edges[i].push_back(j);\n                closure[i][j]=true;\n\
    \            }\n        }\n        for(I k=0;k<n;++k) for(I i=0;i<n;++i) for(I\
    \ j=0;j<n;++j)\n            closure[i][j]=closure[i][j] || (closure[i][k] && closure[k][j]);\n\
    \        const PosetZetaPlan plan(edges);\n        for(I i=0;i<n;++i) for(I j=0;j<n;++j)\
    \ {\n            assert(plan.less(i,j)==(i!=j && closure[i][j]));\n          \
    \  if(closure[i][j]) { lo[j]+=f[i];up[i]+=f[j]; }\n        }\n        assert(plan.lower_zeta<F>(f)==lo\
    \ && plan.lower_mobius<F>(lo)==f);\n        assert(plan.upper_zeta<F>(f)==up &&\
    \ plan.upper_mobius<F>(up)==f);\n    }\n    {\n        std::vector<std::vector<I>>\
    \ edges(193);\n        for(I i=0;i+1<edges.size();++i) edges[i].push_back(i+1);\n\
    \        const PosetZetaPlan plan(edges);\n        const auto z=plan.upper_zeta<int>(std::vector<int>(193,1));\n\
    \        for(I i=0;i<193;++i) assert(z[i]==static_cast<int>(193-i));\n    }\n\n\
    \    {\n        const auto counts=unlabeled_tree_counts<U>(22);\n        const\
    \ auto mod=unlabeled_tree_counts<ModInt<101>>(22);\n        for(I i=0;i<=22;++i)\
    \ {\n            assert(mod.rooted[i]==ModInt<101>(counts.rooted[i]));\n     \
    \       assert(mod.unrooted[i]==ModInt<101>(counts.unrooted[i]));\n        }\n\
    \        for(I n=1;n<=7;++n) {\n            U pmax=1;\n            for(I i=2;i<n;++i)\
    \ pmax*=n;\n            std::set<std::string> rooted,unrooted;\n            for(U\
    \ code=0;code<pmax;++code) {\n                std::vector<I> deg(n,1),prufer(n>1?n-2:0);\n\
    \                U q=code;\n                for(auto& v:prufer) { v=q%n;q/=n;++deg[v];\
    \ }\n                std::vector<std::vector<I>> g(n);\n                for(auto\
    \ v:prufer) {\n                    const auto x=static_cast<I>(std::find(deg.begin(),deg.end(),I{1})-deg.begin());\n\
    \                    g[x].push_back(v);g[v].push_back(x);--deg[x];--deg[v];\n\
    \                }\n                if(n>1) {\n                    I a=n,b=n;\n\
    \                    for(I i=0;i<n;++i) if(deg[i]==1) { if(a==n) a=i;else b=i;\
    \ }\n                    assert(a<n && b<n);\n                    g[a].push_back(b);g[b].push_back(a);\n\
    \                }\n                const auto key=[&](auto&& self,I v,I p)->std::string\
    \ {\n                    std::vector<std::string> children;\n                \
    \    for(auto x:g[v]) if(x!=p) children.push_back(self(self,x,v));\n         \
    \           std::sort(children.begin(),children.end());\n                    std::string\
    \ s=\"(\";\n                    for(const auto& x:children) s+=x;\n          \
    \          return s+\")\";\n                };\n                std::string best;\n\
    \                for(I root=0;root<n;++root) {\n                    const auto\
    \ s=key(key,root,n);\n                    rooted.insert(s);\n                \
    \    if(best.empty() || s<best) best=s;\n                }\n                unrooted.insert(best);\n\
    \            }\n            assert(counts.rooted[n]==rooted.size() && counts.unrooted[n]==unrooted.size());\n\
    \        }\n        assert(counts.rooted[10]==719 && counts.unrooted[10]==106);\n\
    \    }\n\n    const auto check=[](const CholeskyFactor& c,const M& a) {\n    \
    \    const auto& l=c.lower();\n        for(I i=0;i<c.size();++i) for(I j=0;j<c.size();++j)\
    \ {\n            R v=0;\n            for(I k=0;k<=std::min(i,j);++k) v+=l[i][k]*l[j][k];\n\
    \            assert(std::abs(v-a[i][j])<1e-10L);\n        }\n    };\n    for(int\
    \ it=0;it<700;++it) {\n        const I n=1+rng()%15;\n        M z(n,V(n)),a=z;\n\
    \        V rhs(n),v(n),x(n);\n        for(auto& row:z) for(auto& z0:row) z0=static_cast<int>(rng()%9)-4;\n\
    \        for(I i=0;i<n;++i) {\n            x[i]=static_cast<int>(rng()%17)-8;\n\
    \            v[i]=static_cast<int>(rng()%13)-6;\n            for(I j=0;j<n;++j)\
    \ a[i][j]=std::inner_product(z[i].begin(),z[i].end(),z[j].begin(),R(i==j?n:0));\n\
    \        }\n        CholeskyFactor c(a);\n        check(c,a);\n        for(I i=0;i<n;++i)\
    \ rhs[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),R(0));\n       \
    \ const auto s=c.solve(rhs);\n        for(I i=0;i<n;++i) assert(std::abs(x[i]-s[i])<1e-11L);\n\
    \        auto update=a;\n        for(I i=0;i<n;++i) for(I j=0;j<n;++j) update[i][j]+=v[i]*v[j];\n\
    \        assert(c.rank_one_change(v));check(c,update);\n        assert(c.rank_one_change(v,true));check(c,a);\n\
    \        const auto before=c.lower();\n        for(I i=0;i<n;++i) v[i]=2*before[i][0];\n\
    \        assert(!c.rank_one_change(v,true) && c.lower()==before);\n    }\n   \
    \ {\n        const CholeskyFactor c({ {4,0},{0,9} });\n        assert(std::abs(c.log_determinant()-std::log(36.0L))<1e-15L);\n\
    \        bool reject=false;\n        try { (void)CholeskyFactor({ {1,2},{2,1}\
    \ }); }\n        catch(const std::domain_error&) { reject=true; }\n        assert(reject);\n\
    \    }\n}\n"
  dependsOn:
  - daily/linear-algebra/CholeskyFactor.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/PosetZetaPlan.hpp
  - daily/math/UnlabeledTreeCounts.hpp
  - daily/optimization/LengthLimitedPrefixCode.hpp
  isVerificationFile: false
  path: tests/daily_poset_codes_and_cholesky.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_poset_codes_and_cholesky.cpp
layout: document
redirect_from:
- /library/tests/daily_poset_codes_and_cholesky.cpp
- /library/tests/daily_poset_codes_and_cholesky.cpp.html
title: tests/daily_poset_codes_and_cholesky.cpp
---
