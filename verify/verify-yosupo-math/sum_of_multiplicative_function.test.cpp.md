---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/MultiplicativeFloorTable.hpp
    title: "\u4E57\u6CD5\u7684\u95A2\u6570\u306E\u5546\u5217\u7D2F\u7A4D\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeFloorTable.hpp
    title: "\u5546\u5217\u306B\u304A\u3051\u308B\u7D20\u6570\u306E\u91CD\u307F\u4ED8\
      \u304D\u7D2F\u7A4D\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/sum_of_multiplicative_function
    links:
    - https://judge.yosupo.jp/problem/sum_of_multiplicative_function
  bundledCode: "#line 1 \"verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_multiplicative_function\"\
    \n#include <cstdint>\n#include <iostream>\n#line 2 \"daily/math/MultiplicativeFloorTable.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/MultiplicativeFloorTable.hpp.html\n\
    // Summatory multiplicative functions on every floor quotient of a fixed N.\n\n\
    #include <cstddef>\n#line 7 \"daily/math/MultiplicativeFloorTable.hpp\"\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class T>\nclass MultiplicativeFloorTable {\n    using U = std::uint64_t;\n\
    \    using Size = std::size_t;\n    U n_, root_, high_;\n    T zero_;\n    std::vector<T>\
    \ sum_;\n\n    static U isqrt(U n) {\n        U lo=0, hi=U(1)<<32;\n        while\
    \ (hi-lo>1) {\n            const U mid=lo+(hi-lo)/2;\n            if (mid<=n/mid)\
    \ lo=mid;\n            else hi=mid;\n        }\n        return lo;\n    }\n\n\
    public:\n    // prime_power(p,e,p^e) is f(p^e); prime_prefix(v) is sum_{p<=v}\
    \ f(p).\n    template<class Power, class Prefix>\n    MultiplicativeFloorTable(U\
    \ n,T zero,T one,Power prime_power,Prefix prime_prefix,\n                    \
    \         Size max_entries=4'000'000)\n        : n_(n),root_(isqrt(n)),high_(n/(root_+1)),zero_(std::move(zero))\
    \ {\n        const U total=high_+root_;\n        if (total>max_entries || total>sum_.max_size())\n\
    \            throw std::length_error(\"multiplicative floor table budget exceeded\"\
    );\n        sum_.reserve(Size(total));\n        for (U i=1;i<=high_;++i) sum_.push_back(prime_prefix(n_/i));\n\
    \        for (U v=root_;v;--v) sum_.push_back(v==1 ? zero_ : prime_prefix(v));\n\
    \        if (root_<2) {\n            for (auto& x:sum_) x=x+one;\n           \
    \ return;\n        }\n\n        std::vector<bool> composite(Size(root_)+1);\n\
    \        std::vector<U> primes;\n        for (U p=2;p<=root_;++p) if (!composite[p])\
    \ {\n            primes.push_back(p);\n            if (p<=root_/p)\n         \
    \       for (U x=p*p;x<=root_;x+=p) composite[x]=true;\n        }\n\n        std::vector<U>\
    \ powers;\n        std::vector<T> values;\n        for (auto it=primes.rbegin();it!=primes.rend();++it)\
    \ {\n            const U p=*it, square=p*p;\n            const T prefix=prime_prefix(p);\n\
    \            powers.clear();\n            values.clear();\n            for (U\
    \ w=p, e=1;;w*=p,++e) {\n                powers.push_back(w);\n              \
    \  values.push_back(prime_power(p,e,w));\n                if (w>n_/p) break;\n\
    \            }\n            const auto contribution=[&](U v,U i) {\n         \
    \       T change=zero_;\n                for (Size e=0;e+1<powers.size() && powers[e+1]<=v;++e)\
    \ {\n                    const U q=v/powers[e];\n                    // For v=floor(N/i),\
    \ a high q inherits denominator i*p^e.\n                    const T& tail = q<=root_\
    \ ? sum_[total-q] : sum_[i*powers[e]-1];\n                    change=change+values[e]*(tail-prefix)+values[e+1];\n\
    \                }\n                return change;\n            };\n         \
    \   // Only smaller keys are read; descending order keeps their old values.\n\
    \            const U last=n_/square;\n            for (U i=1;i<=high_ && i<=last;++i)\n\
    \                sum_[i-1]=sum_[i-1]+contribution(n_/i,i);\n            for (U\
    \ v=root_;v>=square;--v)\n                sum_[total-v]=sum_[total-v]+contribution(v,0);\n\
    \        }\n        for (auto& x:sum_) x=x+one;\n    }\n\n    Size size() const\
    \ { return sum_.size(); }\n\n    U quotient_at(Size i) const {\n        if (i>=size())\
    \ throw std::out_of_range(\"multiplicative floor table index out of range\");\n\
    \        return i<high_ ? n_/(i+1) : high_+root_-i;\n    }\n\n    T at(U v) const\
    \ {\n        if (v==0) return zero_;\n        if (v<=root_) return sum_[high_+root_-v];\n\
    \        const U i=n_/v;\n        if (i==0 || i>high_ || n_/i!=v)\n          \
    \  throw std::out_of_range(\"value is not a multiplicative floor table quotient\"\
    );\n        return sum_[i-1];\n    }\n};\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/math/PrimeFloorTable.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html\n\
    #include <algorithm>\n#line 6 \"daily/math/PrimeFloorTable.hpp\"\n#include <span>\n\
    #line 10 \"daily/math/PrimeFloorTable.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass PrimeFloorTable {\n    using U = std::uint64_t;\n    using Size =\
    \ std::size_t;\n    U n_, root_, high_;\n    T zero_;\n    std::vector<T> sum_;\n\
    \n    static U isqrt(U n) {\n        U l = 0, r = U(1) << 32;\n        while (r\
    \ - l > 1) {\n            const U mid = l + (r - l) / 2;\n            if (mid\
    \ <= n / mid) l = mid;\n            else r = mid;\n        }\n        return l;\n\
    \    }\n\npublic:\n    // weight is completely multiplicative; prefix2(x) is sum_{2<=j<=x}\
    \ weight(j).\n    template<class Weight, class Prefix>\n    PrimeFloorTable(U\
    \ n, T zero, Weight weight, Prefix prefix2,\n                    Size max_entries\
    \ = 4'000'000)\n        : n_(n), root_(isqrt(n)), high_(n / (root_ + 1)), zero_(std::move(zero))\
    \ {\n        const U total = root_ + high_;\n        if (total > max_entries ||\
    \ total > sum_.max_size())\n            throw std::length_error(\"prime floor\
    \ table budget exceeded\");\n        sum_.reserve(static_cast<Size>(total));\n\
    \        for (U i = 1; i <= high_; ++i) sum_.push_back(prefix2(n_ / i));\n   \
    \     for (U x = root_; x; --x) sum_.push_back(x == 1 ? zero_ : prefix2(x));\n\
    \n        std::vector<bool> composite(static_cast<Size>(root_) + 1);\n       \
    \ for (U p = 2; p <= root_; ++p) {\n            if (composite[p]) continue;\n\
    \            const U square = p * p;\n            if (square <= root_)\n     \
    \           for (U x = square; x <= root_; x += p) composite[x] = true;\n\n  \
    \          const T coeff = weight(p), before = sum_[total - (p - 1)];\n      \
    \      const U last = std::min(high_, n_ / square);\n            const U high_source\
    \ = std::min(last, high_ / p);\n            U i = 1;\n            for (; i <=\
    \ high_source; ++i)\n                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[i\
    \ * p - 1] - before);\n            for (; i <= last; ++i) {\n                const\
    \ U v = n_ / (i * p);\n                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[total\
    \ - v] - before);\n            }\n            for (U v = root_; v >= square; --v)\n\
    \                sum_[total - v] = sum_[total - v] - coeff * (sum_[total - v /\
    \ p] - before);\n        }\n    }\n\n    Size size() const { return sum_.size();\
    \ }\n\n    U quotient_at(Size i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    prime floor table index outside range\");\n        return i < high_ ? n_ / (i\
    \ + 1) : high_ + root_ - i;\n    }\n\n    T at(U v) const {\n        if (!v) return\
    \ zero_;\n        if (v <= root_) return sum_[high_ + root_ - v];\n        const\
    \ U i = n_ / v;\n        if (!i || i > high_ || n_ / i != v)\n            throw\
    \ std::out_of_range(\"value is not a prime floor table quotient\");\n        return\
    \ sum_[i - 1];\n    }\n};\n\ninline std::uint64_t prime_count(std::uint64_t n,\
    \ std::size_t max_entries = 4'000'000) {\n    using U = std::uint64_t;\n    const\
    \ PrimeFloorTable<U> table(\n        n, 0, [](U) { return U(1); }, [](U v) { return\
    \ v - 1; }, max_entries);\n    return table.at(n);\n}\n\n} // namespace eez::daily\n\
    #line 6 \"verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp\"\n\
    \nusing U=std::uint64_t;\nstruct Mint {\n    static constexpr U mod=469762049;\n\
    \    U x;\n    Mint(U y=0):x(y%mod) {}\n    friend Mint operator+(Mint a,Mint\
    \ b) { return a.x+b.x; }\n    friend Mint operator-(Mint a,Mint b) { return a.x+mod-b.x;\
    \ }\n    friend Mint operator*(Mint a,Mint b) { return a.x*b.x; }\n};\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int\
    \ t;\n    if (!(std::cin>>t)) return 0;\n    while (t--) {\n        U n,a,b;\n\
    \        std::cin>>n>>a>>b;\n        using namespace eez::daily;\n        const\
    \ PrimeFloorTable<Mint> counts(n,Mint(0),[](U){return Mint(1);},\n           \
    \                                 [](U x){return Mint(x-1);});\n        const\
    \ PrimeFloorTable<Mint> sums(n,Mint(0),[](U p){return Mint(p);},\n           \
    \ [](U x){return (x%2 ? Mint(x)*Mint((x+1)/2) : Mint(x/2)*Mint(x+1))-1;});\n \
    \       const MultiplicativeFloorTable<Mint> table(n,Mint(0),Mint(1),\n      \
    \      [&](U p,U e,U){return Mint(a)*e+Mint(b)*p;},\n            [&](U x){return\
    \ Mint(a)*counts.at(x)+Mint(b)*sums.at(x);});\n        std::cout<<table.at(n).x<<'\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_multiplicative_function\"\
    \n#include <cstdint>\n#include <iostream>\n#include \"../../daily/math/MultiplicativeFloorTable.hpp\"\
    \n#include \"../../daily/math/PrimeFloorTable.hpp\"\n\nusing U=std::uint64_t;\n\
    struct Mint {\n    static constexpr U mod=469762049;\n    U x;\n    Mint(U y=0):x(y%mod)\
    \ {}\n    friend Mint operator+(Mint a,Mint b) { return a.x+b.x; }\n    friend\
    \ Mint operator-(Mint a,Mint b) { return a.x+mod-b.x; }\n    friend Mint operator*(Mint\
    \ a,Mint b) { return a.x*b.x; }\n};\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin>>t)) return 0;\n \
    \   while (t--) {\n        U n,a,b;\n        std::cin>>n>>a>>b;\n        using\
    \ namespace eez::daily;\n        const PrimeFloorTable<Mint> counts(n,Mint(0),[](U){return\
    \ Mint(1);},\n                                            [](U x){return Mint(x-1);});\n\
    \        const PrimeFloorTable<Mint> sums(n,Mint(0),[](U p){return Mint(p);},\n\
    \            [](U x){return (x%2 ? Mint(x)*Mint((x+1)/2) : Mint(x/2)*Mint(x+1))-1;});\n\
    \        const MultiplicativeFloorTable<Mint> table(n,Mint(0),Mint(1),\n     \
    \       [&](U p,U e,U){return Mint(a)*e+Mint(b)*p;},\n            [&](U x){return\
    \ Mint(a)*counts.at(x)+Mint(b)*sums.at(x);});\n        std::cout<<table.at(n).x<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/math/MultiplicativeFloorTable.hpp
  - daily/math/PrimeFloorTable.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
- /verify/verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp.html
title: verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
---
