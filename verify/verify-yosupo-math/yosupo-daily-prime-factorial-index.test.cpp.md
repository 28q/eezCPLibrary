---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/ConsecutiveSampleShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\uFF08\u8A55\
      \u4FA1\u5024\uFF09\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeFactorialIndex.hpp
    title: "\u5927\u304D\u306A\u968E\u4E57\u306E\u7D20\u6570\u6CD5\u8A08\u7B97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/factorial
    links:
    - https://judge.yosupo.jp/problem/factorial
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/factorial\"\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/math/PrimeFactorialIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFactorialIndex.hpp.html\n\
    #line 2 \"daily/fps/ConsecutiveSampleShift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html\n\
    #line 5 \"daily/fps/ConsecutiveSampleShift.hpp\"\n#include <limits>\n#line 9 \"\
    daily/fps/ConsecutiveSampleShift.hpp\"\n\nnamespace eez::daily {\n\n// Given f(0),...,f(n-1)\
    \ for deg f<n over a field, find f(c),...,f(c+m-1).\ntemplate<class T,class Convolution,class\
    \ Inverse>\nstd::vector<T> consecutive_sample_shift(std::span<const T> y,const\
    \ T& c,std::size_t m,\n    const T& zero,const T& one,Convolution conv,Inverse\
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
    #line 7 \"verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp\"\
    \n#include <iostream>\n#line 9 \"verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t q;\n    if(!(std::cin>>q) || !q) return 0;\n    std::vector<std::uint32_t>\
    \ n(q);\n    for(auto& x:n) std::cin>>x;\n    namespace ntt=eez::daily::ntt998;\n\
    \    const eez::daily::PrimeFactorialIndex<ntt::mint> index(ntt::mod,*std::max_element(n.begin(),n.end()),ntt::convolution);\n\
    \    for(const auto x:n) std::cout<<index.factorial(x).val()<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/factorial\"\n#include \"\
    ../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/math/PrimeFactorialIndex.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n\
    #include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    std::size_t q;\n    if(!(std::cin>>q) || !q) return\
    \ 0;\n    std::vector<std::uint32_t> n(q);\n    for(auto& x:n) std::cin>>x;\n\
    \    namespace ntt=eez::daily::ntt998;\n    const eez::daily::PrimeFactorialIndex<ntt::mint>\
    \ index(ntt::mod,*std::max_element(n.begin(),n.end()),ntt::convolution);\n   \
    \ for(const auto x:n) std::cout<<index.factorial(x).val()<<'\\n';\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/math/PrimeFactorialIndex.hpp
  - daily/fps/ConsecutiveSampleShift.hpp
  - daily/math/Factor64.hpp
  - daily/math/IntegerKthRoot.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp.html
title: verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
---
