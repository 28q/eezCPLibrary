---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdvancedMoves.hpp
    title: "\u9006\u8EE2\u5BFE\u4EA4\u63DB\u30FB\u95BE\u5024\u4ED8\u304D\u4EA4\u63DB\
      \u30FB\u633F\u5165\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationScheduledTransformations.hpp
    title: "\u4EA4\u63DB\u5217\u30FB\u5DE1\u56DE\u30B7\u30D5\u30C8\u30FB\u9006\u7F6E\
      \u63DB\u306E\u6642\u7CFB\u5217\u30AF\u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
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
    \ daily/algorithm/PermutationAdvancedMoves.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationAdvancedMoves.hpp\"\n#include \"\
    ../daily/algorithm/PermutationScheduledTransformations.hpp\"\n#include \"../daily/algorithm/PermutationArrangementCounting.hpp\"\
    \n#include <iostream>\n#include <string>\nusing namespace eez::daily::arrangement;\n\
    using V=std::vector<int>;\nstatic V read(int n,int shift=0){V a(n);for(int&x:a){std::cin>>x;x-=shift;}return\
    \ a;}\nstatic void print(const V&a,int shift=0){for(int x:a)std::cout<<x+shift<<'\
    \ ';std::cout<<'\\n';}\nint main(int argc,char**argv){\n    if(argc!=2)return\
    \ 1;\n    std::string slug=argv[1];int n,k,t;\n    if(slug==\"ARC151B\"){std::uint64_t\
    \ m;std::cin>>n>>m;std::cout<<count_lex_smaller_than_permutation_image(read(n,1),m);}\n\
    \    else if(slug==\"CF1672D\"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n),b=read(n);std::cout<<(equal_endpoint_left_rotations_reachable(a,b)?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"ABC253G\"){std::uint64_t l,r;std::cin>>n>>l>>r;V\
    \ a(n);std::iota(a.begin(),a.end(),1);print(apply_lexicographic_pair_swap_interval(a,l-1,r));}\n\
    \    else if(slug==\"ABC201F\"){std::cin>>n;auto p=read(n,1);V a(n),b(n),c(n);for(int\
    \ i=0;i<n;++i)std::cin>>a[i]>>b[i]>>c[i];std::cout<<minimum_weighted_reinsertion_sort(p,a,b,c).cost;}\n\
    \    else if(slug==\"ARC181D\"){std::cin>>n;auto p=read(n,1);std::cin>>k;for(auto\
    \ x:nondecreasing_prefix_bubble_inversions(p,read(k)))std::cout<<x<<'\\n';}\n\
    \    else if(slug==\"ABC470D\"){std::cin>>n>>k;InverseSwapPermutation p(read(n,1));while(k--){int\
    \ type;std::cin>>type;if(type==1){int x,y;std::cin>>x>>y;p.swap_positions(x-1,y-1);}else\
    \ p.invert();}print(p.current(),1);}\n    else if(slug==\"ABC476E\"){std::cin>>n>>k;IntervalExtremaSwapPermutation\
    \ p(read(n,1));while(k--){int l,r;std::cin>>l>>r;p.swap_extrema(l-1,r);}print(p.current(),1);}\n\
    \    else if(slug==\"ARC176D\"){std::uint64_t m;std::cin>>n>>m;std::cout<<summed_neighbor_differences_after_swaps(read(n,1),m);}\n\
    \    else if(slug==\"ABC214G\"){std::cin>>n;auto a=read(n,1),b=read(n,1);std::cout<<count_permutations_avoiding_two_permutations(a,b);}\n\
    \    else if(slug==\"ABC134F\"){std::cin>>n>>k;std::cout<<count_permutations_absolute_displacement(n,k);}\n\
    \    else if(slug==\"ABC309G\"){std::cin>>n>>k;std::cout<<count_band_avoiding_permutations(n,k);}\n\
    \    else if(slug==\"ABC282G\"){std::uint32_t mod;std::cin>>n>>k>>mod;std::cout<<count_permutation_pairs_comparison_agreement(n,k,mod);}\n\
    \    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationAdvancedMoves.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/PermutationScheduledTransformations.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_02_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:17:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_02_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_02_samples.cpp
- /library/tests/sequence_perm2_02_samples.cpp.html
title: tests/sequence_perm2_02_samples.cpp
---
