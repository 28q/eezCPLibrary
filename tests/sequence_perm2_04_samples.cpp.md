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
    path: daily/algorithm/PermutationConstructiveProfiles.hpp
    title: "\u5C40\u6240\u6761\u4EF6\u30FB\u8F9E\u66F8\u9806\u30FBLIS/LDS \u306B\u3088\
      \u308B\u9806\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationStructuralOptimization.hpp
    title: "\u30D6\u30ED\u30C3\u30AF\u30FB\u65B9\u5411\u4ED8\u304D\u56DE\u8EE2\u30FB\
      \u30B5\u30A4\u30AF\u30EB\u9078\u629E\u306E\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PermutationWeightedCounting.hpp
    title: "\u90E8\u5206\u7F6E\u63DB\u306E\u88DC\u5B8C\u30FB\u5B89\u5B9A\u30BD\u30FC\
      \u30C8\u64CD\u4F5C\u5217\u30FB\u8EE2\u5012\u6570\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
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
    \ daily/algorithm/PermutationStructuralOptimization.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationStructuralOptimization.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationWeightedCounting.hpp\"\n#include \"../daily/algorithm/PermutationConstructiveProfiles.hpp\"\
    \n#include <cassert>\n#include <iomanip>\n#include <iostream>\n#include <string>\n\
    using namespace eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;using\
    \ I=std::int64_t;\nstatic V read(int n,int shift=0){V a(n);for(int&x:a){std::cin>>x;x-=shift;}return\
    \ a;}\ntemplate<class T>static std::vector<T> values(int n){std::vector<T> a(n);for(auto&\
    \ x:a)std::cin>>x;return a;}\nstatic void print(const V&a,int shift=0){for(int\
    \ x:a)std::cout<<x+shift<<' ';std::cout<<'\\n';}\nstatic int lis(V a){V d;for(int\
    \ x:a){auto it=std::lower_bound(d.begin(),d.end(),x);if(it==d.end())d.push_back(x);else\
    \ *it=x;}return int(d.size());}\nint main(int argc,char**argv){\n    if(argc!=2)return\
    \ 1;\n    std::string slug=argv[1];int n,k,t;\n    if(slug==\"ABC328G\"){I c;std::cin>>n>>c;auto\
    \ a=values<I>(n),b=values<I>(n);auto x=minimum_cut_reorder_edit_cost(a,b,c);I\
    \ cost=I(x.block_order.size()-1)*c;int at=0;\n        V used(n);for(auto [l,r]:x.block_order)for(int\
    \ i=l;i<r;++i){assert(!used[i]);used[i]=1;cost+=std::abs(a[i]-b[at++]);}assert(at==n&&cost==x.cost);std::cout<<x.cost;}\n\
    \    else if(slug==\"ARC187C\"){std::cin>>n;auto a=read(n);for(int& x:a)if(x>=0)--x;std::cout<<count_partial_bubble_sweep_preimages(a);}\n\
    \    else if(slug==\"AGC032D\"){U a,b;std::cin>>n>>a>>b;std::cout<<minimum_directional_rotation_sort(read(n,1),a,b).cost;}\n\
    \    else if(slug==\"AGC038F\"){std::cin>>n;auto a=read(n),b=read(n);auto result=maximum_cycle_choice_hamming_distance(a,b);int\
    \ score=0;V x=result.first,y=result.second;\n        for(int i=0;i<n;++i){assert(x[i]==i||x[i]==a[i]);assert(y[i]==i||y[i]==b[i]);score+=x[i]!=y[i];}\n\
    \        detail::permutation(x);detail::permutation(y);assert(score==result.distance);std::cout<<score;}\n\
    \    else if(slug==\"ARC140C\"){std::cin>>n>>k;auto a=maximize_gap_lis_permutation(n,k-1);detail::permutation(a);assert(a[0]==k-1);V\
    \ d;for(int i=1;i<n;++i)d.push_back(std::abs(a[i]-a[i-1]));std::cout<<lis(d);}\n\
    \    else if(slug==\"AGC030F\"){std::cin>>n;auto a=read(2*n);for(int& x:a)if(x>=0)--x;std::cout<<count_partial_pair_minimum_projections(a);}\n\
    \    else if(slug==\"ARC159C\"){std::cin>>n;auto a=read(n);auto p=equalize_by_permutation_additions(a,std::uint64_t(n)*10000);if(p){\n\
    \        std::vector<I> b(a.begin(),a.end());for(auto x:*p){for(int i=0;i<n;++i){b[i]+=x[i];--x[i];}detail::permutation(x);}assert(std::all_of(b.begin(),b.end(),[&](I\
    \ x){return x==b[0];}));}std::cout<<(p?\"Yes\":\"No\");}\n    else if(slug==\"\
    ARC154E\"){U m;std::cin>>n>>m;std::cout<<summed_distance_weighted_inversions_after_reversals(read(n,1),m);}\n\
    \    else if(slug==\"ARC158F\"){U m;std::cin>>n>>m>>k;auto a=values<U>(n),b=values<U>(n);std::cout<<count_stable_digit_sort_schedules(a,b,k,m);}\n\
    \    else if(slug==\"AGC031D\"){U m;std::cin>>n>>m;auto a=read(n,1),b=read(n,1);print(inverse_compose_recurrence(a,b,m),1);}\n\
    \    else if(slug==\"ARC228C\"){std::cin>>n;std::cout<<summed_inversions_after_all_subsequence_sorts(read(n,1));}\n\
    \    else if(slug==\"ABC230G\"){std::cin>>n;std::cout<<count_index_value_non_coprime_pairs(read(n,1));}\n\
    \    else if(slug==\"ABC390G\"){std::cin>>n;std::vector<U> a(n);std::iota(a.begin(),a.end(),1);std::cout<<sum_decimal_concatenations_over_all_orders(a);}\n\
    \    else if(slug==\"CF1208D\"){std::cin>>n;auto a=values<U>(n);auto p=permutation_from_smaller_predecessor_sums(a);assert(p);print(*p,1);}\n\
    \    else if(slug==\"CF1573B\"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n),b=read(n);std::cout<<minimum_two_row_adjacent_swaps_for_lex_order(a,b)->count<<'\\\
    n';}}\n    else if(slug==\"CF1513B\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_balanced_and_split_reorders(values<U>(n))<<'\\\
    n';}}\n    else if(slug==\"CF1535B\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<maximum_directed_gcd_pair_reorder(read(n)).score<<'\\\
    n';}}\n    else if(slug==\"CF1461C\"){std::cin>>t;while(t--){std::cin>>n>>k;auto\
    \ a=read(n,1);std::vector<ProbabilisticPrefixSort> steps(k);for(auto& s:steps)std::cin>>s.length>>s.probability;std::cout<<std::fixed<<std::setprecision(6)<<probability_sorted_after_prefix_sorts(a,steps)<<'\\\
    n';}}\n    else if(slug==\"CF1726A\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<maximum_endpoint_difference_after_rotation(read(n)).difference<<'\\\
    n';}}\n    else if(slug==\"CF1682C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n);auto out=maximum_balanced_lis_lds_reorder(a);auto b=out.values;int\
    \ x=lis(b);std::reverse(b.begin(),b.end());int y=lis(b);assert(out.score==std::min(x,y));std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());assert(a==b);std::cout<<out.score<<'\\\
    n';}}\n    else if(slug==\"CF1658C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ q=read(n);auto p=permutation_from_cyclic_record_counts(q);if(p){detail::permutation(*p);for(int\
    \ i=0;i<n;++i){int max=-1,c=0;for(int j=0;j<n;++j){int x=(*p)[(n-i+j)%n];if(x>max){max=x;++c;}}assert(c==q[i]);}}std::cout<<(p?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF1287C\"){std::cin>>n;auto a=read(n,1);auto\
    \ out=minimum_parity_change_completion(a);assert(out);detail::permutation(out->permutation);int\
    \ c=0;for(int i=0;i<n;++i){assert(a[i]<0||a[i]==out->permutation[i]);if(i)c+=(out->permutation[i]^out->permutation[i-1])&1;}assert(c==out->changes);std::cout<<out->changes;}\n\
    \    else if(slug==\"LC1743\"){std::cin>>n;std::vector<Swap> edges(n);for(auto&\
    \ [i,j]:edges)std::cin>>i>>j;auto p=restore_distinct_path_from_adjacent_pairs(edges);assert(p);auto\
    \ q=*p;std::reverse(q.begin(),q.end());print(std::min(*p,q));}\n    else return\
    \ 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationStructuralOptimization.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/PermutationConstructiveProfiles.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_04_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:04:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_04_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_04_samples.cpp
- /library/tests/sequence_perm2_04_samples.cpp.html
title: tests/sequence_perm2_04_samples.cpp
---
