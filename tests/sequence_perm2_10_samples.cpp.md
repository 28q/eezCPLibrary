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
    path: daily/algorithm/PermutationConstructsAndGames.hpp
    title: "\u30D4\u30DC\u30C3\u30C8\u4EA4\u63DB\u30FB\u6761\u4EF6\u4ED8\u304D\u69CB\
      \u6210\u30FB\u5BFE\u6226\u30B2\u30FC\u30E0"
  - icon: ':warning:'
    path: daily/algorithm/PermutationInsertionCounting.hpp
    title: "\u633F\u5165\u64CD\u4F5C\u30FB\u90E8\u5206\u8EE2\u5012\u8868\u30FB\u7F6E\
      \u63DB\u7D71\u8A08\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationInversionCodeIndex.hpp
    title: "\u52D5\u7684\u8EE2\u5012\u8868\u5FA9\u5143\u30FB\u5024\u57DF\u533A\u9593\
      \u30FB\u8EE2\u5012\u8FBA\u4EA4\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRankPlacement.hpp
    title: "\u5358\u4E00\u30B5\u30A4\u30AF\u30EB\u5272\u5F53\u30FB\u5C0F\u898F\u6A21\
      \u9806\u4F4D\u5DEE\u5206\u914D\u7F6E"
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
    \ daily/algorithm/PermutationInsertionCounting.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationInsertionCounting.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationInversionCodeIndex.hpp\"\n#include \"../daily/algorithm/PermutationConstructsAndGames.hpp\"\
    \n#include \"../daily/algorithm/PermutationRankPlacement.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <string>\nusing namespace eez::daily::arrangement;\n\
    using V=std::vector<int>;using U=std::uint64_t;\nstatic V read(int n,int shift=0){V\
    \ a(n);for(int& x:a){std::cin>>x;x-=shift;}return a;}\ntemplate<class T>static\
    \ void print(const std::vector<T>& a,int shift=0){for(auto x:a)std::cout<<x+shift<<'\
    \ ';std::cout<<'\\n';}\nstatic V pivot(V a,int i){V p(a.begin()+i+1,a.end());p.push_back(a[i]);p.insert(p.end(),a.begin(),a.begin()+i);return\
    \ p;}\nint main(int argc,char**argv){\n    if(argc!=2)return 1;\n    std::string\
    \ slug=argv[1];int n,m,k,t;\n    if(slug==\"CF2039E\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<inversion_count_insertion_profile(n)[n]<<'\\\
    n';}}\n    else if(slug==\"CF1882E1\"){std::cin>>n>>m;auto a=read(n,1),b=read(m,1);auto\
    \ r=synchronous_pivot_block_swap_sort(a,b);if(!r)std::cout<<\"NO\";else{assert(r->size()<=10000);for(auto[i,j]:*r){assert(i>=0&&i<n&&j>=0&&j<m);a=pivot(a,i);b=pivot(b,j);}assert(std::is_sorted(a.begin(),a.end())&&std::is_sorted(b.begin(),b.end()));std::cout<<\"\
    YES\";}}\n    else if(slug==\"CF1677D\"){std::cin>>t;while(t--){std::cin>>n>>k;std::cout<<count_bubble_preimages_from_partial_inversion_code(read(n),k)<<'\\\
    n';}}\n    else if(slug==\"CF1540D\"){std::cin>>n;OnlineInversionCodePermutation\
    \ q(read(n));std::cin>>t;while(t--){int i;std::cin>>k>>i;if(k==1){int x;std::cin>>x;q.set(i-1,x);}else\
    \ std::cout<<q.at(i-1)+1<<'\\n';}}\n    else if(slug==\"CF1909F1\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_diagonal_prefix_square_overlaps(read(n))<<'\\\
    n';}}\n    else if(slug==\"CF1175F\"){std::cin>>n;std::cout<<count_standard_permutation_subarrays(read(n));}\n\
    \    else if(slug==\"CF1156E\"){std::cin>>n;std::cout<<count_endpoint_sum_maximum_segments(read(n,1));}\n\
    \    else if(slug==\"CF2056B\"){std::cin>>t;while(t--){std::cin>>n;std::vector<std::vector<char>>\
    \ a(n,std::vector<char>(n));for(auto& row:a){std::string s;std::cin>>s;for(int\
    \ j=0;j<n;++j)row[j]=s[j]-'0';}auto r=permutation_from_complete_pair_order(a);assert(r);print(*r,1);}}\n\
    \    else if(slug==\"CF1772E\"){std::cin>>t;while(t--){std::cin>>n;auto r=ascending_descending_unlock_game(read(n,1));std::cout<<(r==UnlockSortGameOutcome::ascending?\"\
    First\":r==UnlockSortGameOutcome::descending?\"Second\":\"Tie\")<<'\\n';}}\n \
    \   else if(slug==\"CF1733C\"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);auto\
    \ r=parity_pair_copy_sort_plan(a);assert(r.size()<=a.size());for(auto[i,j]:r){assert(i>=0&&i<j&&j<n);if((a[i]+a[j])&1)a[j]=a[i];else\
    \ a[i]=a[j];}assert(std::is_sorted(a.begin(),a.end()));std::cout<<\"YES\\n\";}}\n\
    \    else if(slug==\"CF2171E\"){std::cin>>t;while(t--){std::cin>>n;auto a=permutation_with_few_coprime_triples(n);detail::permutation(a);int\
    \ z=0;for(int i=2;i<n;++i){int x=a[i]+1,y=a[i-1]+1,w=a[i-2]+1;z+=std::gcd(x,y)==1&&std::gcd(x,w)==1&&std::gcd(y,w)==1;}assert(z<=6);std::cout<<\"\
    YES\\n\";}}\n    else if(slug==\"CF911E\"){std::cin>>n>>k;auto r=lex_max_stack_sortable_completion(n,read(k,1));if(r)print(*r,1);else\
    \ std::cout<<-1;}\n    else if(slug==\"CF1375E\"){std::cin>>n;auto a=read(n);auto\
    \ r=sort_by_all_original_inversion_swaps(a);std::set<Swap> e;for(int i=0;i<n;++i)for(int\
    \ j=i+1;j<n;++j)if(a[i]>a[j])e.emplace(i,j);for(auto x:r){assert(e.erase(x)==1);std::swap(a[x.first],a[x.second]);}assert(e.empty()&&std::is_sorted(a.begin(),a.end()));std::cout<<r.size();}\n\
    \    else if(slug==\"CF1089I\"){unsigned p;std::cin>>t>>p;auto a=read(t);auto\
    \ r=simple_interval_free_permutation_counts(*std::max_element(a.begin(),a.end()),p);for(int\
    \ x:a)std::cout<<r[x]<<'\\n';}\n    else if(slug==\"CF932C\"){std::cin>>n>>m>>k;auto\
    \ p=permutation_cycles_of_two_lengths(n,m,k);if(!p)std::cout<<\"NO\";else{detail::permutation(*p);V\
    \ seen(n);for(int i=0;i<n;++i)if(!seen[i]){int len=0;for(int j=i;!seen[j];j=(*p)[j]){seen[j]=1;++len;}assert(len==m||len==k);}std::cout<<\"\
    YES\";}}\n    else if(slug==\"CF2035C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ r=maximize_alternating_and_or_fold(n);auto p=r.permutation;for(int& x:p)--x;detail::permutation(p);int\
    \ x=0;for(int i=0;i<n;++i){if(i&1)x|=p[i]+1;else x&=p[i]+1;}assert(x==r.value);std::cout<<x<<'\\\
    n';}}\n    else if(slug==\"CF1692G\"){std::cin>>t;while(t--){std::cin>>n>>k;std::cout<<geometric_increasing_window_counts(read(n))[k]<<'\\\
    n';}}\n    else if(slug==\"CF1163E\"){std::cin>>n;std::vector<unsigned>a(n);for(auto&x:a)std::cin>>x;auto\
    \ p=longest_allowed_xor_gray_permutation(a);std::set<unsigned>s(p.begin(),p.end()),allowed(a.begin(),a.end());assert(s.size()==p.size()&&*s.rbegin()==p.size()-1);for(std::size_t\
    \ i=1;i<p.size();++i)assert(allowed.count(p[i-1]^p[i]));std::cout<<std::countr_zero(unsigned(p.size()));}\n\
    \    else if(slug==\"ARC181A\"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto\
    \ r=minimum_excluded_pivot_sort_plan(p);for(int k:r){std::sort(p.begin(),p.begin()+k);std::sort(p.begin()+k+1,p.end());}assert(std::is_sorted(p.begin(),p.end()));std::cout<<r.size()<<'\\\
    n';}}\n    else if(slug==\"ARC220B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n),b=read(n);auto r=maximize_forced_forward_swap_matches(a,b);assert(r.partner.size()==std::size_t(n-1));for(int\
    \ i=0;i<n-1;++i){int j=r.partner[i];assert(j>i&&j<n);std::swap(a[i],a[j]);}int\
    \ z=0;for(int i=0;i<n;++i)z+=a[i]==b[i];assert(z==r.matches);std::cout<<z<<'\\\
    n';}}\n    else if(slug==\"ABC431F\"){std::cin>>n>>k;std::cout<<count_bounded_adjacent_drop_rearrangements(read(n),k);}\n\
    \    else if(slug==\"ABC352F\"){std::cin>>n>>m;std::vector<std::array<int,3>>\
    \ c(m);for(auto&[a,b,d]:c){std::cin>>a>>b>>d;--a;--b;}auto r=possible_ranks_from_differences(n,c);assert(r);for(unsigned\
    \ x:*r)std::cout<<(std::has_single_bit(x)?std::countr_zero(x)+1:-1)<<' ';}\n \
    \   else if(slug==\"ABC330G\"){std::cin>>n;auto a=read(n);for(int&x:a)if(x!=-1)--x;std::cout<<sum_squared_inversions_over_partial_completions(a);}\n\
    \    else if(slug==\"AGC019E\"){std::string a,b;std::cin>>a>>b;std::cout<<count_ordered_one_position_swap_matchings(a,b);}\n\
    \    else if(slug==\"ABC261F\"){std::cin>>n;auto c=read(n),a=read(n);std::cout<<minimum_different_color_adjacent_sort_cost(a,c);}\n\
    \    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationInsertionCounting.hpp
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationInversionCodeIndex.hpp
  - daily/algorithm/PermutationConstructsAndGames.hpp
  - daily/algorithm/PermutationRankPlacement.hpp
  - daily/graph/EulerTrailCover.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_10_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_10_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_10_samples.cpp
- /library/tests/sequence_perm2_10_samples.cpp.html
title: tests/sequence_perm2_10_samples.cpp
---
