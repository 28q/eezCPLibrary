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
    path: daily/algorithm/PermutationAdversarialPaths.hpp
    title: "\u6642\u7CFB\u5217\u7F6E\u63DB\u306E\u5831\u916C\u6700\u5927\u5316\u30FB\
      GCD\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FBLIS\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstrainedConstructs.hpp
    title: "\u6307\u5B9A\u6761\u4EF6\u304B\u3089\u306E\u7F6E\u63DB\u69CB\u6210\u30FB\
      \u5C40\u6240\u4EA4\u63DB\u8A08\u753B"
  - icon: ':warning:'
    path: daily/algorithm/PermutationInversionProfiles.hpp
    title: "\u8EE2\u5012\u6570\u5206\u5E03\u30FB\u5236\u7D04\u4ED8\u304D\u6BD4\u8F03\
      \u4EA4\u63DB\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrbitCounting.hpp
    title: "\u5C40\u6240\u4EA4\u63DB\u306B\u3088\u308B\u5230\u9054\u7D50\u679C\u3068\
      \u9806\u5217\u7D71\u8A08\u306E\u500B\u6570"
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
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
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
    \ daily/algorithm/PermutationInversionProfiles.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationInversionProfiles.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationConstrainedConstructs.hpp\"\n#include \"../daily/algorithm/PermutationOrbitCounting.hpp\"\
    \n#include \"../daily/algorithm/PermutationAdversarialPaths.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <string>\nusing namespace eez::daily::arrangement;\n\
    using V=std::vector<int>;using U=std::uint64_t;using I=std::int64_t;\nstatic V\
    \ read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return a;}\n\
    template<class T>static void print(const std::vector<T>& a,int shift=0){for(auto\
    \ x:a)std::cout<<x+shift<<' ';std::cout<<'\\n';}\nint main(int argc,char**argv){\n\
    \    if(argc!=2)return 1;\n    std::string slug=argv[1];int n,m,k,t;\n    if(slug==\"\
    ABC396F\"){std::cin>>n>>m;print(inversion_profile_by_value_shifts(read(n),m));}\n\
    \    else if(slug==\"AGC038B\"){std::cin>>n>>k;std::cout<<count_distinct_fixed_window_sorts(read(n),k);}\n\
    \    else if(slug==\"AGC030D\"){std::cin>>n>>m;auto a=read(n);std::vector<Swap>\
    \ q(m);for(auto&[i,j]:q){std::cin>>i>>j;--i;--j;}std::cout<<summed_inversions_after_optional_swaps(a,q);}\n\
    \    else if(slug==\"AGC023E\"){std::cin>>n;std::cout<<summed_inversions_under_upper_bounds(read(n));}\n\
    \    else if(slug==\"ARC180B\"){std::cin>>n>>k;auto p=read(n,1);auto a=maximum_single_use_distant_inversion_swaps(p,k);std::set<Swap>\
    \ used;for(auto [i,j]:a){assert(j-i>=k&&p[i]>p[j]&&used.insert({i,j}).second);std::swap(p[i],p[j]);}std::cout<<a.size();}\n\
    \    else if(slug==\"ARC178A\"){std::cin>>n>>m;auto p=least_permutation_avoiding_contiguous_low_sets(n,read(m));if(p)print(*p,1);else\
    \ std::cout<<-1;}\n    else if(slug==\"ARC187A\"){std::cin>>n>>k;auto a=read(n);auto\
    \ p=one_sided_add_neighbor_sort(a,k);if(p){std::vector<I> b(a.begin(),a.end());assert(p->count<=500000);\n\
    \        for(auto [i,r]:p->runs){for(U j=0;j<r;++j){I x=b[i];b[i]=b[i+1]+k;b[i+1]=x;}}\n\
    \        assert(std::is_sorted(b.begin(),b.end()));}std::cout<<(p?\"Yes\":\"No\"\
    );}\n    else if(slug==\"ARC223B\"){std::cin>>t;while(t--){std::cin>>n>>k;std::cout<<count_divisible_sum_neighbor_swap_results(read(n),k)<<'\\\
    n';}}\n    else if(slug==\"ARC206B\"){std::cin>>n;auto p=read(n,1),color=read(n);auto\
    \ r=minimum_recolor_cost_for_adjacent_sort(p,color);U c=0;std::map<int,int> last;for(int\
    \ i=0;i<n;++i){int x=r.recolored[i];assert(x>=1&&x<=n);auto it=last.find(x);if(it!=last.end())assert(it->second<p[i]);last[x]=p[i];if(x!=color[i])c+=color[i];}assert(c==r.cost);std::cout<<c;}\n\
    \    else if(slug==\"ARC186B\"){std::cin>>n;auto a=read(n,1);auto r=count_permutations_from_previous_smaller(a);assert(r);detail::permutation(r->permutation);V\
    \ st;for(int i=0;i<n;++i){while(!st.empty()&&r->permutation[st.back()]>r->permutation[i])st.pop_back();assert(a[i]==(st.empty()?-1:st.back()));st.push_back(i);}std::cout<<r->count;}\n\
    \    else if(slug==\"ARC213A\"){std::cin>>n>>m;std::vector<V> target(n);std::vector<std::uint32_t>\
    \ reward(n);for(int i=0;i<n;++i){std::cin>>reward[i];target[i]=read(m,1);}auto\
    \ r=maximum_timed_permutation_rewards(target,reward,m);std::cout<<r.reward;}\n\
    \    else if(slug==\"ABC226F\"){U e;std::cin>>n>>e;std::cout<<sum_permutation_order_powers(n,e);}\n\
    \    else if(slug==\"ABC470F\"){std::cin>>n>>m;std::string s;std::cin>>s;V a(s.begin(),s.end());std::vector<Swap>\
    \ edges(m);for(auto&[i,j]:edges){std::cin>>i>>j;--i;--j;}std::cout<<count_saturated_even_edge_swap_orbit(a,edges);}\n\
    \    else if(slug==\"AGC010E\"){std::cin>>n;print(minimax_coprime_neighbor_swap_order(read(n)));}\n\
    \    else if(slug==\"AGC080C\"){std::cin>>t;while(t--){std::cin>>n;auto p=read(n,1);auto\
    \ r=prefix_extrema_swap_sort(p);if(r){assert(r->size()<=unsigned(n*n));\n    \
    \    for(auto [i,j]:*r){auto good=[&](int x){return p[x]==*std::min_element(p.begin(),p.begin()+x+1)||p[x]==*std::max_element(p.begin(),p.begin()+x+1);};assert(good(i)&&good(j));std::swap(p[i],p[j]);}\n\
    \        assert(std::is_sorted(p.begin(),p.end()));}std::cout<<(r?\"Yes\":\"No\"\
    )<<'\\n';}}\n    else if(slug==\"ARC221C\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<max_increasing_two_deque_transfers(read(n))<<'\\\
    n';}}\n    else if(slug==\"ARC140F\"){std::cin>>n>>m;print(count_neighbor_difference_histogram(n,m));}\n\
    \    else if(slug==\"ARC231E\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<count_odd_inversion_arrays(read(n))<<'\\\
    n';}}\n    else if(slug==\"ABC227E\"){std::string s;std::cin>>s>>k;V a;for(char\
    \ c:s)a.push_back(c=='K'?0:c=='E'?1:2);std::cout<<count_three_label_adjacent_swap_ball(a,k);}\n\
    \    else if(slug==\"ARC171C\"){std::cin>>n;std::vector<Swap> edges(n-1);for(auto&[i,j]:edges){std::cin>>i>>j;--i;--j;}std::cout<<count_single_use_tree_edge_swaps(n,edges);}\n\
    \    else if(slug==\"ARC180E\"){std::cin>>n;print(minimum_lis_cost_with_inversion_thresholds(read(n)));}\n\
    \    else if(slug==\"ARC168C\"){std::cin>>n>>k;std::string s;std::cin>>s;V a;for(char\
    \ c:s)a.push_back(c-'A');std::cout<<count_three_label_arbitrary_swap_ball(a,k);}\n\
    \    else if(slug==\"ARC141C\"){std::cin>>n;auto a=read(2*n,1),b=read(2*n,1);auto\
    \ s=brackets_from_extreme_reading_orders(a,b);std::cout<<(s?*s:\"-1\");}\n   \
    \ else if(slug==\"ARC169D\"){std::cin>>n>>m;auto a=read(n);auto r=minimum_modular_increments_to_permutation(a,m);if(r){std::set<U>\
    \ residues;U sum=0;for(int i=0;i<n;++i){assert(r->increments[i]<=r->rounds);sum+=r->increments[i];residues.insert((a[i]+r->increments[i])%n);}assert(sum==r->rounds*m&&residues.size()==unsigned(n));std::cout<<r->rounds;}else\
    \ std::cout<<-1;}\n    else if(slug==\"ABC436E\"){std::cin>>n;std::cout<<count_optimal_first_arbitrary_swaps(read(n,1));}\n\
    \    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationInversionProfiles.hpp
  - daily/algorithm/PermutationAdvancedProcessQueries.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationConstrainedConstructs.hpp
  - daily/algorithm/PermutationOrbitCounting.hpp
  - daily/convolution/ntt998.hpp
  - daily/algorithm/PermutationAdversarialPaths.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_06_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_06_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_06_samples.cpp
- /library/tests/sequence_perm2_06_samples.cpp.html
title: tests/sequence_perm2_06_samples.cpp
---
