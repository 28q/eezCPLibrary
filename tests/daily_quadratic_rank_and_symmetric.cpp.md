---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/convolution/SubsetIntersectionHistogram.hpp
    title: "\u96C6\u5408\u5BFE\u306E\u5171\u901A\u90E8\u5206\u307E\u305F\u306F\u548C\
      \u96C6\u5408\u30B5\u30A4\u30BA\u306E\u5206\u5E03"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/WalshHadamard.hpp
    title: "Walsh\u2013Hadamard \u5909\u63DB\u30FBXOR \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: daily/dp/DigitSumIndex.hpp
    title: "\u6841\u306E\u548C\u306B\u3088\u308B\u6574\u6570\u306E\u9806\u4F4D\u30FB\
      \u5FA9\u5143"
  - icon: ':warning:'
    path: daily/dp/SubsetZeta.hpp
    title: "\u90E8\u5206\u96C6\u5408\u30FB\u4E0A\u4F4D\u96C6\u5408\u306E\u30BC\u30FC\
      \u30BF\u5909\u63DB"
  - icon: ':warning:'
    path: daily/linear-algebra/BinaryQuadraticSpectrum.hpp
    title: "\u4E8C\u5143\u4E8C\u6B21\u5F62\u5F0F\u306E Walsh \u5024\u3068\u771F\u7406\
      \u5024\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/math/SymmetricPolynomialIdentities.hpp
    title: "Newton \u6052\u7B49\u5F0F\u306B\u3088\u308B\u5BFE\u79F0\u5F0F\u306E\u5909\
      \u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/SubsetIntersectionHistogram.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/convolution/SubsetIntersectionHistogram.hpp.html\n\
    #line 2 \"daily/dp/SubsetZeta.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SubsetZeta.hpp.html\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <vector>\n\n\
    namespace eez::daily {\n// When superset is false, collect from subsets; otherwise\
    \ collect from supersets.\ntemplate<class T>\nvoid subset_zeta(std::vector<T>&\
    \ a, bool superset = false) {\n    assert(std::has_single_bit(a.size()));\n  \
    \  for (std::size_t bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t\
    \ j = 0; j < a.size(); j += bit * 2)\n            for (std::size_t k = j; k <\
    \ j + bit; ++k)\n                if (superset) a[k] += a[k + bit];\n         \
    \       else a[k + bit] += a[k];\n}\n\ntemplate<class T>\nvoid subset_mobius(std::vector<T>&\
    \ a, bool superset = false) {\n    assert(std::has_single_bit(a.size()));\n  \
    \  for (std::size_t bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t\
    \ j = 0; j < a.size(); j += bit * 2)\n            for (std::size_t k = j; k <\
    \ j + bit; ++k)\n                if (superset) a[k] -= a[k + bit];\n         \
    \       else a[k + bit] -= a[k];\n}\n} // namespace eez::daily\n#line 4 \"daily/convolution/SubsetIntersectionHistogram.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/convolution/SubsetIntersectionHistogram.hpp\"\
    \n#include <stdexcept>\n#line 9 \"daily/convolution/SubsetIntersectionHistogram.hpp\"\
    \n\nnamespace eez::daily {\n\n// Histogram by |A intersect B|, or |A union B|\
    \ if by_union is true.\ntemplate<class T>\nstd::vector<T> subset_intersection_histogram(std::vector<T>\
    \ a,std::vector<T> b,bool by_union=false) {\n    if(a.size()!=b.size() || (!a.empty()\
    \ && !std::has_single_bit(a.size())))\n        throw std::invalid_argument(\"\
    invalid subset histogram dimensions\");\n    if(a.empty()) return {};\n    const\
    \ auto d=static_cast<std::size_t>(std::countr_zero(a.size()));\n    subset_zeta(a,!by_union);\n\
    \    subset_zeta(b,!by_union);\n    std::vector<T> moments(d+1,T{0}),choose(d+1,T{0});\n\
    \    for(std::size_t i=0;i<a.size();++i) {\n        const auto rank=static_cast<std::size_t>(std::popcount(i));\n\
    \        auto& r=moments[by_union?d-rank:rank];\n        r=r+a[i]*b[i];\n    }\n\
    \    choose[0]=T{1};\n    for(std::size_t i=1;i<=d;++i)\n        for(auto j=i;j>0;--j)\
    \ choose[j]=choose[j]+choose[j-1];\n    // moments[j] = sum_{i>=j} C(i,j)*histogram[i].\n\
    \    for(auto i=d;i>0;--i) {\n        for(std::size_t j=0;j<i;++j) moments[j]=moments[j]-choose[j]*moments[i];\n\
    \        for(std::size_t j=1;j<i;++j) choose[j]=choose[j]-choose[j-1];\n    }\n\
    \    if(by_union) std::reverse(moments.begin(),moments.end());\n    return moments;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/convolution/WalshHadamard.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html\n\
    \n#line 8 \"daily/convolution/WalshHadamard.hpp\"\n\nnamespace eez::daily {\n\n\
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
    \ eez::daily\n#line 2 \"daily/dp/DigitSumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/DigitSumIndex.hpp.html\n\
    #line 4 \"daily/dp/DigitSumIndex.hpp\"\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#line 10 \"daily/dp/DigitSumIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass DigitSumIndex {\n    using U=std::uint64_t;\n    using I=std::size_t;\n\
    \    const U upper_;\n    const unsigned base_,sum_;\n    std::vector<unsigned>\
    \ digits_;\n    std::vector<std::vector<U>> free_,tight_;\n\n    static U sat_add(U\
    \ x,U y) {\n        constexpr auto max=std::numeric_limits<U>::max();\n      \
    \  return x>max-y?max:x+y;\n    }\n\npublic:\n    // Numbers in [0,upper] with\
    \ the selected base-b digit sum, in numeric order.\n    DigitSumIndex(U upper,unsigned\
    \ base,unsigned digit_sum)\n        : upper_(upper),base_(base),sum_(digit_sum)\
    \ {\n        if(base<2 || base>36) throw std::invalid_argument(\"digit sum base\
    \ must be in [2,36]\");\n        for(auto x=upper;;x/=base) {\n            digits_.push_back(static_cast<unsigned>(x%base));\n\
    \            if(x<base) break;\n        }\n        std::reverse(digits_.begin(),digits_.end());\n\
    \        const auto n=digits_.size();\n        if(digit_sum>n*(base-1)) return;\n\
    \        free_.assign(n+1,std::vector<U>(digit_sum+1));\n        tight_=free_;\n\
    \        free_[n][0]=tight_[n][0]=1;\n        for(auto i=n;i-- >0;) for(unsigned\
    \ s=0;s<=digit_sum;++s) {\n            for(unsigned d=0;d<base && d<=s;++d) {\n\
    \                free_[i][s]=sat_add(free_[i][s],free_[i+1][s-d]);\n         \
    \       if(d<=digits_[i]) {\n                    const auto& row=d==digits_[i]?tight_[i+1]:free_[i+1];\n\
    \                    tight_[i][s]=sat_add(tight_[i][s],row[s-d]);\n          \
    \      }\n            }\n        }\n    }\n\n    U count() const { return tight_.empty()?0:tight_[0][sum_];\
    \ }\n\n    std::optional<U> kth(U k) const {\n        if(k>=count()) return std::nullopt;\n\
    \        U x=0;\n        auto remain=sum_;\n        bool tight=true;\n       \
    \ for(I i=0;i<digits_.size();++i) {\n            const auto lim=tight?digits_[i]:base_-1;\n\
    \            for(unsigned d=0;d<=lim && d<=remain;++d) {\n                const\
    \ bool next_tight=tight && d==digits_[i];\n                const auto ways=(next_tight?tight_:free_)[i+1][remain-d];\n\
    \                if(k>=ways) { k-=ways;continue; }\n                x=x*base_+d;\n\
    \                remain-=d;tight=next_tight;\n                break;\n       \
    \     }\n        }\n        return x;\n    }\n\n    std::optional<U> rank(U x)\
    \ const {\n        if(x>upper_ || !count()) return std::nullopt;\n        auto\
    \ digits=digits_;\n        for(auto i=digits.size();i-- >0;) { digits[i]=static_cast<unsigned>(x%base_);x/=base_;\
    \ }\n        auto remain=sum_;\n        U ans=0;\n        for(I i=0;i<digits.size();++i)\
    \ {\n            const auto c=digits[i];\n            if(c>remain) return std::nullopt;\n\
    \            for(unsigned d=0;d<c;++d) ans+=free_[i+1][remain-d];\n          \
    \  remain-=c;\n        }\n        if(remain) return std::nullopt;\n        return\
    \ ans;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/linear-algebra/BinaryQuadraticSpectrum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BinaryQuadraticSpectrum.hpp.html\n\
    #include <array>\n#line 7 \"daily/linear-algebra/BinaryQuadraticSpectrum.hpp\"\
    \n#include <span>\n#line 10 \"daily/linear-algebra/BinaryQuadraticSpectrum.hpp\"\
    \n\nnamespace eez::daily {\nstruct BinaryQuadraticBias {\n    int sign;      \
    \ // 0, +1, or -1\n    unsigned exponent;\n};\nstruct BinaryQuadraticCount { std::uint64_t\
    \ value=0;bool two_to_64=false; };\n\n// q(x) = constant + linear*x + sum_{i<j}\
    \ upper[i][j]*x_i*x_j over F2.\nclass BinaryQuadraticSpectrum {\n    using U=std::uint64_t;\n\
    \    struct Step { U first,second,a,b; };\n    unsigned n_=0;\n    U all_=0,remaining_=0,linear_;\n\
    \    bool constant_;\n    std::vector<Step> steps_;\n\npublic:\n    explicit BinaryQuadraticSpectrum(std::span<const\
    \ U> upper,U linear=0,bool constant=false)\n        : linear_(linear),constant_(constant)\
    \ {\n        if(upper.size()>64) throw std::invalid_argument(\"quadratic form\
    \ dimension exceeds 64\");\n        n_=static_cast<unsigned>(upper.size());\n\
    \        all_=n_==64?~U{0}:(U{1}<<n_)-1;\n        remaining_=all_;\n        if(linear_&~all_)\
    \ throw std::invalid_argument(\"quadratic linear mask outside dimension\");\n\
    \        std::array<U,64> adj{};\n        for(unsigned i=0;i<n_;++i) {\n     \
    \       const auto bit=U{1}<<i;\n            if(upper[i]&(~all_|bit|(bit-1)))\
    \ throw std::invalid_argument(\"quadratic row not upper triangular\");\n     \
    \       adj[i]|=upper[i];\n            for(auto b=upper[i];b;b&=b-1) adj[std::countr_zero(b)]|=bit;\n\
    \        }\n        while(remaining_) {\n            auto p=remaining_;\n    \
    \        while(p && !(adj[std::countr_zero(p)]&remaining_)) p&=p-1;\n        \
    \    if(!p) break;\n            const auto i=std::countr_zero(p),j=std::countr_zero(adj[i]&remaining_);\n\
    \            const U x=U{1}<<i,y=U{1}<<j;\n            remaining_^=x|y;\n    \
    \        const auto a=adj[i]&remaining_,b=adj[j]&remaining_;\n            steps_.push_back({x,y,a,b});\n\
    \            for(auto r=remaining_;r;r&=r-1) {\n                const auto k=std::countr_zero(r);\n\
    \                const auto bit=U{1}<<k;\n                if(a&bit) adj[k]^=b&~bit;\n\
    \                if(b&bit) adj[k]^=a&~bit;\n            }\n        }\n    }\n\n\
    \    BinaryQuadraticBias walsh(std::uint64_t frequency=0) const {\n        if(frequency&~all_)\
    \ throw std::out_of_range(\"quadratic frequency mask outside dimension\");\n \
    \       auto l=linear_^frequency;\n        bool c=constant_;\n        for(const\
    \ auto& s:steps_) {\n            const bool a0=(l&s.first)!=0,b0=(l&s.second)!=0;\n\
    \            c^=a0 && b0;\n            l^=s.a&s.b;\n            if(a0) l^=s.b;\n\
    \            if(b0) l^=s.a;\n        }\n        if(l&remaining_) return {0,0};\n\
    \        return {c?-1:1,n_-static_cast<unsigned>(steps_.size())};\n    }\n\n \
    \   // Result indexes 0 and 1 for q(x)+dot(frequency,x).\n    std::array<BinaryQuadraticCount,2>\
    \ counts(std::uint64_t frequency=0) const {\n        const auto bias=walsh(frequency);\n\
    \        std::array<BinaryQuadraticCount,2> out{};\n        if(bias.sign && bias.exponent==n_)\
    \ {\n            out[bias.sign<0]=n_==64?BinaryQuadraticCount{0,true}:BinaryQuadraticCount{U{1}<<n_,false};\n\
    \        } else {\n            const auto half=U{1}<<(n_-1);\n            const\
    \ auto delta=bias.sign?U{1}<<(bias.exponent-1):0;\n            out[0].value=bias.sign<0?half-delta:half+delta;\n\
    \            out[1].value=bias.sign<0?half+delta:half-delta;\n        }\n    \
    \    return out;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/SymmetricPolynomialIdentities.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/SymmetricPolynomialIdentities.hpp.html\n\
    #line 9 \"daily/math/SymmetricPolynomialIdentities.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Elementary and complete coefficients include entry 0=1. Power sums start\
    \ at p_1.\nnamespace symmetric_identities_detail {\ntemplate<class T>\nvoid require_constant(std::span<const\
    \ T> e) {\n    if(e.empty() || !(e[0]==T{1})) throw std::invalid_argument(\"elementary\
    \ coefficients need constant one\");\n}\n}  // namespace symmetric_identities_detail\n\
    \ntemplate<class T>\nstd::vector<T> power_sums_from_elementary(std::span<const\
    \ T> e,std::size_t n) {\n    symmetric_identities_detail::require_constant(e);\n\
    \    std::vector<T> p(n,T{0});\n    for(std::size_t k=1;k<=n;++k) {\n        T\
    \ v{0};\n        for(std::size_t i=1;i<=std::min(k,e.size()-1);++i) {\n      \
    \      const auto term=e[i]*(i==k?static_cast<T>(k):p[k-i-1]);\n            v=i%2?v+term:v-term;\n\
    \        }\n        p[k-1]=v;\n    }\n    return p;\n}\n\ntemplate<class T>\n\
    std::vector<T> complete_symmetric_from_elementary(std::span<const T> e,std::size_t\
    \ n) {\n    symmetric_identities_detail::require_constant(e);\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"symmetric row too large\");\n    std::vector<T> h(n+1,T{0});\n\
    \    h[0]=T{1};\n    for(std::size_t k=1;k<=n;++k)\n        for(std::size_t i=1;i<=std::min(k,e.size()-1);++i)\n\
    \            h[k]=i%2?h[k]+e[i]*h[k-i]:h[k]-e[i]*h[k-i];\n    return h;\n}\n\n\
    template<class F>\nstd::vector<F> elementary_from_power_sums(std::span<const F>\
    \ p) {\n    if(p.size()==std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    symmetric row too large\");\n    std::vector<F> e(p.size()+1,F{0});\n    e[0]=F{1};\n\
    \    for(std::size_t k=1;k<=p.size();++k) {\n        F v{0};\n        for(std::size_t\
    \ i=1;i<=k;++i)\n            v=i%2?v+e[k-i]*p[i-1]:v-e[k-i]*p[i-1];\n        const\
    \ auto d=static_cast<F>(k);\n        if(d==F{0}) throw std::domain_error(\"Newton\
    \ identity denominator is not a unit\");\n        const F inverse=[&] {\n    \
    \        if constexpr(requires { d.inv(); }) return d.inv();\n            else\
    \ return F{1}/d;\n        }();\n        if(!(inverse*d==F{1})) throw std::domain_error(\"\
    Newton identity denominator is not a unit\");\n        e[k]=v*inverse;\n    }\n\
    \    return e;\n}\n}  // namespace eez::daily\n#line 14 \"tests/daily_quadratic_rank_and_symmetric.cpp\"\
    \n#include <random>\n#line 16 \"tests/daily_quadratic_rank_and_symmetric.cpp\"\
    \n#include <type_traits>\n#line 18 \"tests/daily_quadratic_rank_and_symmetric.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing I=std::size_t;\n\
    using R=ModInt<8>;\nusing F=ModInt<101>;\n\nstruct Matrix {\n    std::array<R,4>\
    \ a{};\n    explicit Matrix(int k=0):a{R(k),R(0),R(0),R(k)} {}\n    friend bool\
    \ operator==(const Matrix&,const Matrix&)=default;\n    Matrix& operator+=(const\
    \ Matrix& y) { for(I i=0;i<4;++i) a[i]+=y.a[i];return *this; }\n    friend Matrix\
    \ operator+(Matrix x,const Matrix& y) { return x+=y; }\n    friend Matrix operator-(Matrix\
    \ x,const Matrix& y) { for(I i=0;i<4;++i) x.a[i]-=y.a[i];return x; }\n    friend\
    \ Matrix operator*(const Matrix& x,const Matrix& y) {\n        Matrix r;\n   \
    \     for(I i=0;i<2;++i) for(I j=0;j<2;++j) for(I k=0;k<2;++k)\n            r.a[2*i+j]+=x.a[2*i+k]*y.a[2*k+j];\n\
    \        return r;\n    }\n};\n\nunsigned digit_sum(U x,unsigned b) {\n    unsigned\
    \ s=0;\n    while(x) { s+=static_cast<unsigned>(x%b);x/=b; }\n    return s;\n\
    }\n\ntemplate<class T>\nvoid symmetric_test(const std::vector<T>& roots,I n) {\n\
    \    std::vector<T> elem(n+1),complete(n+1),p(n);\n    elem[0]=complete[0]=T(1);\n\
    \    for(const auto x:roots) {\n        auto pow=x;\n        for(I i=1;i<=n;++i)\
    \ {\n            p[i-1]+=pow;\n            pow*=x;\n        }\n        for(auto\
    \ i=n;i>0;--i) elem[i]+=x*elem[i-1];\n        for(I i=1;i<=n;++i) complete[i]+=x*complete[i-1];\n\
    \    }\n    assert(power_sums_from_elementary<T>(elem,n)==p);\n    assert(complete_symmetric_from_elementary<T>(elem,n)==complete);\n\
    \    if constexpr(std::is_same_v<T,F>) assert(elementary_from_power_sums<T>(p)==elem);\n\
    }\n\nint main() {\n    constexpr auto max=std::numeric_limits<U>::max();\n   \
    \ std::mt19937_64 rng(918342);\n    for(int t=0;t<650;++t) {\n        const unsigned\
    \ n=rng()%13;\n        const U size=U{1}<<n;\n        const U linear=rng()&(size-1);\n\
    \        const bool constant=(rng()&1)!=0;\n        std::vector<U> upper(n);\n\
    \        for(unsigned i=0;i<n;++i) upper[i]=(rng()&(size-1))&~((U{1}<<(i+1))-1);\n\
    \        const BinaryQuadraticSpectrum quad(upper,linear,constant);\n        std::vector<long\
    \ long> want(size);\n        for(U x=0;x<size;++x) {\n            auto v=static_cast<unsigned>(constant)+std::popcount(x&linear);\n\
    \            for(unsigned i=0;i<n;++i) if((x>>i)&1) v+=std::popcount(x&upper[i]);\n\
    \            want[x]=(v&1)?-1:1;\n        }\n        walsh_hadamard(want);\n \
    \       for(U f=0;f<size;++f) {\n            const auto got=quad.walsh(f);\n \
    \           assert(got.sign*(1LL<<got.exponent)==want[f]);\n            const\
    \ auto hist=quad.counts(f);\n            assert(!hist[0].two_to_64 && !hist[1].two_to_64\
    \ && hist[0].value+hist[1].value==size);\n            assert(static_cast<long\
    \ long>(hist[0].value)-static_cast<long long>(hist[1].value)==want[f]);\n    \
    \    }\n    }\n    {\n        std::vector<U> rows(64);\n        assert(BinaryQuadraticSpectrum(rows).counts()[0].two_to_64);\n\
    \        assert(BinaryQuadraticSpectrum(rows,0,true).counts()[1].two_to_64);\n\
    \        const auto balance=BinaryQuadraticSpectrum(rows,U{1}<<63).counts();\n\
    \        assert(balance[0].value==(U{1}<<63) && balance[1].value==(U{1}<<63));\n\
    \        for(unsigned i=0;i<64;i+=2) rows[i]=U{1}<<(i+1);\n        const BinaryQuadraticSpectrum\
    \ q(rows);\n        for(int i=0;i<4000;++i) {\n            const auto f=rng();\n\
    \            const auto b=q.walsh(f);\n            const int sign=std::popcount((f>>1)&f&0x5555555555555555ULL)%2?-1:1;\n\
    \            assert(b.sign==sign && b.exponent==32);\n        }\n    }\n\n   \
    \ for(int t=0;t<1100;++t) {\n        const U upper=rng()%18000;\n        const\
    \ unsigned base=2+rng()%35,sum=rng()%70;\n        const DigitSumIndex idx(upper,base,sum);\n\
    \        std::vector<U> want;\n        for(U i=0;i<=upper;++i) if(digit_sum(i,base)==sum)\
    \ want.push_back(i);\n        assert(idx.count()==want.size());\n        for(I\
    \ i=0;i<want.size();++i) {\n            assert(idx.kth(i)==want[i]);\n       \
    \     assert(idx.rank(want[i])==i);\n        }\n        assert(!idx.kth(want.size())\
    \ && !idx.rank(upper+1));\n    }\n    {\n        std::vector<U> choose(65);choose[0]=1;\n\
    \        for(I i=1;i<=64;++i) for(auto j=i;j>0;--j) choose[j]+=choose[j-1];\n\
    \        for(unsigned s=0;s<=64;++s) {\n            const DigitSumIndex idx(max,2,s);\n\
    \            assert(idx.count()==choose[s]);\n            const U first=s==64?max:(U{1}<<s)-1;\n\
    \            const U last=s==0?0:max^((U{1}<<(64-s))-1);\n            assert(idx.kth(0)==first\
    \ && idx.kth(choose[s]-1)==last);\n            assert(idx.rank(first)==0 && idx.rank(last)==choose[s]-1);\n\
    \        }\n        for(unsigned base=2;base<=36;++base) for(int t=0;t<10;++t)\
    \ {\n            const auto x=rng();const auto s=digit_sum(x,base);\n        \
    \    const DigitSumIndex idx(max,base,s);\n            const auto k=idx.rank(x);\n\
    \            assert(k && idx.kth(*k)==x);\n        }\n    }\n\n    for(int t=0;t<310;++t)\
    \ {\n        const I n=I{1}<<(rng()%9);\n        std::vector<Matrix> a(n),b(n);\n\
    \        for(auto& x:a) for(auto& r:x.a) r=R(rng());\n        for(auto& x:b) for(auto&\
    \ r:x.a) r=R(rng());\n        for(const bool by_union:{false,true}) {\n      \
    \      std::vector<Matrix> want(std::countr_zero(n)+1);\n            for(I i=0;i<n;++i)\
    \ for(I j=0;j<n;++j) want[std::popcount(by_union?i|j:i&j)]+=a[i]*b[j];\n     \
    \       assert(subset_intersection_histogram(a,b,by_union)==want);\n        }\n\
    \    }\n    {\n        constexpr unsigned d=18;\n        std::vector<U> a(I{1}<<d,1),choose(d+1);\n\
    \        choose[0]=1;\n        for(unsigned i=1;i<=d;++i) for(auto j=i;j>0;--j)\
    \ choose[j]+=choose[j-1];\n        const auto i=subset_intersection_histogram(a,a),u=subset_intersection_histogram(a,a,true);\n\
    \        U pow=1;\n        for(unsigned k=0;k<=d;++k) {\n            assert(u[k]==i[d-k]\
    \ && u[k]==choose[k]*pow);\n            pow*=3;\n        }\n    }\n\n    for(int\
    \ t=0;t<1600;++t) {\n        const I n=rng()%45,m=rng()%30;\n        std::vector<F>\
    \ roots(m);\n        std::vector<R> r(m);\n        for(I i=0;i<m;++i) { const\
    \ auto x=rng();roots[i]=F(x);r[i]=R(x); }\n        symmetric_test(roots,n);symmetric_test(r,n);\n\
    \    }\n    bool rejected=false;\n    try { (void)elementary_from_power_sums<R>(std::vector<R>{1,1});\
    \ }\n    catch(const std::domain_error&) { rejected=true; }\n    assert(rejected);\n\
    }\n"
  code: "#include \"../daily/convolution/SubsetIntersectionHistogram.hpp\"\n#include\
    \ \"../daily/convolution/WalshHadamard.hpp\"\n#include \"../daily/dp/DigitSumIndex.hpp\"\
    \n#include \"../daily/linear-algebra/BinaryQuadraticSpectrum.hpp\"\n#include \"\
    ../daily/math/ModInt.hpp\"\n#include \"../daily/math/SymmetricPolynomialIdentities.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <vector>\n\nusing namespace\
    \ eez::daily;\nusing U=std::uint64_t;\nusing I=std::size_t;\nusing R=ModInt<8>;\n\
    using F=ModInt<101>;\n\nstruct Matrix {\n    std::array<R,4> a{};\n    explicit\
    \ Matrix(int k=0):a{R(k),R(0),R(0),R(k)} {}\n    friend bool operator==(const\
    \ Matrix&,const Matrix&)=default;\n    Matrix& operator+=(const Matrix& y) { for(I\
    \ i=0;i<4;++i) a[i]+=y.a[i];return *this; }\n    friend Matrix operator+(Matrix\
    \ x,const Matrix& y) { return x+=y; }\n    friend Matrix operator-(Matrix x,const\
    \ Matrix& y) { for(I i=0;i<4;++i) x.a[i]-=y.a[i];return x; }\n    friend Matrix\
    \ operator*(const Matrix& x,const Matrix& y) {\n        Matrix r;\n        for(I\
    \ i=0;i<2;++i) for(I j=0;j<2;++j) for(I k=0;k<2;++k)\n            r.a[2*i+j]+=x.a[2*i+k]*y.a[2*k+j];\n\
    \        return r;\n    }\n};\n\nunsigned digit_sum(U x,unsigned b) {\n    unsigned\
    \ s=0;\n    while(x) { s+=static_cast<unsigned>(x%b);x/=b; }\n    return s;\n\
    }\n\ntemplate<class T>\nvoid symmetric_test(const std::vector<T>& roots,I n) {\n\
    \    std::vector<T> elem(n+1),complete(n+1),p(n);\n    elem[0]=complete[0]=T(1);\n\
    \    for(const auto x:roots) {\n        auto pow=x;\n        for(I i=1;i<=n;++i)\
    \ {\n            p[i-1]+=pow;\n            pow*=x;\n        }\n        for(auto\
    \ i=n;i>0;--i) elem[i]+=x*elem[i-1];\n        for(I i=1;i<=n;++i) complete[i]+=x*complete[i-1];\n\
    \    }\n    assert(power_sums_from_elementary<T>(elem,n)==p);\n    assert(complete_symmetric_from_elementary<T>(elem,n)==complete);\n\
    \    if constexpr(std::is_same_v<T,F>) assert(elementary_from_power_sums<T>(p)==elem);\n\
    }\n\nint main() {\n    constexpr auto max=std::numeric_limits<U>::max();\n   \
    \ std::mt19937_64 rng(918342);\n    for(int t=0;t<650;++t) {\n        const unsigned\
    \ n=rng()%13;\n        const U size=U{1}<<n;\n        const U linear=rng()&(size-1);\n\
    \        const bool constant=(rng()&1)!=0;\n        std::vector<U> upper(n);\n\
    \        for(unsigned i=0;i<n;++i) upper[i]=(rng()&(size-1))&~((U{1}<<(i+1))-1);\n\
    \        const BinaryQuadraticSpectrum quad(upper,linear,constant);\n        std::vector<long\
    \ long> want(size);\n        for(U x=0;x<size;++x) {\n            auto v=static_cast<unsigned>(constant)+std::popcount(x&linear);\n\
    \            for(unsigned i=0;i<n;++i) if((x>>i)&1) v+=std::popcount(x&upper[i]);\n\
    \            want[x]=(v&1)?-1:1;\n        }\n        walsh_hadamard(want);\n \
    \       for(U f=0;f<size;++f) {\n            const auto got=quad.walsh(f);\n \
    \           assert(got.sign*(1LL<<got.exponent)==want[f]);\n            const\
    \ auto hist=quad.counts(f);\n            assert(!hist[0].two_to_64 && !hist[1].two_to_64\
    \ && hist[0].value+hist[1].value==size);\n            assert(static_cast<long\
    \ long>(hist[0].value)-static_cast<long long>(hist[1].value)==want[f]);\n    \
    \    }\n    }\n    {\n        std::vector<U> rows(64);\n        assert(BinaryQuadraticSpectrum(rows).counts()[0].two_to_64);\n\
    \        assert(BinaryQuadraticSpectrum(rows,0,true).counts()[1].two_to_64);\n\
    \        const auto balance=BinaryQuadraticSpectrum(rows,U{1}<<63).counts();\n\
    \        assert(balance[0].value==(U{1}<<63) && balance[1].value==(U{1}<<63));\n\
    \        for(unsigned i=0;i<64;i+=2) rows[i]=U{1}<<(i+1);\n        const BinaryQuadraticSpectrum\
    \ q(rows);\n        for(int i=0;i<4000;++i) {\n            const auto f=rng();\n\
    \            const auto b=q.walsh(f);\n            const int sign=std::popcount((f>>1)&f&0x5555555555555555ULL)%2?-1:1;\n\
    \            assert(b.sign==sign && b.exponent==32);\n        }\n    }\n\n   \
    \ for(int t=0;t<1100;++t) {\n        const U upper=rng()%18000;\n        const\
    \ unsigned base=2+rng()%35,sum=rng()%70;\n        const DigitSumIndex idx(upper,base,sum);\n\
    \        std::vector<U> want;\n        for(U i=0;i<=upper;++i) if(digit_sum(i,base)==sum)\
    \ want.push_back(i);\n        assert(idx.count()==want.size());\n        for(I\
    \ i=0;i<want.size();++i) {\n            assert(idx.kth(i)==want[i]);\n       \
    \     assert(idx.rank(want[i])==i);\n        }\n        assert(!idx.kth(want.size())\
    \ && !idx.rank(upper+1));\n    }\n    {\n        std::vector<U> choose(65);choose[0]=1;\n\
    \        for(I i=1;i<=64;++i) for(auto j=i;j>0;--j) choose[j]+=choose[j-1];\n\
    \        for(unsigned s=0;s<=64;++s) {\n            const DigitSumIndex idx(max,2,s);\n\
    \            assert(idx.count()==choose[s]);\n            const U first=s==64?max:(U{1}<<s)-1;\n\
    \            const U last=s==0?0:max^((U{1}<<(64-s))-1);\n            assert(idx.kth(0)==first\
    \ && idx.kth(choose[s]-1)==last);\n            assert(idx.rank(first)==0 && idx.rank(last)==choose[s]-1);\n\
    \        }\n        for(unsigned base=2;base<=36;++base) for(int t=0;t<10;++t)\
    \ {\n            const auto x=rng();const auto s=digit_sum(x,base);\n        \
    \    const DigitSumIndex idx(max,base,s);\n            const auto k=idx.rank(x);\n\
    \            assert(k && idx.kth(*k)==x);\n        }\n    }\n\n    for(int t=0;t<310;++t)\
    \ {\n        const I n=I{1}<<(rng()%9);\n        std::vector<Matrix> a(n),b(n);\n\
    \        for(auto& x:a) for(auto& r:x.a) r=R(rng());\n        for(auto& x:b) for(auto&\
    \ r:x.a) r=R(rng());\n        for(const bool by_union:{false,true}) {\n      \
    \      std::vector<Matrix> want(std::countr_zero(n)+1);\n            for(I i=0;i<n;++i)\
    \ for(I j=0;j<n;++j) want[std::popcount(by_union?i|j:i&j)]+=a[i]*b[j];\n     \
    \       assert(subset_intersection_histogram(a,b,by_union)==want);\n        }\n\
    \    }\n    {\n        constexpr unsigned d=18;\n        std::vector<U> a(I{1}<<d,1),choose(d+1);\n\
    \        choose[0]=1;\n        for(unsigned i=1;i<=d;++i) for(auto j=i;j>0;--j)\
    \ choose[j]+=choose[j-1];\n        const auto i=subset_intersection_histogram(a,a),u=subset_intersection_histogram(a,a,true);\n\
    \        U pow=1;\n        for(unsigned k=0;k<=d;++k) {\n            assert(u[k]==i[d-k]\
    \ && u[k]==choose[k]*pow);\n            pow*=3;\n        }\n    }\n\n    for(int\
    \ t=0;t<1600;++t) {\n        const I n=rng()%45,m=rng()%30;\n        std::vector<F>\
    \ roots(m);\n        std::vector<R> r(m);\n        for(I i=0;i<m;++i) { const\
    \ auto x=rng();roots[i]=F(x);r[i]=R(x); }\n        symmetric_test(roots,n);symmetric_test(r,n);\n\
    \    }\n    bool rejected=false;\n    try { (void)elementary_from_power_sums<R>(std::vector<R>{1,1});\
    \ }\n    catch(const std::domain_error&) { rejected=true; }\n    assert(rejected);\n\
    }\n"
  dependsOn:
  - daily/convolution/SubsetIntersectionHistogram.hpp
  - daily/dp/SubsetZeta.hpp
  - daily/convolution/WalshHadamard.hpp
  - daily/dp/DigitSumIndex.hpp
  - daily/linear-algebra/BinaryQuadraticSpectrum.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/SymmetricPolynomialIdentities.hpp
  isVerificationFile: false
  path: tests/daily_quadratic_rank_and_symmetric.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_quadratic_rank_and_symmetric.cpp
layout: document
redirect_from:
- /library/tests/daily_quadratic_rank_and_symmetric.cpp
- /library/tests/daily_quadratic_rank_and_symmetric.cpp.html
title: tests/daily_quadratic_rank_and_symmetric.cpp
---
