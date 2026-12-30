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
    path: daily/algorithm/PermutationConstraintCompletion.hpp
    title: "\u7F6E\u63DB\u306E\u5408\u540C\u30FB\u53EF\u63DB\u5236\u7D04\u3068\u7279\
      \u6B8A\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PermutationDynamicSortability.hpp
    title: "\u52D5\u7684\u6DFB\u5B57\u5236\u7D04\u30FB\u5270\u4F59\u5236\u7D04\u306B\
      \u3088\u308B\u6574\u5217\u53EF\u5426"
  - icon: ':warning:'
    path: daily/algorithm/PermutationEndpointObjectives.hpp
    title: "\u7B26\u53F7\u53CD\u8EE2\u4EA4\u63DB\u30FB\u4E21\u7AEF\u79FB\u52D5\u30FB\
      \u4E8C\u5217\u5DEE\u30FB\u533A\u9593\u5206\u5272"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationStatisticalCounts.hpp
    title: "\u6700\u77ED\u64CD\u4F5C\u56DE\u6570\u5206\u5E03\u3068\u90E8\u5206\u7F6E\
      \u63DB\u306E\u671F\u5F85\u8EE2\u5012\u6570"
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
    \ daily/algorithm/PermutationDynamicSortability.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationDynamicSortability.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationConstraintCompletion.hpp\"\n#include \"../daily/algorithm/PermutationStatisticalCounts.hpp\"\
    \n#include \"../daily/algorithm/PermutationEndpointObjectives.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <set>\n#include <string>\nusing namespace\
    \ eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;using\
    \ I=std::int64_t;\nstatic V read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return\
    \ a;}\ntemplate<class T>static void print(const std::vector<T>& a,int shift=0){for(auto\
    \ x:a)std::cout<<x+shift<<' ';std::cout<<'\\n';}\nstatic U inv(const V& a){U out=0;for(int\
    \ i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)out+=a[i]>a[j];return\
    \ out;}\nstatic int rounds(V p){int k=0;while(p.size()>1){V q;for(int i=0;i<int(p.size());++i)if((!i||p[i-1]<p[i])&&(i+1==int(p.size())||p[i+1]<p[i]))q.push_back(p[i]);p.swap(q);++k;}return\
    \ k;}\nint main(int argc,char**argv){\n    if(argc!=2)return 1;\n    std::string\
    \ slug=argv[1];int n,m,k,t;\n    if(slug==\"CF2278E\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<maximum_sum_negating_neighbor_swaps(read(n)).sum<<'\\\
    n';}}\n    else if(slug==\"CF2249B\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_permutations_from_cut_maxima(read(n-1,1))<<'\\\
    n';}}\n    else if(slug==\"CF2247D2\"){std::cin>>t;while(t--){std::cin>>n>>m;DynamicXorIndexSortThreshold\
    \ a(read(n));std::cout<<a.minimum_threshold()<<'\\n';while(m--){int i,x;std::cin>>i>>x;std::cout<<a.assign(i,x)<<'\\\
    n';}}}\n    else if(slug==\"CF2237E\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=read(n,1),b=read(n);for(int& x:b)if(x>=0)--x;auto q=complete_commuting_permutation(p,b);if(q){detail::permutation(*q);for(int\
    \ i=0;i<n;++i)assert((b[i]==-1||b[i]==(*q)[i])&&p[(*q)[i]]==(*q)[p[i]]);std::cout<<\"\
    YES\\n\";print(*q,1);}else std::cout<<\"NO\\n\";}}\n    else if(slug==\"CF2187A\"\
    ){std::cin>>t;while(t--){std::cin>>n;auto r=maximum_value_gap_sort_threshold(read(n));if(r)std::cout<<*r<<'\\\
    n';else std::cout<<-1<<'\\n';}}\n    else if(slug==\"CF2138B\"){std::cin>>t;while(t--){std::cin>>n>>m;DistanceTwoSortShortcutIndex\
    \ idx(read(n,1));while(m--){int l,r;std::cin>>l>>r;std::cout<<(idx.perfect(l-1,r)?\"\
    YES\":\"NO\")<<'\\n';}}}\n    else if(slug==\"CF2123G\"){std::cin>>t;while(t--){std::cin>>n>>m>>k;DynamicModularAdditionSortability\
    \ idx(read(n),m);while(k--){int type,x;std::cin>>type>>x;if(type==1){int v;std::cin>>v;idx.assign(x-1,v);}else\
    \ std::cout<<(idx.sortable(x)?\"YES\":\"NO\")<<'\\n';}}}\n    else if(slug==\"\
    CF2101B\"){std::cin>>t;while(t--){std::cin>>n;print(least_quartet_swap_permutation(read(n,1)),1);}}\n\
    \    else if(slug==\"CF2086C\"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1),d=read(n,1);print(repair_counts_for_permutation_erasures(p,d));}}\n\
    \    else if(slug==\"CF2060G\"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n),b=read(n);auto\
    \ r=sort_two_rows_by_crossed_column_swaps(a,b);if(r){assert(std::is_sorted(r->first.begin(),r->first.end())&&std::is_sorted(r->second.begin(),r->second.end()));}std::cout<<(r?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF2040C\"){std::cin>>t;while(t--){U\
    \ rank;std::cin>>n>>rank;auto r=kth_max_subarray_minima_permutation(n,rank);if(r)print(*r,1);else\
    \ std::cout<<-1<<'\\n';}}\n    else if(slug==\"CF2034E\"){std::cin>>t;while(t--){std::cin>>n>>k;auto\
    \ r=harmonious_distinct_permutations(n,k);if(r){std::set<V> s;std::vector<U> sums(n);assert(int(r->size())==k);for(auto\
    \ p:*r){assert(s.insert(p).second);for(int i=0;i<n;++i){sums[i]+=p[i];--p[i];}detail::permutation(p);}assert(std::all_of(sums.begin(),sums.end(),[&](U\
    \ x){return x==sums.front();}));}std::cout<<(r?\"YES\":\"NO\")<<'\\n';}}\n   \
    \ else if(slug==\"CF2030D\"){std::cin>>t;while(t--){std::cin>>n>>m;auto p=read(n,1);std::string\
    \ s;std::cin>>s;DynamicDirectionalNeighborSortability idx(p,s);while(m--){int\
    \ i;std::cin>>i;std::cout<<(idx.flip(i-1)?\"YES\":\"NO\")<<'\\n';}}}\n    else\
    \ if(slug==\"CF1958E\"){std::cin>>t;while(t--){std::cin>>n>>k;auto r=permutation_for_exact_peak_erosion_rounds(n,k);if(r){detail::permutation(*r);assert(rounds(*r)==k);}std::cout<<(r?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF1951F\"){std::cin>>t;while(t--){U\
    \ x;std::cin>>n>>x;auto p=read(n,1);auto r=permutation_for_composite_inversion_sum(p,x);if(r){detail::permutation(*r);V\
    \ q(n);for(int i=0;i<n;++i)q[i]=(*r)[p[i]];assert(inv(q)+inv(*r)==x);}std::cout<<(r?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF1822D\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ r=permutation_with_distinct_prefix_residues(n);if(r){V p=*r;std::set<int> residues;int\
    \ sum=0;for(int& x:p){sum=(sum+x)%n;assert(residues.insert(sum).second);--x;}detail::permutation(p);}std::cout<<(r?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF1792C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=read(n,1);auto r=minimum_pair_to_ends_sort_plan(p);for(auto[x,y]:r){p.erase(std::find(p.begin(),p.end(),x));p.erase(std::find(p.begin(),p.end(),y));p.insert(p.begin(),x);p.push_back(y);}assert(std::is_sorted(p.begin(),p.end()));std::cout<<r.size()<<'\\\
    n';}}\n    else if(slug==\"CF1768E\"){unsigned mod;std::cin>>n>>mod;std::cout<<sum_shortest_equal_prefix_suffix_sorts(n,mod);}\n\
    \    else if(slug==\"CF1763D\"){std::cin>>t;while(t--){int i,j,x,y;std::cin>>n>>i>>j>>x>>y;std::cout<<count_bitonic_permutations_with_two_entries(n,i-1,j-1,x-1,y-1)<<'\\\
    n';}}\n    else if(slug==\"CF1753C\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<expected_random_binary_sort_attempts(read(n))<<'\\\
    n';}}\n    else if(slug==\"CF1516E\"){std::cin>>n>>k;auto r=count_exact_transposition_outcomes(n,k);r.erase(r.begin());print(r);}\n\
    \    else if(slug==\"CF1513F\"){std::cin>>n;auto a=read(n),b=read(n);auto r=minimum_l1_after_one_b_swap(a,b);if(r.exchange){auto\
    \ [x,y]=*r.exchange;std::swap(b[x],b[y]);}U c=0;for(int i=0;i<n;++i)c+=std::abs(I(a[i])-b[i]);assert(c==r.cost);std::cout<<r.cost;}\n\
    \    else if(slug==\"CF1326C\"){std::cin>>n>>k;auto p=read(n,1);auto r=maximize_partition_maxima(p,k);U\
    \ sum=0;for(int i=0;i<k;++i)sum+=*std::max_element(p.begin()+r.cuts[i],p.begin()+r.cuts[i+1]);assert(sum==r.sum);std::cout<<r.sum+k<<\"\
    \ \"<<r.count;}\n    else if(slug==\"CF1096F\"){std::cin>>n;auto p=read(n);for(int&\
    \ x:p)if(x>=0)--x;auto r=expected_partial_permutation_inversions(p);assert(r);std::cout<<*r;}\n\
    \    else if(slug==\"CF1234E\"){std::cin>>n>>m;print(distance_profile_for_each_move_to_front(n,read(m,1)));}\n\
    \    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationDynamicSortability.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationConstraintCompletion.hpp
  - daily/algorithm/PermutationStatisticalCounts.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationEndpointObjectives.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_07_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_07_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_07_samples.cpp
- /library/tests/sequence_perm2_07_samples.cpp.html
title: tests/sequence_perm2_07_samples.cpp
---
