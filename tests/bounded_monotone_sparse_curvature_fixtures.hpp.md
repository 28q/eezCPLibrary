---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_sparse_curvature.cpp
    title: benchmarks/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_sparse_curvature.cpp
    title: tests/bounded_monotone_sparse_curvature.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"tests/bounded_monotone_sparse_curvature_fixtures.hpp\"\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace curvature_fixture\
    \ {\nusing I=__int128_t;\nusing U=std::uint64_t;\nusing V=std::vector<std::int64_t>;\n\
    \ninline std::pair<V,V> make(int n,int m,int mode,U seed){\n    std::mt19937_64\
    \ rng(seed);\n    const auto create=[&](int len,bool right){\n        V x(len);\n\
    \        if(mode==242){\n            std::int64_t d=right?2LL*len+2089:2048;\n\
    \            for(int i=1;i<len;++i){\n                if(right)d+=i%12389==527?1024:-2;\n\
    \                else d+=i%18181==867?-511:1;\n                x[i]=x[i-1]+d;\n\
    \            }\n            return x;\n        }\n        const int span=std::max(7,len/(right?13:9));\n\
    \        const std::int64_t initial=mode==240?1000+len/8:1000;\n        std::int64_t\
    \ d=initial;\n        for(int i=1;i<len;++i){\n            if(mode==243)d=140+std::int64_t(rng()%359);\n\
    \            else if(mode==244)d=2000-i/1024;\n            else if(mode==248)d=(i%2?151:1)+std::int64_t(rng()%10);\n\
    \            else if(mode==249)d=97+(i/std::max(1,len/7)%2?21:0)+(right?2:0);\n\
    \            else if(mode==250)d=(right?110:140)+std::int64_t(rng()%201);\n  \
    \          else if(mode==240||mode==241||mode==245||mode==246||mode==247){\n \
    \               if((i+(right?span/3:0))%span==0)d=initial;\n                else\
    \ d-=mode==240?std::int64_t(rng()%2):std::int64_t(rng()%59==0);\n            \
    \    const bool cluster=mode==245&&3*len/5<=i&&i<3*len/5+len/240;\n          \
    \      if(cluster)d+=(i%2?31:-31);\n            }else throw std::invalid_argument(\"\
    curvature mode\");\n            x[i]=x[i-1]+d;\n        }\n        return x;\n\
    \    };\n    auto a=create(n,false),b=create(m,true);\n    if(mode==246||mode==247){\n\
    \        const I scale=(I(std::numeric_limits<U>::max())/4)/std::max<I>(1,std::max(a.back(),b.back()));\n\
    \        for(auto* v:{&a,&b}){\n            const I base=mode==246?I(std::numeric_limits<std::int64_t>::max())-I(v->back())*scale:\n\
    \                                   I(std::numeric_limits<std::int64_t>::min());\n\
    \            for(auto& x:*v)x=std::int64_t(base+I(x)*scale);\n        }\n    }\n\
    \    return {std::move(a),std::move(b)};\n}\n} // namespace curvature_fixture\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace curvature_fixture {\nusing I=__int128_t;\nusing U=std::uint64_t;\n\
    using V=std::vector<std::int64_t>;\n\ninline std::pair<V,V> make(int n,int m,int\
    \ mode,U seed){\n    std::mt19937_64 rng(seed);\n    const auto create=[&](int\
    \ len,bool right){\n        V x(len);\n        if(mode==242){\n            std::int64_t\
    \ d=right?2LL*len+2089:2048;\n            for(int i=1;i<len;++i){\n          \
    \      if(right)d+=i%12389==527?1024:-2;\n                else d+=i%18181==867?-511:1;\n\
    \                x[i]=x[i-1]+d;\n            }\n            return x;\n      \
    \  }\n        const int span=std::max(7,len/(right?13:9));\n        const std::int64_t\
    \ initial=mode==240?1000+len/8:1000;\n        std::int64_t d=initial;\n      \
    \  for(int i=1;i<len;++i){\n            if(mode==243)d=140+std::int64_t(rng()%359);\n\
    \            else if(mode==244)d=2000-i/1024;\n            else if(mode==248)d=(i%2?151:1)+std::int64_t(rng()%10);\n\
    \            else if(mode==249)d=97+(i/std::max(1,len/7)%2?21:0)+(right?2:0);\n\
    \            else if(mode==250)d=(right?110:140)+std::int64_t(rng()%201);\n  \
    \          else if(mode==240||mode==241||mode==245||mode==246||mode==247){\n \
    \               if((i+(right?span/3:0))%span==0)d=initial;\n                else\
    \ d-=mode==240?std::int64_t(rng()%2):std::int64_t(rng()%59==0);\n            \
    \    const bool cluster=mode==245&&3*len/5<=i&&i<3*len/5+len/240;\n          \
    \      if(cluster)d+=(i%2?31:-31);\n            }else throw std::invalid_argument(\"\
    curvature mode\");\n            x[i]=x[i-1]+d;\n        }\n        return x;\n\
    \    };\n    auto a=create(n,false),b=create(m,true);\n    if(mode==246||mode==247){\n\
    \        const I scale=(I(std::numeric_limits<U>::max())/4)/std::max<I>(1,std::max(a.back(),b.back()));\n\
    \        for(auto* v:{&a,&b}){\n            const I base=mode==246?I(std::numeric_limits<std::int64_t>::max())-I(v->back())*scale:\n\
    \                                   I(std::numeric_limits<std::int64_t>::min());\n\
    \            for(auto& x:*v)x=std::int64_t(base+I(x)*scale);\n        }\n    }\n\
    \    return {std::move(a),std::move(b)};\n}\n} // namespace curvature_fixture\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/bounded_monotone_sparse_curvature_fixtures.hpp
  requiredBy:
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  timestamp: '2026-12-23 04:47:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bounded_monotone_sparse_curvature_fixtures.hpp
layout: document
redirect_from:
- /library/tests/bounded_monotone_sparse_curvature_fixtures.hpp
- /library/tests/bounded_monotone_sparse_curvature_fixtures.hpp.html
title: tests/bounded_monotone_sparse_curvature_fixtures.hpp
---
