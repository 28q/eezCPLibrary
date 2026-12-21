---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/MultiplicativeFloorTable.hpp
    title: "\u4E57\u6CD5\u7684\u95A2\u6570\u306E\u5546\u5217\u7D2F\u7A4D\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/multiplicative_floor_table.cpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <iostream>\n#include <limits>\n#include <random>\n\
    #include <stdexcept>\n#include <vector>\n#line 2 \"daily/math/MultiplicativeFloorTable.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/MultiplicativeFloorTable.hpp.html\n\
    // Summatory multiplicative functions on every floor quotient of a fixed N.\n\n\
    #include <cstddef>\n#line 8 \"daily/math/MultiplicativeFloorTable.hpp\"\n#include\
    \ <utility>\n#line 10 \"daily/math/MultiplicativeFloorTable.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass MultiplicativeFloorTable {\n    using\
    \ U = std::uint64_t;\n    using Size = std::size_t;\n    U n_, root_, high_;\n\
    \    T zero_;\n    std::vector<T> sum_;\n\n    static U isqrt(U n) {\n       \
    \ U lo=0, hi=U(1)<<32;\n        while (hi-lo>1) {\n            const U mid=lo+(hi-lo)/2;\n\
    \            if (mid<=n/mid) lo=mid;\n            else hi=mid;\n        }\n  \
    \      return lo;\n    }\n\npublic:\n    // prime_power(p,e,p^e) is f(p^e); prime_prefix(v)\
    \ is sum_{p<=v} f(p).\n    template<class Power, class Prefix>\n    MultiplicativeFloorTable(U\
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
    );\n        return sum_[i-1];\n    }\n};\n\n} // namespace eez::daily\n#line 9\
    \ \"tests/multiplicative_floor_table.cpp\"\n\nusing T=eez::daily::MultiplicativeFloorTable<int>;\n\
    using U=std::uint64_t;\n\nstruct Mod8 {\n    U x;\n    Mod8(U y):x(y&7) {}\n \
    \   friend Mod8 operator+(Mod8 a,Mod8 b) { return a.x+b.x; }\n    friend Mod8\
    \ operator-(Mod8 a,Mod8 b) { return a.x+8-b.x; }\n    friend Mod8 operator*(Mod8\
    \ a,Mod8 b) { return a.x*b.x; }\n};\n\nint main() {\n    int checked=0;\n    std::mt19937\
    \ rng(9432);\n    for (int turn=0;turn<1200;++turn) {\n        const U n=turn<500\
    \ ? turn : rng()%10000;\n        const U a=rng()%80,b=rng()%60,c=rng()%30;\n \
    \       const auto power=[&](U p,U e,U pw) -> Mod8 {\n            U t=1;\n   \
    \         for (U i=0;i<e;++i) t*=p;\n            assert(t==pw);\n            return\
    \ (p%2)*a+b*e+c*pw*e;\n        };\n        std::vector<Mod8> primer(n+1,0), answer(n+1,0);\n\
    \        std::vector<bool> comp(n+1);\n        for (U p=2;p<=n;++p)\n        \
    \    if (!comp[p] && p<=n/p)\n                for (U i=p*p;i<=n;i+=p) comp[i]=true;\n\
    \        for (U x=1;x<=n;++x) {\n            primer[x]=primer[x-1];\n        \
    \    if (x>=2 && !comp[x]) primer[x]=primer[x]+power(x,1,x);\n            U y=x;\n\
    \            Mod8 r=1;\n            for (U p=2;p<=y/p;++p) if (y%p==0) {\n   \
    \             U e=0,w=1;\n                do { y/=p; ++e; w*=p; } while (y%p==0);\n\
    \                r=r*power(p,e,w);\n            }\n            if (y>1) r=r*power(y,1,y);\n\
    \            answer[x]=answer[x-1]+r;\n        }\n        const eez::daily::MultiplicativeFloorTable<Mod8>\
    \ table(\n            n,0,1,power,[&](U v){return primer[v];});\n        assert(table.at(0).x==0);\n\
    \        std::size_t i=0;\n        for (U d=1;d<=n;) {\n            const U v=n/d;\n\
    \            assert(table.quotient_at(i++)==v && table.at(v).x==answer[v].x);\n\
    \            ++checked;\n            d=n/v+1;\n        }\n        assert(i==table.size());\n\
    \        try { (void)table.quotient_at(i); assert(false); }\n        catch (const\
    \ std::out_of_range&) {}\n    }\n    const auto f=[](U,U,U){return 1;};\n    const\
    \ auto g=[](U){return 0;};\n    try { (void)T(std::numeric_limits<U>::max(),0,1,f,g,10);\
    \ assert(false); }\n    catch (const std::length_error&) {}\n    try { (void)T(10,0,1,f,g).at(4);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)T(10,0,1,f,g).at(11);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    std::cout<<checked<<\"\
    \ quotient sums\\n\";\n}\n"
  code: "#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\n#include \"../daily/math/MultiplicativeFloorTable.hpp\"\
    \n\nusing T=eez::daily::MultiplicativeFloorTable<int>;\nusing U=std::uint64_t;\n\
    \nstruct Mod8 {\n    U x;\n    Mod8(U y):x(y&7) {}\n    friend Mod8 operator+(Mod8\
    \ a,Mod8 b) { return a.x+b.x; }\n    friend Mod8 operator-(Mod8 a,Mod8 b) { return\
    \ a.x+8-b.x; }\n    friend Mod8 operator*(Mod8 a,Mod8 b) { return a.x*b.x; }\n\
    };\n\nint main() {\n    int checked=0;\n    std::mt19937 rng(9432);\n    for (int\
    \ turn=0;turn<1200;++turn) {\n        const U n=turn<500 ? turn : rng()%10000;\n\
    \        const U a=rng()%80,b=rng()%60,c=rng()%30;\n        const auto power=[&](U\
    \ p,U e,U pw) -> Mod8 {\n            U t=1;\n            for (U i=0;i<e;++i) t*=p;\n\
    \            assert(t==pw);\n            return (p%2)*a+b*e+c*pw*e;\n        };\n\
    \        std::vector<Mod8> primer(n+1,0), answer(n+1,0);\n        std::vector<bool>\
    \ comp(n+1);\n        for (U p=2;p<=n;++p)\n            if (!comp[p] && p<=n/p)\n\
    \                for (U i=p*p;i<=n;i+=p) comp[i]=true;\n        for (U x=1;x<=n;++x)\
    \ {\n            primer[x]=primer[x-1];\n            if (x>=2 && !comp[x]) primer[x]=primer[x]+power(x,1,x);\n\
    \            U y=x;\n            Mod8 r=1;\n            for (U p=2;p<=y/p;++p)\
    \ if (y%p==0) {\n                U e=0,w=1;\n                do { y/=p; ++e; w*=p;\
    \ } while (y%p==0);\n                r=r*power(p,e,w);\n            }\n      \
    \      if (y>1) r=r*power(y,1,y);\n            answer[x]=answer[x-1]+r;\n    \
    \    }\n        const eez::daily::MultiplicativeFloorTable<Mod8> table(\n    \
    \        n,0,1,power,[&](U v){return primer[v];});\n        assert(table.at(0).x==0);\n\
    \        std::size_t i=0;\n        for (U d=1;d<=n;) {\n            const U v=n/d;\n\
    \            assert(table.quotient_at(i++)==v && table.at(v).x==answer[v].x);\n\
    \            ++checked;\n            d=n/v+1;\n        }\n        assert(i==table.size());\n\
    \        try { (void)table.quotient_at(i); assert(false); }\n        catch (const\
    \ std::out_of_range&) {}\n    }\n    const auto f=[](U,U,U){return 1;};\n    const\
    \ auto g=[](U){return 0;};\n    try { (void)T(std::numeric_limits<U>::max(),0,1,f,g,10);\
    \ assert(false); }\n    catch (const std::length_error&) {}\n    try { (void)T(10,0,1,f,g).at(4);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)T(10,0,1,f,g).at(11);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    std::cout<<checked<<\"\
    \ quotient sums\\n\";\n}\n"
  dependsOn:
  - daily/math/MultiplicativeFloorTable.hpp
  isVerificationFile: false
  path: tests/multiplicative_floor_table.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiplicative_floor_table.cpp
layout: document
redirect_from:
- /library/tests/multiplicative_floor_table.cpp
- /library/tests/multiplicative_floor_table.cpp.html
title: tests/multiplicative_floor_table.cpp
---
