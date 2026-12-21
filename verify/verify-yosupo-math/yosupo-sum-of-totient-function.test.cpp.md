---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SummatoryDeconvolution.hpp
    title: "Dirichlet \u7573\u307F\u8FBC\u307F\u304B\u3089\u7DCF\u548C\u3092\u5FA9\
      \u5143 (SummatoryDeconvolution)"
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
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_totient_function\"\n\
    #line 2 \"daily/math/SummatoryDeconvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SummatoryDeconvolution.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// small[x] = sum_{i<=x} f(i),\
    \ g_sum and h_sum are prefix sums of\n// g and g*f (Dirichlet convolution), where\
    \ g(1) is the ring identity.\ntemplate<class T,class G,class H>\nT summatory_deconvolution(std::uint64_t\
    \ n,std::span<const T> small,G g_sum,H h_sum) {\n    using U=std::uint64_t;\n\
    \    if (small.empty()) throw std::invalid_argument(\"empty prefix table\");\n\
    \    const U b=small.size()-1;\n    if (n<=b) return small[n];\n    const U d_max=n/(b+1);\n\
    \    if (b+1<=d_max) throw std::invalid_argument(\"need floor(sqrt(n)) prefixes\"\
    );\n    std::vector<T> high;\n    if (d_max>=high.max_size()) throw std::length_error(\"\
    too many quotient states\");\n    high.assign(std::size_t(d_max)+1,small[0]);\n\
    \    for (U d=d_max;d;--d) {\n        const U x=n/d;\n        T value=h_sum(x);\n\
    \        for (U i=2;i<=x;) {\n            const U q=x/i,j=x/q;\n            //\
    \ floor(floor(n/d)/i)=floor(n/(d*i)). If q>b, d*i<=d_max.\n            const T&\
    \ f=q<=b ? small[q] : high[d*i];\n            value=value-(g_sum(j)-g_sum(i-1))*f;\n\
    \            if (j==x) break; // avoid overflowing j+1 when x=UINT64_MAX\n   \
    \         i=j+1;\n        }\n        high[d]=value;\n    }\n    return high[1];\n\
    }\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp\"\
    \n\n#include <algorithm>\n#include <iostream>\n#include <numeric>\n\nconstexpr\
    \ unsigned mod=998244353;\nstruct Mint {\n    unsigned x;\n    explicit Mint(std::uint64_t\
    \ v=0) : x(v%mod) {}\n    friend Mint operator-(Mint a,Mint b) { return Mint(a.x+mod-b.x);\
    \ }\n    friend Mint operator*(Mint a,Mint b) { return Mint(std::uint64_t(a.x)*b.x);\
    \ }\n};\n\nint main() {\n    using U=std::uint64_t;\n    U n;\n    if (!(std::cin>>n))\
    \ return 0;\n    const unsigned b=unsigned(std::min<U>(n,3000000));\n    std::vector<unsigned>\
    \ phi(b+1);\n    std::iota(phi.begin(),phi.end(),0);\n    for(unsigned p=2;p<=b;++p)\
    \ if(phi[p]==p)\n        for(unsigned i=p;i<=b;i+=p) phi[i]-=phi[i]/p;\n    std::vector<Mint>\
    \ prefix;\n    prefix.reserve(b+1);\n    unsigned acc=0;\n    for (unsigned x:phi)\
    \ {\n        acc=(acc+x)%mod;\n        prefix.emplace_back(acc);\n    }\n    auto\
    \ G=[](U x){return Mint(x);};\n    auto H=[](U x){return x%2 ? Mint(x)*Mint(x/2+1)\
    \ : Mint(x/2)*Mint(x+1);};\n    std::cout<<eez::daily::summatory_deconvolution(n,std::span<const\
    \ Mint>(prefix),G,H).x<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_totient_function\"\
    \n#include \"../../daily/math/SummatoryDeconvolution.hpp\"\n\n#include <algorithm>\n\
    #include <iostream>\n#include <numeric>\n\nconstexpr unsigned mod=998244353;\n\
    struct Mint {\n    unsigned x;\n    explicit Mint(std::uint64_t v=0) : x(v%mod)\
    \ {}\n    friend Mint operator-(Mint a,Mint b) { return Mint(a.x+mod-b.x); }\n\
    \    friend Mint operator*(Mint a,Mint b) { return Mint(std::uint64_t(a.x)*b.x);\
    \ }\n};\n\nint main() {\n    using U=std::uint64_t;\n    U n;\n    if (!(std::cin>>n))\
    \ return 0;\n    const unsigned b=unsigned(std::min<U>(n,3000000));\n    std::vector<unsigned>\
    \ phi(b+1);\n    std::iota(phi.begin(),phi.end(),0);\n    for(unsigned p=2;p<=b;++p)\
    \ if(phi[p]==p)\n        for(unsigned i=p;i<=b;i+=p) phi[i]-=phi[i]/p;\n    std::vector<Mint>\
    \ prefix;\n    prefix.reserve(b+1);\n    unsigned acc=0;\n    for (unsigned x:phi)\
    \ {\n        acc=(acc+x)%mod;\n        prefix.emplace_back(acc);\n    }\n    auto\
    \ G=[](U x){return Mint(x);};\n    auto H=[](U x){return x%2 ? Mint(x)*Mint(x/2+1)\
    \ : Mint(x/2)*Mint(x+1);};\n    std::cout<<eez::daily::summatory_deconvolution(n,std::span<const\
    \ Mint>(prefix),G,H).x<<'\\n';\n}\n"
  dependsOn:
  - daily/math/SummatoryDeconvolution.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp.html
title: verify/verify-yosupo-math/yosupo-sum-of-totient-function.test.cpp
---
