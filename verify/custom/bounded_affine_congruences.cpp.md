---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/BoundedAffineCongruences.hpp
    title: "\u6709\u754C\u6574\u6570\u533A\u9593\u306E\u4E00\u6B21\u5408\u540C\u5F0F\
      \u3092\u8FFD\u52A0\u30FB\u64A4\u56DE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"verify/custom/bounded_affine_congruences.cpp\"\n#include\
    \ <algorithm>\n#include <iostream>\n#include <string>\n#line 2 \"daily/math/BoundedAffineCongruences.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/BoundedAffineCongruences.hpp.html\n\
    #line 4 \"daily/math/BoundedAffineCongruences.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass BoundedAffineCongruences\
    \ {\npublic:\n    using Count=__uint128_t;\n    using Word=std::uint64_t;\n  \
    \  using Signed=std::int64_t;\n    using Token=std::size_t;\n    struct Progression\
    \ {Signed first;Word period;Count count;};\nprivate:\n    using W=__int128_t;\n\
    \    Progression current_{0,0,0};\n    std::vector<Progression> history_;\n\n\
    \    static Word norm(Signed x,Word m){\n        const W r=W(x)%W(m);\n      \
    \  return Word(r<0?r+m:r);\n    }\n    static Word mul(Word x,Word y,Word m){return\
    \ Word(Count(x)*y%m);}\n    static Word sub(Word x,Word y,Word m){return x>=y?x-y:m-(y-x);}\n\
    \    static Word inverse(Word a,Word m){\n        Word r=m,s=a,u=0,v=1;\n    \
    \    while(s){\n            const Word t=sub(u,mul(r/s,v,m),m);\n            r%=s;std::swap(r,s);u=v;v=t;\n\
    \        }\n        return u;\n    }\n    void set(Progression p){history_.push_back(current_);current_=p;}\n\
    \    Signed at(Count i)const{\n        return Signed(W(current_.first)+W(Count(current_.period)*i));\n\
    \    }\n\npublic:\n    BoundedAffineCongruences(Signed lower,Signed upper){\n\
    \        if(lower<=upper){\n            const Count n=Count(W(upper)-lower)+1;\n\
    \            current_={lower,n>1?Word(1):Word(0),n};\n        }\n    }\n    Count\
    \ count()const{return current_.count;}\n    std::optional<Progression> progression()const{\n\
    \        if(!count())return std::nullopt;\n        return current_;\n    }\n \
    \   std::optional<Signed> first()const{return kth(0);}\n    std::optional<Signed>\
    \ kth(Count i)const{\n        if(i>=count())return std::nullopt;\n        return\
    \ at(i);\n    }\n    bool contains(Signed x)const{\n        if(!count() || x<current_.first)return\
    \ false;\n        if(count()==1)return x==current_.first;\n        const Count\
    \ d=Count(W(x)-current_.first);\n        return d%current_.period==0 && d/current_.period<count();\n\
    \    }\n\n    Token snapshot()const{return history_.size();}\n    void rollback(Token\
    \ t){\n        if(t>history_.size())throw std::out_of_range(\"affine congruence\
    \ rollback token\");\n        if(t==history_.size())return;\n        current_=history_[t];history_.resize(t);\n\
    \    }\n\n    void clip(Signed lower,Signed upper){\n        if(lower>upper ||\
    \ !count() || current_.first>upper || at(count()-1)<lower){\n            set({0,0,0});return;\n\
    \        }\n        if(count()==1){set(current_);return;}\n        const W d=W(lower)-current_.first;\n\
    \        const Count from=d<=0?0:(Count(d)+current_.period-1)/current_.period;\n\
    \        const Count last=(Count(W(upper)-current_.first))/current_.period;\n\
    \        const Count to=std::min(count()-1,last);\n        if(from>to){set({0,0,0});return;}\n\
    \        set({at(from),to==from?0:current_.period,to-from+1});\n    }\n\n    void\
    \ intersect(Signed a,Signed b,Word modulus){\n        if(!modulus)throw std::invalid_argument(\"\
    zero affine congruence modulus\");\n        intersect_residues(norm(a,modulus),norm(b,modulus),modulus);\n\
    \    }\n    void intersect_residues(Word a,Word b,Word m){\n        if(!m)throw\
    \ std::invalid_argument(\"zero affine congruence modulus\");\n        if(!count()\
    \ || m==1){set(current_);return;}\n        const Word A=mul(a,current_.period,m),B=sub(b%m,mul(a,norm(current_.first,m),m),m);\n\
    \        const Word g=std::gcd(A,m);\n        if(B%g){set({0,0,0});return;}\n\
    \        const Word q=m/g, j=q==1?0:mul(B/g,inverse(A/g,q),q);\n        if(j>=count()){set({0,0,0});return;}\n\
    \        const Count n=1+(count()-1-j)/q;\n        // Two surviving values certify\
    \ their spacing fits in uint64_t.\n        const Word period=n>1?Word(Count(current_.period)*q):0;\n\
    \        set({at(j),period,n});\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 5 \"verify/custom/bounded_affine_congruences.cpp\"\nusing C=eez::daily::BoundedAffineCongruences;\n\
    std::string decimal(C::Count x){\n    std::string s;\n    do{s+=char('0'+x%10);x/=10;}while(x);\n\
    \    std::reverse(s.begin(),s.end());return s;\n}\nint main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    C::Signed lo,hi;\n    int q;\n    while(std::cin>>lo>>hi>>q){\n        if(q<0)return\
    \ 1;\n        C set(lo,hi);\n        while(q--){\n            char op;\n     \
    \       if(!(std::cin>>op))return 1;\n            if(op=='s'){\n             \
    \   C::Signed a,b;C::Word m;\n                if(!(std::cin>>a>>b>>m))return 1;\n\
    \                set.intersect(a,b,m);\n            }else if(op=='u'){\n     \
    \           C::Word a,b,m;\n                if(!(std::cin>>a>>b>>m))return 1;\n\
    \                set.intersect_residues(a,b,m);\n            }else if(op=='c'){\n\
    \                if(!(std::cin>>lo>>hi))return 1;\n                set.clip(lo,hi);\n\
    \            }else if(op=='r'){\n                C::Token t;\n               \
    \ if(!(std::cin>>t))return 1;\n                set.rollback(t);\n            }else\
    \ return 1;\n            C::Signed x;C::Word k;\n            if(!(std::cin>>x>>k))return\
    \ 1;\n            auto p=set.progression();\n            std::cout<<(p?p->first:0)<<'\
    \ '<<(p?p->period:0)<<' '<<decimal(set.count())<<' ';\n            if(auto y=set.kth(k))std::cout<<*y;else\
    \ std::cout<<\"NONE\";\n            std::cout<<' '<<set.contains(x)<<'\\n';\n\
    \        }\n    }\n}\n"
  code: "#include <algorithm>\n#include <iostream>\n#include <string>\n#include \"\
    ../../daily/math/BoundedAffineCongruences.hpp\"\nusing C=eez::daily::BoundedAffineCongruences;\n\
    std::string decimal(C::Count x){\n    std::string s;\n    do{s+=char('0'+x%10);x/=10;}while(x);\n\
    \    std::reverse(s.begin(),s.end());return s;\n}\nint main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    C::Signed lo,hi;\n    int q;\n    while(std::cin>>lo>>hi>>q){\n        if(q<0)return\
    \ 1;\n        C set(lo,hi);\n        while(q--){\n            char op;\n     \
    \       if(!(std::cin>>op))return 1;\n            if(op=='s'){\n             \
    \   C::Signed a,b;C::Word m;\n                if(!(std::cin>>a>>b>>m))return 1;\n\
    \                set.intersect(a,b,m);\n            }else if(op=='u'){\n     \
    \           C::Word a,b,m;\n                if(!(std::cin>>a>>b>>m))return 1;\n\
    \                set.intersect_residues(a,b,m);\n            }else if(op=='c'){\n\
    \                if(!(std::cin>>lo>>hi))return 1;\n                set.clip(lo,hi);\n\
    \            }else if(op=='r'){\n                C::Token t;\n               \
    \ if(!(std::cin>>t))return 1;\n                set.rollback(t);\n            }else\
    \ return 1;\n            C::Signed x;C::Word k;\n            if(!(std::cin>>x>>k))return\
    \ 1;\n            auto p=set.progression();\n            std::cout<<(p?p->first:0)<<'\
    \ '<<(p?p->period:0)<<' '<<decimal(set.count())<<' ';\n            if(auto y=set.kth(k))std::cout<<*y;else\
    \ std::cout<<\"NONE\";\n            std::cout<<' '<<set.contains(x)<<'\\n';\n\
    \        }\n    }\n}\n"
  dependsOn:
  - daily/math/BoundedAffineCongruences.hpp
  isVerificationFile: false
  path: verify/custom/bounded_affine_congruences.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/bounded_affine_congruences.cpp
layout: document
redirect_from:
- /library/verify/custom/bounded_affine_congruences.cpp
- /library/verify/custom/bounded_affine_congruences.cpp.html
title: verify/custom/bounded_affine_congruences.cpp
---
