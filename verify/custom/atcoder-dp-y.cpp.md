---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/SparseObstaclePaths.hpp
    title: "\u758E\u306A\u901A\u884C\u7981\u6B62\u70B9\u3092\u907F\u3051\u308B\u683C\
      \u5B50\u7D4C\u8DEF\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://atcoder.jp/contests/dp/tasks/dp_y
  bundledCode: "#line 1 \"verify/custom/atcoder-dp-y.cpp\"\n// Local adapter for https://atcoder.jp/contests/dp/tasks/dp_y\n\
    #line 2 \"daily/dp/SparseObstaclePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SparseObstaclePaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Count up/right paths from (0,0) to goal with some lattice vertices forbidden.\n\
    template<class Count, class Choose>\nCount sparse_obstacle_paths(std::pair<std::uint64_t,std::uint64_t>\
    \ goal,\n        std::vector<std::pair<std::uint64_t,std::uint64_t>> blocked,\
    \ Choose choose) {\n    using Point = std::pair<std::uint64_t,std::uint64_t>;\n\
    \    const auto [x,y] = goal;\n    if (x > std::numeric_limits<std::uint64_t>::max()\
    \ - y)\n        throw std::overflow_error(\"path length\");\n    blocked.erase(std::remove_if(blocked.begin(),blocked.end(),[&](Point\
    \ p) {\n        return p.first > x || p.second > y;\n    }),blocked.end());\n\
    \    std::sort(blocked.begin(),blocked.end());\n    blocked.erase(std::unique(blocked.begin(),blocked.end()),blocked.end());\n\
    \    if (!blocked.empty() && (blocked.front() == Point{} || blocked.back() ==\
    \ goal))\n        return Count{};\n    blocked.push_back(goal);\n    const auto\
    \ paths = [&](Point a,Point b) -> Count {\n        const auto dx = b.first - a.first,\
    \ dy = b.second - a.second;\n        return choose(dx+dy,dx);\n    };\n    std::vector<Count>\
    \ dp(blocked.size());\n    for (std::size_t i=0;i<blocked.size();++i) {\n    \
    \    dp[i]=paths(Point{},blocked[i]);\n        for (std::size_t j=0;j<i;++j)\n\
    \            if (blocked[j].second <= blocked[i].second)\n                dp[i]-=dp[j]*paths(blocked[j],blocked[i]);\n\
    \    }\n    return dp.back();\n}\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2\
    \ \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PrimeCombinatorics.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#line 9 \"daily/math/PrimeCombinatorics.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass PrimeCombinatorics {\n    using U = std::uint32_t;\n \
    \   using W = std::uint64_t;\n\n    U p_;\n    static bool is_prime(U p) {\n \
    \       if (p < 2) return false;\n        for (U d = 2; d <= p / d; ++d) if (p\
    \ % d == 0) return false;\n        return true;\n    }\n\n    U mul(U a, U b)\
    \ const { return W(a) * b % p_; }\n    U power(U a, U e) const {\n        U r\
    \ = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r = mul(r, a);\n\
    \        return r;\n    }\n\n    std::vector<U> fact_, inv_fact_;\n\npublic:\n\
    \    PrimeCombinatorics(U p, U n) : p_(p) {\n        if (!is_prime(p) || n >=\
    \ p) throw std::invalid_argument(\"need prime p and limit below p\");\n      \
    \  if (n >= fact_.max_size()) throw std::length_error(\"factorial table too large\"\
    );\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
    \        fact_[0] = 1;\n        for (U i = 1; i <= n; ++i) fact_[i] = mul(fact_[i\
    \ - 1], i);\n        inv_fact_[n] = power(fact_[n], p_ - 2);\n        for (U i\
    \ = n; i; --i) inv_fact_[i - 1] = mul(inv_fact_[i], i);\n    }\n\n    U modulus()\
    \ const { return p_; }\n    U limit() const { return static_cast<U>(fact_.size()\
    \ - 1); }\n    U factorial(U n) const {\n        assert(n <= limit());\n     \
    \   return fact_[n];\n    }\n    U inv_factorial(U n) const {\n        assert(n\
    \ <= limit());\n        return inv_fact_[n];\n    }\n    U inverse(U n) const\
    \ {\n        assert(n > 0 && n <= limit());\n        return mul(inv_fact_[n],\
    \ fact_[n - 1]);\n    }\n    U choose(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], mul(inv_fact_[k], inv_fact_[n - k])) :\
    \ 0;\n    }\n    U permute(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], inv_fact_[n - k]) : 0;\n    }\n    U multi_choose(U\
    \ n, U k) const {\n        if (k == 0) return 1;\n        if (n == 0) return 0;\n\
    \        assert(W(n) + k - 1 <= limit());\n        return choose(static_cast<U>(W(n)\
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 5 \"verify/custom/atcoder-dp-y.cpp\"\
    \n#include <iostream>\n\nint main() {\n    using namespace eez::daily;\n    constexpr\
    \ std::uint32_t mod=1000000007;\n    std::uint64_t h,w,n;\n    std::cin>>h>>w>>n;\n\
    \    std::vector<std::pair<std::uint64_t,std::uint64_t>> blocked;\n    for (std::uint64_t\
    \ p=0;p<n;++p) {\n        std::uint64_t r,c;\n        std::cin>>r>>c;\n      \
    \  blocked.emplace_back(r-1,c-1);\n    }\n    const PrimeCombinatorics comb(mod,h+w-2);\n\
    \    std::cout<<sparse_obstacle_paths<ModInt<mod>>({h-1,w-1},std::move(blocked),\n\
    \        [&](auto i,auto j){return comb.choose(i,j);}).value()<<'\\n';\n}\n"
  code: "// Local adapter for https://atcoder.jp/contests/dp/tasks/dp_y\n#include\
    \ \"../../daily/dp/SparseObstaclePaths.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include \"../../daily/math/PrimeCombinatorics.hpp\"\n#include <iostream>\n\n\
    int main() {\n    using namespace eez::daily;\n    constexpr std::uint32_t mod=1000000007;\n\
    \    std::uint64_t h,w,n;\n    std::cin>>h>>w>>n;\n    std::vector<std::pair<std::uint64_t,std::uint64_t>>\
    \ blocked;\n    for (std::uint64_t p=0;p<n;++p) {\n        std::uint64_t r,c;\n\
    \        std::cin>>r>>c;\n        blocked.emplace_back(r-1,c-1);\n    }\n    const\
    \ PrimeCombinatorics comb(mod,h+w-2);\n    std::cout<<sparse_obstacle_paths<ModInt<mod>>({h-1,w-1},std::move(blocked),\n\
    \        [&](auto i,auto j){return comb.choose(i,j);}).value()<<'\\n';\n}\n"
  dependsOn:
  - daily/dp/SparseObstaclePaths.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: verify/custom/atcoder-dp-y.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/atcoder-dp-y.cpp
layout: document
redirect_from:
- /library/verify/custom/atcoder-dp-y.cpp
- /library/verify/custom/atcoder-dp-y.cpp.html
title: verify/custom/atcoder-dp-y.cpp
---
