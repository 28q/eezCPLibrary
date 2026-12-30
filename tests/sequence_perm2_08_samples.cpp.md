---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdditionalReconstructions.hpp
    title: "\u30DA\u30A2\u6975\u5024\u30FB\u5206\u5272\u5C65\u6B74\u30FB\u5FAA\u74B0\
      \u7A93\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdditionalStatistics.hpp
    title: "\u7F6E\u63DB\u5408\u6210\u5217\u30FB\u90E8\u5206\u5217\u30FB\u7A93\u306E\
      \u6570\u3048\u4E0A\u3052\u7D71\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstrainedSortingCosts.hpp
    title: "\u96A3\u63A5\u30DE\u30FC\u30AB\u30FC\u4ED8\u304D\u518D\u633F\u5165\u30FB\
      \u4E8C\u7FA4\u306E\u5024\u5206\u96E2\u30FB\u533A\u9593\u30BD\u30FC\u30C8\u8CBB\
      \u7528"
  - icon: ':warning:'
    path: daily/algorithm/PermutationExtendedProcesses.hpp
    title: "\u56FA\u5B9A\u4F4D\u7F6E\u5FAA\u74B0\u30FB\u5168\u65B9\u5411\u30D0\u30D6\
      \u30EB\u30FB\u30E9\u30D9\u30EB\u79FB\u52D5"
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
    \ daily/algorithm/PermutationExtendedProcesses.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationExtendedProcesses.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationAdditionalReconstructions.hpp\"\n#include \"\
    ../daily/algorithm/PermutationConstrainedSortingCosts.hpp\"\n#include \"../daily/algorithm/PermutationAdditionalStatistics.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <set>\n#include <string>\n\
    using namespace eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;using\
    \ I=std::int64_t;\nstatic V read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return\
    \ a;}\ntemplate<class T>static void print(const std::vector<T>& a,int shift=0){for(auto\
    \ x:a)std::cout<<x+shift<<' ';std::cout<<'\\n';}\nstatic int count_inv_windows(const\
    \ V& p){int n=int(p.size()),sum=0;for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)sum+=!std::is_sorted(p.begin()+l,p.begin()+r+1);return\
    \ sum;}\nint main(int argc,char**argv){\n    if(argc!=2)return 1;\n    std::string\
    \ slug=argv[1];int n,m,k,t;\n    if(slug==\"CF1917D\"){std::cin>>t;while(t--){std::cin>>n>>m;auto\
    \ p=read(n),q=read(m);std::cout<<inversion_count_dyadic_product_permutations(p,q)<<'\\\
    n';}}\n    else if(slug==\"CF1896E\"){std::cin>>t;while(t--){std::cin>>n;print(fixation_times_after_unfixed_rotations(read(n,1)));}}\n\
    \    else if(slug==\"CF1839D\"){std::cin>>t;while(t--){std::cin>>n;print(minimum_marker_guarded_relocation_counts(read(n,1)));}}\n\
    \    else if(slug==\"CF1295E\"){std::cin>>n;auto p=read(n,1);std::vector<std::uint32_t>w(n);for(auto&x:w)std::cin>>x;auto\
    \ r=minimum_weighted_permutation_separation(p,w);U cost=0;for(int i=0;i<n;++i)if((i<r.cut)!=(p[i]<r.small_labels))cost+=w[i];assert(cost==r.cost);std::cout<<cost;}\n\
    \    else if(slug==\"CF1315C\"||slug==\"CF1759G\"){std::cin>>t;while(t--){std::cin>>n;if(slug==\"\
    CF1759G\")n/=2;auto a=read(n,1);auto p=least_permutation_from_disjoint_pair_extrema(a,slug==\"\
    CF1315C\");if(p){detail::permutation(*p);for(int i=0;i<n;++i)assert((slug==\"\
    CF1315C\"?std::min((*p)[2*i],(*p)[2*i+1]):std::max((*p)[2*i],(*p)[2*i+1]))==a[i]);print(*p,1);}else\
    \ std::cout<<-1<<'\\n';}}\n    else if(slug==\"CF1352G\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=permutation_with_neighbor_gaps_two_to_four(n);if(p){detail::permutation(*p);for(int\
    \ i=1;i<n;++i){int d=std::abs((*p)[i]-(*p)[i-1]);assert(2<=d&&d<=4);}}std::cout<<(p?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF1330B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ r=split_into_two_standard_permutations(read(n,1));std::cout<<r.size()<<'\\n';for(int\
    \ x:r)std::cout<<x<<' '<<n-x<<'\\n';}}\n    else if(slug==\"CF1738D\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ b=read(n);auto r=permutation_from_last_opposite_pointers(b);assert(r);auto p=r->permutation;for(int&\
    \ x:p)--x;detail::permutation(p);int l=0,h=n+1;for(int x:r->permutation)if(x<=r->threshold){assert(b[x-1]==h);l=x;}else{assert(b[x-1]==l);h=x;}std::cout<<\"\
    YES\\n\";}}\n    else if(slug==\"CF1091D\"){std::cin>>n;std::cout<<count_full_sum_windows_in_lex_concatenation(n);}\n\
    \    else if(slug==\"CF2041M\"){std::cin>>n;auto a=read(n);auto r=minimum_quadratic_prefix_suffix_sort(a);auto\
    \ pref=[&](){std::sort(a.begin(),a.begin()+r.prefix_length);};auto suff=[&](){std::sort(a.end()-r.suffix_length,a.end());};if(r.prefix_first){pref();suff();}else{suff();pref();}assert(std::is_sorted(a.begin(),a.end()));std::cout<<r.cost;}\n\
    \    else if(slug==\"CF2145D\"){std::cin>>t;while(t--){std::cin>>n>>k;auto p=permutation_with_inverted_subarray_count(n,k);if(p){detail::permutation(*p);assert(count_inv_windows(*p)==k);}std::cout<<(p?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF2124F1\"){std::cin>>t;while(t--){std::cin>>n>>m;std::vector<Swap>\
    \ bad(m);for(auto&[i,x]:bad){std::cin>>i>>x;--i;}std::cout<<count_forbidden_cyclic_block_concatenations(n,bad)<<'\\\
    n';}}\n    else if(slug==\"CF1986G1\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_permutation_index_product_divisibility_pairs(read(n,1))<<'\\\
    n';}}\n    else if(slug==\"CF1976E\"){std::cin>>n>>m;auto l=read(m,1),r=read(m,1);std::vector<Swap>\
    \ s;for(int i=0;i<m;++i)s.emplace_back(l[i],r[i]);std::cout<<count_permutations_from_split_maxima_history(n,s);}\n\
    \    else if(slug==\"CF1973E\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_value_sum_ranges_allowing_sort(read(n,1))<<'\\\
    n';}}\n    else if(slug==\"CF2064E\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=read(n,1),color=read(n);std::cout<<count_colored_gravity_preimages(p,color)<<'\\\
    n';}}\n    else if(slug==\"CF1716E\"){std::cin>>n;GlobalXorSwapMaxSubarray q(read(1<<n));std::cin>>m;while(m--){std::cin>>k;std::cout<<q.flip(k)<<'\\\
    n';}}\n    else if(slug==\"CF1223D\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n);auto p=minimum_whole_label_end_sort_plan(a);for(auto [x,front]:p){V\
    \ same,other;for(int v:a)(v==x?same:other).push_back(v);if(front){same.insert(same.end(),other.begin(),other.end());a=std::move(same);}else{other.insert(other.end(),same.begin(),same.end());a=std::move(other);}}assert(std::is_sorted(a.begin(),a.end()));std::cout<<p.size()<<'\\\
    n';}}\n    else if(slug==\"CF1622D\"){std::cin>>n>>k;std::string s;std::cin>>s;V\
    \ a;for(char c:s)a.push_back(c-'0');std::cout<<count_binary_shuffle_exactly_k_ones(a,k);}\n\
    \    else if(slug==\"CF2259F\"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);std::string\
    \ s;std::cin>>s;print(binary_inversions_after_bubble_sweeps(a,s));}}\n    else\
    \ if(slug==\"CF2190A\"){std::cin>>t;while(t--){std::cin>>n;std::string s;std::cin>>s;V\
    \ a;for(char c:s)a.push_back(c-'0');auto r=binary_descending_subsequence_sort_game(a);if(r){V\
    \ b;for(int i:*r)b.push_back(a[i]);assert(std::is_sorted(b.rbegin(),b.rend()));std::reverse(b.begin(),b.end());for(int\
    \ i=0;i<int(r->size());++i)a[(*r)[i]]=b[i];assert(std::is_sorted(a.begin(),a.end()));}std::cout<<(r?\"\
    Alice\":\"Bob\")<<'\\n';}}\n    else if(slug==\"CF2143D1\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_two_monotone_rail_subsequences(read(n))<<'\\\
    n';}}\n    else if(slug==\"CF1861E\"){std::cin>>n>>k;std::cout<<sum_disjoint_permutation_window_packing(n,k);}\n\
    \    else if(slug==\"CF1542E1\"){unsigned mod;std::cin>>n>>mod;std::cout<<count_abnormal_permutation_pairs(n,mod);}\n\
    \    else if(slug==\"CF1284C\"){unsigned mod;std::cin>>n>>mod;std::cout<<sum_framed_segments_over_permutations(n,mod);}\n\
    \    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationExtendedProcesses.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationAdditionalReconstructions.hpp
  - daily/algorithm/PermutationConstrainedSortingCosts.hpp
  - daily/algorithm/PermutationAdditionalStatistics.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_08_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_08_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_08_samples.cpp
- /library/tests/sequence_perm2_08_samples.cpp.html
title: tests/sequence_perm2_08_samples.cpp
---
