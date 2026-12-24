---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/HalvingMultisetTransform.hpp
    title: "\u8981\u7D20\u3092\u5207\u308A\u6368\u3066\u534A\u6E1B\u3057\u3066 2 \u3064\
      \u306E\u591A\u91CD\u96C6\u5408\u3092\u4E00\u81F4\u3055\u305B\u308B"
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
    \ daily/algorithm/HalvingMultisetTransform.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/HalvingMultisetTransform.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include\
    \ <random>\n#include <vector>\n\nusing U=std::uint64_t;\nusing V=std::vector<U>;\n\
    using namespace eez::daily;\nstatic void check(const V& a,const V& b,std::optional<U>\
    \ ans){\n    auto w=halving_multiset_plan(a,b);\n    assert(halving_multiset_can_transform(a,b)==ans.has_value());\n\
    \    assert(halving_multiset_min_operations(a,b)==ans);\n    assert(w.has_value()==ans.has_value());\n\
    \    if(!w)return;\n    assert(w->operations==*ans && w->by_source.size()==a.size());\n\
    \    std::vector<bool> used(b.size());\n    U sum=0;\n    for(std::size_t i=0;i<a.size();++i){\n\
    \        auto [j,k]=w->by_source[i]; assert(j<b.size()&&!used[j]&&k<=64);used[j]=true;\n\
    \        U v=a[i];sum+=k;while(k!=0){v/=2;--k;}assert(v==b[j]);\n    }\n    assert(sum==*ans);\n\
    }\nstatic void generate(std::vector<V>& all,V& x,int n,U lo){\n    if(n==0){all.push_back(x);return;}\n\
    \    for(U v=lo;v<=8;++v){x.push_back(v);generate(all,x,n-1,v);x.pop_back();}\n\
    }\nstatic std::optional<U> permutation_ref(const V& a,const V& b){\n    std::vector<std::size_t>\
    \ perm(a.size());std::iota(perm.begin(),perm.end(),std::size_t{0});\n    do{\n\
    \        U total=0;bool ok=true;\n        for(std::size_t i=0;i<a.size();++i){\n\
    \            U v=a[i],w=b[perm[i]];while(v>w){v/=2;++total;}\n            if(v!=w){ok=false;break;}\n\
    \        }\n        if(ok)return total;\n    }while(std::next_permutation(perm.begin(),perm.end()));\n\
    \    return std::nullopt;\n}\nint main(){\n    std::size_t pairs=0;std::mt19937_64\
    \ rng(91427);\n    for(int n=0;n<=4;++n){\n        std::vector<V> all;V buf;generate(all,buf,n,0);\n\
    \        std::map<V,int> id;\n        for(std::size_t i=0;i<all.size();++i)id.emplace(all[i],static_cast<int>(i));\n\
    \        for(std::size_t s=0;s<all.size();++s){\n            std::vector<int>\
    \ dist(all.size(),-1);std::queue<int> q;q.push(static_cast<int>(s));dist[s]=0;\n\
    \            while(!q.empty()){\n                int v=q.front();q.pop();\n  \
    \              for(int j=0;j<n;++j) {\n                    V z=all[v];z[j]/=2;std::sort(z.begin(),z.end());int\
    \ h=id.at(z);\n                    if(dist[h]==-1){dist[h]=dist[v]+1;q.push(h);}\n\
    \                }\n            }\n            for(std::size_t i=0;i<all.size();++i){\n\
    \                auto x=all[s],y=all[i];std::shuffle(x.begin(),x.end(),rng);std::shuffle(y.begin(),y.end(),rng);\n\
    \                check(x,y,dist[i]<0?std::nullopt:std::optional<U>(dist[i]));++pairs;\n\
    \            }\n        }\n    }\n    assert(pairs==274357);\n    for(int rep=0;rep<1500;++rep){\n\
    \        const std::size_t n=1+rng()%6;V x(n),y(n);\n        for(std::size_t i=0;i<n;++i){\n\
    \            x[i]=rng(); if(rep%3==0)x[i]=rng()%4; if(rep%5==0)x[i]=U{1}<<(rng()%64);\n\
    \            y[i]=x[i];for(int k=static_cast<int>(rng()%65);k>0;--k)y[i]/=2;\n\
    \        }\n        if(rep%4==0)y[rng()%n]^=rng();\n        std::shuffle(y.begin(),y.end(),rng);\n\
    \        check(x,y,permutation_ref(x,y));\n    }\n    const U max=std::numeric_limits<U>::max();\n\
    \    check({0,max,U{1}<<63},{0,0,1},127);\n    check({0,1,2},{0,0},std::nullopt);check({4,5},{2,3},std::nullopt);\n\
    \    V large(200000,max), q(large.size(),0);check(large,q,64*U{200000});\n   \
    \ std::cout<<pairs<<\" multiset-BFS comparisons, 1500 full-width permutation tests,\
    \ 200k fixture\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/HalvingMultisetTransform.hpp
  isVerificationFile: false
  path: tests/daily_halving_multiset_transform.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_halving_multiset_transform.cpp
layout: document
redirect_from:
- /library/tests/daily_halving_multiset_transform.cpp
- /library/tests/daily_halving_multiset_transform.cpp.html
title: tests/daily_halving_multiset_transform.cpp
---
