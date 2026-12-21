---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/CoprimeRectangleCounter.hpp
    title: "\u4E8C\u3064\u306E\u6574\u6570\u533A\u9593\u306E\u4E92\u3044\u306B\u7D20\
      \u306A\u7D44\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeSieve.hpp
    title: "\u7D20\u6570\u7BE9\u30FB\u6700\u5C0F\u7D20\u56E0\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/sum_of_totient_function
    links:
    - https://judge.yosupo.jp/problem/sum_of_totient_function
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_totient_function\"\n\
    #line 2 \"daily/math/CoprimeRectangleCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/CoprimeRectangleCounter.hpp.html\n\
    #line 2 \"daily/math/PrimeSieve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeSieve.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass PrimeSieve\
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
    \ eez::daily\n#line 4 \"daily/math/CoprimeRectangleCounter.hpp\"\n#include <algorithm>\n\
    #line 8 \"daily/math/CoprimeRectangleCounter.hpp\"\n#include <unordered_map>\n\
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
    \n#line 5 \"daily/math/ExtendedGcd.hpp\"\n#include <limits>\n#include <optional>\n\
    #line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 5 \"verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::uint64_t n;\n    if(!(std::cin>>n)) return\
    \ 0;\n    using F=eez::daily::ModInt<998244353>;\n    eez::daily::CoprimeRectangleCounter<F>\
    \ counter(2000000);\n    std::cout<<(counter.count_leq(n,n)+F(n!=0))/F(2)<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_totient_function\"\
    \n#include \"../../daily/math/CoprimeRectangleCounter.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <cstdint>\n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::uint64_t n;\n    if(!(std::cin>>n)) return\
    \ 0;\n    using F=eez::daily::ModInt<998244353>;\n    eez::daily::CoprimeRectangleCounter<F>\
    \ counter(2000000);\n    std::cout<<(counter.count_leq(n,n)+F(n!=0))/F(2)<<'\\\
    n';\n}\n"
  dependsOn:
  - daily/math/CoprimeRectangleCounter.hpp
  - daily/math/PrimeSieve.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp.html
title: verify/verify-yosupo-math/yosupo-daily-coprime-totient-sum.test.cpp
---
