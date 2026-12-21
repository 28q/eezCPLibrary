---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/ExactBinary64Sum.hpp
    title: "binary64 \u306E\u4E38\u3081\u3092\u4E00\u56DE\u306B\u3059\u308B\u6B63\u78BA\
      \u306A\u7DCF\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/ExactBinary64Sum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExactBinary64Sum.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Exact integer\
    \ sum in units of 2^-1074, rounded just once on value().\nclass ExactBinary64Sum\
    \ {\n    using U=std::uint64_t;\n    using W=std::uint32_t;\n    using Magnitude=std::array<W,68>;\n\
    \    static_assert(sizeof(double)==sizeof(U)&&std::numeric_limits<double>::is_iec559&&\n\
    \                  std::numeric_limits<double>::digits==53&&std::numeric_limits<double>::max_exponent==1024);\n\
    \    static constexpr U sign=U{1}<<63,lead=U{1}<<52,frac=lead-1;\n    Magnitude\
    \ plus_{},minus_{};\n    U size_=0;\n\n    static void add_block(Magnitude& a,std::size_t\
    \ pos,U value) {\n        for (;value;++pos) {\n            const U sum=static_cast<U>(a[pos])+static_cast<W>(value);\n\
    \            a[pos]=static_cast<W>(sum);\n            value=(value>>32)+(sum>>32);\n\
    \        }\n    }\n\n    static void add_array(Magnitude& a,const Magnitude& b)\
    \ {\n        U carry=0;\n        for (std::size_t i=0;i<a.size();++i) {\n    \
    \        const U sum=static_cast<U>(a[i])+b[i]+carry;\n            a[i]=static_cast<W>(sum);\n\
    \            carry=sum>>32;\n        }\n    }\n\npublic:\n    U size() const noexcept\
    \ { return size_; }\n\n    void add(double x) {\n        const U raw=std::bit_cast<U>(x),exp=(raw>>52)&2047;\n\
    \        if (exp==2047) throw std::invalid_argument(\"exact sum needs finite input\"\
    );\n        if (size_==std::numeric_limits<U>::max()) throw std::overflow_error(\"\
    exact sum term count\");\n        ++size_;\n        auto& a=(raw&sign)?minus_:plus_;\n\
    \        const U mantissa=(raw&frac)|(exp?lead:0);\n        const U shift=exp?exp-1:0,off=shift%32,pos=shift/32;\n\
    \        add_block(a,pos,static_cast<U>(static_cast<W>(mantissa))<<off);\n   \
    \     add_block(a,pos+1,(mantissa>>32)<<off);\n    }\n\n    void merge(const ExactBinary64Sum&\
    \ other) {\n        if (other.size_>std::numeric_limits<U>::max()-size_)\n   \
    \         throw std::overflow_error(\"exact sum term count\");\n        size_+=other.size_;\n\
    \        add_array(plus_,other.plus_);\n        add_array(minus_,other.minus_);\n\
    \    }\n\n    double value() const noexcept {\n        auto last=plus_.size();\n\
    \        while (last&&plus_[last-1]==minus_[last-1]) --last;\n        if (!last)\
    \ return 0.0;\n        const bool negative=plus_[last-1]<minus_[last-1];\n   \
    \     const auto& a=negative?minus_:plus_;\n        const auto& b=negative?plus_:minus_;\n\
    \        Magnitude d{};\n        U borrow=0;\n        for (std::size_t i=0;i<last;++i)\
    \ {\n            const U sub=static_cast<U>(b[i])+borrow;\n            d[i]=static_cast<W>(static_cast<U>(a[i])-sub);\n\
    \            borrow=a[i]<sub;\n        }\n        // Borrow cancellation can make\
    \ the top difference limb zero.\n        while (last&&!d[last-1]) --last;\n  \
    \      const U top=32*(last-1)+std::bit_width(d[last-1])-1;\n        const U raw_sign=negative?sign:0;\n\
    \        if (top<=52) return std::bit_cast<double>(raw_sign|(static_cast<U>(d[1])<<32)|d[0]);\n\
    \        const auto bit=[&](U i){return (d[i/32]>>(i%32))&1U;};\n        const\
    \ U drop=top-52;\n        U mantissa=0;\n        for (U k=top+1;k-->drop;) mantissa=(mantissa<<1)|bit(k);\n\
    \        U exponent=top-51;\n        if (bit(drop-1)) {\n            bool sticky=false;\n\
    \            const U lower=drop-1;\n            for (U i=0;i<lower/32;++i) sticky=sticky||d[i]!=0;\n\
    \            const W mask=(W{1}<<(lower%32))-1;\n            sticky=sticky||(d[lower/32]&mask)!=0;\n\
    \            if (sticky||(mantissa&1)) {\n                ++mantissa;\n      \
    \          if (mantissa==2*lead) { mantissa=lead; ++exponent; }\n            }\n\
    \        }\n        if (exponent>=2047) return std::bit_cast<double>(raw_sign|(U{2047}<<52));\n\
    \        return std::bit_cast<double>(raw_sign|(exponent<<52)|(mantissa&frac));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_exact_binary64_sum.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <random>\n\
    #include <vector>\n\nusing namespace eez::daily;\n\nstatic double added(std::initializer_list<double>\
    \ values) {\n    ExactBinary64Sum x;\n    for (const auto p:values) x.add(p);\n\
    \    return x.value();\n}\n\nint main() {\n    const double denorm=std::numeric_limits<double>::denorm_min();\n\
    \    const double max=std::numeric_limits<double>::max();\n    const double normal=std::numeric_limits<double>::min();\n\
    \    const double inf=std::numeric_limits<double>::infinity();\n    assert(added({max,1,-max})==1);\n\
    \    assert(added({max,max,-max,-max,denorm})==denorm);\n    assert(added({-max,-max,max,max,-denorm})==-denorm);\n\
    \    assert(added({normal,-denorm})==std::nextafter(normal,0));\n    assert(added({std::nextafter(normal,0),denorm})==normal);\n\
    \    const auto half=std::ldexp(1.0,-53);\n    assert(added({1,half})==1);\n \
    \   assert(added({1,half,denorm})==std::nextafter(1.0,2.0));\n    assert(added({std::nextafter(1.0,2.0),half})==1+std::ldexp(1.0,-51));\n\
    \    assert(added({-1,-half})==-1);\n    assert(added({max,std::ldexp(1.0,970)})==inf);\n\
    \    assert(added({max,std::ldexp(1.0,970),-denorm})==max);\n    assert(added({max,max})==inf&&added({-max,-max})==-inf);\n\
    \    assert(!std::signbit(added({-0.0,-1,1})));\n\n    std::mt19937_64 rng(402733);\n\
    \    for (int z=0;z<2000;++z) {\n        std::vector<double> v;\n        std::int64_t\
    \ expected=0;\n        const int p=int(rng()%1200)-600;\n        for (int j=0;j<80;++j)\
    \ {\n            const auto x=static_cast<std::int64_t>(rng()%100000)-50000;\n\
    \            expected+=x;\n            v.push_back(std::ldexp(static_cast<double>(x),p));\n\
    \        }\n        v.push_back(max);\n        v.push_back(-max);\n        std::shuffle(v.begin(),v.end(),rng);\n\
    \        ExactBinary64Sum a,b,c;\n        for (std::size_t i=0;i<v.size();++i)\
    \ {\n            a.add(v[i]);\n            (i%2?b:c).add(v[i]);\n        }\n \
    \       b.merge(c);\n        assert(b.size()==v.size());\n        assert(a.value()==std::ldexp(static_cast<double>(expected),p)&&b.value()==a.value());\n\
    \    }\n    ExactBinary64Sum huge;\n    huge.add(max);\n    for (int j=0;j<63;++j)\
    \ huge.merge(huge);\n    assert(huge.size()==(std::uint64_t{1}<<63)&&huge.value()==inf);\n\
    \    try { huge.merge(huge);assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    assert(huge.size()==(std::uint64_t{1}<<63));\n    try { huge.add(inf);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    assert(huge.value()==inf);\n\
    }\n"
  code: "#include \"../daily/math/ExactBinary64Sum.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cmath>\n#include <random>\n#include <vector>\n\nusing namespace\
    \ eez::daily;\n\nstatic double added(std::initializer_list<double> values) {\n\
    \    ExactBinary64Sum x;\n    for (const auto p:values) x.add(p);\n    return\
    \ x.value();\n}\n\nint main() {\n    const double denorm=std::numeric_limits<double>::denorm_min();\n\
    \    const double max=std::numeric_limits<double>::max();\n    const double normal=std::numeric_limits<double>::min();\n\
    \    const double inf=std::numeric_limits<double>::infinity();\n    assert(added({max,1,-max})==1);\n\
    \    assert(added({max,max,-max,-max,denorm})==denorm);\n    assert(added({-max,-max,max,max,-denorm})==-denorm);\n\
    \    assert(added({normal,-denorm})==std::nextafter(normal,0));\n    assert(added({std::nextafter(normal,0),denorm})==normal);\n\
    \    const auto half=std::ldexp(1.0,-53);\n    assert(added({1,half})==1);\n \
    \   assert(added({1,half,denorm})==std::nextafter(1.0,2.0));\n    assert(added({std::nextafter(1.0,2.0),half})==1+std::ldexp(1.0,-51));\n\
    \    assert(added({-1,-half})==-1);\n    assert(added({max,std::ldexp(1.0,970)})==inf);\n\
    \    assert(added({max,std::ldexp(1.0,970),-denorm})==max);\n    assert(added({max,max})==inf&&added({-max,-max})==-inf);\n\
    \    assert(!std::signbit(added({-0.0,-1,1})));\n\n    std::mt19937_64 rng(402733);\n\
    \    for (int z=0;z<2000;++z) {\n        std::vector<double> v;\n        std::int64_t\
    \ expected=0;\n        const int p=int(rng()%1200)-600;\n        for (int j=0;j<80;++j)\
    \ {\n            const auto x=static_cast<std::int64_t>(rng()%100000)-50000;\n\
    \            expected+=x;\n            v.push_back(std::ldexp(static_cast<double>(x),p));\n\
    \        }\n        v.push_back(max);\n        v.push_back(-max);\n        std::shuffle(v.begin(),v.end(),rng);\n\
    \        ExactBinary64Sum a,b,c;\n        for (std::size_t i=0;i<v.size();++i)\
    \ {\n            a.add(v[i]);\n            (i%2?b:c).add(v[i]);\n        }\n \
    \       b.merge(c);\n        assert(b.size()==v.size());\n        assert(a.value()==std::ldexp(static_cast<double>(expected),p)&&b.value()==a.value());\n\
    \    }\n    ExactBinary64Sum huge;\n    huge.add(max);\n    for (int j=0;j<63;++j)\
    \ huge.merge(huge);\n    assert(huge.size()==(std::uint64_t{1}<<63)&&huge.value()==inf);\n\
    \    try { huge.merge(huge);assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    assert(huge.size()==(std::uint64_t{1}<<63));\n    try { huge.add(inf);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    assert(huge.value()==inf);\n\
    }\n"
  dependsOn:
  - daily/math/ExactBinary64Sum.hpp
  isVerificationFile: false
  path: tests/daily_exact_binary64_sum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_exact_binary64_sum.cpp
layout: document
redirect_from:
- /library/tests/daily_exact_binary64_sum.cpp
- /library/tests/daily_exact_binary64_sum.cpp.html
title: tests/daily_exact_binary64_sum.cpp
---
