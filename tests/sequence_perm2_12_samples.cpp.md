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
    path: daily/algorithm/PermutationClassicConstructs.hpp
    title: "\u57FA\u672C\u69CB\u6210\u30FB\u7F6E\u63DB\u9806\u4F4D\u30FB\u56FA\u5B9A\
      \u56DE\u6570\u51E6\u7406"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstrainedOrderOptimization.hpp
    title: "\u88DC\u5B8C\u6570\u30FB\u8907\u6570\u9806\u4F4D\u30FB\u30B8\u30E3\u30F3\
      \u30D7\u6700\u77ED\u30FB\u671F\u5F85\u7D71\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationExplicitSwapSchedules.hpp
    title: "\u660E\u793A\u30B3\u30FC\u30C9\u30FB\u68EE\u6797\u4EA4\u63DB\u9806\u30FB\
      \u533A\u9593\u53CD\u8EE2\u6574\u5217"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationSearchAndRankCounts.hpp
    title: "\u4E8C\u5206\u63A2\u7D22\u4E00\u4EA4\u63DB\u30FB\u63A5\u982D\u30D0\u30D6\
      \u30EB\u30FB\u8F9E\u66F8\u9806\u4F4D\u3068\u88DC\u5B8C\u8A08\u6570"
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
    \ daily/algorithm/PermutationClassicConstructs.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationClassicConstructs.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationExplicitSwapSchedules.hpp\"\n#include \"../daily/algorithm/PermutationConstrainedOrderOptimization.hpp\"\
    \n#include <cassert>\n#include <iomanip>\n#include <iostream>\n#include <string>\n\
    using namespace eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;using\
    \ I=std::int64_t;\nstatic V read(int n,int shift=0){V a(n);for(int&x:a){std::cin>>x;x-=shift;}return\
    \ a;}\ntemplate<class T>static void print(const std::vector<T>& a,int shift=0){for(auto\
    \ x:a)std::cout<<x+shift<<' ';std::cout<<'\\n';}\nstatic bool prime(int x){if(x<2)return\
    \ false;for(int i=2;i<=x/i;++i)if(x%i==0)return false;return true;}\nstatic int\
    \ lis(V a){V tail;for(int x:a){auto it=std::lower_bound(tail.begin(),tail.end(),x);if(it==tail.end())tail.push_back(x);else\
    \ *it=x;}return int(tail.size());}\nint main(int argc,char**argv){\n    if(argc!=2)return\
    \ 1;\n    std::string slug=argv[1];int n,m,k,t;\n    if(slug==\"CSES3152\"){U\
    \ k;std::cin>>n>>k;print(array_after_forward_bubble_rounds(read(n),k));}\n   \
    \ else if(slug==\"CSES3422\"){std::cin>>n;auto a=read(n,1),b=read(n,1);auto r=third_permutation_avoiding_two_labels(a,b);if(r){detail::permutation(*r);for(int\
    \ i=0;i<n;++i)assert((*r)[i]!=a[i]&&(*r)[i]!=b[i]);}std::cout<<(r?\"YES\":\"NO\"\
    );}\n    else if(slug==\"CSES3423\"){std::cin>>n;auto p=permutation_prime_position_sums(n);for(int\
    \ i=0;i<n;++i)assert(prime(i+1+p[i]));for(int&x:p)--x;detail::permutation(p);std::cout<<\"\
    YES\";}\n    else if(slug==\"CSES3175\"){std::cin>>n;auto r=lex_min_permutation_without_unit_gaps(n);if(r)print(*r,1);else\
    \ std::cout<<\"NO SOLUTION\";}\n    else if(slug==\"CSES1075\"){std::cin>>n;std::cout<<count_permutations_without_unit_neighbor_gaps(n);}\n\
    \    else if(slug==\"CSES3398\"){std::cin>>n;std::cout<<permutation_positive_return_rounds_mod(read(n,1));}\n\
    \    else if(slug==\"CSES3397\"){std::cin>>t;while(t--){std::cin>>k>>n;if(k==1){U\
    \ r;std::cin>>r;auto p=permutation_from_lex_rank_uint64(n,r-1);assert(p);print(*p,1);}else{auto\
    \ r=permutation_lex_rank_uint64(read(n,1));assert(r);std::cout<<*r+1<<'\\n';}}}\n\
    \    else if(slug==\"CSES2215\"){std::cin>>t;while(t--){std::cin>>n>>k;auto p=permutation_with_longest_monotone_length(n,k);if(p){detail::permutation(*p);int\
    \ l=lis(*p);auto q=*p;std::reverse(q.begin(),q.end());assert(std::max(l,lis(q))==k);}std::cout<<(p?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CSES2075\"){std::cin>>n;auto p=read(n,1);auto\
    \ plan=bounded_reversal_sort_plan(p);assert(plan.size()<=p.size());for(auto[l,r]:plan)std::reverse(p.begin()+l,p.begin()+r);assert(std::is_sorted(p.begin(),p.end()));std::cout<<\"\
    YES\";}\n    else if(slug==\"CF1682E\"){std::cin>>n>>m;auto p=read(n,1);std::vector<Swap>\
    \ e(m);for(auto&[x,y]:e){std::cin>>x>>y;--x;--y;}auto r=order_forest_swaps_to_sort(p,e);assert(r);detail::permutation(*r);for(int\
    \ i:*r)std::swap(p[e[i].first],p[e[i].second]);assert(std::is_sorted(p.begin(),p.end()));std::cout<<\"\
    YES\";}\n    else if(slug==\"CF798E\"){std::cin>>n;auto a=read(n);for(int&x:a)if(x!=-1)--x;auto\
    \ p=permutation_from_greedy_unused_larger_code(a);assert(p);detail::permutation(*p);V\
    \ used(n);for(int i=0;i<n;++i){int x=-1;for(int j=0;j<n;++j)if(!used[j]&&(*p)[j]>(*p)[i]){x=j;used[j]=1;break;}assert(x==a[i]);}std::cout<<\"\
    YES\";}\n    else if(slug==\"CF251B\"){std::cin>>n>>k;auto q=read(n,1),p=read(n,1);std::cout<<(first_hit_under_permutation_or_inverse(q,p,k)?\"\
    YES\":\"NO\");}\n    else if(slug==\"CF804E\"){std::cin>>n;auto r=all_pair_swaps_return_plan(n);if(r){V\
    \ p(n);std::iota(p.begin(),p.end(),0);std::set<Swap>seen;for(auto[i,j]:*r){assert(i<j&&i>=0&&j<n&&seen.emplace(i,j).second);std::swap(p[i],p[j]);}assert(int(r->size())==n*(n-1)/2&&std::is_sorted(p.begin(),p.end()));}std::cout<<(r?\"\
    YES\":\"NO\");}\n    else if(slug==\"CF340E\"){std::cin>>n;auto a=read(n);for(int&x:a)if(x!=-1)--x;std::cout<<count_derangement_completions(a);}\n\
    \    else if(slug==\"CF463D\"){std::cin>>n>>k;std::vector<V>p(k);for(auto&x:p)x=read(n,1);auto\
    \ r=longest_common_subsequence_many_permutations(p);for(auto& a:p){int j=0;for(int\
    \ x:a)if(j<int(r.size())&&r[j]==x)++j;assert(j==int(r.size()));}std::cout<<r.size();}\n\
    \    else if(slug==\"CF513G2\"){std::cin>>n>>k;std::cout<<std::fixed<<std::setprecision(8)<<expected_inversions_after_random_interval_reversals(read(n,1),k);}\n\
    \    else if(slug==\"CF1696D\"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto\
    \ r=endpoint_extrema_jump_path(p);assert(r.front()==0&&r.back()==n-1);std::cout<<r.size()-1<<'\\\
    n';}}\n    else if(slug==\"CF1918G\"){std::cin>>n;auto p=nonzero_neighbor_sum_permutation_array(n);if(p){V\
    \ b(n);for(int i=0;i<n;++i){assert((*p)[i]);if(i)b[i]+=(*p)[i-1];if(i+1<n)b[i]+=(*p)[i+1];}std::sort(b.begin(),b.end());std::sort(p->begin(),p->end());assert(*p==b);}std::cout<<(p?\"\
    YES\":\"NO\");}\n    else if(slug==\"CF1978C\"){std::cin>>t;while(t--){U k;std::cin>>n>>k;auto\
    \ p=permutation_with_exact_manhattan_displacement(n,k);if(p){detail::permutation(*p);U\
    \ z=0;for(int i=0;i<n;++i)z+=std::abs((*p)[i]-i);assert(z==k);}std::cout<<(p?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF1872D\"){std::cin>>t;while(t--){U\
    \ n,x,y;std::cin>>n>>x>>y;std::cout<<maximum_divisibility_signed_permutation_weight(n,x,y)<<'\\\
    n';}}\n    else if(slug==\"CF1730F\"){std::cin>>n>>k;auto p=read(n,1);auto r=minimum_inversions_for_globally_bounded_drops(p,k);detail::permutation(r.indices);assert(eez::daily::inversion_count(r.indices)==unsigned(r.swaps));std::cout<<r.swaps;}\n\
    \    else if(slug==\"CF1685D1\"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto\
    \ r=minimum_cyclic_relative_permutation_weight(p);detail::permutation(r.order);I\
    \ z=0;for(int j=0;j<n;++j)z+=std::abs(r.order[j]-p[r.order[(j+1)%n]]);assert(z==r.weight);std::cout<<r.weight<<'\\\
    n';}}\n    else if(slug==\"CF1081G\"){unsigned mod;std::cin>>n>>k>>mod;std::cout<<expected_inversions_after_depth_limited_mergesort(n,k-1,mod);}\n\
    \    else if(slug==\"CF303A\"){std::cin>>n;auto p=construct_modular_sum_permutation_triple(n);if(p){V\
    \ a,b,c;for(auto[x,y,z]:*p){a.push_back(x);b.push_back(y);c.push_back(z);assert((x+y)%n==z);}detail::permutation(a);detail::permutation(b);detail::permutation(c);}std::cout<<(p?\"\
    YES\":\"NO\");}\n    else if(slug==\"CF1617C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n);auto r=minimum_modulo_permutation_replacements(a);if(!r)std::cout<<-1<<'\\\
    n';else{for(auto[i,m]:r->operations)a[i]%=m;assert(a==r->permutation);for(int&x:a)--x;detail::permutation(a);std::cout<<r->operations.size()<<'\\\
    n';}}}\n    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationClassicConstructs.hpp
  - daily/algorithm/PermutationSearchAndRankCounts.hpp
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationExplicitSwapSchedules.hpp
  - daily/algorithm/PermutationConstrainedOrderOptimization.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_12_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_12_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_12_samples.cpp
- /library/tests/sequence_perm2_12_samples.cpp.html
title: tests/sequence_perm2_12_samples.cpp
---
