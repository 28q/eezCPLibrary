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
    path: daily/algorithm/PermutationExactReordering.hpp
    title: "\u533A\u9593\u4EA4\u63DB\u30FB\u9806\u4F4D\u69CB\u6210\u30FB\u6307\u5B9A\
      \u6574\u5217\u30D7\u30ED\u30BB\u30B9"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationSearchAndRankCounts.hpp
    title: "\u4E8C\u5206\u63A2\u7D22\u4E00\u4EA4\u63DB\u30FB\u63A5\u982D\u30D0\u30D6\
      \u30EB\u30FB\u8F9E\u66F8\u9806\u4F4D\u3068\u88DC\u5B8C\u8A08\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationSwapCostProfiles.hpp
    title: "\u5883\u754C\u8CBB\u7528\u30FB\u7B26\u53F7\u5909\u66F4\u30FB\u9023\u7D9A\
      \u533A\u9593\u8EE2\u5012\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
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
    \ daily/algorithm/PermutationSearchAndRankCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationSearchAndRankCounts.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationExactReordering.hpp\"\n#include \"../daily/algorithm/PermutationSwapCostProfiles.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <string>\nusing namespace\
    \ eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;\n\
    static V read(int n,int s=0){V a(n);for(int&x:a){std::cin>>x;x-=s;}return a;}\n\
    template<class T>static void print(const std::vector<T>& a,int shift=0){for(auto\
    \ x:a)std::cout<<x+shift<<' ';std::cout<<'\\n';}\nstatic V blocks(V a,TwoBlocks\
    \ q){auto[l,m,r,s]=q;assert(0<=l&&l<m&&m<=r&&r<s&&s<=int(a.size()));assert(std::accumulate(a.begin()+l,a.begin()+m,0)==std::accumulate(a.begin()+r,a.begin()+s,0));V\
    \ b(a.begin(),a.begin()+l);b.insert(b.end(),a.begin()+r,a.begin()+s);b.insert(b.end(),a.begin()+m,a.begin()+r);b.insert(b.end(),a.begin()+l,a.begin()+m);b.insert(b.end(),a.begin()+s,a.end());return\
    \ b;}\nint main(int argc,char**argv){\n    if(argc!=2)return 1;\n    std::string\
    \ slug=argv[1];int n,m,k,t;\n    if(slug==\"CF2203F\"){std::cin>>n;print(binary_search_hit_counts_after_one_swap(n));}\n\
    \    else if(slug==\"CF2146F\"){std::cin>>t;while(t--){std::cin>>n>>m;std::vector<std::array<int,3>>\
    \ c(m);for(auto&[k,l,r]:c)std::cin>>k>>l>>r;std::cout<<count_prefix_bubble_round_constraints(n,c)<<'\\\
    n';}}\n    else if(slug==\"CF1343F\"){std::cin>>t;while(t--){std::cin>>n;std::vector<V>\
    \ a(n-1);for(auto& x:a){std::cin>>k;x=read(k,1);}auto r=permutation_from_unordered_ending_segments(n,a);assert(r);detail::permutation(*r);V\
    \ pos(n);for(int i=0;i<n;++i)pos[(*r)[i]]=i;std::set<int> ends;for(auto&x:a){int\
    \ l=n,h=-1;for(int v:x){l=std::min(l,pos[v]);h=std::max(h,pos[v]);}assert(h-l+1==int(x.size())&&ends.insert(h).second);}std::cout<<\"\
    YES\\n\";}}\n    else if(slug==\"CF2192E\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n),b=read(n);auto r=equal_multisets_by_column_swaps(a,b);if(!r)std::cout<<\"\
    NO\\n\";else{std::set<int> s;for(int i:*r){assert(s.insert(i).second);std::swap(a[i],b[i]);}std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());assert(a==b);std::cout<<\"\
    YES\\n\";}}}\n    else if(slug==\"ARC125C\"){std::cin>>n>>k;print(lex_min_permutation_with_fixed_lis(n,read(k,1)),1);}\n\
    \    else if(slug==\"AGC014F\"){std::cin>>n;std::cout<<prefix_records_to_tail_sort_rounds(read(n,1));}\n\
    \    else if(slug==\"ARC194B\"){std::cin>>n;auto a=read(n,1);std::vector<std::uint32_t>c(n-1);std::iota(c.begin(),c.end(),1U);std::cout<<minimum_increasing_edge_price_adjacent_sort(a,c);}\n\
    \    else if(slug==\"AGC074B\"||slug==\"ARC203B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n),b=read(n);bool equal=slug==\"AGC074B\";auto r=equal?equal_length_equal_sum_binary_swap_plan(a,b):equal_sum_variable_length_binary_swap_plan(a,b);if(r){assert(!equal||r->size()<=a.size()/2);for(auto\
    \ q:*r){assert(!equal||q[1]-q[0]==q[3]-q[2]);a=blocks(a,q);}assert(a==b);}std::cout<<(r?\"\
    Yes\":\"No\")<<'\\n';}}\n    else if(slug==\"CF501D\"){std::cin>>n;auto a=read(n),b=read(n);print(add_lexicographic_permutation_ranks(a,b));}\n\
    \    else if(slug==\"CF540E\"){std::cin>>n;std::vector<std::pair<U,U>> s(n);for(auto&[a,b]:s)std::cin>>a>>b;std::cout<<infinite_identity_swap_inversions(s);}\n\
    \    else if(slug==\"CF396D\"){std::cin>>n;std::cout<<sum_inversions_of_lexicographic_prefix(read(n,1));}\n\
    \    else if(slug==\"CF873D\"){std::cin>>n>>k;auto p=permutation_with_early_stop_mergesort_calls(n,k);if(!p)std::cout<<\"\
    NO\";else{detail::permutation(*p);auto go=[&](auto&& self,int l,int r)->int{if(std::is_sorted(p->begin()+l,p->begin()+r))return\
    \ 1;int m=(l+r)/2;int x=1+self(self,l,m)+self(self,m,r);std::inplace_merge(p->begin()+l,p->begin()+m,p->begin()+r);return\
    \ x;};assert(go(go,0,n)==k);std::cout<<\"YES\";}}\n    else if(slug==\"CF864D\"\
    ){std::cin>>n;auto r=minimum_replacements_lex_min_permutation(read(n,1));std::cout<<r.replacements<<'\\\
    n';print(r.permutation,1);}\n    else if(slug==\"CF847B\"){std::cin>>n;for(auto&\
    \ a:extract_repeated_prefix_record_piles(read(n)))print(a);}\n    else if(slug==\"\
    CF715E\"){std::cin>>n;auto a=read(n,1),b=read(n,1);print(count_partial_permutation_pairs_by_swap_distance(a,b));}\n\
    \    else if(slug==\"CF553B\"){U k;std::cin>>n>>k;auto r=kth_self_cycle_flattened_permutation(n,k);assert(r);print(*r,1);}\n\
    \    else if(slug==\"CF441D\"){std::cin>>n;auto p=read(n,1);std::cin>>m;auto r=lex_min_swap_plan_for_exact_sort_distance(p,m);std::cout<<r.size()<<'\\\
    n';for(auto[i,j]:r)std::cout<<i+1<<' '<<j+1<<' ';}\n    else if(slug==\"CF425A\"\
    ){std::cin>>n>>k;std::cout<<maximum_subarray_sum_after_bounded_arbitrary_swaps(read(n),k);}\n\
    \    else if(slug==\"CF361B\"){std::cin>>n>>k;auto p=permutation_with_exact_gcd_aligned_count(n,k);if(!p)std::cout<<\"\
    NO\";else{detail::permutation(*p);int x=0;for(int i=0;i<n;++i)x+=std::gcd(i+1,(*p)[i]+1)>1;assert(x==k);std::cout<<\"\
    YES\";}}\n    else if(slug==\"CF351E\"){std::cin>>n;auto r=minimum_signed_inversions_with_equal_magnitudes(read(n));assert(eez::daily::inversion_count(r.signed_values)==r.inversions);std::cout<<r.inversions;}\n\
    \    else if(slug==\"CF285E\"){std::cin>>n>>k;std::cout<<count_unit_displacement_permutations(n)[k];}\n\
    \    else if(slug==\"CF220E\"){U k;std::cin>>n>>k;std::cout<<count_middle_excisions_under_inversion_budget(read(n),k);}\n\
    \    else if(slug==\"CF67B\"){std::cin>>n>>k;auto r=lex_min_permutation_from_gap_predecessor_counts(read(n),k);assert(r);print(*r,1);}\n\
    \    else if(slug==\"CF909F\"){std::cin>>n;auto r=construct_and_constrained_derangements(n);for(bool\
    \ type:{false,true}){auto p=type?r.nonzero:r.zero;if(!p){std::cout<<\"NO\\n\"\
    ;continue;}V a=*p;for(int&x:a)--x;detail::permutation(a);for(int i=1;i<=n;++i)assert((*p)[i-1]!=i&&bool((*p)[i-1]&i)==type);std::cout<<\"\
    YES\\n\";}}\n    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationSearchAndRankCounts.hpp
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationExactReordering.hpp
  - daily/graph/EulerTrailCover.hpp
  - daily/algorithm/PermutationSwapCostProfiles.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_11_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_11_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_11_samples.cpp
- /library/tests/sequence_perm2_11_samples.cpp.html
title: tests/sequence_perm2_11_samples.cpp
---
