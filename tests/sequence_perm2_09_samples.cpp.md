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
    path: daily/algorithm/PermutationImplicitOrderQueries.hpp
    title: "\u6697\u9ED9\u8F9E\u66F8\u9806\u30FB\u6DFB\u5B57XOR\u66F4\u65B0\u30FB\u96A3\
      \u63A5\u5DEE\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationTwoTrackProcesses.hpp
    title: "\u540C\u6642\u30E9\u30D9\u30EB\u78BA\u5B9A\u30FB\u4E8C\u5217\u5206\u5272\
      \u30FB\u7F6E\u63DB\u30B2\u30FC\u30E0"
  - icon: ':warning:'
    path: daily/algorithm/PermutationValueSortingObjectives.hpp
    title: "\u533A\u9593\u30BD\u30FC\u30C8\u8CBB\u7528\u30FB\u7247\u5074\u53CD\u5C04\
      \u30FB\u6574\u6570\u52A0\u6E1B\u7B97\u306B\u3088\u308B\u6574\u5217"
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
    \ daily/algorithm/PermutationOrderExpectation.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationOrderExpectation.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationTwoTrackProcesses.hpp\"\n#include \"../daily/algorithm/PermutationImplicitOrderQueries.hpp\"\
    \n#include \"../daily/algorithm/PermutationValueSortingObjectives.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <string>\nusing namespace eez::daily::arrangement;\n\
    using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;\nstatic V\
    \ read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return a;}\n\
    template<class T>static void print(const std::vector<T>& a,int shift=0){for(auto\
    \ x:a)std::cout<<x+shift<<' ';std::cout<<'\\n';}\nint main(int argc,char**argv){\n\
    \    if(argc!=2)return 1;\n    std::string slug=argv[1];int n,m,k,t;\n    if(slug==\"\
    ARC213D\"){std::cin>>n>>k;print(sum_min_signed_inversions_by_fixed_label(n,k-1));}\n\
    \    else if(slug==\"CF1211E\"){std::cin>>n;auto a=read(n);auto r=longest_initial_label_double_permutation(a);V\
    \ x,y;for(int i=0;i<n;++i){if(r.color[i]==1)x.push_back(a[i]);if(r.color[i]==2)y.push_back(a[i]);if(!r.color[i])assert(a[i]>r.length);}assert(x==y);std::sort(x.begin(),x.end());for(int\
    \ i=0;i<r.length;++i)assert(x[i]==i+1);assert(int(x.size())==r.length);std::cout<<2*r.length;}\n\
    \    else if(slug==\"CF1860C\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<lucky_misere_left_smaller_positions(read(n,1)).size()<<'\\\
    n';}}\n    else if(slug==\"CF1783F\"){std::cin>>n;auto a=read(n,1),b=read(n,1);auto\
    \ r=minimum_synchronous_two_permutation_fixes(a,b);for(int i:r){std::iter_swap(a.begin()+i,std::find(a.begin(),a.end(),i));std::iter_swap(b.begin()+i,std::find(b.begin(),b.end(),i));}assert(std::is_sorted(a.begin(),a.end())&&std::is_sorted(b.begin(),b.end()));std::cout<<r.size();}\n\
    \    else if(slug==\"CF1698E\"){std::cin>>t;while(t--){std::cin>>n>>k;auto a=read(n,1),b=read(n);for(int&\
    \ x:b)if(x!=-1)--x;std::cout<<count_expiring_label_swap_targets(a,b,k)<<'\\n';}}\n\
    \    else if(slug==\"CF1473C\"){std::cin>>t;while(t--){std::cin>>n>>k;print(lex_max_mountain_relabel(n,k),1);}}\n\
    \    else if(slug==\"CF1481E\"){std::cin>>n;std::cout<<min_single_tail_moves_to_color_blocks(read(n));}\n\
    \    else if(slug==\"CF1443E\"){std::cin>>n>>t;LexPermutationAdvanceRangeSum q(n);while(t--){std::cin>>k;if(k==1){int\
    \ l,r;std::cin>>l>>r;std::cout<<q.sum(l-1,r)+r-l+1<<'\\n';}else{U x;std::cin>>x;q.advance(x);}}}\n\
    \    else if(slug==\"CF1401F\"){std::cin>>n>>t;XorIndexRangeSum q(read(1<<n));while(t--){std::cin>>k;if(k==1){int\
    \ i,x;std::cin>>i>>x;q.set(i-1,x);}else if(k==2){std::cin>>m;q.reverse_blocks(m);}else\
    \ if(k==3){std::cin>>m;q.swap_halves(m);}else{int l,r;std::cin>>l>>r;std::cout<<q.sum(l-1,r)<<'\\\
    n';}}}\n    else if(slug==\"CF2222D\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n),p=maximum_prefix_difference_weighted_inversion_permutation(a);detail::permutation(p);I\
    \ score=0;for(int i=0;i<n;++i){I w=0;for(int j=i+1;j<n;++j){w+=a[j-1];if(p[i]>p[j])score+=w;}}std::cout<<score<<'\\\
    n';}}\n    else if(slug==\"CF1946E\"){std::cin>>t;while(t--){std::cin>>n>>m>>k;auto\
    \ a=read(m,1),b=read(k,1);std::cout<<count_permutations_with_record_position_lists(n,a,b)<<'\\\
    n';}}\n    else if(slug==\"CF1927E\"){std::cin>>t;while(t--){std::cin>>n>>k;auto\
    \ p=even_window_balanced_permutation(n,k);detail::permutation(p);I s=std::accumulate(p.begin(),p.begin()+k,I(0)),lo=s,hi=s;for(int\
    \ i=k;i<n;++i){s+=p[i]-p[i-k];lo=std::min(lo,s);hi=std::max(hi,s);}assert(hi-lo<=1);std::cout<<\"\
    YES\\n\";}}\n    else if(slug==\"CF1827B1\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<sum_all_subarray_span_sort_costs(read(n))<<'\\\
    n';}}\n    else if(slug==\"CF2206H\"){std::cin>>n;std::cout<<minimum_positive_reflection_sort_tail(read(n));}\n\
    \    else if(slug==\"CF2200G\"){std::cin>>t;while(t--){I x;std::cin>>n>>x;std::vector<std::pair<char,I>>\
    \ a(n);for(auto&[op,y]:a){std::string s;std::cin>>s;op=s[0];y=std::stoll(s.substr(1));}std::cout<<expected_uniform_affine_operation_order(x,a)<<'\\\
    n';}}\n    else if(slug==\"CF1339B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n),p=arrange_nondecreasing_neighbor_gaps(a);I last=0;for(int i=1;i<n;++i){I\
    \ d=std::abs(I(p[i])-p[i-1]);assert(d>=last);last=d;}std::sort(a.begin(),a.end());std::sort(p.begin(),p.end());assert(a==p);std::cout<<\"\
    YES\\n\";}}\n    else if(slug==\"CF1926E\"){std::cin>>t;while(t--){U a,b;std::cin>>a>>b;std::cout<<kth_label_by_two_adic_order(a,b)<<'\\\
    n';}}\n    else if(slug==\"CF1033C\"){std::cin>>n;for(char x:permutation_value_multiple_jump_wins(read(n,1)))std::cout<<(x?'A':'B');}\n\
    \    else if(slug==\"CF1968D\"){std::cin>>t;while(t--){int b,s;U turns;std::cin>>n>>turns>>b>>s;auto\
    \ p=read(n,1),a=read(n);auto x=maximum_stay_or_cycle_reward(p,a,b-1,turns).score,y=maximum_stay_or_cycle_reward(p,a,s-1,turns).score;std::cout<<(x==y?\"\
    Draw\":x>y?\"Bodya\":\"Sasha\")<<'\\n';}}\n    else if(slug==\"CF1859C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ r=maximize_dot_product_minus_maximum_term(n);detail::permutation(r.permutation);std::cout<<r.score<<'\\\
    n';}}\n    else if(slug==\"CF1866C\"){std::cin>>n;std::vector<std::vector<std::pair<int,int>>>\
    \ e(n);for(auto& a:e){std::cin>>m;a.resize(m);for(auto&[v,w]:a){std::cin>>v>>w;--v;}}std::cout<<unfolded_dag_binary_inversions(e)[0].inversions;}\n\
    \    else if(slug==\"CF1635C\"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n);auto\
    \ r=rightward_difference_sort_plan(a);if(!r)std::cout<<\"NO\\n\";else{assert(r->size()<=a.size());std::vector<I>x(a.begin(),a.end());for(auto[i,j,k]:*r){assert(i<j&&j<k);x[i]=x[j]-x[k];}assert(std::is_sorted(x.begin(),x.end()));std::cout<<\"\
    YES\\n\";}}}\n    else if(slug==\"CF1861D\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<min_segment_integer_multiplications_to_strict_order(read(n))<<'\\\
    n';}}\n    else if(slug==\"CF1809D\"){std::cin>>t;while(t--){std::string s;std::cin>>s;V\
    \ a;for(char c:s)a.push_back(c-'0');std::cout<<minimum_binary_sort_swap_or_delete_cost(a)<<'\\\
    n';}}\n    else if(slug==\"CF1747C\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<(first_decrement_and_swap_wins(read(n))?\"\
    Alice\":\"Bob\")<<'\\n';}}\n    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationTwoTrackProcesses.hpp
  - daily/algorithm/PermutationImplicitOrderQueries.hpp
  - daily/algorithm/PermutationValueSortingObjectives.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_09_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_09_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_09_samples.cpp
- /library/tests/sequence_perm2_09_samples.cpp.html
title: tests/sequence_perm2_09_samples.cpp
---
