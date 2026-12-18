---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/BitSegmentTree.hpp
    title: "\u70B9\u4EE3\u5165\u3068\u975E\u53EF\u63DB\u533A\u9593\u7A4D\u306E\u30D3\
      \u30C3\u30C8\u30BB\u30B0\u30E1\u30F3\u30C8\u6728"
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
    \ fast/data-structure/BitSegmentTree.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../fast/data-structure/BitSegmentTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <random>\n\
    #include <string>\n#include <string_view>\n#include <vector>\n\nstruct Word {\n\
    \    std::string s;\n    Word()=delete;\n    explicit Word(std::string a):s(std::move(a)){}\n\
    };\nWord cat(const Word& x,const Word& y){return Word(x.s+y.s);}\nWord empty(){return\
    \ Word(\"\");}\nconstexpr unsigned P=998244353;\nstruct Affine {unsigned a,b;\
    \ bool operator==(const Affine&)const=default;};\nAffine concat(Affine f,Affine\
    \ g){\n    return {static_cast<unsigned>(1ull*f.a*g.a%P),static_cast<unsigned>((1ull*f.b*g.a+g.b)%P)};\n\
    }\nAffine one(){return {1,0};}\nusing W=eez::fast::BitSegmentTree<Word,cat,empty>;\n\
    using A=eez::fast::BitSegmentTree<Affine,concat,one>;\n\nint main(){\n    std::mt19937\
    \ rng(20261218);\n    W zero;assert(zero.prod(0,0).s.empty());\n    auto ok=[](const\
    \ Word& x){return x.s.empty();};\n    assert(zero.max_right(0,ok)==0&&zero.min_left(0,ok)==0);\n\
    \    try{ W bad(-1); assert(false); }catch(const std::length_error&){}\n    try{\
    \ W bad((1<<29)+1); assert(false); }catch(const std::length_error&){}\n    for(int\
    \ n : {0,1,2,3,7,8,9,15,16,17,31,32,33,63,64,65,257,511,512,513,1023,1024,1025}){\n\
    \        for(int rep=0;rep<14;++rep){\n            std::string s(n,'a');\n   \
    \         std::vector<Word> v;\n            std::vector<Affine> a;\n         \
    \   for(char& x:s){\n                x='a'+rng()%4;v.emplace_back(std::string(1,x));\n\
    \                a.push_back({static_cast<unsigned>(rng()%P),static_cast<unsigned>(rng()%P)});\n\
    \            }\n            W t(v);A u(a);\n            for(int k=0;k<500;++k){\n\
    \                unsigned l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);\n\
    \                if(n&&k%4==0){\n                    unsigned i=rng()%n;\n   \
    \                 s[i]='a'+rng()%4;t.set(i,Word(std::string(1,s[i])));\n     \
    \               a[i]={k%16?static_cast<unsigned>(rng()%P):0u,static_cast<unsigned>(rng()%P)};\n\
    \                    u.set(i,a[i]);assert(t.get(i).s[0]==s[i]&&u.get(i)==a[i]);\n\
    \                }\n                assert(t.all_prod().s==s&&t.prod(l,r).s==s.substr(l,r-l));\n\
    \                auto f=u.prod(l,r);\n                for(unsigned arg:{0u,1u,73u}){\n\
    \                    unsigned y=arg;\n                    for(unsigned i=l;i<r;++i)y=(1ull*a[i].a*y+a[i].b)%P;\n\
    \                    assert((1ull*f.a*arg+f.b)%P==y);\n                }\n   \
    \             const unsigned len=1+rng()%13;\n                std::string p=s.substr(l,len),q=s.substr(r-std::min<unsigned>(r,len),std::min<unsigned>(r,len));\n\
    \                if(!p.empty()&&k%3==0)p[rng()%p.size()]='z';\n              \
    \  if(!q.empty()&&k%3==0)q[rng()%q.size()]='z';\n                const auto pr=[&](const\
    \ Word& z){return p.starts_with(z.s);};\n                const auto pl=[&](const\
    \ Word& z){return q.ends_with(z.s);};\n                unsigned x=l,y=r;\n   \
    \             while(x<static_cast<unsigned>(n)&&x-l<p.size()&&s[x]==p[x-l])++x;\n\
    \                while(y&&r-y<q.size()&&s[y-1]==q[q.size()-1-(r-y)])--y;\n   \
    \             assert(t.max_right(l,pr)==static_cast<int>(x));\n              \
    \  assert(t.min_left(r,pl)==static_cast<int>(y));\n            }\n        }\n\
    \    }\n}\n"
  dependsOn:
  - fast/data-structure/BitSegmentTree.hpp
  isVerificationFile: false
  path: tests/bit_segment_tree.cpp
  requiredBy: []
  timestamp: '2026-12-18 18:04:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bit_segment_tree.cpp
layout: document
redirect_from:
- /library/tests/bit_segment_tree.cpp
- /library/tests/bit_segment_tree.cpp.html
title: tests/bit_segment_tree.cpp
---
