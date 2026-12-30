---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/dp/MatrixChainPlan.hpp
    title: "\u884C\u5217\u7A4D\u306E\u6700\u9069\u306A\u62EC\u308A\u65B9"
  - icon: ':heavy_check_mark:'
    path: daily/fps/ConsecutiveSampleShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\uFF08\u8A55\
      \u4FA1\u5024\uFF09\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':heavy_check_mark:'
    path: daily/math/CoprimeRectangleCounter.hpp
    title: "\u4E8C\u3064\u306E\u6574\u6570\u533A\u9593\u306E\u4E92\u3044\u306B\u7D20\
      \u306A\u7D44\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeFactorialIndex.hpp
    title: "\u5927\u304D\u306A\u968E\u4E57\u306E\u7D20\u6570\u6CD5\u8A08\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeSieve.hpp
    title: "\u7D20\u6570\u7BE9\u30FB\u6700\u5C0F\u7D20\u56E0\u6570"
  - icon: ':warning:'
    path: daily/math/WythoffGame.hpp
    title: "Wythoff \u30B2\u30FC\u30E0\u306E\u52DD\u6557\u3068\u5FC5\u52DD\u624B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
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
    \    return out;\n}\n}\n#line 2 \"daily/dp/MatrixChainPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MatrixChainPlan.hpp.html\n\
    #line 5 \"daily/dp/MatrixChainPlan.hpp\"\n#include <limits>\n#include <optional>\n\
    #line 10 \"daily/dp/MatrixChainPlan.hpp\"\n\nnamespace eez::daily {\nstruct MatrixChainStep\
    \ { std::size_t begin,split,end; };\nstruct MatrixChainPlan {\n    std::uint64_t\
    \ cost;\n    std::vector<MatrixChainStep> steps;\n};\n\n// Matrix i has shape\
    \ dimensions[i] x dimensions[i+1].\ninline std::optional<MatrixChainPlan> matrix_chain_plan(std::span<const\
    \ std::uint64_t> dimensions) {\n    using U=std::uint64_t;\n    using I=std::size_t;\n\
    \    constexpr auto max=std::numeric_limits<U>::max();\n    if(dimensions.empty())\
    \ throw std::invalid_argument(\"matrix chain requires at least one dimension\"\
    );\n    for(auto d:dimensions) if(!d) throw std::invalid_argument(\"matrix dimension\
    \ must be positive\");\n    const auto n=dimensions.size()-1;\n    std::vector<std::vector<std::optional<U>>>\
    \ dp(n+1,std::vector<std::optional<U>>(n+1));\n    std::vector<std::vector<I>>\
    \ pick(n+1,std::vector<I>(n+1));\n    for(I i=0;i<=n;++i) {\n        dp[i][i]=0;\n\
    \        if(i<n) dp[i][i+1]=0;\n    }\n    for(I len=2;len<=n;++len) for(I l=0;l<=n-len;++l)\
    \ {\n        const auto r=l+len;\n        if(dimensions[l]>max/dimensions[r])\
    \ continue;\n        const auto ac=dimensions[l]*dimensions[r];\n        for(auto\
    \ j=l+1;j<r;++j) {\n            if(!dp[l][j] || !dp[j][r] || ac>max/dimensions[j])\
    \ continue;\n            const auto op=ac*dimensions[j],x=*dp[l][j],y=*dp[j][r];\n\
    \            if(x>max-y || x+y>max-op) continue;\n            const auto cand=x+y+op;\n\
    \            if(!dp[l][r] || cand<*dp[l][r]) { dp[l][r]=cand;pick[l][r]=j; }\n\
    \        }\n    }\n    if(!dp[0][n]) return std::nullopt;\n    MatrixChainPlan\
    \ out{*dp[0][n],{}};\n    struct Frame { I l,r;bool done; };\n    std::vector<Frame>\
    \ stack{{0,n,false}};\n    while(!stack.empty()) {\n        const auto [l,r,done]=stack.back();stack.pop_back();\n\
    \        if(r-l<=1) continue;\n        const auto j=pick[l][r];\n        if(done)\
    \ out.steps.push_back({l,j,r});\n        else {\n            stack.push_back({l,r,true});\n\
    \            stack.push_back({j,r,false});\n            stack.push_back({l,j,false});\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"\
    daily/math/CoprimeRectangleCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/CoprimeRectangleCounter.hpp.html\n\
    #line 2 \"daily/math/PrimeSieve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeSieve.hpp.html\n\
    \n#include <cassert>\n#line 8 \"daily/math/PrimeSieve.hpp\"\n#include <utility>\n\
    #line 10 \"daily/math/PrimeSieve.hpp\"\n\nnamespace eez::daily {\n\nclass PrimeSieve\
    \ {\n    std::vector<std::uint32_t> least_, primes_;\n\npublic:\n    explicit\
    \ PrimeSieve(std::uint32_t n) {\n        if (n >= least_.max_size()) throw std::length_error(\"\
    prime sieve too large\");\n        least_.resize(std::size_t(n) + 1);\n      \
    \  if (n >= 1) least_[1] = 1;\n        for (std::uint64_t i = 2; i <= n; ++i)\
    \ {\n            const auto x = static_cast<std::uint32_t>(i);\n            if\
    \ (!least_[x]) {\n                least_[x] = x;\n                primes_.push_back(x);\n\
    \            }\n            for (auto p : primes_) {\n                const std::uint64_t\
    \ y = i * p;\n                if (y > n) break;\n                least_[y] = p;\n\
    \                if (p == least_[x]) break;\n            }\n        }\n    }\n\
    \n    std::uint32_t limit() const { return static_cast<std::uint32_t>(least_.size()\
    \ - 1); }\n    const std::vector<std::uint32_t>& primes() const { return primes_;\
    \ }\n    std::uint32_t least_factor(std::uint32_t x) const {\n        assert(x\
    \ <= limit());\n        return least_[x];\n    }\n    bool is_prime(std::uint32_t\
    \ x) const { return x >= 2 && least_factor(x) == x; }\n\n    std::vector<std::pair<std::uint32_t,\
    \ int>> factorize(std::uint32_t x) const {\n        assert(1 <= x && x <= limit());\n\
    \        std::vector<std::pair<std::uint32_t, int>> result;\n        while (x\
    \ > 1) {\n            const auto p = least_[x];\n            if (result.empty()\
    \ || result.back().first != p) result.emplace_back(p, 0);\n            ++result.back().second;\n\
    \            x /= p;\n        }\n        return result;\n    }\n\n    std::vector<std::uint32_t>\
    \ totients() const {\n        std::vector<std::uint32_t> phi(least_.size());\n\
    \        if (limit() >= 1) phi[1] = 1;\n        for (std::size_t x = 2; x < phi.size();\
    \ ++x) {\n            const auto p = least_[x];\n            const auto q = x\
    \ / p;\n            phi[x] = phi[q] * (least_[q] == p ? p : p - 1);\n        }\n\
    \        return phi;\n    }\n\n    std::vector<int> mobius() const {\n       \
    \ std::vector<int> mu(least_.size());\n        if (limit() >= 1) mu[1] = 1;\n\
    \        for (std::size_t x = 2; x < mu.size(); ++x) {\n            const auto\
    \ p = least_[x];\n            const auto q = x / p;\n            mu[x] = least_[q]\
    \ == p ? 0 : -mu[q];\n        }\n        return mu;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n#line 8 \"daily/math/CoprimeRectangleCounter.hpp\"\n#include <unordered_map>\n\
    #line 10 \"daily/math/CoprimeRectangleCounter.hpp\"\n\nnamespace eez::daily {\n\
    \n// Z controls result arithmetic. Use an exact signed integer or a modular type.\n\
    template<class Z>\nclass CoprimeRectangleCounter {\n    using U=std::uint64_t;\n\
    \    std::vector<std::int64_t> small_;\n    std::unordered_map<U,Z> memo_;\n\n\
    public:\n    explicit CoprimeRectangleCounter(std::uint32_t cutoff=100000) {\n\
    \        if(!cutoff) throw std::invalid_argument(\"Mertens cutoff must be positive\"\
    );\n        const auto mu=PrimeSieve(cutoff).mobius();\n        small_.resize(mu.size());\n\
    \        for(std::size_t i=1;i<mu.size();++i) small_[i]=small_[i-1]+mu[i];\n \
    \   }\n\n    Z mertens(U x) {\n        if(x<small_.size()) return Z(small_[x]);\n\
    \        if(const auto it=memo_.find(x);it!=memo_.end()) return it->second;\n\
    \        Z answer{1};\n        for(U l=2;l<=x;) {\n            const auto q=x/l,r=x/q;\n\
    \            answer=answer-Z(r-l+1)*mertens(q);\n            if(r==x) break;\n\
    \            l=r+1;\n        }\n        memo_.emplace(x,answer);\n        return\
    \ answer;\n    }\n\n    // 1<=a<=x, 1<=b<=y with gcd(a,b)=1.\n    Z count_leq(U\
    \ x,U y) {\n        const auto end=std::min(x,y);\n        Z answer{0};\n    \
    \    for(U l=1;l<=end;) {\n            const auto a=x/l,b=y/l,r=std::min(x/a,y/b);\n\
    \            const auto weight=mertens(r)-mertens(l-1);\n            answer=answer+weight*Z(a)*Z(b);\n\
    \            if(r==end) break;\n            l=r+1;\n        }\n        return\
    \ answer;\n    }\n\n    Z count_rectangle(U lx,U rx,U ly,U ry) {\n        if(lx>rx\
    \ || ly>ry) return Z{0};\n        if(!lx || !ly) throw std::invalid_argument(\"\
    positive coprime rectangle endpoints required\");\n        return count_leq(rx,ry)-count_leq(lx-1,ry)-count_leq(rx,ly-1)+count_leq(lx-1,ly-1);\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2 \"\
    daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 7 \"daily/math/ModInt.hpp\"\
    \n#include <istream>\n#include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P\
    \ >= 2);\n    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n\
    \    template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PrimeFactorialIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFactorialIndex.hpp.html\n\
    #line 2 \"daily/fps/ConsecutiveSampleShift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html\n\
    #line 9 \"daily/fps/ConsecutiveSampleShift.hpp\"\n\nnamespace eez::daily {\n\n\
    // Given f(0),...,f(n-1) for deg f<n over a field, find f(c),...,f(c+m-1).\ntemplate<class\
    \ T,class Convolution,class Inverse>\nstd::vector<T> consecutive_sample_shift(std::span<const\
    \ T> y,const T& c,std::size_t m,\n    const T& zero,const T& one,Convolution conv,Inverse\
    \ inv) {\n    const auto n=y.size();\n    if(!m||!n)return std::vector<T>(m,zero);\n\
    \    if(n==1)return std::vector<T>(m,y[0]);\n    if(n>std::numeric_limits<std::size_t>::max()-m)\n\
    \        throw std::length_error(\"sample-shift length overflows\");\n    T factorial=one,idx=one;\n\
    \    for(std::size_t i=1;i<n;++i){\n        factorial=factorial*idx;\n       \
    \ idx=idx+one;\n    }\n    if(factorial==zero)throw std::invalid_argument(\"sample\
    \ points must be distinct\");\n    std::vector<T> invfact(n,one);\n    invfact.back()=inv(factorial);\n\
    \    idx=idx-one;\n    const T start=c-idx;\n    for(std::size_t i=n-1;i>0;--i){invfact[i-1]=invfact[i]*idx;idx=idx-one;}\n\
    \    std::vector<T> weights(n,zero);\n    for(std::size_t i=0;i<n;++i){\n    \
    \    const auto j=n-1-i;\n        weights[i]=y[i]*invfact[i]*invfact[j];\n   \
    \     if(j&1)weights[i]=zero-weights[i];\n    }\n    const auto width=n+m-1;\n\
    \    std::vector<T> terms(width,zero),reciprocal(width,zero);\n    T product=one,t=start;\n\
    \    for(std::size_t i=0;i<width;++i){\n        terms[i]=t;reciprocal[i]=product;\n\
    \        if(!(t==zero))product=product*t;\n        t=t+one;\n    }\n    product=inv(product);\n\
    \    for(std::size_t i=width;i-- >0;){\n        if(terms[i]==zero)reciprocal[i]=zero;\n\
    \        else {\n            reciprocal[i]=reciprocal[i]*product;\n          \
    \  product=product*terms[i];\n        }\n    }\n    auto sum=conv(weights,reciprocal);\n\
    \    std::vector<T> values(m,zero);\n    product=one;\n    std::size_t zeros=0,zero_position=0;\n\
    \    const auto enter=[&](std::size_t i){\n        if(terms[i]==zero){++zeros;zero_position=i;}\n\
    \        else product=product*terms[i];\n    };\n    for(std::size_t i=0;i<n;++i)enter(i);\n\
    \    for(std::size_t j=0;j<m;++j){\n        const auto i=n-1+j;\n        if(zeros)values[j]=y[i-zero_position];\n\
    \        else if(i<sum.size())values[j]=sum[i]*product;\n        if(j+1<m){\n\
    \            if(terms[j]==zero)--zeros;\n            else product=product*reciprocal[j];\n\
    \            enter(i+1);\n        }\n    }\n    return values;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #line 4 \"daily/math/Factor64.hpp\"\n#include <array>\n#line 8 \"daily/math/Factor64.hpp\"\
    \n#include <numeric>\n#line 11 \"daily/math/Factor64.hpp\"\n\nnamespace eez::daily\
    \ {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline constexpr\
    \ std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\ninline\
    \ constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a, U b,\
    \ U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U a,\
    \ U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n      \
    \  if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s) {\n\
    \    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/math/IntegerKthRoot.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\n\
    #line 7 \"daily/math/IntegerKthRoot.hpp\"\n\nnamespace eez::daily {\n\ninline\
    \ constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned k) {\n  \
    \  if (!k) throw std::invalid_argument(\"zero root exponent\");\n    if (k ==\
    \ 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n    if\
    \ (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n        std::uint64_t\
    \ p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n            if (p > x /\
    \ a) return false;\n            p *= a;\n        }\n        return true;\n   \
    \ };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits - 1) / k + 1);\n\
    \    while (hi - lo > 1) {\n        const auto m = lo + (hi - lo) / 2;\n     \
    \   (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  // namespace eez::daily\n\
    #line 11 \"daily/math/PrimeFactorialIndex.hpp\"\n\nnamespace eez::daily {\n\n\
    // The convolution callback multiplies coefficient vectors over F, of characteristic\
    \ p.\ntemplate<class F>\nclass PrimeFactorialIndex {\n    using U=std::uint32_t;\n\
    \    U p_,limit_,block_=1;\n    std::vector<F> prefix_;\n\n    static F inverse(F\
    \ x) {\n        if constexpr(requires { x.inv(); }) return x.inv();\n        else\
    \ return F{1}/x;\n    }\n\npublic:\n    template<class Convolution>\n    PrimeFactorialIndex(U\
    \ prime,U max_n,Convolution multiply) : p_(prime),limit_(max_n) {\n        if(!is_prime_64(p_)\
    \ || max_n>=p_ || !(F(p_)==F{0}) || F{0}==F{1})\n            throw std::invalid_argument(\"\
    factorial needs prime field and max_n below characteristic\");\n        if(!max_n)\
    \ { prefix_={F{1}};return; }\n        block_=static_cast<U>(std::bit_ceil(integer_kth_root(max_n,2)));\n\
    \        const auto chunks=max_n/block_;\n        std::vector<F> samples{F{1},F(std::uint64_t(block_)+1)};\n\
    \        const auto inv_block=inverse(F(block_));\n        const auto shift=[&](F\
    \ start,std::size_t length) {\n            return consecutive_sample_shift<F>(samples,start,length,F{0},F{1},multiply,inverse);\n\
    \        };\n        for(U b=1;b<block_;b*=2) {\n            const auto tail=shift(F(b+1),b);\n\
    \            const auto other=shift(F(b)*inv_block,2*b+1);\n            samples.insert(samples.end(),tail.begin(),tail.end());\n\
    \            for(std::size_t i=0;i<samples.size();++i) samples[i]=samples[i]*other[i];\n\
    \        }\n        if(chunks>samples.size()) {\n            const auto tail=shift(F(samples.size()),chunks-samples.size());\n\
    \            samples.insert(samples.end(),tail.begin(),tail.end());\n        }\n\
    \        prefix_.assign(std::size_t(chunks)+1,F{1});\n        for(U j=0;j<chunks;++j)\
    \ prefix_[j+1]=prefix_[j]*samples[j];\n    }\n\n    F factorial(std::uint64_t\
    \ n) const {\n        if(n>=p_) return F{0};\n        if(n>limit_) throw std::out_of_range(\"\
    factorial beyond indexed limit\");\n        const auto chunks=n/block_;\n    \
    \    auto answer=prefix_[chunks];\n        for(auto j=chunks*block_+1;j<=n;++j)\
    \ answer=answer*F(j);\n        return answer;\n    }\n};\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/WythoffGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/WythoffGame.hpp.html\n\
    #line 6 \"daily/math/WythoffGame.hpp\"\n\nnamespace eez::daily {\nnamespace wythoff_detail\
    \ {\n// A_k=floor(phi*k); for x>=k, x<=A_k iff x*(x-k)<=k*k.\ntemplate<class Z>\n\
    bool at_least(const Z& k,const Z& x) { return x<k || x*(x-k)<=k*k; }\n\ntemplate<class\
    \ Z>\nZ lower_point(const Z& k) {\n    Z l=k,r=k+k;\n    while(l<r) {\n      \
    \  const Z mid=l+(r-l+Z{1})/Z{2};\n        if(at_least(k,mid)) l=mid;\n      \
    \  else r=mid-Z{1};\n    }\n    return l;\n}\n\ntemplate<class Z,class Test>\n\
    Z first_true(const Z& limit,Test test) {\n    Z l{0},r=limit;\n    while(l<r)\
    \ {\n        const Z mid=l+(r-l)/Z{2};\n        if(test(mid)) r=mid;\n       \
    \ else l=mid+Z{1};\n    }\n    return l;\n}\n}  // namespace wythoff_detail\n\n\
    // Returns one move to a cold position, preserving the input pile order.\ntemplate<class\
    \ Z>\nstd::optional<std::pair<Z,Z>> wythoff_winning_move(Z a,Z b) {\n    using\
    \ namespace wythoff_detail;\n    if(a<Z{0} || b<Z{0}) throw std::invalid_argument(\"\
    negative Wythoff heap\");\n    const auto swapped=b<a;\n    if(swapped) std::swap(a,b);\n\
    \    const Z d=b-a;\n    Z x=a,y=b;\n    if(at_least(d,a)) {\n        const Z\
    \ next=a+Z{1};\n        if(!at_least(d,next)) return std::nullopt;\n        const\
    \ Z k=first_true(a,[&](const Z& i){return at_least(i,a);});\n        const Z k_next=a+Z{1};\n\
    \        if(!at_least(k,k_next)) y=a+k;\n        else {\n            const Z j=first_true(a,[&](const\
    \ Z& i) {\n                const Z rest=a-i;\n                return at_least(i,rest);\n\
    \            });\n            y=a-j;\n        }\n    } else {\n        x=lower_point(d);\n\
    \        y=x+d;\n    }\n    if(swapped) std::swap(x,y);\n    return std::pair<Z,Z>{x,y};\n\
    }\n}  // namespace eez::daily\n#line 13 \"tests/daily_factorial_coprime_and_chain.cpp\"\
    \n#include <random>\n#include <set>\n#line 17 \"tests/daily_factorial_coprime_and_chain.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing I=std::size_t;\n\
    using L=long long;\n\ntemplate<unsigned P>\nvoid check_factorials() {\n    using\
    \ F=ModInt<P>;\n    for(unsigned max:{0U,1U,P/2,P-1}) {\n        const PrimeFactorialIndex<F>\
    \ index(P,max,[](const auto& a,const auto& b) {\n            std::vector<F> out(a.size()+b.size()-1);\n\
    \            for(I i=0;i<a.size();++i) for(I j=0;j<b.size();++j) out[i+j]+=a[i]*b[j];\n\
    \            return out;\n        });\n        F ref=1;\n        for(unsigned\
    \ i=0;i<=max;++i) {\n            if(i) ref*=F(i);\n            assert(index.factorial(i)==ref);\n\
    \        }\n        assert(index.factorial(P)==F(0) && index.factorial(std::numeric_limits<U>::max())==F(0));\n\
    \    }\n}\n\nint main() {\n    check_factorials<2>();\n    check_factorials<3>();\n\
    \    check_factorials<5>();\n    check_factorials<17>();\n    check_factorials<101>();\n\
    \    check_factorials<1009>();\n    {\n        using F=ntt998::mint;\n       \
    \ constexpr auto p=ntt998::mod;\n        const PrimeFactorialIndex<F> a(p,p-1,ntt998::convolution);\n\
    \        F tail=1;\n        for(unsigned i=1;i<=15000;++i) {\n            assert(a.factorial(p-i)*tail==F(p-1));\n\
    \            tail*=F(p-i);\n        }\n        F prefix=1;\n        for(unsigned\
    \ i=1;i<=1300000;++i) {\n            prefix*=F(i);\n            if(i%5003==0)\
    \ assert(a.factorial(i)==prefix);\n        }\n    }\n\n    std::mt19937_64 rng(1113458);\n\
    \    CoprimeRectangleCounter<L> c(13);\n    for(int rep=0;rep<1700;++rep) {\n\
    \        const U a=1+rng()%65,b=a+rng()%82,u=1+rng()%54,v=u+rng()%87;\n      \
    \  L want=0;\n        for(U i=a;i<=b;++i) for(U j=u;j<=v;++j) want+=std::gcd(i,j)==1;\n\
    \        assert(c.count_rectangle(a,b,u,v)==want);\n    }\n    {\n        const\
    \ unsigned n=230000;\n        const auto phi=PrimeSieve(n).totients();\n     \
    \   const auto sum=std::accumulate(phi.begin(),phi.end(),L{0});\n        assert(c.count_leq(n,n)==2*sum-1);\n\
    \        assert(c.count_leq(0,n)==0 && c.count_rectangle(7,6,1,9)==0);\n     \
    \   using F=ModInt<998244353>;\n        CoprimeRectangleCounter<F> modular(20);\n\
    \        assert(modular.count_leq(std::numeric_limits<U>::max(),1)==F(std::numeric_limits<U>::max()));\n\
    \    }\n\n    for(int rep=0;rep<1800;++rep) {\n        std::vector<U> d(1+rng()%10);\n\
    \        for(auto& x:d) x=1+rng()%15;\n        const I n=d.size()-1;\n       \
    \ const auto enumerate=[&](auto&& self,I l,I r)->std::vector<U> {\n          \
    \  if(r-l<=1) return {0};\n            std::vector<U> all;\n            for(auto\
    \ j=l+1;j<r;++j) {\n                const auto a=self(self,l,j),b=self(self,j,r);\n\
    \                for(auto x:a) for(auto y:b) all.push_back(x+y+d[l]*d[j]*d[r]);\n\
    \            }\n            return all;\n        };\n        const auto all=enumerate(enumerate,0,n);\n\
    \        const auto ans=matrix_chain_plan(d).value();\n        assert(ans.cost==*std::min_element(all.begin(),all.end()));\n\
    \        std::set<std::pair<I,I>> active;\n        for(I i=0;i<n;++i) active.emplace(i,i+1);\n\
    \        U cost=0;\n        for(const auto [a,b,c]:ans.steps) {\n            assert(active.erase({a,b})==1\
    \ && active.erase({b,c})==1);\n            active.emplace(a,c);\n            cost+=d[a]*d[b]*d[c];\n\
    \        }\n        assert(cost==ans.cost && (!n || (active.size()==1 && active.contains({0,n}))));\n\
    \    }\n    {\n        constexpr auto max=std::numeric_limits<U>::max();\n   \
    \     assert(matrix_chain_plan(std::vector<U>{max,1,1})->cost==max);\n       \
    \ assert(!matrix_chain_plan(std::vector<U>{max,1,2}));\n        const auto half_big=max/2+10;\n\
    \        const auto possible=matrix_chain_plan(std::vector<U>{1,half_big,1,1});\n\
    \        assert(possible && possible->cost==half_big+1);\n    }\n\n    constexpr\
    \ int n=160;\n    std::vector<std::vector<bool>> win(n+1,std::vector<bool>(n+1));\n\
    \    for(int x=0;x<=n;++x) for(int y=0;y<=n;++y) {\n        bool w=false;\n  \
    \      for(int t=1;t<=x;++t) w|=!win[x-t][y];\n        for(int t=1;t<=y;++t) w|=!win[x][y-t];\n\
    \        for(int t=1;t<=std::min(x,y);++t) w|=!win[x-t][y-t];\n        win[x][y]=w;\n\
    \        const auto m=wythoff_winning_move(x,y);\n        assert(bool(m)==w);\n\
    \        if(m) {\n            const auto [u,v]=*m;\n            assert(u<=x &&\
    \ v<=y && (u!=x || v!=y));\n            assert(u==x || v==y || x-u==y-v);\n  \
    \          assert(!win[u][v]);\n        }\n    }\n    for(L i=1,k=1,j=1;i<=40;++i)\
    \ {\n        const L a=j-(i%2==0),b=a+k;\n        assert(!wythoff_winning_move(a,b));\n\
    \        const auto r=wythoff_winning_move(a,b+1);\n        assert(r && !wythoff_winning_move(r->first,r->second));\n\
    \        const auto t=k+j;k=j;j=t;\n    }\n}\n"
  code: "#include \"../daily/convolution/ntt998.hpp\"\n#include \"../daily/dp/MatrixChainPlan.hpp\"\
    \n#include \"../daily/math/CoprimeRectangleCounter.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include \"../daily/math/PrimeFactorialIndex.hpp\"\n#include \"../daily/math/WythoffGame.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n#include <set>\n#include\
    \ <utility>\n#include <vector>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    using I=std::size_t;\nusing L=long long;\n\ntemplate<unsigned P>\nvoid check_factorials()\
    \ {\n    using F=ModInt<P>;\n    for(unsigned max:{0U,1U,P/2,P-1}) {\n       \
    \ const PrimeFactorialIndex<F> index(P,max,[](const auto& a,const auto& b) {\n\
    \            std::vector<F> out(a.size()+b.size()-1);\n            for(I i=0;i<a.size();++i)\
    \ for(I j=0;j<b.size();++j) out[i+j]+=a[i]*b[j];\n            return out;\n  \
    \      });\n        F ref=1;\n        for(unsigned i=0;i<=max;++i) {\n       \
    \     if(i) ref*=F(i);\n            assert(index.factorial(i)==ref);\n       \
    \ }\n        assert(index.factorial(P)==F(0) && index.factorial(std::numeric_limits<U>::max())==F(0));\n\
    \    }\n}\n\nint main() {\n    check_factorials<2>();\n    check_factorials<3>();\n\
    \    check_factorials<5>();\n    check_factorials<17>();\n    check_factorials<101>();\n\
    \    check_factorials<1009>();\n    {\n        using F=ntt998::mint;\n       \
    \ constexpr auto p=ntt998::mod;\n        const PrimeFactorialIndex<F> a(p,p-1,ntt998::convolution);\n\
    \        F tail=1;\n        for(unsigned i=1;i<=15000;++i) {\n            assert(a.factorial(p-i)*tail==F(p-1));\n\
    \            tail*=F(p-i);\n        }\n        F prefix=1;\n        for(unsigned\
    \ i=1;i<=1300000;++i) {\n            prefix*=F(i);\n            if(i%5003==0)\
    \ assert(a.factorial(i)==prefix);\n        }\n    }\n\n    std::mt19937_64 rng(1113458);\n\
    \    CoprimeRectangleCounter<L> c(13);\n    for(int rep=0;rep<1700;++rep) {\n\
    \        const U a=1+rng()%65,b=a+rng()%82,u=1+rng()%54,v=u+rng()%87;\n      \
    \  L want=0;\n        for(U i=a;i<=b;++i) for(U j=u;j<=v;++j) want+=std::gcd(i,j)==1;\n\
    \        assert(c.count_rectangle(a,b,u,v)==want);\n    }\n    {\n        const\
    \ unsigned n=230000;\n        const auto phi=PrimeSieve(n).totients();\n     \
    \   const auto sum=std::accumulate(phi.begin(),phi.end(),L{0});\n        assert(c.count_leq(n,n)==2*sum-1);\n\
    \        assert(c.count_leq(0,n)==0 && c.count_rectangle(7,6,1,9)==0);\n     \
    \   using F=ModInt<998244353>;\n        CoprimeRectangleCounter<F> modular(20);\n\
    \        assert(modular.count_leq(std::numeric_limits<U>::max(),1)==F(std::numeric_limits<U>::max()));\n\
    \    }\n\n    for(int rep=0;rep<1800;++rep) {\n        std::vector<U> d(1+rng()%10);\n\
    \        for(auto& x:d) x=1+rng()%15;\n        const I n=d.size()-1;\n       \
    \ const auto enumerate=[&](auto&& self,I l,I r)->std::vector<U> {\n          \
    \  if(r-l<=1) return {0};\n            std::vector<U> all;\n            for(auto\
    \ j=l+1;j<r;++j) {\n                const auto a=self(self,l,j),b=self(self,j,r);\n\
    \                for(auto x:a) for(auto y:b) all.push_back(x+y+d[l]*d[j]*d[r]);\n\
    \            }\n            return all;\n        };\n        const auto all=enumerate(enumerate,0,n);\n\
    \        const auto ans=matrix_chain_plan(d).value();\n        assert(ans.cost==*std::min_element(all.begin(),all.end()));\n\
    \        std::set<std::pair<I,I>> active;\n        for(I i=0;i<n;++i) active.emplace(i,i+1);\n\
    \        U cost=0;\n        for(const auto [a,b,c]:ans.steps) {\n            assert(active.erase({a,b})==1\
    \ && active.erase({b,c})==1);\n            active.emplace(a,c);\n            cost+=d[a]*d[b]*d[c];\n\
    \        }\n        assert(cost==ans.cost && (!n || (active.size()==1 && active.contains({0,n}))));\n\
    \    }\n    {\n        constexpr auto max=std::numeric_limits<U>::max();\n   \
    \     assert(matrix_chain_plan(std::vector<U>{max,1,1})->cost==max);\n       \
    \ assert(!matrix_chain_plan(std::vector<U>{max,1,2}));\n        const auto half_big=max/2+10;\n\
    \        const auto possible=matrix_chain_plan(std::vector<U>{1,half_big,1,1});\n\
    \        assert(possible && possible->cost==half_big+1);\n    }\n\n    constexpr\
    \ int n=160;\n    std::vector<std::vector<bool>> win(n+1,std::vector<bool>(n+1));\n\
    \    for(int x=0;x<=n;++x) for(int y=0;y<=n;++y) {\n        bool w=false;\n  \
    \      for(int t=1;t<=x;++t) w|=!win[x-t][y];\n        for(int t=1;t<=y;++t) w|=!win[x][y-t];\n\
    \        for(int t=1;t<=std::min(x,y);++t) w|=!win[x-t][y-t];\n        win[x][y]=w;\n\
    \        const auto m=wythoff_winning_move(x,y);\n        assert(bool(m)==w);\n\
    \        if(m) {\n            const auto [u,v]=*m;\n            assert(u<=x &&\
    \ v<=y && (u!=x || v!=y));\n            assert(u==x || v==y || x-u==y-v);\n  \
    \          assert(!win[u][v]);\n        }\n    }\n    for(L i=1,k=1,j=1;i<=40;++i)\
    \ {\n        const L a=j-(i%2==0),b=a+k;\n        assert(!wythoff_winning_move(a,b));\n\
    \        const auto r=wythoff_winning_move(a,b+1);\n        assert(r && !wythoff_winning_move(r->first,r->second));\n\
    \        const auto t=k+j;k=j;j=t;\n    }\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/dp/MatrixChainPlan.hpp
  - daily/math/CoprimeRectangleCounter.hpp
  - daily/math/PrimeSieve.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/PrimeFactorialIndex.hpp
  - daily/fps/ConsecutiveSampleShift.hpp
  - daily/math/Factor64.hpp
  - daily/math/IntegerKthRoot.hpp
  - daily/math/WythoffGame.hpp
  isVerificationFile: false
  path: tests/daily_factorial_coprime_and_chain.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_factorial_coprime_and_chain.cpp
layout: document
redirect_from:
- /library/tests/daily_factorial_coprime_and_chain.cpp
- /library/tests/daily_factorial_coprime_and_chain.cpp.html
title: tests/daily_factorial_coprime_and_chain.cpp
---
