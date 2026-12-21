---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/PythagoreanTriples.hpp
    title: "\u30D4\u30BF\u30B4\u30E9\u30B9\u6570\u306E\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/PythagoreanTriples.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PythagoreanTriples.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct PythagoreanTriple { std::uint64_t a,b,c; };\n\
    enum class PythagoreanBound { hypotenuse,perimeter };\nenum class PythagoreanMode\
    \ { primitive,all };\n\nnamespace pythagorean_detail {\nusing U=std::uint64_t;\n\
    \n// Input preserves the Berggren orientation: a odd, b even.\ninline std::optional<PythagoreanTriple>\
    \ child(PythagoreanTriple p,int branch,U limit) {\n    const auto [a,b,c]=p;\n\
    \    const U room=(limit-c)/2;\n    const U x=branch==2?b:a;\n    const U y=branch==0?c-b:branch==1?b:c-a;\n\
    \    const U z=branch==1?c:0;\n    if (x>room||y>room-x||z>room-x-y) return std::nullopt;\n\
    \    const U sum=x+y+z,next_c=c+2*sum;\n    if (branch==0) return PythagoreanTriple{a+2*(c-b),b+2*sum,next_c};\n\
    \    if (branch==1) return PythagoreanTriple{a+2*(b+c),b+2*(a+c),next_c};\n  \
    \  return PythagoreanTriple{a+2*sum,b+2*(c-a),next_c};\n}\n\ninline U weight(PythagoreanTriple\
    \ p,PythagoreanBound bound,U limit) {\n    if (bound==PythagoreanBound::hypotenuse)\
    \ return p.c<=limit?p.c:0;\n    if (p.c>limit||p.a>limit-p.c||p.b>limit-p.c-p.a)\
    \ return 0;\n    return p.a+p.b+p.c;\n}\n\n} // namespace pythagorean_detail\n\
    \n// Calls visit(triple) with a <= b, no specified output order. False stops the\
    \ walk.\ntemplate<class Callback>\nbool for_each_pythagorean_triple(std::uint64_t\
    \ limit,PythagoreanBound bound,\n                                PythagoreanMode\
    \ mode,Callback&& visit) {\n    using U=std::uint64_t;\n    const PythagoreanTriple\
    \ root{3,4,5};\n    if (!pythagorean_detail::weight(root,bound,limit)) return\
    \ true;\n    std::vector<PythagoreanTriple> stack{root};\n    while (!stack.empty())\
    \ {\n        const auto p=stack.back();\n        stack.pop_back();\n        const\
    \ U w=pythagorean_detail::weight(p,bound,limit);\n        const auto a=std::min(p.a,p.b),b=std::max(p.a,p.b);\n\
    \        const U scales=mode==PythagoreanMode::primitive?1:limit/w;\n        for\
    \ (U k=1;k<=scales;++k)\n            if (!visit(PythagoreanTriple{a*k,b*k,p.c*k}))\
    \ return false;\n        for (int branch=2;branch>=0;--branch)\n            if\
    \ (const auto next=pythagorean_detail::child(p,branch,limit);\n              \
    \  next&&pythagorean_detail::weight(*next,bound,limit))\n                stack.push_back(*next);\n\
    \    }\n    return true;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_pythagorean_triples.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <set>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing Key=std::array<U,3>;\n\
    using Keys=std::set<Key>;\n\nstatic Keys enumerated(U limit,PythagoreanBound bound,PythagoreanMode\
    \ mode) {\n    Keys out;\n    const auto complete=for_each_pythagorean_triple(limit,bound,mode,[&](PythagoreanTriple\
    \ p){\n        assert(p.a<=p.b&&p.a*p.a+p.b*p.b==p.c*p.c);\n        assert(out.insert({p.a,p.b,p.c}).second);\n\
    \        return true;\n    });\n    assert(complete);\n    return out;\n}\n\n\
    int main() {\n    using B=PythagoreanBound;\n    using M=PythagoreanMode;\n  \
    \  for (const U limit:{0,1,4,5,11,12,13,25,97,641})\n        for (const auto bound:{B::hypotenuse,B::perimeter})\n\
    \            for (const auto mode:{M::primitive,M::all}) {\n                Keys\
    \ brute;\n                for (U c=1;c<=limit;++c) {\n                    U b=c-1;\n\
    \                    for (U a=1;a<=b;++a) {\n                        while (a*a+b*b>c*c)\
    \ --b;\n                        if (a<=b&&a*a+b*b==c*c&&\n                   \
    \         (bound==B::hypotenuse||a+b+c<=limit)&&\n                           \
    \ (mode==M::all||std::gcd(a,b)==1))\n                            brute.insert({a,b,c});\n\
    \                    }\n                }\n                assert(enumerated(limit,bound,mode)==brute);\n\
    \            }\n    // Euclid's coprime-pair parametrization is independent of\
    \ the tree traversal.\n    for (const U limit:{1000,10000,100000})\n        for\
    \ (const auto bound:{B::hypotenuse,B::perimeter})\n            for (const auto\
    \ mode:{M::primitive,M::all}) {\n                Keys other;\n               \
    \ for (U m=2;m*m<=limit;++m) for (U n=1;n<m;++n) {\n                    if ((m+n)%2==0||std::gcd(m,n)!=1)\
    \ continue;\n                    const U a=m*m-n*n,b=2*m*n,c=m*m+n*n;\n      \
    \              const U w=bound==B::hypotenuse?c:a+b+c;\n                    for\
    \ (U k=1;k*w<=limit;++k) {\n                        other.insert({k*std::min(a,b),k*std::max(a,b),k*c});\n\
    \                        if (mode==M::primitive) break;\n                    }\n\
    \                }\n                assert(enumerated(limit,bound,mode)==other);\n\
    \            }\n    const auto max=std::numeric_limits<U>::max();\n    U count=0;\n\
    \    const auto complete=for_each_pythagorean_triple(max,B::perimeter,M::primitive,[&](PythagoreanTriple){\n\
    \        return ++count<73000;\n    });\n    assert(!complete&&count==73000);\n\
    \    const auto full=for_each_pythagorean_triple(max,B::hypotenuse,M::all,[&](PythagoreanTriple\
    \ p){\n        assert(p.a==3&&p.b==4&&p.c==5);\n        return false;\n    });\n\
    \    assert(!full);\n    // A very large primitive parent from Euclid: m and n\
    \ have opposite parity.\n    constexpr U m=U{1}<<31,n=m-1;\n    const PythagoreanTriple\
    \ large{m*m-n*n,2*m*n,m*m+n*n};\n    const auto a=pythagorean_detail::child(large,0,max);\n\
    \    assert(a&&a->c>large.c);\n    assert(!pythagorean_detail::child(large,1,max));\n\
    \    assert(!pythagorean_detail::child(large,2,max));\n    assert(!pythagorean_detail::weight(large,B::perimeter,large.c));\n\
    }\n"
  code: "#include \"../daily/math/PythagoreanTriples.hpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <limits>\n#include <numeric>\n#include <set>\n\nusing namespace\
    \ eez::daily;\nusing U=std::uint64_t;\nusing Key=std::array<U,3>;\nusing Keys=std::set<Key>;\n\
    \nstatic Keys enumerated(U limit,PythagoreanBound bound,PythagoreanMode mode)\
    \ {\n    Keys out;\n    const auto complete=for_each_pythagorean_triple(limit,bound,mode,[&](PythagoreanTriple\
    \ p){\n        assert(p.a<=p.b&&p.a*p.a+p.b*p.b==p.c*p.c);\n        assert(out.insert({p.a,p.b,p.c}).second);\n\
    \        return true;\n    });\n    assert(complete);\n    return out;\n}\n\n\
    int main() {\n    using B=PythagoreanBound;\n    using M=PythagoreanMode;\n  \
    \  for (const U limit:{0,1,4,5,11,12,13,25,97,641})\n        for (const auto bound:{B::hypotenuse,B::perimeter})\n\
    \            for (const auto mode:{M::primitive,M::all}) {\n                Keys\
    \ brute;\n                for (U c=1;c<=limit;++c) {\n                    U b=c-1;\n\
    \                    for (U a=1;a<=b;++a) {\n                        while (a*a+b*b>c*c)\
    \ --b;\n                        if (a<=b&&a*a+b*b==c*c&&\n                   \
    \         (bound==B::hypotenuse||a+b+c<=limit)&&\n                           \
    \ (mode==M::all||std::gcd(a,b)==1))\n                            brute.insert({a,b,c});\n\
    \                    }\n                }\n                assert(enumerated(limit,bound,mode)==brute);\n\
    \            }\n    // Euclid's coprime-pair parametrization is independent of\
    \ the tree traversal.\n    for (const U limit:{1000,10000,100000})\n        for\
    \ (const auto bound:{B::hypotenuse,B::perimeter})\n            for (const auto\
    \ mode:{M::primitive,M::all}) {\n                Keys other;\n               \
    \ for (U m=2;m*m<=limit;++m) for (U n=1;n<m;++n) {\n                    if ((m+n)%2==0||std::gcd(m,n)!=1)\
    \ continue;\n                    const U a=m*m-n*n,b=2*m*n,c=m*m+n*n;\n      \
    \              const U w=bound==B::hypotenuse?c:a+b+c;\n                    for\
    \ (U k=1;k*w<=limit;++k) {\n                        other.insert({k*std::min(a,b),k*std::max(a,b),k*c});\n\
    \                        if (mode==M::primitive) break;\n                    }\n\
    \                }\n                assert(enumerated(limit,bound,mode)==other);\n\
    \            }\n    const auto max=std::numeric_limits<U>::max();\n    U count=0;\n\
    \    const auto complete=for_each_pythagorean_triple(max,B::perimeter,M::primitive,[&](PythagoreanTriple){\n\
    \        return ++count<73000;\n    });\n    assert(!complete&&count==73000);\n\
    \    const auto full=for_each_pythagorean_triple(max,B::hypotenuse,M::all,[&](PythagoreanTriple\
    \ p){\n        assert(p.a==3&&p.b==4&&p.c==5);\n        return false;\n    });\n\
    \    assert(!full);\n    // A very large primitive parent from Euclid: m and n\
    \ have opposite parity.\n    constexpr U m=U{1}<<31,n=m-1;\n    const PythagoreanTriple\
    \ large{m*m-n*n,2*m*n,m*m+n*n};\n    const auto a=pythagorean_detail::child(large,0,max);\n\
    \    assert(a&&a->c>large.c);\n    assert(!pythagorean_detail::child(large,1,max));\n\
    \    assert(!pythagorean_detail::child(large,2,max));\n    assert(!pythagorean_detail::weight(large,B::perimeter,large.c));\n\
    }\n"
  dependsOn:
  - daily/math/PythagoreanTriples.hpp
  isVerificationFile: false
  path: tests/daily_pythagorean_triples.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_pythagorean_triples.cpp
layout: document
redirect_from:
- /library/tests/daily_pythagorean_triples.cpp
- /library/tests/daily_pythagorean_triples.cpp.html
title: tests/daily_pythagorean_triples.cpp
---
