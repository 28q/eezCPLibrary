---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_marginal.cpp
    title: benchmarks/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_marginal.cpp
    title: tests/bounded_monotone_marginal.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"tests/bounded_monotone_marginal_fixtures.hpp\"\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <limits>\n#include <random>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace marginal_fixture\
    \ {\nusing I=__int128_t;\nusing U=std::uint64_t;\nusing V=std::vector<std::int64_t>;\n\
    \ninline std::pair<V,V> make(int n,int m,int mode,U seed){\n    std::mt19937_64\
    \ rng(seed);\n    const auto gen=[&](int length,bool side){\n        V x(length);\n\
    \        const bool fast=side==(mode==302);\n        for(int i=1;i<length;++i){\n\
    \            U d=fast?500+rng()%129:95+rng()%73;\n            if(mode==301||mode==302||mode==307||mode==311||mode==312){\n\
    \                // Reserve deterministic, irregular very sparse outlier positions.\n\
    \                if((i%24317==1219)||(i%29389==4711))d=fast?rng()%5:900+rng()%121;\n\
    \            }else if(mode==303){\n                d=fast?44+rng()%8:31+rng()%13;\n\
    \                if(i%51031==1103)d=fast?21:67;\n            }else if(mode==304){\n\
    \                d=100+rng()%171;\n            }else if(mode==305){\n        \
    \        d=123+rng()%13;\n            }else if(mode==306){\n                if(i%2149==131)d=fast?71:661;\n\
    \            }else if(mode==308){\n                d=(fast?(i%2?29:131):(i%2?62:70))+rng()%5;\n\
    \            }else if(mode==309){\n                constexpr U a[4]={14,20,145,177},b[4]={70,84,68,82};\n\
    \                d=(fast?a[i%4]:b[i%4])+rng()%5;\n                if(i%66007==373)d=fast?2:332;\n\
    \            }else if(mode==310){\n                d=(i%2?151:1)+rng()%10;\n \
    \           }else if(mode==313){\n                d=fast?(i%2?36:114):(i%2?16:45);\n\
    \            }else if(mode!=300)throw std::invalid_argument(\"unknown marginal\
    \ shape\");\n            x[i]=x[i-1]+std::int64_t(d);\n        }\n        return\
    \ x;\n    };\n    auto a=gen(n,false),b=gen(m,true);\n    if(mode==307||mode==311||mode==312){\n\
    \        const I scale=(I(std::numeric_limits<U>::max())/4)/std::max<I>(1,std::max(a.back(),b.back()));\n\
    \        for(auto* x:{&a,&b}){\n            const bool high=mode==311||(mode==307&&x==&b);\n\
    \            const I base=high?I(std::numeric_limits<std::int64_t>::max())-I(x->back())*scale:\n\
    \                              I(std::numeric_limits<std::int64_t>::min());\n\
    \            for(auto& v:*x)v=std::int64_t(base+I(v)*scale);\n        }\n    }\n\
    \    return {std::move(a),std::move(b)};\n}\n} // namespace marginal_fixture\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace marginal_fixture {\nusing I=__int128_t;\nusing U=std::uint64_t;\n\
    using V=std::vector<std::int64_t>;\n\ninline std::pair<V,V> make(int n,int m,int\
    \ mode,U seed){\n    std::mt19937_64 rng(seed);\n    const auto gen=[&](int length,bool\
    \ side){\n        V x(length);\n        const bool fast=side==(mode==302);\n \
    \       for(int i=1;i<length;++i){\n            U d=fast?500+rng()%129:95+rng()%73;\n\
    \            if(mode==301||mode==302||mode==307||mode==311||mode==312){\n    \
    \            // Reserve deterministic, irregular very sparse outlier positions.\n\
    \                if((i%24317==1219)||(i%29389==4711))d=fast?rng()%5:900+rng()%121;\n\
    \            }else if(mode==303){\n                d=fast?44+rng()%8:31+rng()%13;\n\
    \                if(i%51031==1103)d=fast?21:67;\n            }else if(mode==304){\n\
    \                d=100+rng()%171;\n            }else if(mode==305){\n        \
    \        d=123+rng()%13;\n            }else if(mode==306){\n                if(i%2149==131)d=fast?71:661;\n\
    \            }else if(mode==308){\n                d=(fast?(i%2?29:131):(i%2?62:70))+rng()%5;\n\
    \            }else if(mode==309){\n                constexpr U a[4]={14,20,145,177},b[4]={70,84,68,82};\n\
    \                d=(fast?a[i%4]:b[i%4])+rng()%5;\n                if(i%66007==373)d=fast?2:332;\n\
    \            }else if(mode==310){\n                d=(i%2?151:1)+rng()%10;\n \
    \           }else if(mode==313){\n                d=fast?(i%2?36:114):(i%2?16:45);\n\
    \            }else if(mode!=300)throw std::invalid_argument(\"unknown marginal\
    \ shape\");\n            x[i]=x[i-1]+std::int64_t(d);\n        }\n        return\
    \ x;\n    };\n    auto a=gen(n,false),b=gen(m,true);\n    if(mode==307||mode==311||mode==312){\n\
    \        const I scale=(I(std::numeric_limits<U>::max())/4)/std::max<I>(1,std::max(a.back(),b.back()));\n\
    \        for(auto* x:{&a,&b}){\n            const bool high=mode==311||(mode==307&&x==&b);\n\
    \            const I base=high?I(std::numeric_limits<std::int64_t>::max())-I(x->back())*scale:\n\
    \                              I(std::numeric_limits<std::int64_t>::min());\n\
    \            for(auto& v:*x)v=std::int64_t(base+I(v)*scale);\n        }\n    }\n\
    \    return {std::move(a),std::move(b)};\n}\n} // namespace marginal_fixture\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/bounded_monotone_marginal_fixtures.hpp
  requiredBy:
  - tests/bounded_monotone_marginal.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  timestamp: '2026-12-23 04:00:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bounded_monotone_marginal_fixtures.hpp
layout: document
redirect_from:
- /library/tests/bounded_monotone_marginal_fixtures.hpp
- /library/tests/bounded_monotone_marginal_fixtures.hpp.html
title: tests/bounded_monotone_marginal_fixtures.hpp
---
