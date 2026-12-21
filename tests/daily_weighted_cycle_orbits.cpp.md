---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/fps/CountingSeries.hpp
    title: "\u90E8\u5206\u548C\u306E\u500B\u6570\u30FBEuler \u5909\u63DB\u30FBStirling\
      \ \u6570\u30FBBell \u6570\u3068\u6BCD\u95A2\u6570"
  - icon: ':x:'
    path: daily/fps/FPS.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5FAE\u7A4D\u5206\u30FB\u5DE8\u5927\u6307\u6570\u30FB\u591A\u9805\u5F0F\u9664\
      \u7B97"
  - icon: ':x:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':x:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':x:'
    path: daily/fps/SparseFormalPowerSeries.hpp
    title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\
      \u6570\u306E\u6F14\u7B97"
  - icon: ':x:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':warning:'
    path: daily/fps/WeightedCycleOrbits.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u30CD\u30C3\u30AF\u30EC\u30B9\u30FB\u30D6\u30EC\
      \u30B9\u30EC\u30C3\u30C8\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':question:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':x:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/math/NecklaceBraceletCount.hpp
    title: "\u56DE\u8EE2\u30FB\u53CD\u8EE2\u3092\u540C\u4E00\u8996\u3057\u305F\u74B0\
      \u72B6\u5F69\u8272\u6570"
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
    \ daily/fps/WeightedCycleOrbits.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// Local brute-force oracle: enumerate colored words; no generating functions\
    \ or inversion.\n#include \"../daily/fps/WeightedCycleOrbits.hpp\"\n#include \"\
    ../daily/math/NecklaceBraceletCount.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <random>\n#include <set>\n\nusing namespace eez::daily::fps998;\nusing\
    \ Word=std::vector<int>;\nstatic Word canonical(Word w) {\n    Word best=w;\n\
    \    for (usize k=1;k<w.size();++k) {\n        std::rotate(w.begin(),w.begin()+1,w.end());\n\
    \        best=std::min(best,w);\n    }\n    return best;\n}\nstatic bool primitive(const\
    \ Word& w) {\n    for (usize p=1;p<w.size();++p) if (w.size()%p==0) {\n      \
    \  bool eq=true;\n        for (usize k=p;k<w.size();++k) if (w[k]!=w[k-p]) { eq=false;\
    \ break; }\n        if (eq) return false;\n    }\n    return true;\n}\nstatic\
    \ void check(const std::vector<int>& weights,usize n) {\n    using S=std::vector<std::set<Word>>;\n\
    \    std::array<S,4> seen{S(n),S(n),S(n),S(n)};\n    Word w;\n    auto gen=[&](auto&&\
    \ self,usize t)->void {\n        if (!w.empty()) {\n            const auto rot=canonical(w);\n\
    \            auto rev=w;\n            std::reverse(rev.begin(),rev.end());\n \
    \           const auto di=std::min(rot,canonical(rev));\n            seen[0][t].insert(rot);\n\
    \            seen[1][t].insert(di);\n            if (primitive(w)) { seen[2][t].insert(rot);\
    \ seen[3][t].insert(di); }\n        }\n        for (usize c=0;c<weights.size();++c)\
    \ {\n            const usize u=t+weights[c];\n            if (u>=n) continue;\n\
    \            w.push_back(int(c)); self(self,u); w.pop_back();\n        }\n   \
    \ };\n    gen(gen,0);\n    Series a(n); for (int x:weights) if (usize(x)<n) a[x]+=1;\n\
    \    auto [r,d,pr,pd]=weighted_cycle_orbits(a);\n    std::array<const Series*,4>\
    \ out{&r,&d,&pr,&pd};\n    for (usize k=0;k<4;++k) {\n        assert(out[k]->size()==n);\n\
    \        for (usize i=0;i<n;++i) assert((*out[k])[i]==mint(seen[k][i].size()));\n\
    \    }\n}\n// Burnside over actual permutations of bead positions. For each permutation\
    \ cycle,\n// one color is chosen; DP adds (cycle length) * (its weight) to the\
    \ total.\nstatic void check_dense() {\n    constexpr int n=70;\n    Series a(n),rot(n),brace(n);\n\
    \    for (int w=2;w<=36;++w) a[w]=1+w%4;\n    for (int l=1;2*l<n;++l) {\n    \
    \    Series rotations(n),reflections(n);\n        for (int reflect=0;reflect<2;++reflect)\
    \ for (int shift=0;shift<l;++shift) {\n            std::vector<bool> seen(l);\n\
    \            Series dp(n); dp[0]=1;\n            for (int i=0;i<l;++i) if (!seen[i])\
    \ {\n                int v=i,k=0;\n                do { seen[v]=true; ++k; v=(shift+(reflect?l-v:v))%l;\
    \ } while(!seen[v]);\n                Series next(n);\n                for(int\
    \ t=0;t<n;++t) if(dp[t]!=0)\n                    for(int w=2;w<=36&&t+k*w<n;++w)\
    \ next[t+k*w]+=dp[t]*a[w];\n                dp=std::move(next);\n            }\n\
    \            (reflect?reflections:rotations)+=dp;\n        }\n        rot+=rotations/mint(l);\n\
    \        brace+=(rotations+reflections)/mint(2*l);\n    }\n    auto x=weighted_cycle_orbits(a);\n\
    \    assert(x.necklaces==rot&&x.bracelets==brace);\n}\nint main() {\n    check_dense();\n\
    \    for (usize n:{0,1,2,7,10}) check({},n);\n    for (auto w:std::vector<Word>{\
    \ {1},{2},{1,1},{1,2,2},{1,2,3},{2,2,2},{1,1,1} })\n        check(w,11);\n   \
    \ std::mt19937 rng(14008);\n    for (int trial=0;trial<90;++trial) {\n       \
    \ Word w(1+rng()%4);\n        for (auto& x:w) x=int(1+rng()%5);\n        check(w,2+rng()%8);\n\
    \    }\n    // One fixed bead weight reduces to the independent scalar Burnside\
    \ implementation.\n    for (usize weight:{1,2,7}) {\n        constexpr usize n=2049;\n\
    \        Series a(n); a[weight]=5;\n        auto b=weighted_cycle_orbits(a);\n\
    \        for (usize i=1;i<n;++i) {\n            if (i%weight) { assert(b.necklaces[i]==0&&b.bracelets[i]==0);\
    \ continue; }\n            auto x=eez::daily::necklace_bracelet_count(i/weight,mint(5),[](mint\
    \ x,std::uint64_t d){return x*mint(d).inv();});\n            assert(b.necklaces[i]==x.rotation_orbits&&b.bracelets[i]==x.dihedral_orbits);\n\
    \        }\n    }\n    bool threw=false;\n    try { weighted_cycle_orbits(Series{1,0,1});\
    \ } catch(const std::invalid_argument&) { threw=true; }\n    assert(threw);\n\
    }\n"
  dependsOn:
  - daily/fps/WeightedCycleOrbits.hpp
  - daily/fps/CountingSeries.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  - daily/math/NecklaceBraceletCount.hpp
  isVerificationFile: false
  path: tests/daily_weighted_cycle_orbits.cpp
  requiredBy: []
  timestamp: '2026-12-21 17:25:21+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_cycle_orbits.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_cycle_orbits.cpp
- /library/tests/daily_weighted_cycle_orbits.cpp.html
title: tests/daily_weighted_cycle_orbits.cpp
---
