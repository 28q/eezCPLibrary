---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/ParametricOptimumEnvelope.hpp
    title: "\u4E00\u6B21\u8CBB\u7528\u95A2\u6570\u306E\u6700\u9069\u5024\u306E\u533A\
      \u5206\u7DDA\u5F62\u5305\u7D61\u3068\u5207\u66FF\u70B9"
  - icon: ':warning:'
    path: verify/custom/parametric_optimum_envelope.cpp
    title: verify/custom/parametric_optimum_envelope.cpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/parametric_optimum_envelope.cpp\"\n#include <cassert>\n\
    #include <random>\n#define EEZ_PARAMETRIC_TEST\n#line 1 \"verify/custom/parametric_optimum_envelope.cpp\"\
    \n#include <iostream>\n#include <boost/multiprecision/cpp_int.hpp>\n#line 2 \"\
    daily/optimization/ParametricOptimumEnvelope.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/ParametricOptimumEnvelope.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Int>\nclass ParametricOptimumEnvelope {\npublic:\n    struct Rational{Int numerator,denominator;};\n\
    \    struct Line {\n        Int intercept,slope;\n        bool operator==(const\
    \ Line&)const=default;\n    };\n    enum class Tie { minimum_slope, maximum_slope\
    \ };\n    struct Piece {Rational start;Line line;};\nprivate:\n    Rational left_,right_;\n\
    \    std::vector<Piece> pieces_;\n    std::size_t calls_=0;\n\n    static Rational\
    \ norm(Rational x){\n        if(x.denominator<=0)throw std::invalid_argument(\"\
    nonpositive parameter denominator\");\n        Int a=x.numerator<0?-x.numerator:x.numerator,b=x.denominator;\n\
    \        while(b!=0){Int r=a%b;a=std::move(b);b=std::move(r);}\n        x.numerator/=a;x.denominator/=a;\n\
    \        return x;\n    }\n    static bool less(const Rational& a,const Rational&\
    \ b){\n        return a.numerator*b.denominator<b.numerator*a.denominator;\n \
    \   }\n    static Int scaled(const Line& a,const Rational& x){\n        return\
    \ a.intercept*x.denominator+a.slope*x.numerator;\n    }\n    struct Witness{Rational\
    \ point;Line line;Tie tie;};\n    static bool contradicts(const Witness& w,const\
    \ Line& a){\n        const Int u=scaled(a,w.point),v=scaled(w.line,w.point);\n\
    \        if(u!=v)return u<v;\n        return w.tie==Tie::minimum_slope?a.slope<w.line.slope:a.slope>w.line.slope;\n\
    \    }\n    [[noreturn]] static void inconsistent(){throw std::invalid_argument(\"\
    inconsistent parametric optimum oracle\");}\n\npublic:\n    template<class Oracle>\n\
    \    ParametricOptimumEnvelope(Rational left,Rational right,Oracle oracle,\n \
    \                              std::size_t call_limit=1'000'000,\n           \
    \                    std::size_t piece_limit=1'000'000)\n        :left_(norm(std::move(left))),right_(norm(std::move(right))){\n\
    \        if(less(right_,left_))throw std::invalid_argument(\"inverted parameter\
    \ interval\");\n        if(!piece_limit)throw std::length_error(\"parametric piece\
    \ limit\");\n        const auto ask=[&](const Rational& x,Tie tie)->Witness{\n\
    \            if(calls_>=call_limit)throw std::length_error(\"parametric oracle\
    \ call limit\");\n            ++calls_;\n            return {x,oracle(x,tie),tie};\n\
    \        };\n        const auto a=ask(left_,Tie::minimum_slope);\n        pieces_.push_back({left_,a.line});\n\
    \        if(!less(left_,right_))return;\n        const auto b=ask(right_,Tie::maximum_slope);\n\
    \        if(a.line==b.line)return;\n        std::vector<std::pair<Witness,Witness>>\
    \ pending{{a,b}};\n        while(!pending.empty()){\n            auto [x,y]=std::move(pending.back());pending.pop_back();\n\
    \            if(x.line.slope<=y.line.slope || contradicts(x,y.line) || contradicts(y,x.line))\n\
    \                inconsistent();\n            const auto t=norm({y.line.intercept-x.line.intercept,x.line.slope-y.line.slope});\n\
    \            if(!less(x.point,t) || less(y.point,t))inconsistent();\n        \
    \    auto z=less(t,y.point)?ask(t,Tie::minimum_slope):y;\n            const Int\
    \ v=scaled(x.line,t),w=scaled(z.line,t);\n            if(w>v || contradicts(x,z.line)\
    \ || contradicts(y,z.line))inconsistent();\n            if(w==v){\n          \
    \      if(z.line!=y.line || !less(pieces_.back().start,t))inconsistent();\n  \
    \              if(pieces_.size()==piece_limit)throw std::length_error(\"parametric\
    \ piece limit\");\n                pieces_.push_back({t,y.line});\n          \
    \  }else{\n                if(!(x.line.slope>z.line.slope && z.line.slope>y.line.slope))inconsistent();\n\
    \                // Every strict discovery adds one eventual piece.\n        \
    \        if(piece_limit-pieces_.size()<=pending.size()+1)\n                  \
    \  throw std::length_error(\"parametric piece limit\");\n                pending.emplace_back(z,std::move(y));\n\
    \                pending.emplace_back(std::move(x),std::move(z));\n          \
    \  }\n        }\n    }\n    std::span<const Piece> pieces()const{return pieces_;}\n\
    \    std::size_t oracle_calls()const{return calls_;}\n    const Line& line_at(const\
    \ Rational& t)const{\n        if(t.denominator<=0 || less(t,left_) || less(right_,t))\n\
    \            throw std::out_of_range(\"parameter outside envelope\");\n      \
    \  auto i=std::upper_bound(pieces_.begin(),pieces_.end(),t,\n            [](const\
    \ Rational& x,const Piece& p){return less(x,p.start);});\n        return (--i)->line;\n\
    \    }\n    Rational value_at(const Rational& t)const{\n        return norm({scaled(line_at(t),t),t.denominator});\n\
    \    }\n};\n} // namespace eez::daily\n#line 4 \"verify/custom/parametric_optimum_envelope.cpp\"\
    \nusing Z=boost::multiprecision::cpp_int;\nusing P=eez::daily::ParametricOptimumEnvelope<Z>;\n\
    P::Line oracle(const std::vector<P::Line>& lines,const P::Rational& x,P::Tie tie)\
    \ {\n    auto best=lines.front();\n    const auto score=[&](const P::Line& l)->Z{return\
    \ l.intercept*x.denominator+l.slope*x.numerator;};\n    Z value=score(best);\n\
    \    for(const auto& l:lines){\n        const Z now=score(l);\n        if(now<value\
    \ || (now==value && (tie==P::Tie::minimum_slope?l.slope<best.slope:l.slope>best.slope))){\n\
    \            best=l;value=now;\n        }\n    }\n    return best;\n}\n#ifndef\
    \ EEZ_PARAMETRIC_TEST\nint main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    P::Rational l,r;\n    while(std::cin>>n>>l.numerator>>l.denominator>>r.numerator>>r.denominator){\n\
    \        if(!n)return 1;\n        std::vector<P::Line> lines(n);\n        for(auto&\
    \ x:lines)if(!(std::cin>>x.intercept>>x.slope))return 1;\n        const P p(l,r,[&](const\
    \ auto& x,auto tie){return oracle(lines,x,tie);});\n        std::cout<<p.pieces().size()<<'\\\
    n';\n        for(const auto& x:p.pieces())\n            std::cout<<x.start.numerator<<'\
    \ '<<x.start.denominator<<' '\n                     <<x.line.intercept<<' '<<x.line.slope<<'\\\
    n';\n    }\n}\n#endif\n#line 5 \"tests/parametric_optimum_envelope.cpp\"\nbool\
    \ less(const P::Rational& a,const P::Rational& b){\n    return a.numerator*b.denominator<b.numerator*a.denominator;\n\
    }\nint main(){\n    std::mt19937 rng(150318);\n    std::size_t checks=0;\n   \
    \ for(int t=0;t<3000;++t){\n        const int n=1+rng()%15;\n        std::vector<P::Line>\
    \ lines(n);\n        for(auto& l:lines)l={int(rng()%35)-17,int(rng()%21)-10};\n\
    \        if(t%4==0)lines.back()=lines.front();\n        const P::Rational a{-int(rng()%20),1+rng()%8},b{int(rng()%20),1+rng()%8};\n\
    \        auto query=[&](const auto& x,auto tie){return oracle(lines,x,tie);};\n\
    \        const P p(a,b,query);\n        std::vector<P::Rational> qs{a,b};\n  \
    \      for(auto x:lines)for(auto y:lines)if(x.slope>y.slope){\n            P::Rational\
    \ z{y.intercept-x.intercept,x.slope-y.slope};\n            if(!less(z,a) && !less(b,z))qs.push_back(z);\n\
    \        }\n        std::sort(qs.begin(),qs.end(),less);\n        const auto count=qs.size();\n\
    \        for(std::size_t j=1;j<count;++j){\n            const auto x=qs[j-1],y=qs[j];\n\
    \            qs.push_back({x.numerator*y.denominator+y.numerator*x.denominator,2*x.denominator*y.denominator});\n\
    \        }\n        for(const auto& x:qs){\n            const auto tie=less(a,b)&&!less(x,b)?P::Tie::maximum_slope:P::Tie::minimum_slope;\n\
    \            assert(p.line_at(x)==query(x,tie));\n            ++checks;\n    \
    \    }\n        assert(p.oracle_calls()<=2*p.pieces().size());\n        const\
    \ P again(a,b,query,p.oracle_calls(),p.pieces().size());\n        assert(again.pieces().size()==p.pieces().size());\n\
    \    }\n    const Z big=Z(1)<<350;\n    const std::vector<P::Line> ls={{0,big},{1,-big},{big,0}};\n\
    \    auto query=[&](const auto& x,auto tie){return oracle(ls,x,tie);};\n    const\
    \ P wide({0,1},{1,1},query);\n    assert(wide.pieces().size()==2 && wide.pieces()[1].start.denominator==2*big);\n\
    \    assert(wide.value_at({1,2*big}).numerator==1 && wide.value_at({1,2*big}).denominator==2);\n\
    \    try{(void)P({0,1},{1,1},query,1);assert(false);}catch(const std::length_error&){}\n\
    \    try{(void)P({0,1},{1,1},query,99,1);assert(false);}catch(const std::length_error&){}\n\
    \    try{(void)P({0,0},{1,1},query);assert(false);}catch(const std::invalid_argument&){}\n\
    \    int times=0;\n    try{(void)P({0,1},{1,1},[&](auto,auto)->P::Line{\n    \
    \    ++times;return times==1?P::Line{0,2}:times==2?P::Line{1,0}:P::Line{2,0};\n\
    \    });assert(false);}catch(const std::invalid_argument&){}\n    std::cout<<checks<<\"\
    \ exact candidates and interval interiors\\n\";\n}\n"
  code: "#include <cassert>\n#include <random>\n#define EEZ_PARAMETRIC_TEST\n#include\
    \ \"../verify/custom/parametric_optimum_envelope.cpp\"\nbool less(const P::Rational&\
    \ a,const P::Rational& b){\n    return a.numerator*b.denominator<b.numerator*a.denominator;\n\
    }\nint main(){\n    std::mt19937 rng(150318);\n    std::size_t checks=0;\n   \
    \ for(int t=0;t<3000;++t){\n        const int n=1+rng()%15;\n        std::vector<P::Line>\
    \ lines(n);\n        for(auto& l:lines)l={int(rng()%35)-17,int(rng()%21)-10};\n\
    \        if(t%4==0)lines.back()=lines.front();\n        const P::Rational a{-int(rng()%20),1+rng()%8},b{int(rng()%20),1+rng()%8};\n\
    \        auto query=[&](const auto& x,auto tie){return oracle(lines,x,tie);};\n\
    \        const P p(a,b,query);\n        std::vector<P::Rational> qs{a,b};\n  \
    \      for(auto x:lines)for(auto y:lines)if(x.slope>y.slope){\n            P::Rational\
    \ z{y.intercept-x.intercept,x.slope-y.slope};\n            if(!less(z,a) && !less(b,z))qs.push_back(z);\n\
    \        }\n        std::sort(qs.begin(),qs.end(),less);\n        const auto count=qs.size();\n\
    \        for(std::size_t j=1;j<count;++j){\n            const auto x=qs[j-1],y=qs[j];\n\
    \            qs.push_back({x.numerator*y.denominator+y.numerator*x.denominator,2*x.denominator*y.denominator});\n\
    \        }\n        for(const auto& x:qs){\n            const auto tie=less(a,b)&&!less(x,b)?P::Tie::maximum_slope:P::Tie::minimum_slope;\n\
    \            assert(p.line_at(x)==query(x,tie));\n            ++checks;\n    \
    \    }\n        assert(p.oracle_calls()<=2*p.pieces().size());\n        const\
    \ P again(a,b,query,p.oracle_calls(),p.pieces().size());\n        assert(again.pieces().size()==p.pieces().size());\n\
    \    }\n    const Z big=Z(1)<<350;\n    const std::vector<P::Line> ls={{0,big},{1,-big},{big,0}};\n\
    \    auto query=[&](const auto& x,auto tie){return oracle(ls,x,tie);};\n    const\
    \ P wide({0,1},{1,1},query);\n    assert(wide.pieces().size()==2 && wide.pieces()[1].start.denominator==2*big);\n\
    \    assert(wide.value_at({1,2*big}).numerator==1 && wide.value_at({1,2*big}).denominator==2);\n\
    \    try{(void)P({0,1},{1,1},query,1);assert(false);}catch(const std::length_error&){}\n\
    \    try{(void)P({0,1},{1,1},query,99,1);assert(false);}catch(const std::length_error&){}\n\
    \    try{(void)P({0,0},{1,1},query);assert(false);}catch(const std::invalid_argument&){}\n\
    \    int times=0;\n    try{(void)P({0,1},{1,1},[&](auto,auto)->P::Line{\n    \
    \    ++times;return times==1?P::Line{0,2}:times==2?P::Line{1,0}:P::Line{2,0};\n\
    \    });assert(false);}catch(const std::invalid_argument&){}\n    std::cout<<checks<<\"\
    \ exact candidates and interval interiors\\n\";\n}\n"
  dependsOn:
  - verify/custom/parametric_optimum_envelope.cpp
  - daily/optimization/ParametricOptimumEnvelope.hpp
  isVerificationFile: false
  path: tests/parametric_optimum_envelope.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/parametric_optimum_envelope.cpp
layout: document
redirect_from:
- /library/tests/parametric_optimum_envelope.cpp
- /library/tests/parametric_optimum_envelope.cpp.html
title: tests/parametric_optimum_envelope.cpp
---
