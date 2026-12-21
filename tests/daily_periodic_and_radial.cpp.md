---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/convolution/KrawtchoukTransform.hpp
    title: "Hamming \u91CD\u307F\u3067\u5727\u7E2E\u3057\u305F Walsh \u5909\u63DB"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/WalshHadamard.hpp
    title: "Walsh\u2013Hadamard \u5909\u63DB\u30FBXOR \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: daily/dp/SubtractionGameGrundy.hpp
    title: "\u77F3\u53D6\u308A\u30B2\u30FC\u30E0\u306E Grundy \u6570\u3068\u5468\u671F"
  - icon: ':warning:'
    path: daily/linear-algebra/SymmetricInertia.hpp
    title: "\u5BFE\u79F0\u884C\u5217\u306E\u6163\u6027\u3068\u4E8C\u6B21\u5F62\u5F0F\
      \u306E\u5411\u304D"
  - icon: ':warning:'
    path: daily/math/AbsorbingMarkovChain.hpp
    title: "Markov \u9023\u9396\u306E\u5230\u9054\u78BA\u7387\u3068\u6761\u4EF6\u4ED8\
      \u304D\u5230\u9054\u6642\u9593"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/KrawtchoukTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/KrawtchoukTransform.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Walsh transform of f(mask)=by_weight[popcount(mask)] on d=size-1 bits.\n\
    // The result is indexed by the Hamming weight of the frequency.\ntemplate<class\
    \ T>\nstd::vector<T> krawtchouk_transform(std::span<const T> by_weight) {\n  \
    \  if(by_weight.empty()) return {};\n    const auto n=by_weight.size();\n    std::vector<T>\
    \ out(n,T{0}),row(n,T{0});\n    row[0]=T{1};\n    for(std::size_t i=1;i<n;++i)\n\
    \        for(auto j=i;j>0;--j) row[j]=row[j]+row[j-1]; // (1+z)^d\n    for(std::size_t\
    \ i=0;i<n;++i) {\n        for(std::size_t j=0;j<n;++j) out[i]=out[i]+row[j]*by_weight[j];\n\
    \        if(i+1==n) break;\n        // P_{i+1}*(1+z)=P_i*(1-z).\n        auto\
    \ old=row[0];\n        for(std::size_t j=1;j<n;++j) {\n            const auto\
    \ next=row[j];\n            row[j]=row[j]-old-row[j-1];\n            old=next;\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"\
    daily/convolution/WalshHadamard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html\n\
    \n#include <bit>\n#line 6 \"daily/convolution/WalshHadamard.hpp\"\n#include <stdexcept>\n\
    #line 8 \"daily/convolution/WalshHadamard.hpp\"\n\nnamespace eez::daily {\n\n\
    // Unnormalised transform (its square is N times the identity).\ntemplate<class\
    \ T>\nvoid walsh_hadamard(std::vector<T>& a) {\n    const auto n = a.size();\n\
    \    if (!n) return;\n    if (!std::has_single_bit(n)) throw std::invalid_argument(\"\
    WHT size must be a power of two\");\n    for (std::size_t k = 1; k < n; k <<=\
    \ 1) {\n        for (std::size_t i = 0; i < n; i += 2 * k) for (std::size_t j\
    \ = 0; j < k; ++j) {\n            const T x = a[i + j], y = a[i + k + j];\n  \
    \          a[i + j] = x + y;\n            a[i + k + j] = x - y;\n        }\n \
    \   }\n}\n\ntemplate<class T>\nvoid inverse_walsh_hadamard(std::vector<T>& a)\
    \ {\n    if (a.empty()) return;\n    walsh_hadamard(a);\n    const auto n = static_cast<T>(a.size());\n\
    \    if constexpr (requires { n.inv(); }) {\n        const auto scale = n.inv();\n\
    \        for (std::size_t i = 0; i < a.size(); ++i) a[i] = a[i] * scale;\n   \
    \ } else {\n        for (std::size_t i = 0; i < a.size(); ++i) a[i] = a[i] / n;\n\
    \    }\n}\n\ntemplate<class T>\nstd::vector<T> xor_convolution(std::vector<T>\
    \ a, std::vector<T> b) {\n    if (a.size() != b.size()) throw std::invalid_argument(\"\
    XOR convolution size mismatch\");\n    if (a.empty()) return a;\n    walsh_hadamard(a);\n\
    \    walsh_hadamard(b);\n    for (std::size_t i = 0; i < a.size(); ++i) a[i] =\
    \ a[i] * b[i];\n    inverse_walsh_hadamard(a);\n    return a;\n}\n\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/dp/SubtractionGameGrundy.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SubtractionGameGrundy.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/dp/SubtractionGameGrundy.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#line 9 \"daily/dp/SubtractionGameGrundy.hpp\"\
    \n#include <unordered_map>\n#include <utility>\n#line 12 \"daily/dp/SubtractionGameGrundy.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SubtractionGameGrundy {\n    using U=std::uint64_t;\n\
    \    using I=std::size_t;\n    std::vector<I> values_;\n    std::optional<std::pair<I,I>>\
    \ period_;\n\npublic:\n    // Compute at most max_values entries. Zero-sized moves\
    \ are invalid.\n    explicit SubtractionGameGrundy(std::vector<U> moves,I max_values)\
    \ {\n        static_assert(std::numeric_limits<I>::digits<=64);\n        if(!max_values\
    \ || max_values>values_.max_size())\n            throw std::invalid_argument(\"\
    invalid subtraction game budget\");\n        std::sort(moves.begin(),moves.end());\n\
    \        moves.erase(std::unique(moves.begin(),moves.end()),moves.end());\n  \
    \      if(moves.empty()) { values_.push_back(0);period_={{0,1}};return; }\n  \
    \      if(!moves[0]) throw std::invalid_argument(\"subtraction move must be positive\"\
    );\n        const auto width=moves.back()<=max_values?static_cast<I>(moves.back()):I{0};\n\
    \        constexpr U base=0xc2b2ae3d27d4eb4fULL;\n        U high=1;\n        for(auto\
    \ x=base,p=U(width);p;) {\n            if(p&1) high*=x;\n            p>>=1;\n\
    \            if(p) x*=x;\n        }\n        U hash=0;\n        std::vector<I>\
    \ mark(moves.size()+1,0);\n        std::unordered_multimap<U,I> seen;\n      \
    \  for(I i=0;i<max_values;++i) {\n            for(auto m:moves) {\n          \
    \      if(m>i) break;\n                mark[values_[i-static_cast<I>(m)]]=i+1;\n\
    \            }\n            I x=0;\n            while(mark[x]==i+1) ++x;\n   \
    \         values_.push_back(x);\n            if(!width) continue;\n          \
    \  hash=hash*base+U(x)+1;\n            if(i>=width) hash-=(U(values_[i-width])+1)*high;\n\
    \            if(i+1<width) continue;\n            const I start=i+1-width;\n \
    \           const auto [l,r]=seen.equal_range(hash);\n            for(auto it=l;it!=r;++it)\
    \ {\n                const auto before=it->second;\n                if(std::equal(values_.begin()+start,values_.end(),values_.begin()+before))\
    \ {\n                    period_={{before,start-before}};\n                  \
    \  return;\n                }\n            }\n            seen.emplace(hash,start);\n\
    \        }\n    }\n\n    I computed() const { return values_.size(); }\n\n   \
    \ // If present: first valid index, positive period length.\n    std::optional<std::pair<I,I>>\
    \ period() const { return period_; }\n\n    I grundy(U heap) const {\n       \
    \ if(heap<values_.size()) return values_[static_cast<I>(heap)];\n        if(!period_)\
    \ throw std::out_of_range(\"subtraction game beyond computed prefix\");\n    \
    \    const auto [start,length]=*period_;\n        return values_[start+static_cast<I>((heap-start)%length)];\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/linear-algebra/SymmetricInertia.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricInertia.hpp.html\n\
    #line 7 \"daily/linear-algebra/SymmetricInertia.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class F>\nstruct SymmetricInertia {\n    std::size_t positive=0,negative=0,zero=0;\n\
    \    // An empty vector means there is no direction of this kind.\n    std::vector<F>\
    \ positive_direction,negative_direction,kernel_direction;\n};\n\n// Exact congruence\
    \ reduction over an ordered field.\ntemplate<class F>\nSymmetricInertia<F> symmetric_inertia(std::vector<std::vector<F>>\
    \ a) {\n    const auto n=a.size();\n    for(const auto& row:a) if(row.size()!=n)\
    \ throw std::invalid_argument(\"inertia matrix must be square\");\n    for(std::size_t\
    \ i=0;i<n;++i) for(auto j=i+1;j<n;++j)\n        if(!(a[i][j]==a[j][i])) throw\
    \ std::invalid_argument(\"inertia matrix must be symmetric\");\n    const F zero{0};\n\
    \    std::vector<std::vector<F>> basis(n,std::vector<F>(n,zero));\n    for(std::size_t\
    \ i=0;i<n;++i) basis[i][i]=F{1};\n    SymmetricInertia<F> result;\n    std::size_t\
    \ k=0;\n    for(;k<n;++k) {\n        auto p=k;\n        while(p<n && a[p][p]==zero)\
    \ ++p;\n        if(p==n) {\n            auto q=n;\n            for(auto i=k;i<n\
    \ && q==n;++i) for(auto j=i+1;j<n;++j)\n                if(!(a[i][j]==zero)) {\
    \ p=i;q=j;break; }\n            if(q==n) break;\n            for(auto& row:a)\
    \ row[p]=row[p]+row[q];\n            for(std::size_t j=0;j<n;++j) {\n        \
    \        a[p][j]=a[p][j]+a[q][j];\n                basis[p][j]=basis[p][j]+basis[q][j];\n\
    \            }\n        }\n        if(p!=k) {\n            a[k].swap(a[p]);\n\
    \            for(auto& row:a) std::swap(row[k],row[p]);\n            basis[k].swap(basis[p]);\n\
    \        }\n        const auto pivot=a[k][k];\n        if(pivot<zero) {\n    \
    \        ++result.negative;\n            if(result.negative_direction.empty())\
    \ result.negative_direction=basis[k];\n        } else {\n            ++result.positive;\n\
    \            if(result.positive_direction.empty()) result.positive_direction=basis[k];\n\
    \        }\n        for(auto i=k+1;i<n;++i) {\n            const auto ratio=a[k][i]/pivot;\n\
    \            for(auto j=i;j<n;++j) {\n                a[i][j]=a[i][j]-ratio*a[k][j];\n\
    \                a[j][i]=a[i][j];\n            }\n            for(std::size_t\
    \ j=0;j<n;++j) basis[i][j]=basis[i][j]-ratio*basis[k][j];\n        }\n       \
    \ for(auto j=k+1;j<n;++j) a[k][j]=a[j][k]=zero;\n    }\n    result.zero=n-k;\n\
    \    if(k<n) result.kernel_direction=std::move(basis[k]);\n    return result;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/math/AbsorbingMarkovChain.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/AbsorbingMarkovChain.hpp.html\n\
    #line 4 \"daily/math/AbsorbingMarkovChain.hpp\"\n#include <cmath>\n#line 12 \"\
    daily/math/AbsorbingMarkovChain.hpp\"\n\nnamespace eez::daily {\nstruct MarkovTransition\
    \ { std::size_t to; long double weight; };\nstruct MarkovHittingResult {\n   \
    \ long double probability;\n    bool almost_sure;\n    std::optional<long double>\
    \ conditional_steps;\n};\n\n// Stop immediately on any target. Empty/all-zero\
    \ rows outside targets are traps.\ninline std::vector<MarkovHittingResult> absorbing_markov_chain(\n\
    \    const std::vector<std::vector<MarkovTransition>>& edges,std::span<const std::size_t>\
    \ targets,\n    long double pivot_tolerance=64*std::numeric_limits<long double>::epsilon())\
    \ {\n    using I=std::size_t;\n    using R=long double;\n    if(!(pivot_tolerance>=0\
    \ && pivot_tolerance<1))\n        throw std::invalid_argument(\"invalid Markov\
    \ pivot tolerance\");\n    const auto n=edges.size();\n    std::vector<bool> target(n),reach(n),bad(n);\n\
    \    std::vector<std::vector<I>> rev(n);\n    std::vector<I> queue;\n    for(const\
    \ auto x:targets) {\n        if(x>=n) throw std::invalid_argument(\"invalid Markov\
    \ target\");\n        if(!target[x]) { target[x]=true;reach[x]=true;queue.push_back(x);\
    \ }\n    }\n    for(I i=0;i<n;++i) for(const auto [j,w]:edges[i]) {\n        if(j>=n\
    \ || !(w>=0) || !std::isfinite(w)) throw std::invalid_argument(\"invalid Markov\
    \ transition\");\n        if(!target[i] && w>0 && i!=j) rev[j].push_back(i);\n\
    \    }\n    const auto propagate=[&](std::vector<bool>& mark) {\n        for(I\
    \ i=0;i<queue.size();++i)\n            for(auto p:rev[queue[i]]) if(!mark[p])\
    \ { mark[p]=true;queue.push_back(p); }\n    };\n    propagate(reach);\n    queue.clear();\n\
    \    std::vector<I> active,id(n,n);\n    for(I i=0;i<n;++i) {\n        if(!reach[i])\
    \ { bad[i]=true;queue.push_back(i); }\n        else if(!target[i]) { id[i]=active.size();active.push_back(i);\
    \ }\n    }\n    propagate(bad);\n    const auto m=active.size();\n    std::vector<std::vector<R>>\
    \ a(m,std::vector<R>(m,0));\n    std::vector<R> rhs(m,0),wait(m,1);\n    for(I\
    \ i=0;i<m;++i) {\n        const auto v=active[i];\n        R scale=0,total=0;\n\
    \        for(const auto [j,w]:edges[v]) if(j!=v) scale=std::max(scale,w);\n  \
    \      for(const auto [j,w]:edges[v]) if(j!=v) total+=w/scale;\n        a[i][i]=1;\n\
    \        for(const auto [j,w]:edges[v]) {\n            const auto q=(w/scale)/total;\n\
    \            if(!std::isfinite(q) || (w>0 && q==0)) throw std::overflow_error(\"\
    Markov probability scale\");\n            if(j==v) wait[i]+=q;\n            else\
    \ if(target[j]) rhs[i]+=q;\n            else if(id[j]!=n) a[i][id[j]]-=q;\n  \
    \      }\n        if(!std::isfinite(wait[i])) throw std::overflow_error(\"Markov\
    \ waiting time overflows\");\n    }\n\n    std::vector<I> swaps(m);\n    for(I\
    \ k=0;k<m;++k) {\n        auto p=k;\n        for(I i=k+1;i<m;++i) if(std::abs(a[i][k])>std::abs(a[p][k]))\
    \ p=i;\n        if(!(std::abs(a[p][k])>pivot_tolerance)) throw std::domain_error(\"\
    ill-conditioned Markov equations\");\n        a[k].swap(a[p]);\n        swaps[k]=p;\n\
    \        for(I i=k+1;i<m;++i) {\n            const auto t=a[i][k]/a[k][k];\n \
    \           a[i][k]=t;\n            for(I j=k+1;j<m;++j) a[i][j]-=t*a[k][j];\n\
    \        }\n    }\n    const auto solve=[&](std::vector<R> b) {\n        for(I\
    \ k=0;k<m;++k) std::swap(b[k],b[swaps[k]]);\n        for(I i=0;i<m;++i) for(I\
    \ j=0;j<i;++j) b[i]-=a[i][j]*b[j];\n        for(auto i=m;i-- >0;) {\n        \
    \    for(auto j=i+1;j<m;++j) b[i]-=a[i][j]*b[j];\n            b[i]/=a[i][i];\n\
    \            if(!std::isfinite(b[i])) throw std::overflow_error(\"Markov solution\
    \ overflows\");\n        }\n        return b;\n    };\n    auto p=solve(std::move(rhs));\n\
    \    for(I i=0;i<m;++i) {\n        if(!bad[active[i]]) p[i]=1;\n        else {\n\
    \            if(!(p[i]>0)) throw std::domain_error(\"Markov probability lost to\
    \ rounding\");\n            p[i]=std::min(R{1},p[i]);\n        }\n        wait[i]*=p[i];\n\
    \    }\n    const auto h=solve(std::move(wait));\n    std::vector<MarkovHittingResult>\
    \ out(n,{0,false,std::nullopt});\n    for(I i=0;i<n;++i) if(target[i]) out[i]={1,true,0};\n\
    \    for(I i=0;i<m;++i) {\n        const auto conditional=h[i]/p[i];\n       \
    \ if(!std::isfinite(conditional) || conditional<1-pivot_tolerance)\n         \
    \   throw std::domain_error(\"unreliable Markov conditional time\");\n       \
    \ out[active[i]]={p[i],!bad[active[i]],std::max(R{1},conditional)};\n    }\n \
    \   return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2\
    \ \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 9 \"tests/daily_periodic_and_radial.cpp\"\
    \n#include <cassert>\n#line 14 \"tests/daily_periodic_and_radial.cpp\"\n#include\
    \ <numeric>\n#include <random>\n#include <set>\n#line 19 \"tests/daily_periodic_and_radial.cpp\"\
    \n\nusing namespace eez::daily;\nusing I=std::size_t;\nusing U=std::uint64_t;\n\
    using R=long double;\nusing L=long long;\n\nstruct Q {\n    L a,b;\n    Q(L x=0,L\
    \ y=1):a(x),b(y) {\n        assert(y);\n        if(b<0) { a=-a;b=-b; }\n     \
    \   const auto g=std::gcd(a,b);a/=g;b/=g;\n    }\n    friend bool operator==(Q\
    \ x,Q y)=default;\n    friend bool operator<(Q x,Q y){return x.a*y.b<y.a*x.b;}\n\
    \    friend Q operator+(Q x,Q y){return {x.a*y.b+y.a*x.b,x.b*y.b};}\n    friend\
    \ Q operator-(Q x,Q y){return {x.a*y.b-y.a*x.b,x.b*y.b};}\n    friend Q operator*(Q\
    \ x,Q y){return {x.a*y.a,x.b*y.b};}\n    friend Q operator/(Q x,Q y){return {x.a*y.b,x.b*y.a};}\n\
    };\n\nint main() {\n    std::mt19937_64 rng(7856837);\n    for(int rep=0;rep<600;++rep)\
    \ {\n        std::vector<U> moves;\n        for(U m=1;m<=20;++m) if((rng()&7)==0)\
    \ moves.push_back(m);\n        const SubtractionGameGrundy game(moves,3000);\n\
    \        std::vector<I> want(5200);\n        for(I i=0;i<want.size();++i) {\n\
    \            std::set<I> child;\n            for(auto m:moves) if(m<=i) child.insert(want[i-m]);\n\
    \            while(child.contains(want[i])) ++want[i];\n            if(i<game.computed()\
    \ || game.period()) assert(game.grundy(i)==want[i]);\n        }\n        if(const\
    \ auto p=game.period()) {\n            const auto [start,length]=*p;\n       \
    \     assert(length>0 && start+length<game.computed()+1);\n            for(I i=start+length;i<want.size();++i)\
    \ assert(want[i]==want[i-length]);\n            assert(game.grundy(std::numeric_limits<U>::max())==\n\
    \                   want[start+(std::numeric_limits<U>::max()-start)%length]);\n\
    \        }\n    }\n    {\n        const SubtractionGameGrundy g({std::numeric_limits<U>::max()},5);\n\
    \        assert(!g.period() && g.grundy(4)==0);\n        bool bad=false;\n   \
    \     try { (void)g.grundy(5); } catch(const std::out_of_range&) { bad=true; }\n\
    \        assert(bad);\n        const SubtractionGameGrundy h({},1);\n        assert(h.period()\
    \ && h.grundy(std::numeric_limits<U>::max())==0);\n    }\n    {\n        using\
    \ F=ModInt<8>;\n        for(unsigned d=0;d<=13;++d) for(int rep=0;rep<28;++rep)\
    \ {\n            std::vector<F> f(d+1);\n            for(auto& x:f) x=F(rng());\n\
    \            const auto g=krawtchouk_transform<F>(f);\n            std::vector<F>\
    \ explicit_cube(I{1}<<d);\n            for(I x=0;x<explicit_cube.size();++x) explicit_cube[x]=f[std::popcount(x)];\n\
    \            walsh_hadamard(explicit_cube);\n            for(I x=0;x<explicit_cube.size();++x)\
    \ assert(explicit_cube[x]==g[std::popcount(x)]);\n        }\n    }\n\n    for(int\
    \ rep=0;rep<1500;++rep) {\n        const I n=rng()%7;\n        std::vector<std::vector<Q>>\
    \ a(n,std::vector<Q>(n)),c=a;\n        std::vector<L> d(n);\n        for(I i=0;i<n;++i){\
    \ c[i][i]=1;d[i]=static_cast<L>(rng()%5)-2; }\n        if(n>=2) for(int t=0;t<8;++t)\
    \ {\n            const auto i=rng()%n,j=rng()%n;\n            if(i==j) continue;\n\
    \            const auto sign=(rng()&1)?1:-1;\n            for(auto& row:c) row[i]=row[i]+Q(sign)*row[j];\n\
    \        }\n        for(I i=0;i<n;++i) for(I j=0;j<n;++j) for(I k=0;k<n;++k)\n\
    \            a[i][j]=a[i][j]+c[k][i]*Q(d[k])*c[k][j];\n        const auto r=symmetric_inertia(a);\n\
    \        assert(r.positive==static_cast<I>(std::count_if(d.begin(),d.end(),[](L\
    \ x){return x>0;})));\n        assert(r.negative==static_cast<I>(std::count_if(d.begin(),d.end(),[](L\
    \ x){return x<0;})));\n        assert(r.zero==static_cast<I>(std::count(d.begin(),d.end(),0)));\n\
    \        const auto eval=[&](const std::vector<Q>& x) {\n            Q z=0;\n\
    \            for(I i=0;i<n;++i) for(I j=0;j<n;++j) z=z+x[i]*a[i][j]*x[j];\n  \
    \          return z;\n        };\n        if(r.positive) assert(Q(0)<eval(r.positive_direction));\n\
    \        if(r.negative) assert(eval(r.negative_direction)<Q(0));\n        if(r.zero)\
    \ {\n            assert(std::any_of(r.kernel_direction.begin(),r.kernel_direction.end(),[](Q\
    \ x){return x!=Q(0);}));\n            for(I i=0;i<n;++i) {\n                Q\
    \ v=0;\n                for(I j=0;j<n;++j) v=v+a[i][j]*r.kernel_direction[j];\n\
    \                assert(v==Q(0));\n            }\n        }\n    }\n    {\n  \
    \      const auto r=symmetric_inertia<Q>({ {0,1},{1,0} });\n        assert(r.positive==1\
    \ && r.negative==1 && r.zero==0);\n    }\n\n    for(int rep=0;rep<1600;++rep)\
    \ {\n        const I n=4+rng()%20;\n        std::vector<std::vector<MarkovTransition>>\
    \ graph(n);\n        std::vector<R> p(n),h(n);\n        std::vector<bool> sure(n);\n\
    \        const std::vector<I> terminals{n-1,n-3};\n        for(auto t:terminals)\
    \ { p[t]=1;sure[t]=true; }\n        for(auto i=n-3;i-- >0;) {\n            const\
    \ R loop=rng()%25;\n            graph[i].push_back({i,loop});\n            R denom=0,dp=0,dh=0;\n\
    \            bool all=true;\n            for(I j=i+1;j<n;++j) if((rng()&3)==0)\
    \ {\n                const R w=1+rng()%21;\n                graph[i].push_back({j,w});\n\
    \                denom+=w;\n                dp+=w*p[j];dh+=w*h[j];all&=sure[j];\n\
    \            }\n            if(!denom) continue;\n            p[i]=dp/denom;sure[i]=all;\n\
    \            h[i]=dh/denom+p[i]*(1+loop/denom);\n        }\n        const auto\
    \ got=absorbing_markov_chain(graph,terminals);\n        for(I i=0;i<n;++i) {\n\
    \            assert(std::abs(got[i].probability-p[i])<1e-12L && got[i].almost_sure==sure[i]);\n\
    \            if(!p[i]) assert(!got[i].conditional_steps);\n            else assert(std::abs(*got[i].conditional_steps-h[i]/p[i])<1e-10L);\n\
    \        }\n    }\n    for(int rep=0;rep<600;++rep) {\n        const R a=1+rng()%11,b=1+rng()%9,c=1+rng()%13,d=1+rng()%15,e=1+rng()%17,f=1+rng()%19;\n\
    \        const std::vector<std::vector<MarkovTransition>> edges{\n           \
    \ { {1,a},{2,b},{3,c} },{ {0,d},{2,e},{3,f} },{},{ {3,1} }\n        };\n     \
    \   const std::vector<I> t{2};\n        const auto got=absorbing_markov_chain(edges,t);\n\
    \        const R A=a/(a+b+c), B=b/(a+b+c), C=d/(d+e+f), D=e/(d+e+f);\n       \
    \ const auto p0=(B+A*D)/(1-A*C),p1=D+C*p0;\n        const auto h0=(p0+A*p1)/(1-A*C),h1=p1+C*h0;\n\
    \        assert(!got[0].almost_sure && !got[1].almost_sure);\n        assert(std::abs(got[0].probability-p0)<1e-12L\
    \ && std::abs(*got[0].conditional_steps-h0/p0)<1e-12L);\n        assert(std::abs(got[1].probability-p1)<1e-12L\
    \ && std::abs(*got[1].conditional_steps-h1/p1)<1e-12L);\n    }\n    {\n      \
    \  const std::vector<I> t{1};\n        const auto got=absorbing_markov_chain({\
    \ { {0,1},{1,1e-250L} },{} },t);\n        assert(got[0].almost_sure && got[0].probability==1);\n\
    \        assert(std::abs(*got[0].conditional_steps/1e250L-1)<1e-12L);\n      \
    \  const auto stuck=absorbing_markov_chain({ { {1,2} },{ {0,1} },{} },std::vector<I>{2});\n\
    \        assert(!stuck[0].conditional_steps && !stuck[1].conditional_steps);\n\
    \    }\n}\n"
  code: "#include \"../daily/convolution/KrawtchoukTransform.hpp\"\n#include \"../daily/convolution/WalshHadamard.hpp\"\
    \n#include \"../daily/dp/SubtractionGameGrundy.hpp\"\n#include \"../daily/linear-algebra/SymmetricInertia.hpp\"\
    \n#include \"../daily/math/AbsorbingMarkovChain.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cmath>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <set>\n#include <utility>\n#include <vector>\n\nusing\
    \ namespace eez::daily;\nusing I=std::size_t;\nusing U=std::uint64_t;\nusing R=long\
    \ double;\nusing L=long long;\n\nstruct Q {\n    L a,b;\n    Q(L x=0,L y=1):a(x),b(y)\
    \ {\n        assert(y);\n        if(b<0) { a=-a;b=-b; }\n        const auto g=std::gcd(a,b);a/=g;b/=g;\n\
    \    }\n    friend bool operator==(Q x,Q y)=default;\n    friend bool operator<(Q\
    \ x,Q y){return x.a*y.b<y.a*x.b;}\n    friend Q operator+(Q x,Q y){return {x.a*y.b+y.a*x.b,x.b*y.b};}\n\
    \    friend Q operator-(Q x,Q y){return {x.a*y.b-y.a*x.b,x.b*y.b};}\n    friend\
    \ Q operator*(Q x,Q y){return {x.a*y.a,x.b*y.b};}\n    friend Q operator/(Q x,Q\
    \ y){return {x.a*y.b,x.b*y.a};}\n};\n\nint main() {\n    std::mt19937_64 rng(7856837);\n\
    \    for(int rep=0;rep<600;++rep) {\n        std::vector<U> moves;\n        for(U\
    \ m=1;m<=20;++m) if((rng()&7)==0) moves.push_back(m);\n        const SubtractionGameGrundy\
    \ game(moves,3000);\n        std::vector<I> want(5200);\n        for(I i=0;i<want.size();++i)\
    \ {\n            std::set<I> child;\n            for(auto m:moves) if(m<=i) child.insert(want[i-m]);\n\
    \            while(child.contains(want[i])) ++want[i];\n            if(i<game.computed()\
    \ || game.period()) assert(game.grundy(i)==want[i]);\n        }\n        if(const\
    \ auto p=game.period()) {\n            const auto [start,length]=*p;\n       \
    \     assert(length>0 && start+length<game.computed()+1);\n            for(I i=start+length;i<want.size();++i)\
    \ assert(want[i]==want[i-length]);\n            assert(game.grundy(std::numeric_limits<U>::max())==\n\
    \                   want[start+(std::numeric_limits<U>::max()-start)%length]);\n\
    \        }\n    }\n    {\n        const SubtractionGameGrundy g({std::numeric_limits<U>::max()},5);\n\
    \        assert(!g.period() && g.grundy(4)==0);\n        bool bad=false;\n   \
    \     try { (void)g.grundy(5); } catch(const std::out_of_range&) { bad=true; }\n\
    \        assert(bad);\n        const SubtractionGameGrundy h({},1);\n        assert(h.period()\
    \ && h.grundy(std::numeric_limits<U>::max())==0);\n    }\n    {\n        using\
    \ F=ModInt<8>;\n        for(unsigned d=0;d<=13;++d) for(int rep=0;rep<28;++rep)\
    \ {\n            std::vector<F> f(d+1);\n            for(auto& x:f) x=F(rng());\n\
    \            const auto g=krawtchouk_transform<F>(f);\n            std::vector<F>\
    \ explicit_cube(I{1}<<d);\n            for(I x=0;x<explicit_cube.size();++x) explicit_cube[x]=f[std::popcount(x)];\n\
    \            walsh_hadamard(explicit_cube);\n            for(I x=0;x<explicit_cube.size();++x)\
    \ assert(explicit_cube[x]==g[std::popcount(x)]);\n        }\n    }\n\n    for(int\
    \ rep=0;rep<1500;++rep) {\n        const I n=rng()%7;\n        std::vector<std::vector<Q>>\
    \ a(n,std::vector<Q>(n)),c=a;\n        std::vector<L> d(n);\n        for(I i=0;i<n;++i){\
    \ c[i][i]=1;d[i]=static_cast<L>(rng()%5)-2; }\n        if(n>=2) for(int t=0;t<8;++t)\
    \ {\n            const auto i=rng()%n,j=rng()%n;\n            if(i==j) continue;\n\
    \            const auto sign=(rng()&1)?1:-1;\n            for(auto& row:c) row[i]=row[i]+Q(sign)*row[j];\n\
    \        }\n        for(I i=0;i<n;++i) for(I j=0;j<n;++j) for(I k=0;k<n;++k)\n\
    \            a[i][j]=a[i][j]+c[k][i]*Q(d[k])*c[k][j];\n        const auto r=symmetric_inertia(a);\n\
    \        assert(r.positive==static_cast<I>(std::count_if(d.begin(),d.end(),[](L\
    \ x){return x>0;})));\n        assert(r.negative==static_cast<I>(std::count_if(d.begin(),d.end(),[](L\
    \ x){return x<0;})));\n        assert(r.zero==static_cast<I>(std::count(d.begin(),d.end(),0)));\n\
    \        const auto eval=[&](const std::vector<Q>& x) {\n            Q z=0;\n\
    \            for(I i=0;i<n;++i) for(I j=0;j<n;++j) z=z+x[i]*a[i][j]*x[j];\n  \
    \          return z;\n        };\n        if(r.positive) assert(Q(0)<eval(r.positive_direction));\n\
    \        if(r.negative) assert(eval(r.negative_direction)<Q(0));\n        if(r.zero)\
    \ {\n            assert(std::any_of(r.kernel_direction.begin(),r.kernel_direction.end(),[](Q\
    \ x){return x!=Q(0);}));\n            for(I i=0;i<n;++i) {\n                Q\
    \ v=0;\n                for(I j=0;j<n;++j) v=v+a[i][j]*r.kernel_direction[j];\n\
    \                assert(v==Q(0));\n            }\n        }\n    }\n    {\n  \
    \      const auto r=symmetric_inertia<Q>({ {0,1},{1,0} });\n        assert(r.positive==1\
    \ && r.negative==1 && r.zero==0);\n    }\n\n    for(int rep=0;rep<1600;++rep)\
    \ {\n        const I n=4+rng()%20;\n        std::vector<std::vector<MarkovTransition>>\
    \ graph(n);\n        std::vector<R> p(n),h(n);\n        std::vector<bool> sure(n);\n\
    \        const std::vector<I> terminals{n-1,n-3};\n        for(auto t:terminals)\
    \ { p[t]=1;sure[t]=true; }\n        for(auto i=n-3;i-- >0;) {\n            const\
    \ R loop=rng()%25;\n            graph[i].push_back({i,loop});\n            R denom=0,dp=0,dh=0;\n\
    \            bool all=true;\n            for(I j=i+1;j<n;++j) if((rng()&3)==0)\
    \ {\n                const R w=1+rng()%21;\n                graph[i].push_back({j,w});\n\
    \                denom+=w;\n                dp+=w*p[j];dh+=w*h[j];all&=sure[j];\n\
    \            }\n            if(!denom) continue;\n            p[i]=dp/denom;sure[i]=all;\n\
    \            h[i]=dh/denom+p[i]*(1+loop/denom);\n        }\n        const auto\
    \ got=absorbing_markov_chain(graph,terminals);\n        for(I i=0;i<n;++i) {\n\
    \            assert(std::abs(got[i].probability-p[i])<1e-12L && got[i].almost_sure==sure[i]);\n\
    \            if(!p[i]) assert(!got[i].conditional_steps);\n            else assert(std::abs(*got[i].conditional_steps-h[i]/p[i])<1e-10L);\n\
    \        }\n    }\n    for(int rep=0;rep<600;++rep) {\n        const R a=1+rng()%11,b=1+rng()%9,c=1+rng()%13,d=1+rng()%15,e=1+rng()%17,f=1+rng()%19;\n\
    \        const std::vector<std::vector<MarkovTransition>> edges{\n           \
    \ { {1,a},{2,b},{3,c} },{ {0,d},{2,e},{3,f} },{},{ {3,1} }\n        };\n     \
    \   const std::vector<I> t{2};\n        const auto got=absorbing_markov_chain(edges,t);\n\
    \        const R A=a/(a+b+c), B=b/(a+b+c), C=d/(d+e+f), D=e/(d+e+f);\n       \
    \ const auto p0=(B+A*D)/(1-A*C),p1=D+C*p0;\n        const auto h0=(p0+A*p1)/(1-A*C),h1=p1+C*h0;\n\
    \        assert(!got[0].almost_sure && !got[1].almost_sure);\n        assert(std::abs(got[0].probability-p0)<1e-12L\
    \ && std::abs(*got[0].conditional_steps-h0/p0)<1e-12L);\n        assert(std::abs(got[1].probability-p1)<1e-12L\
    \ && std::abs(*got[1].conditional_steps-h1/p1)<1e-12L);\n    }\n    {\n      \
    \  const std::vector<I> t{1};\n        const auto got=absorbing_markov_chain({\
    \ { {0,1},{1,1e-250L} },{} },t);\n        assert(got[0].almost_sure && got[0].probability==1);\n\
    \        assert(std::abs(*got[0].conditional_steps/1e250L-1)<1e-12L);\n      \
    \  const auto stuck=absorbing_markov_chain({ { {1,2} },{ {0,1} },{} },std::vector<I>{2});\n\
    \        assert(!stuck[0].conditional_steps && !stuck[1].conditional_steps);\n\
    \    }\n}\n"
  dependsOn:
  - daily/convolution/KrawtchoukTransform.hpp
  - daily/convolution/WalshHadamard.hpp
  - daily/dp/SubtractionGameGrundy.hpp
  - daily/linear-algebra/SymmetricInertia.hpp
  - daily/math/AbsorbingMarkovChain.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_periodic_and_radial.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_periodic_and_radial.cpp
layout: document
redirect_from:
- /library/tests/daily_periodic_and_radial.cpp
- /library/tests/daily_periodic_and_radial.cpp.html
title: tests/daily_periodic_and_radial.cpp
---
