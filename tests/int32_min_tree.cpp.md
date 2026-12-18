---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/Int32MinTree.hpp
    title: "\u70B9\u4EE3\u5165\u3068\u7B26\u53F7\u4ED8\u304D32\u30D3\u30C3\u30C8\u533A\
      \u9593\u6700\u5C0F\u306EAVX2\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/Int32MinTree.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../fast/data-structure/Int32MinTree.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <climits>\n#include <random>\n#include <vector>\n\
    \nusing T=eez::fast::Int32MinTree;\nint main(){\n    std::mt19937 rng(20261218);\n\
    \    for(int n : {0,1,2,7,8,9,15,16,17,63,64,65,127,511,512,513,4095,4096,4097,131073}){\n\
    \        for(int rep=0;rep<(n>4097?1:15);++rep){\n            std::vector<int>\
    \ a(n);\n            for(int& x:a)x=rep%3==0?0:rep%3==1?static_cast<int>(rng()):INT_MAX;\n\
    \            T t(a);\n            const auto bound=[&](int k){\n             \
    \   if(k%5==0)return INT_MAX;\n                if(k%5==1)return INT_MIN;\n   \
    \             if(k%5==2)return 0;\n                if(k%5==3)return INT_MIN+10007;\n\
    \                return static_cast<int>(rng());\n            };\n           \
    \ for(int k=0;k<(n>4097?350:700);++k){\n                int l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);\n\
    \                if(n&&k%3!=1){\n                    int i=rep%3==0?n/2:rng()%n;\n\
    \                    t.set(i,a[i]=bound(k));assert(t.get(i)==a[i]);\n        \
    \        }\n                const auto min=[](auto b,auto e){return b==e?INT_MAX:*std::min_element(b,e);};\n\
    \                assert(t.prod(l,r)==min(a.begin()+l,a.begin()+r));\n        \
    \        if(k%7==0)assert(t.all_prod()==min(a.begin(),a.end()));\n           \
    \     int x=l,y=r-1,lim=bound(k+1);\n                while(x<n&&a[x]>=lim)++x;\n\
    \                while(y>=0&&a[y]>=lim)--y;\n                assert(x==t.first_less(l,lim)&&y==t.last_less(r,lim));\n\
    \            }\n        }\n    }\n}\n"
  dependsOn:
  - fast/data-structure/Int32MinTree.hpp
  isVerificationFile: false
  path: tests/int32_min_tree.cpp
  requiredBy: []
  timestamp: '2026-12-18 18:04:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/int32_min_tree.cpp
layout: document
redirect_from:
- /library/tests/int32_min_tree.cpp
- /library/tests/int32_min_tree.cpp.html
title: tests/int32_min_tree.cpp
---
