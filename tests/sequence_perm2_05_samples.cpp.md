---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdvancedProcessQueries.hpp
    title: "\u9806\u5217\u306E\u64CD\u4F5C\u9006\u50CF\u6570\u30FB\u533A\u9593\u4E26\
      \u3079\u66FF\u3048\u30FB\u6BD4\u8F03\u4EA4\u63DB\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstructiveProfiles.hpp
    title: "\u5C40\u6240\u6761\u4EF6\u30FB\u8F9E\u66F8\u9806\u30FBLIS/LDS \u306B\u3088\
      \u308B\u9806\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PermutationLocalRearrangementQueries.hpp
    title: "\u5C40\u6240\u4EA4\u63DB\u30FB\u5FAA\u74B0\u6D88\u53BB\u30FB\u9806\u5E8F\
      \u306E\u5FA9\u5143\u3068\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRankAndMergePlans.hpp
    title: "\u9806\u4F4D\u6307\u5B9A\u30FB\u4E8C\u5217\u306E\u30DE\u30FC\u30B8\u30FB\
      \u9806\u5217\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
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
    \ daily/algorithm/PermutationAdvancedProcessQueries.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationAdvancedProcessQueries.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationRankAndMergePlans.hpp\"\n#include \"../daily/algorithm/PermutationLocalRearrangementQueries.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <string>\nusing namespace\
    \ eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;using\
    \ I=std::int64_t;\nstatic V read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return\
    \ a;}\ntemplate<class T> static std::vector<T> values(int n){std::vector<T>a(n);for(auto&\
    \ x:a)std::cin>>x;return a;}\nstatic void print(const V&a,int shift=0){for(int\
    \ x:a)std::cout<<x+shift<<' ';std::cout<<'\\n';}\nint main(int argc,char**argv){\n\
    \    if(argc!=2)return 1;\n    std::string slug=argv[1];int n,m,k,t;\n    if(slug==\"\
    ARC149E\"){U steps;std::cin>>n>>m>>steps;std::cout<<count_cyclic_window_sort_preimages(read(n,1),m,steps);}\n\
    \    else if(slug==\"ARC160F\"){std::cin>>n>>m;ComparatorSortingInputCounter count(n);while(m--){U\
    \ x,y;std::cin>>x>>y;int a=int((x+count.count())%n),b=int((y+2*count.count())%n);if(a>b)std::swap(a,b);std::cout<<count.compare_exchange(a,b)<<'\\\
    n';}}\n    else if(slug==\"ARC225D\"||slug==\"ARC225E\"){std::cin>>n;auto p=read(n,1);auto\
    \ c=minimum_fixed_gap_swap_costs(p);U distance=0;auto trace=minimum_fixed_gap_sort(p,2000000);\n\
    \        for(auto [l,r]:trace){for(int i=l+1;i<r;++i)assert(p[i]==i);std::swap(p[l],p[r]);distance+=r-l;}\n\
    \        assert(std::is_sorted(p.begin(),p.end())&&distance==c.distance_cost&&trace.size()==c.count);std::cout<<(slug==\"\
    ARC225D\"?distance:c.count);}\n    else if(slug==\"ARC114F\"){std::cin>>n>>k;print(minimum_worst_block_reorder(read(n,1),k).values,1);}\n\
    \    else if(slug==\"ARC173E\"){std::cin>>n;std::cout<<maximum_rearranged_adjacent_xor_pyramid(values<U>(n));}\n\
    \    else if(slug==\"ARC176C\"){std::cin>>n>>m;std::vector<ArbitraryPairMaximumConstraint>\
    \ c(m);for(auto& [i,j,x]:c){std::cin>>i>>j>>x;--i;--j;--x;}auto r=count_arbitrary_pair_maximum_permutations(n,c);if(r){detail::permutation(r->permutation);for(auto\
    \ [i,j,x]:c)assert(std::max(r->permutation[i],r->permutation[j])==x);}std::cout<<(r?r->count:0);}\n\
    \    else if(slug==\"ABC405G\"){std::cin>>n>>k;auto a=read(n);std::vector<RangeThresholdShuffleQuery>\
    \ q(k);for(auto& [l,r,x]:q){std::cin>>l>>r>>x;--l;}for(auto x:range_threshold_shuffle_counts(a,q))std::cout<<x<<'\\\
    n';}\n    else if(slug==\"CF1500B\"){U rank;std::cin>>n>>m>>rank;auto a=read(n),b=read(m);auto\
    \ time=kth_periodic_word_mismatch(a,b,rank);assert(time);std::cout<<*time;}\n\
    \    else if(slug==\"CF1436C\"){std::cin>>n>>m>>k;std::cout<<count_binary_search_success_permutations(n,m-1,k);}\n\
    \    else if(slug==\"CF1508B\"){std::cin>>t;while(t--){U rank;std::cin>>n>>rank;auto\
    \ p=kth_layered_almost_sorted_permutation(n,rank);if(p)print(*p,1);else std::cout<<-1<<'\\\
    n';}}\n    else if(slug==\"CF1768D\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=read(n,1);auto r=minimum_arbitrary_swaps_to_one_inversion(p);assert(r);for(auto\
    \ [i,j]:r->swaps)std::swap(p[i],p[j]);int count=0;for(int i=0;i<n;++i)for(int\
    \ j=i+1;j<n;++j)count+=p[i]>p[j];assert(count==1);std::cout<<r->swaps.size()<<'\\\
    n';}}\n    else if(slug==\"CF1713C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=square_index_sum_permutation(n);detail::permutation(p);for(int i=0;i<n;++i){int\
    \ x=i+p[i],r=int(std::sqrt(double(x)));assert(x==r*r);}std::cout<<\"YES\\n\";}}\n\
    \    else if(slug==\"CF1858C\"){std::cin>>t;while(t--){std::cin>>n;auto p=maximize_distinct_circular_gcds(n);std::set<int>\
    \ g;for(int i=0;i<n;++i)g.insert(std::gcd(p[i],p[(i+1)%n]));for(int& x:p)--x;detail::permutation(p);std::cout<<g.size()<<'\\\
    n';}}\n    else if(slug==\"CF1746C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=read(n,1);auto r=increasing_suffix_add_sort_schedule(p);assert(int(r.size())==n);std::vector<I>\
    \ a(p.begin(),p.end());for(int i=0;i<n;++i)for(int j=r[i];j<n;++j)a[j]+=i+1;assert(std::is_sorted(a.begin(),a.end()));std::cout<<\"\
    YES\\n\";}}\n    else if(slug==\"CF1674D\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n),b=a;std::sort(b.begin(),b.end());std::cout<<(middle_insert_extract_reachable(a,b)?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF1728B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=maximize_resetting_accumulator(n);I x=0;for(int a:p)x=x<a?x+a:0;for(int& a:p)--a;detail::permutation(p);std::cout<<x<<'\\\
    n';}}\n    else if(slug==\"CF1777B\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<sum_reversed_concatenation_inversions(n)<<'\\\
    n';}}\n    else if(slug==\"CF1207D\"){std::cin>>n;std::vector<Swap>a(n);for(auto&[i,j]:a)std::cin>>i>>j;std::cout<<count_orders_unsorted_in_both_coordinates(a);}\n\
    \    else if(slug==\"CF1382D\"){std::cin>>t;while(t--){std::cin>>n;auto p=read(2*n,1);auto\
    \ x=unmerge_by_smaller_head(p,n);if(x){V q;int i=0,j=0;assert(x->first.size()==unsigned(n)&&x->second.size()==unsigned(n));while(i<n||j<n){if(j==n||(i<n&&x->first[i]<x->second[j]))q.push_back(x->first[i++]);else\
    \ q.push_back(x->second[j++]);}assert(p==q);}std::cout<<(x?\"YES\":\"NO\")<<'\\\
    n';}}\n    else if(slug==\"CF1778B\"){std::cin>>t;while(t--){std::cin>>n>>m>>k;auto\
    \ a=read(n,1),b=read(m,1);auto r=minimum_adjacent_swaps_to_break_bounded_subsequence(a,b,k);assert(r);for(int\
    \ i:*r)std::swap(a[i],a[i+1]);auto pos=move_detail::inverse(a);bool bad=false;for(int\
    \ i=1;i<m;++i){int d=pos[b[i]]-pos[b[i-1]];bad|=d<=0||d>k;}assert(bad);std::cout<<r->size()<<'\\\
    n';}}\n    else if(slug==\"CF1622B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=read(n,1);std::string s;std::cin>>s;V f;for(char c:s)f.push_back(c-'0');auto\
    \ q=minimum_l1_priority_reranking(p,f);detail::permutation(q);for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)if(f[i]<f[j])assert(q[i]<q[j]);I cost=0;for(int i=0;i<n;++i)cost+=std::abs(q[i]-p[i]);std::cout<<cost<<'\\\
    n';}}\n    else if(slug==\"CF1483B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n);auto p=circular_coprime_erasure_order(a);std::cout<<p.size()<<' ';print(p,1);}}\n\
    \    else if(slug==\"CF1659D\"){std::cin>>t;while(t--){std::cin>>n;auto p=binary_array_from_prefix_sort_sums(read(n));assert(p);print(*p);}}\n\
    \    else if(slug==\"CF1510K\"){std::cin>>n;auto p=read(2*n,1);auto x=minimum_global_pair_half_swap_sort(p);if(x){for(int\
    \ t:*x){if(t==0){for(int i=0;i<2*n;i+=2)std::swap(p[i],p[i+1]);}else for(int i=0;i<n;++i)std::swap(p[i],p[n+i]);}assert(std::is_sorted(p.begin(),p.end()));std::cout<<x->size();}else\
    \ std::cout<<-1;}\n    else if(slug==\"CF1509C\"){std::cin>>n;auto p=read(n);auto\
    \ x=minimum_prefix_span_sum_reorder(p);std::cout<<x.cost;}\n    else return 2;\n\
    }\n"
  dependsOn:
  - daily/algorithm/PermutationAdvancedProcessQueries.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationRankAndMergePlans.hpp
  - daily/algorithm/PermutationConstructiveProfiles.hpp
  - daily/algorithm/PermutationLocalRearrangementQueries.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_05_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_05_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_05_samples.cpp
- /library/tests/sequence_perm2_05_samples.cpp.html
title: tests/sequence_perm2_05_samples.cpp
---
