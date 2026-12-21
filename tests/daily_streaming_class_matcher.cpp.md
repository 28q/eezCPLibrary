---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/StreamingClassMatcher.hpp
    title: "\u30D0\u30A4\u30C8\u96C6\u5408\u30D1\u30BF\u30FC\u30F3\u306E\u9010\u6B21\
      \u7167\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/StreamingClassMatcher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/StreamingClassMatcher.hpp.html\n\
    #include <algorithm>\n#include <bitset>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass StreamingClassMatcher {\n\
    \    using Word=std::uint64_t;\n    std::size_t size_,limit_,words_;\n    Word\
    \ last_=0;\n    std::vector<Word> masks_,states_;\n\npublic:\n    using Class=std::bitset<256>;\n\
    \n    explicit StreamingClassMatcher(std::span<const Class> pattern,std::size_t\
    \ limit=0)\n        : size_(pattern.size()),limit_(std::min(limit,size_)),words_(size_/64+(size_%64!=0))\
    \ {\n        if (!size_) return;\n        if (words_>masks_.max_size()/256 ||\
    \ limit_>=states_.max_size()/words_)\n            throw std::length_error(\"streaming\
    \ class matcher too large\");\n        last_=Word{1}<<((size_-1)%64);\n      \
    \  masks_.resize(256*words_);\n        states_.resize((limit_+1)*words_);\n  \
    \      for (std::size_t i=0;i<size_;++i) {\n            const auto bit=Word{1}<<(i%64);\n\
    \            for (std::size_t c=0;c<256;++c)\n                if (pattern[i][c])\
    \ masks_[c*words_+i/64]|=bit;\n        }\n    }\n    std::size_t length() const\
    \ { return size_; }\n    std::size_t limit() const { return limit_; }\n    void\
    \ reset() { std::fill(states_.begin(),states_.end(),0); }\n\n    // True iff a\
    \ match with at most limit() substitutions ends here.\n    bool push(unsigned\
    \ char c) {\n        if (!size_) return true;\n        const auto mask=std::size_t(c)*words_;\n\
    \        for (std::size_t e=limit_+1;e;) {\n            --e;\n            const\
    \ auto base=e*words_;\n            Word carry=1,lower_carry=1;\n            for\
    \ (std::size_t i=0;i<words_;++i) {\n                const Word old=states_[base+i],allowed=masks_[mask+i];\n\
    \                Word v=((old<<1)|carry)&allowed;\n                carry=old>>63;\n\
    \                if (e) {\n                    const Word lower=states_[base-words_+i];\n\
    \                    v|=((lower<<1)|lower_carry)&~allowed;\n                 \
    \   lower_carry=lower>>63;\n                }\n                states_[base+i]=v;\n\
    \            }\n        }\n        return (states_.back()&last_)!=0;\n    }\n\
    \    // Exact when within the configured limit, nullopt otherwise.\n    std::optional<std::size_t>\
    \ mismatches() const {\n        if (!size_) return 0;\n        for (std::size_t\
    \ e=0;e<=limit_;++e)\n            if (states_[(e+1)*words_-1]&last_) return e;\n\
    \        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n#line 2\
    \ \"tests/daily_streaming_class_matcher.cpp\"\n#include <array>\n#include <cassert>\n\
    #include <random>\n#line 6 \"tests/daily_streaming_class_matcher.cpp\"\nusing\
    \ M=eez::daily::StreamingClassMatcher;\n\nvoid check(const std::vector<M::Class>&\
    \ p,const std::vector<unsigned char>& t,std::size_t k) {\n    M m(p,k);\n    assert(m.length()==p.size()\
    \ && m.limit()==std::min(k,p.size()));\n    assert(m.mismatches()==(p.empty()?std::optional<std::size_t>(0):std::nullopt));\n\
    \    for (int repeat=0;repeat<2;++repeat) {\n        m.reset();\n        for (std::size_t\
    \ i=0;i<t.size();++i) {\n            std::optional<std::size_t> dist;\n      \
    \      if (i+1>=p.size()) {\n                std::size_t d=0;\n              \
    \  for (std::size_t j=0;j<p.size();++j) if (!p[j][t[i+1-p.size()+j]]) ++d;\n \
    \               if (d<=k) dist=d;\n            }\n            const auto ok=m.push(t[i]);\n\
    \            assert(ok==bool(dist) && m.mismatches()==dist);\n        }\n    }\n\
    }\nint main() {\n    std::mt19937 gen(54288);\n    const std::array boundary={0,1,2,62,63,64,65,66,127,128,129,193};\n\
    \    for (int q=0;q<2800;++q) {\n        std::vector<M::Class> p(q%2 ? gen()%90\
    \ : boundary[gen()%boundary.size()]);\n        std::vector<unsigned char> t(p.size()+gen()%70);\n\
    \        for (auto& c:p) {\n            const auto kind=gen()%6;\n           \
    \ if (kind==0) c.set();\n            else if (kind==1) c.reset();\n          \
    \  else if (kind==2) c.set('x').set(255);\n            else for (std::size_t j=0;j<256;++j)\
    \ if (gen()%3) c.set(j);\n        }\n        for (auto& c:t) c=static_cast<unsigned\
    \ char>(gen()%256);\n        if (q%3==0) for (std::size_t i=0;i<p.size();++i)\
    \ p[i].set(t[i]);\n        const auto k = q%11==0 && p.size()<40 ? p.size()+10\
    \ : gen()%12;\n        check(p,t,k);\n    }\n    const M::Class any=~M::Class{};\n\
    \    std::vector<M::Class> p(8193,any);\n    p[0].reset().set(0);\n    p[64].reset().set(255);\n\
    \    M stress(p,1);\n    for (int i=0;i<8192;++i) assert(!stress.push(i==0?0:255));\n\
    \    assert(stress.push(255) && stress.mismatches()==0);\n    assert(stress.push(255)\
    \ && stress.mismatches()==1);\n    stress.reset();\n    assert(!stress.mismatches());\n\
    }\n"
  code: "#include \"../daily/string/StreamingClassMatcher.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n#include <vector>\nusing M=eez::daily::StreamingClassMatcher;\n\
    \nvoid check(const std::vector<M::Class>& p,const std::vector<unsigned char>&\
    \ t,std::size_t k) {\n    M m(p,k);\n    assert(m.length()==p.size() && m.limit()==std::min(k,p.size()));\n\
    \    assert(m.mismatches()==(p.empty()?std::optional<std::size_t>(0):std::nullopt));\n\
    \    for (int repeat=0;repeat<2;++repeat) {\n        m.reset();\n        for (std::size_t\
    \ i=0;i<t.size();++i) {\n            std::optional<std::size_t> dist;\n      \
    \      if (i+1>=p.size()) {\n                std::size_t d=0;\n              \
    \  for (std::size_t j=0;j<p.size();++j) if (!p[j][t[i+1-p.size()+j]]) ++d;\n \
    \               if (d<=k) dist=d;\n            }\n            const auto ok=m.push(t[i]);\n\
    \            assert(ok==bool(dist) && m.mismatches()==dist);\n        }\n    }\n\
    }\nint main() {\n    std::mt19937 gen(54288);\n    const std::array boundary={0,1,2,62,63,64,65,66,127,128,129,193};\n\
    \    for (int q=0;q<2800;++q) {\n        std::vector<M::Class> p(q%2 ? gen()%90\
    \ : boundary[gen()%boundary.size()]);\n        std::vector<unsigned char> t(p.size()+gen()%70);\n\
    \        for (auto& c:p) {\n            const auto kind=gen()%6;\n           \
    \ if (kind==0) c.set();\n            else if (kind==1) c.reset();\n          \
    \  else if (kind==2) c.set('x').set(255);\n            else for (std::size_t j=0;j<256;++j)\
    \ if (gen()%3) c.set(j);\n        }\n        for (auto& c:t) c=static_cast<unsigned\
    \ char>(gen()%256);\n        if (q%3==0) for (std::size_t i=0;i<p.size();++i)\
    \ p[i].set(t[i]);\n        const auto k = q%11==0 && p.size()<40 ? p.size()+10\
    \ : gen()%12;\n        check(p,t,k);\n    }\n    const M::Class any=~M::Class{};\n\
    \    std::vector<M::Class> p(8193,any);\n    p[0].reset().set(0);\n    p[64].reset().set(255);\n\
    \    M stress(p,1);\n    for (int i=0;i<8192;++i) assert(!stress.push(i==0?0:255));\n\
    \    assert(stress.push(255) && stress.mismatches()==0);\n    assert(stress.push(255)\
    \ && stress.mismatches()==1);\n    stress.reset();\n    assert(!stress.mismatches());\n\
    }\n"
  dependsOn:
  - daily/string/StreamingClassMatcher.hpp
  isVerificationFile: false
  path: tests/daily_streaming_class_matcher.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_streaming_class_matcher.cpp
layout: document
redirect_from:
- /library/tests/daily_streaming_class_matcher.cpp
- /library/tests/daily_streaming_class_matcher.cpp.html
title: tests/daily_streaming_class_matcher.cpp
---
