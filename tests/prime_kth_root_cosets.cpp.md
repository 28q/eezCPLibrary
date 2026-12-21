---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeKthRootCosets.hpp
    title: "\u7D20\u6570\u6CD5\u306E k \u4E57\u6839\u96C6\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/prime_kth_root_cosets.cpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n#include <vector>\n#line 2 \"daily/math/PrimeKthRootCosets.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PrimeKthRootCosets.hpp.html\n\
    // Compressed exact k-th-root solution sets in a 64-bit prime field.\n\n#line\
    \ 8 \"daily/math/PrimeKthRootCosets.hpp\"\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #line 4 \"daily/math/Factor64.hpp\"\n#include <array>\n#include <bit>\n#include\
    \ <cstddef>\n#line 11 \"daily/math/Factor64.hpp\"\n\nnamespace eez::daily {\n\n\
    namespace factor64_detail {\nusing U = std::uint64_t;\ninline constexpr std::array<U,\
    \ 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\ninline constexpr U default_seed\
    \ = 0xabcdef9286147339ULL;\n\ninline U mul(U a, U b, U n) { return static_cast<U>(__uint128_t(a)\
    \ * b % n); }\n\ninline U pow(U a, U b, U n) {\n    U r = 1;\n    for (; b; b\
    \ >>= 1, a = mul(a, a, n))\n        if (b & 1) r = mul(r, a, n);\n    return r;\n\
    }\n\ninline U random(U& s) {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z =\
    \ (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n\
    \    return z ^ (z >> 31);\n}\n\ninline U difference(U a, U b) { return a < b\
    \ ? b - a : a - b; }\n\ninline U split(U n, U& state) {\n    constexpr U batch\
    \ = 128, limit = U(1) << 19;\n    for (;;) {\n        const U c = 1 + random(state)\
    \ % (n - 1);\n        U y = 1 + random(state) % (n - 1);\n        const auto step\
    \ = [&](U x) {\n            const U z = mul(x, x, n);\n            return z <\
    \ n - c ? z + c : z - (n - c);\n        };\n        U g = 1, x = 0, last = 0,\
    \ len = 0;\n        for (U r = 1; r <= limit && g == 1; r *= 2) {\n          \
    \  x = y;\n            for (U i = 0; i < r; ++i) y = step(y);\n            for\
    \ (U i = 0; i < r && g == 1; i += len) {\n                last = y;\n        \
    \        len = std::min(batch, r - i);\n                U product = 1;\n     \
    \           for (U j = 0; j < len; ++j) {\n                    y = step(y);\n\
    \                    product = mul(product, difference(x, y), n);\n          \
    \      }\n                g = std::gcd(product, n);\n            }\n        }\n\
    \        if (g == n) {\n            for (U j = 0; j < len; ++j) {\n          \
    \      last = step(last);\n                g = std::gcd(difference(x, last), n);\n\
    \                if (g > 1 && g < n) return g;\n            }\n        } else\
    \ if (g > 1) return g;\n    }\n}\n\n} // namespace factor64_detail\n\ninline bool\
    \ is_prime_64(std::uint64_t n) {\n    using namespace factor64_detail;\n    if\
    \ (n < 2) return false;\n    for (U p : bases) if (n % p == 0) return n == p;\n\
    \    const int s = std::countr_zero(n - 1);\n    const U d = (n - 1) >> s;\n \
    \   for (U a : bases) {\n        U x = pow(a, d, n);\n        if (x == 1 || x\
    \ == n - 1) continue;\n        for (int k = 1; k < s && x != n - 1; ++k) x = mul(x,\
    \ x, n);\n        if (x != n - 1) return false;\n    }\n    return true;\n}\n\n\
    inline std::vector<std::uint64_t> factorize_64(\n    std::uint64_t n, std::uint64_t\
    \ seed = factor64_detail::default_seed) {\n    using namespace factor64_detail;\n\
    \    if (!n) throw std::invalid_argument(\"zero has no finite prime factorization\"\
    );\n    U state = seed ^ n;\n    std::vector<U> factors;\n    for (U p : bases)\n\
    \        for (; n % p == 0; n /= p) factors.push_back(p);\n    const auto visit\
    \ = [&](const auto& self, U x) -> void {\n        if (x == 1) return;\n      \
    \  if (is_prime_64(x)) { factors.push_back(x); return; }\n        const U d =\
    \ split(x, state);\n        self(self, d);\n        self(self, x / d);\n    };\n\
    \    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n    return\
    \ factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n    std::uint64_t\
    \ n, std::uint64_t seed = factor64_detail::default_seed) {\n    const auto p =\
    \ factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n    for (std::size_t\
    \ l = 0, r; l < p.size(); l = r) {\n        r = l;\n        const std::size_t\
    \ old = result.size();\n        std::uint64_t power = 1;\n        for (; r < p.size()\
    \ && p[r] == p[l]; ++r) {\n            power *= p[l];\n            for (std::size_t\
    \ j = 0; j < old; ++j) {\n                const auto d = result[j] * power; //\
    \ A divisor of n.\n                result.push_back(d);\n            }\n     \
    \   }\n    }\n    std::sort(result.begin(), result.end());\n    return result;\n\
    }\n} // namespace eez::daily\n#line 13 \"daily/math/PrimeKthRootCosets.hpp\"\n\
    \nnamespace eez::daily {\n\nclass PrimeKthRootCosets {\npublic:\n    using Word=std::uint64_t;\n\
    \n    class Coset {\n        friend class PrimeKthRootCosets;\n        Word p_,\
    \ rep_, step_, count_;\n        bool all_;\n        Coset(Word p,Word rep,Word\
    \ step,Word count,bool all=false)\n            : p_(p),rep_(rep),step_(step),count_(count),all_(all)\
    \ {}\n\n    public:\n        Word representative() const { return rep_; }\n  \
    \      Word step() const { return step_; }\n        Word count() const { return\
    \ count_; }\n        bool all_residues() const { return all_; }\n        [[nodiscard]]\
    \ std::optional<Word> at(Word i) const {\n            if (i>=count_) return std::nullopt;\n\
    \            if (all_) return i;\n            return mul(rep_,power(step_,i,p_),p_);\n\
    \        }\n    };\n\n    explicit PrimeKthRootCosets(Word prime) : p_(prime)\
    \ {\n        if (!is_prime_64(prime)) throw std::invalid_argument(\"k-th root\
    \ modulus must be prime\");\n        const Word order=p_-1;\n        const auto\
    \ factors=factorize_64(order);\n        for (std::size_t i=0;i<factors.size();)\
    \ {\n            const Word ell=factors[i];\n            Word q=1;\n         \
    \   do { q*=ell; } while (++i<factors.size() && factors[i]==ell);\n          \
    \  const Word other=order/q;\n            parts_.push_back({ell,q,other*inverse(other%q,q)});\n\
    \        }\n\n        if (p_==2) return;\n        for (g_=2;g_<p_;++g_) {\n  \
    \          bool primitive=true;\n            for (const auto& part:parts_)\n \
    \               if (power(g_,order/part.ell,p_)==1) { primitive=false; break;\
    \ }\n            if (primitive) return;\n        }\n        throw std::logic_error(\"\
    no primitive root found in prime field\");\n    }\n\n    Word modulus() const\
    \ { return p_; }\n\n    [[nodiscard]] std::optional<Coset> roots(Word k,Word a)\
    \ const {\n        a%=p_;\n        if (k==0) {\n            if (a!=1) return std::nullopt;\n\
    \            return Coset(p_,0,1,p_,true);\n        }\n        if (a==0) return\
    \ Coset(p_,0,1,1);\n        const Word order=p_-1, d=std::gcd(k,order);\n    \
    \    if (power(a,order/d,p_)!=1) return std::nullopt;\n        Word root=1;\n\
    \        for (const auto& [ell,q,projector]:parts_) {\n            const Word\
    \ f=std::gcd(k,q);\n            if (f==q) continue;\n            const Word target=power(a,projector,p_);\n\
    \            if (f==1) {\n                root=mul(root,power(target,inverse(k%q,q),p_),p_);\n\
    \            } else if (target!=1) {\n                const Word Q=q/f, h=power(g_,order/q,p_),\
    \ z=power(h,f,p_);\n                const Word log=prime_power_log(target,z,Q,ell);\n\
    \                const Word exp=mul(log,inverse((k/f)%Q,Q),Q);\n             \
    \   root=mul(root,power(h,exp,p_),p_);\n            }\n        }\n        return\
    \ Coset(p_,root,power(g_,order/d,p_),d);\n    }\n\nprivate:\n    using Wide=__uint128_t;\n\
    \    struct Part { Word ell,q,projector; };\n    Word p_, g_=1;\n    std::vector<Part>\
    \ parts_;\n\n    static Word mul(Word a,Word b,Word m) { return Word(Wide(a)*b%m);\
    \ }\n\n    static Word power(Word a,Word n,Word m) {\n        Word r=1;\n    \
    \    while (n) {\n            if (n&1) r=mul(r,a,m);\n            n>>=1;\n   \
    \         if (n) a=mul(a,a,m);\n        }\n        return r;\n    }\n\n    static\
    \ Word inverse(Word a,Word m) {\n        Word r=m,s=a,u=0,v=1;\n        while\
    \ (s) {\n            const Word w=mul(r/s,v,m);\n            const Word next=u>=w\
    \ ? u-w : m-(w-u);\n            r%=s;\n            std::swap(r,s);\n         \
    \   u=v;\n            v=next;\n        }\n        return u;\n    }\n\n    Word\
    \ prime_power_log(Word target,Word z,Word Q,Word ell) const {\n        // Mixed\
    \ case only: ell^2 <= q <= p-1, hence width <= 65536.\n        Word lo=0,hi=65536;\n\
    \        while (hi-lo>1) {\n            const Word mid=lo+(hi-lo)/2;\n       \
    \     if (mid*mid>=ell) hi=mid;\n            else lo=mid;\n        }\n       \
    \ const Word width=hi, gamma=power(z,Q/ell,p_);\n        std::vector<std::pair<Word,Word>>\
    \ baby;\n        baby.reserve(width);\n        Word v=1;\n        for (Word j=0;j<width;++j)\
    \ {\n            baby.emplace_back(v,j);\n            v=mul(v,gamma,p_);\n   \
    \     }\n        std::sort(baby.begin(),baby.end());\n        const Word giant=power(gamma,ell-(width%ell),p_);\n\
    \        const auto digit=[&](Word x) {\n            for (Word b=0;b*width<ell;++b,x=mul(x,giant,p_))\
    \ {\n                const auto it=std::lower_bound(baby.begin(),baby.end(),std::pair<Word,Word>{x,0});\n\
    \                if (it!=baby.end() && it->first==x && b*width+it->second<ell)\n\
    \                    return b*width+it->second;\n            }\n            throw\
    \ std::logic_error(\"missing discrete-log digit in k-th root\");\n        };\n\
    \n        Word result=0;\n        for (Word place=1;place<Q;place*=ell) {\n  \
    \          const Word a=digit(power(target,Q/(place*ell),p_))*place;\n       \
    \     result+=a;\n            if (a) target=mul(target,power(z,Q-a,p_),p_);\n\
    \        }\n        if (target!=1) throw std::logic_error(\"incorrect discrete-log\
    \ lift in k-th root\");\n        return result;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 10 \"tests/prime_kth_root_cosets.cpp\"\n\nusing Solver=eez::daily::PrimeKthRootCosets;\n\
    using U=Solver::Word;\nusing W=__uint128_t;\n\nU powm(U x,U k,U p) {\n    U r=1;\n\
    \    for(int bit=63;bit>=0;--bit) {\n        r=U(W(r)*r%p);\n        if ((k>>bit)&1)\
    \ r=U(W(r)*x%p);\n    }\n    return r;\n}\n\nint main() {\n    int queries=0;\n\
    \    for(U p=2;p<=120;++p) {\n        bool prime=true;\n        for(U d=2;d*d<=p;++d)\
    \ if(p%d==0) prime=false;\n        if(!prime) continue;\n        const Solver\
    \ solver(p);\n        for(U k=0;k<2*p+3;++k) {\n            std::vector<std::vector<U>>\
    \ want(p);\n            for(U x=0;x<p;++x) want[powm(x,k,p)].push_back(x);\n \
    \           for(U a=0;a<p;++a,++queries) {\n                const auto got=solver.roots(k,a+p);\n\
    \                assert(bool(got)==!want[a].empty());\n                if (!got)\
    \ continue;\n                assert(got->all_residues()==(k==0));\n          \
    \      assert(got->count()==want[a].size() && !got->at(got->count()));\n     \
    \           assert(got->at(0)==got->representative());\n                std::vector<U>\
    \ actual;\n                for(U i=0;i<got->count();++i) actual.push_back(*got->at(i));\n\
    \                std::sort(actual.begin(),actual.end());\n                assert(actual==want[a]);\n\
    \            }\n        }\n    }\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    std::mt19937_64 rng(6361);\n    for(U p : {U(998244353),U(9223372036737335297ULL),U(18446744073709551557ULL)})\
    \ {\n        const Solver plan(p);\n        const auto all=plan.roots(0,1);\n\
    \        assert(all && all->all_residues() && all->count()==p && all->at(p-1)==p-1);\n\
    \        assert(!all->at(p) && !plan.roots(0,2));\n        assert(plan.roots(max,0)->at(0)==0);\n\
    \        for(int i=0;i<300;++i) {\n            const U k=(i%2 ? rng() : U(1)<<(i%63))|U(i%3==0);\n\
    \            const U x=1+rng()%(p-1), a=powm(x,k,p);\n            const auto roots=plan.roots(k,a);\n\
    \            assert(roots && !roots->all_residues());\n            const U d=std::gcd(k,p-1);\n\
    \            assert(roots->count()==d && powm(roots->step(),d,p)==1);\n      \
    \      for(U j : {U(0),d/2,d-1}) assert(powm(*roots->at(j),k,p)==a);\n       \
    \ }\n    }\n\n    // A mixed component with a prime digit wider than 2^30.\n \
    \   constexpr U ell=2147483423, p=18446740208239187717ULL;\n    const Solver large(p);\n\
    \    const auto root=large.roots(ell,powm(max%p,ell,p));\n    assert(root && root->count()==ell\
    \ && root->step()!=1 && powm(root->step(),ell,p)==1);\n    assert(powm(*root->at(ell-1),ell,p)==powm(max%p,ell,p));\n\
    \    for(U bad : {U(0),U(1),U(4),max}) {\n        try { (void)Solver(bad); assert(false);\
    \ }\n        catch(const std::invalid_argument&) {}\n    }\n    std::cout<<queries<<\"\
    \ complete small cosets and 901 planted wide queries\\n\";\n}\n"
  code: "#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n#include <vector>\n\
    #include \"../daily/math/PrimeKthRootCosets.hpp\"\n\nusing Solver=eez::daily::PrimeKthRootCosets;\n\
    using U=Solver::Word;\nusing W=__uint128_t;\n\nU powm(U x,U k,U p) {\n    U r=1;\n\
    \    for(int bit=63;bit>=0;--bit) {\n        r=U(W(r)*r%p);\n        if ((k>>bit)&1)\
    \ r=U(W(r)*x%p);\n    }\n    return r;\n}\n\nint main() {\n    int queries=0;\n\
    \    for(U p=2;p<=120;++p) {\n        bool prime=true;\n        for(U d=2;d*d<=p;++d)\
    \ if(p%d==0) prime=false;\n        if(!prime) continue;\n        const Solver\
    \ solver(p);\n        for(U k=0;k<2*p+3;++k) {\n            std::vector<std::vector<U>>\
    \ want(p);\n            for(U x=0;x<p;++x) want[powm(x,k,p)].push_back(x);\n \
    \           for(U a=0;a<p;++a,++queries) {\n                const auto got=solver.roots(k,a+p);\n\
    \                assert(bool(got)==!want[a].empty());\n                if (!got)\
    \ continue;\n                assert(got->all_residues()==(k==0));\n          \
    \      assert(got->count()==want[a].size() && !got->at(got->count()));\n     \
    \           assert(got->at(0)==got->representative());\n                std::vector<U>\
    \ actual;\n                for(U i=0;i<got->count();++i) actual.push_back(*got->at(i));\n\
    \                std::sort(actual.begin(),actual.end());\n                assert(actual==want[a]);\n\
    \            }\n        }\n    }\n    constexpr U max=std::numeric_limits<U>::max();\n\
    \    std::mt19937_64 rng(6361);\n    for(U p : {U(998244353),U(9223372036737335297ULL),U(18446744073709551557ULL)})\
    \ {\n        const Solver plan(p);\n        const auto all=plan.roots(0,1);\n\
    \        assert(all && all->all_residues() && all->count()==p && all->at(p-1)==p-1);\n\
    \        assert(!all->at(p) && !plan.roots(0,2));\n        assert(plan.roots(max,0)->at(0)==0);\n\
    \        for(int i=0;i<300;++i) {\n            const U k=(i%2 ? rng() : U(1)<<(i%63))|U(i%3==0);\n\
    \            const U x=1+rng()%(p-1), a=powm(x,k,p);\n            const auto roots=plan.roots(k,a);\n\
    \            assert(roots && !roots->all_residues());\n            const U d=std::gcd(k,p-1);\n\
    \            assert(roots->count()==d && powm(roots->step(),d,p)==1);\n      \
    \      for(U j : {U(0),d/2,d-1}) assert(powm(*roots->at(j),k,p)==a);\n       \
    \ }\n    }\n\n    // A mixed component with a prime digit wider than 2^30.\n \
    \   constexpr U ell=2147483423, p=18446740208239187717ULL;\n    const Solver large(p);\n\
    \    const auto root=large.roots(ell,powm(max%p,ell,p));\n    assert(root && root->count()==ell\
    \ && root->step()!=1 && powm(root->step(),ell,p)==1);\n    assert(powm(*root->at(ell-1),ell,p)==powm(max%p,ell,p));\n\
    \    for(U bad : {U(0),U(1),U(4),max}) {\n        try { (void)Solver(bad); assert(false);\
    \ }\n        catch(const std::invalid_argument&) {}\n    }\n    std::cout<<queries<<\"\
    \ complete small cosets and 901 planted wide queries\\n\";\n}\n"
  dependsOn:
  - daily/math/PrimeKthRootCosets.hpp
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: tests/prime_kth_root_cosets.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/prime_kth_root_cosets.cpp
layout: document
redirect_from:
- /library/tests/prime_kth_root_cosets.cpp
- /library/tests/prime_kth_root_cosets.cpp.html
title: tests/prime_kth_root_cosets.cpp
---
