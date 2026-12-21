---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  - icon: ':heavy_check_mark:'
    path: daily/math/SmallPrimeStirling.hpp
    title: "\u5C0F\u3055\u3044\u7D20\u6570\u3092\u6CD5\u3068\u3059\u308B\u5927\u304D\
      \u306A Stirling \u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n
    links:
    - https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-stirling-second-small-prime.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n\"\
    \n#line 2 \"daily/math/SmallPrimeStirling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SmallPrimeStirling.hpp.html\n\
    #line 2 \"daily/math/PrimeCombinatorics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass PrimeCombinatorics {\n  \
    \  using U = std::uint32_t;\n    using W = std::uint64_t;\n\n    U p_;\n    static\
    \ bool is_prime(U p) {\n        if (p < 2) return false;\n        for (U d = 2;\
    \ d <= p / d; ++d) if (p % d == 0) return false;\n        return true;\n    }\n\
    \n    U mul(U a, U b) const { return W(a) * b % p_; }\n    U power(U a, U e) const\
    \ {\n        U r = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r\
    \ = mul(r, a);\n        return r;\n    }\n\n    std::vector<U> fact_, inv_fact_;\n\
    \npublic:\n    PrimeCombinatorics(U p, U n) : p_(p) {\n        if (!is_prime(p)\
    \ || n >= p) throw std::invalid_argument(\"need prime p and limit below p\");\n\
    \        if (n >= fact_.max_size()) throw std::length_error(\"factorial table\
    \ too large\");\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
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
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 8 \"daily/math/SmallPrimeStirling.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class StirlingPrimeTables { first,second,both\
    \ };\n\nclass SmallPrimeStirling {\n    using U=std::uint64_t;\n    using W=std::uint32_t;\n\
    \    using Table=std::vector<std::uint16_t>;\n    W p_;\n    PrimeCombinatorics\
    \ choose_;\n    Table first_,second_;\n\n    static W table_limit(W p) {\n   \
    \     if (p<2||p>65535) throw std::invalid_argument(\"Stirling prime outside range\"\
    );\n        return p-1;\n    }\n    static std::size_t at(W n,W k) {\n       \
    \ return static_cast<std::size_t>(n)*(n+1)/2+k;\n    }\n    W product(W x,W y)\
    \ const noexcept { return static_cast<W>(U(x)*y%p_); }\n    W negative(W x) const\
    \ noexcept { return x?p_-x:0; }\n\n    W lucas(U n,U k) const {\n        if (k>n)\
    \ return 0;\n        W out=1;\n        for (;k;n/=p_,k/=p_) {\n            out=product(out,choose_.choose(n%p_,k%p_));\n\
    \            if (!out) break;\n        }\n        return out;\n    }\n    W signed_choose(U\
    \ n,U k) const {\n        if (k>n) return 0;\n        const auto x=lucas(n,k);\n\
    \        return (n-k)%2?negative(x):x;\n    }\n\npublic:\n    explicit SmallPrimeStirling(W\
    \ prime,StirlingPrimeTables tables=StirlingPrimeTables::both,\n              \
    \                  std::size_t max_cells=25000000):\n        p_(prime),choose_(p_,table_limit(p_))\
    \ {\n        const bool first=tables==StirlingPrimeTables::first||tables==StirlingPrimeTables::both;\n\
    \        const bool second=tables==StirlingPrimeTables::second||tables==StirlingPrimeTables::both;\n\
    \        const unsigned count=static_cast<unsigned>(first)+static_cast<unsigned>(second);\n\
    \        if (!count) throw std::invalid_argument(\"invalid Stirling table choice\"\
    );\n        const auto cells=at(p_,0);\n        if (cells>max_cells/count) throw\
    \ std::length_error(\"Stirling cell budget\");\n        if (first) { first_.resize(cells);first_[0]=1;\
    \ }\n        if (second) { second_.resize(cells);second_[0]=1; }\n        for\
    \ (W n=1;n<p_;++n) {\n            const auto row=at(n,0),prev=at(n-1,0);\n   \
    \         for (W k=1;k<=n;++k) {\n                if (first) {\n             \
    \       const auto previous=k<n?first_[prev+k]:0;\n                    first_[row+k]=(first_[prev+k-1]+p_-product(n-1,previous))%p_;\n\
    \                }\n                if (second) {\n                    const auto\
    \ previous=k<n?second_[prev+k]:0;\n                    second_[row+k]=(second_[prev+k-1]+product(k,previous))%p_;\n\
    \                }\n            }\n        }\n    }\n\n    W modulus() const noexcept\
    \ { return p_; }\n\n    W signed_first(U n,U k) const {\n        if (first_.empty())\
    \ throw std::logic_error(\"first-kind Stirling table not constructed\");\n   \
    \     const U blocks=n/p_;\n        if (k>n||k<blocks) return 0;\n        const\
    \ W tail=n%p_,residue=(k-blocks)%(p_-1);\n        const U q=(k-blocks)/(p_-1);\n\
    \        W ans=residue<=tail?product(first_[at(tail,residue)],signed_choose(blocks,q)):0;\n\
    \        // A tail of degree p-1 can contribute a second exponent with residue\
    \ zero.\n        if (tail==p_-1&&residue==0&&q) ans=(ans+signed_choose(blocks,q-1))%p_;\n\
    \        return ans;\n    }\n\n    W unsigned_first(U n,U k) const {\n       \
    \ const auto x=signed_first(n,k);\n        return k<=n&&(n-k)%2?negative(x):x;\n\
    \    }\n\n    W second(U n,U k) const {\n        if (second_.empty()) throw std::logic_error(\"\
    second-kind Stirling table not constructed\");\n        if (k>n) return 0;\n \
    \       if (!k) return n==0?1:0;\n        const U blocks=k/p_,q=(n-k)/(p_-1);\n\
    \        const W tail=k%p_,residue=(n-k)%(p_-1);\n        if (!tail) return residue==0?lucas(blocks+q-1,q):0;\n\
    \        if (tail+residue>=p_) return 0;\n        return product(second_[at(tail+residue,tail)],lucas(blocks+q,q));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-stirling-second-small-prime.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    unsigned t,p;\n    if (!(std::cin>>t>>p)) return\
    \ 0;\n    const eez::daily::SmallPrimeStirling plan(p,eez::daily::StirlingPrimeTables::second);\n\
    \    for (unsigned i=0;i<t;++i) {\n        std::uint64_t n,k;\n        std::cin>>n>>k;\n\
    \        std::cout<<plan.second(n,k)<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n\"\
    \n#include \"../../daily/math/SmallPrimeStirling.hpp\"\n#include <cstdint>\n#include\
    \ <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    unsigned t,p;\n    if (!(std::cin>>t>>p)) return 0;\n    const eez::daily::SmallPrimeStirling\
    \ plan(p,eez::daily::StirlingPrimeTables::second);\n    for (unsigned i=0;i<t;++i)\
    \ {\n        std::uint64_t n,k;\n        std::cin>>n>>k;\n        std::cout<<plan.second(n,k)<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/math/SmallPrimeStirling.hpp
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-stirling-second-small-prime.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-stirling-second-small-prime.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-stirling-second-small-prime.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-stirling-second-small-prime.test.cpp.html
title: verify/verify-yosupo-math/yosupo-stirling-second-small-prime.test.cpp
---
