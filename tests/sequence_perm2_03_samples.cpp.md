---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstraintCounting.hpp
    title: "\u63A5\u982D\u8F9E\u5236\u7D04\u4ED8\u304D\u9806\u5217\u306E\u500B\u6570\
      \u30FB\u8EE2\u5012\u6570\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationCycleColoringGame.hpp
    title: "\u7F6E\u63DB\u306E\u30B5\u30A4\u30AF\u30EB\u3092\u4E00\u8272\u306B\u3059\
      \u308B\u7740\u8272\u30B2\u30FC\u30E0"
  - icon: ':warning:'
    path: daily/algorithm/PermutationLocalOperationPlans.hpp
    title: "\u5C40\u6240\u4EA4\u63DB\u30FB\u5024\u5909\u5316\u30FB\u63A5\u982D\u8F9E\
      \u6D88\u53BB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderQueries.hpp
    title: "\u7F6E\u63DB\u306E\u53CD\u5FA9\u30FB\u9806\u4F4D\u30FB\u533A\u9593\u6574\
      \u5217\u306E\u7167\u4F1A"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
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
    \ daily/algorithm/PermutationCycleColoringGame.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationCycleColoringGame.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationConstraintCounting.hpp\"\n#include \"../daily/algorithm/PermutationOrderQueries.hpp\"\
    \n#include \"../daily/algorithm/PermutationLocalOperationPlans.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <string>\nusing namespace eez::daily::arrangement;\n\
    using V=std::vector<int>;\nstatic V read(int n,int shift=0){V a(n);for(int&x:a){std::cin>>x;x-=shift;}return\
    \ a;}\nstatic void print(const V&a,int shift=0){for(int x:a)std::cout<<x+shift<<'\
    \ ';std::cout<<'\\n';}\nint main(int argc,char**argv){\n    if(argc!=2)return\
    \ 1;\n    std::string slug=argv[1];int n,k,t;\n    if(slug==\"ABC199E\"){std::cin>>n>>k;std::vector<PrefixThresholdBound>\
    \ b;\n        while(k--){int x,y,z;std::cin>>x>>y>>z;b.push_back({x,y,0,z});}\n\
    \        std::cout<<count_prefix_threshold_permutations_exact(n,b);}\n    else\
    \ if(slug==\"ABC468G\"){std::string s;std::cin>>n>>s;V f;for(char c:s)f.push_back(c=='o');std::cout<<count_contiguous_smallest_flags(f);}\n\
    \    else if(slug==\"ABC371G\"){std::cin>>n;auto p=read(n,1),a=read(n,1);print(minimum_fixed_permutation_orbit(p,a).values,1);}\n\
    \    else if(slug==\"ARC132C\"){std::cin>>n>>k;auto a=read(n);for(int& x:a)if(x>=0)--x;std::cout<<count_banded_partial_permutations(a,k);}\n\
    \    else if(slug==\"ARC198C\"){std::cin>>n;auto a=read(n),b=read(n);auto p=error_drift_arbitrary_swap_plan(a,b,31000);if(p){for(auto\
    \ [i,j]:*p){assert(i<j&&i>=0&&j<n);int x=a[i],y=a[j];a[i]=y-1;a[j]=x+1;}assert(a==b);}std::cout<<(p?\"\
    Yes\":\"No\");}\n    else if(slug==\"ARC218E\"){std::cin>>n>>k;SplitReversalInversionIndex\
    \ index(read(n,1));while(k--){int i;std::uint64_t steps;std::cin>>i>>steps;index.swap_adjacent(i-1);std::cout<<index.total(steps)<<'\\\
    n';}}\n    else if(slug==\"ABC302G\"){std::cin>>n;auto a=read(n),b=a;std::sort(b.begin(),b.end());auto\
    \ p=four_symbol_minimum_swap_plan(a,b);assert(p);for(auto [i,j]:*p)std::swap(a[i],a[j]);assert(a==b);std::cout<<p->size();}\n\
    \    else if(slug==\"AGC006B\"){std::cin>>n>>k;auto p=construct_median_pyramid(n,k-1);if(p)\
    \ {auto a=*p;while(a.size()>1){V b;for(int i=0;i+2<int(a.size());++i){std::array<int,3>\
    \ v={a[i],a[i+1],a[i+2]};std::sort(v.begin(),v.end());b.push_back(v[1]);}a.swap(b);}assert(a.front()==k-1);}std::cout<<(p?\"\
    Yes\":\"No\");}\n    else if(slug==\"ABC380G\"){std::cin>>n>>k;auto x=inversion_expectation_after_window_shuffle(read(n,1),k);std::uint64_t\
    \ inverse=1,y=x.denominator;\n        for(unsigned m=998244351;m;m>>=1,y=y*y%998244353)if(m&1U)inverse=inverse*y%998244353;\n\
    \        std::cout<<inverse*x.numerator%998244353;}\n    else if(slug==\"AGC054C\"\
    ){std::cin>>n>>k;std::cout<<inversion_cap_sort_preimages(read(n,1),k);}\n    else\
    \ if(slug==\"ABC431G\"){std::cin>>n>>k;auto a=read(n);RankedSingleSwapIndex index(a);while(k--){std::uint64_t\
    \ rank;std::cin>>rank;auto p=index.kth(rank-1);assert(p);auto b=a;std::swap(b[p->first],b[p->second]);print(b);}}\n\
    \    else if(slug==\"ARC214E\"){std::cin>>t;while(t--){std::uint64_t width;std::cin>>n>>width;auto\
    \ a=read(n),b=read(n);auto c=minimum_exact_k_adjacent_swap_packages(a,b,width);if(c)std::cout<<*c;else\
    \ std::cout<<-1;std::cout<<'\\n';}}\n    else if(slug==\"ARC195D\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<minimum_adjacent_swaps_and_equal_prefix_erasures(read(n)).count()<<'\\\
    n';}}\n    else if(slug==\"ABC237G\"){std::cin>>n>>t>>k;auto a=read(n,1);std::vector<RangeSortStep>\
    \ steps;while(t--){int c,l,r;std::cin>>c>>l>>r;steps.push_back({l-1,r,c==2});}std::cout<<track_value_after_range_sorts(a,k-1,steps)+1;}\n\
    \    else if(slug==\"AGC003C\"){std::cin>>n;auto a=read(n),b=a;std::sort(b.begin(),b.end());for(int&\
    \ x:a)x=int(std::lower_bound(b.begin(),b.end(),x)-b.begin());std::iota(b.begin(),b.end(),0);std::cout<<minimum_paid_adjacent_swaps_with_free_distance_two(a,b);}\n\
    \    else if(slug==\"CF1792D\"){std::cin>>t;while(t--){std::cin>>n>>k;std::vector<V>\
    \ p(n);for(auto& a:p)a=read(k,1);print(maximum_identity_composition_prefixes(p));}}\n\
    \    else if(slug==\"CF1833D\"){std::cin>>t;while(t--){std::cin>>n;print(largest_single_reversed_block_reorder(read(n,1)).values,1);}}\n\
    \    else if(slug==\"CF2276F\"){std::cin>>t;while(t--){std::cin>>n>>k;std::cout<<(permutation_cycle_coloring_game_first_wins(read(n,1),k)?\"\
    Alice\":\"Bob\")<<'\\n';}}\n    else if(slug==\"CF1374F\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n);auto p=adjacent_triple_right_rotation_sort(a,std::size_t(n)*n);if(p){for(int\
    \ i:*p)std::rotate(a.begin()+i,a.begin()+i+2,a.begin()+i+3);assert(std::is_sorted(a.begin(),a.end()));}std::cout<<(p?\"\
    Yes\":\"No\")<<'\\n';}}\n    else if(slug==\"CF1450D\"){std::cin>>t;while(t--){std::cin>>n;for(bool\
    \ v:permutation_sliding_minimum_profile(read(n,1)))std::cout<<v;std::cout<<'\\\
    n';}}\n    else if(slug==\"LC3193\"){std::cin>>n>>k;V exact(n+1,-1);while(k--){int\
    \ end,num;std::cin>>end>>num;exact[end+1]=num;}std::cout<<count_prefix_inversion_checkpoints(exact,1000000007);}\n\
    \    else if(slug==\"LC1409\"){std::cin>>n>>k;print(move_to_front_query_ranks(n,read(k,1)).previous_ranks);}\n\
    \    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationCycleColoringGame.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/PermutationConstraintCounting.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationOrderQueries.hpp
  - daily/data-structure/WaveletMatrix.hpp
  - daily/algorithm/PermutationLocalOperationPlans.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_03_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:10:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_03_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_03_samples.cpp
- /library/tests/sequence_perm2_03_samples.cpp.html
title: tests/sequence_perm2_03_samples.cpp
---
