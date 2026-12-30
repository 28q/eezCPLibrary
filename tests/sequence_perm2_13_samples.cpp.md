---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/PermutationArithmeticConstructions.hpp
    title: "\u7D20\u6570\u30FBGCD\u30FB\u96A3\u63A5\u5024\u30FB\u56FA\u5B9A\u9577\u533A\
      \u9593\u306E\u6761\u4EF6\u4ED8\u304D\u9806\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedRankStatistics.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u9806\u5217\u9806\u4F4D\u30FB\u5168\u9806\u5217\
      \u7D71\u8A08\u30FB\u533A\u9593\u5185\u5270\u4F59\u9806\u306E\u5B89\u5B9A\u4E26\
      \u3079\u66FF\u3048"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRoundAndWeightedTransforms.hpp
    title: "\u540C\u6642\u96A3\u63A5\u4EA4\u63DB\u30FB\u96A3\u63A5\u30B3\u30D4\u30FC\
      \u30FB\u91CD\u307F\u4ED8\u304D\u6574\u5217"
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
    \ daily/algorithm/PermutationRoundAndWeightedTransforms.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationRoundAndWeightedTransforms.hpp\"\
    \n#include \"../daily/algorithm/PermutationArithmeticConstructions.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationRestrictedRankStatistics.hpp\"\n#include <cassert>\n\
    #include <cmath>\n#include <iostream>\n#include <set>\n#include <string>\nusing\
    \ namespace eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;using\
    \ I=std::int64_t;\nstatic V read(int n,int shift=0){V a(n);for(int& x:a){std::cin>>x;x-=shift;}return\
    \ a;}\nstatic bool prime(int n){if(n<2)return false;for(int x=2;x<=n/x;++x)if(n%x==0)return\
    \ false;return true;}\nstatic void perm1(V p){for(int&x:p)--x;detail::permutation(p);}\n\
    static U inv(const V&p){U z=0;for(int i=0;i<int(p.size());++i)for(int j=i+1;j<int(p.size());++j)z+=p[i]>p[j];return\
    \ z;}\nint main(int argc,char**argv){\n    if(argc!=2)return 1;\n    std::string\
    \ slug=argv[1];int n,k,t,m;\n    if(slug==\"CF2303C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n);auto r=minimize_variation_one_adjacent_round(a);V used(n);for(auto[i,j]:r.swaps){assert(j==i+1&&!used[i]&&!used[j]);used[i]=used[j]=1;std::swap(a[i],a[j]);}I\
    \ z=0;for(int i=1;i<n;++i)z+=std::llabs(I(a[i])-a[i-1]);assert(z==r.cost);std::cout<<z<<'\\\
    n';}}\n    else if(slug==\"CF2293D\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<sum_run_counts_over_index_permutations(read(n))<<'\\\
    n';}}\n    else if(slug==\"CF2226F\"){std::cin>>t;while(t--){std::cin>>n>>m;GcdRestrictedPermutationInversionSum\
    \ idx(n);while(m--){int i,g;std::cin>>i>>g;std::cout<<idx.specify(i-1,g)<<'\\\
    n';}}}\n    else if(slug==\"CF2197B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=read(n,1),a=read(n,1);std::cout<<(permutation_can_generate_by_bilateral_neighbor_copy(p,a)?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF2144B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n,1);auto r=maximize_sort_window_by_completion(a);detail::permutation(r.permutation);for(int\
    \ i=0;i<n;++i)if(a[i]!=-1)assert(a[i]==r.permutation[i]);std::sort(r.permutation.begin()+r.window.first,r.permutation.begin()+r.window.second);assert(std::is_sorted(r.permutation.begin(),r.permutation.end()));std::cout<<r.window.second-r.window.first<<'\\\
    n';}}\n    else if(slug==\"CF2089A\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=permutation_many_prime_prefix_averages(n);perm1(p);I s=0;int z=0;for(int i=0;i<n;++i){s+=p[i];z+=prime(int((s+i)/(i+1)));}assert(z>=n/3-1);std::cout<<\"\
    YES\\n\";}}\n    else if(slug==\"CF2048B\"||slug==\"CF1770B\"){std::cin>>t;while(t--){std::cin>>n>>k;auto\
    \ r=slug==\"CF2048B\"?minimum_fixed_window_minima_sum(n,k):minimize_maximum_fixed_window_extrema_sum(n,k);perm1(r.permutation);U\
    \ z=0;for(int i=0;i+k<=n;++i){auto[x,y]=std::minmax_element(r.permutation.begin()+i,r.permutation.begin()+i+k);if(slug==\"\
    CF2048B\")z+=*x;else z=std::max(z,U(*x)+*y);}assert(z==r.cost);std::cout<<z<<'\\\
    n';}}\n    else if(slug==\"CF2037C\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=permutation_composite_neighbor_sums(n);if(!p)std::cout<<\"NO\\n\";else{perm1(*p);for(int\
    \ i=1;i<n;++i)assert(!prime((*p)[i-1]+(*p)[i]));std::cout<<\"YES\\n\";}}}\n  \
    \  else if(slug==\"CF2027B\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<minimum_deletion_before_descending_stalin(read(n)).deleted.size()<<'\\\
    n';}}\n    else if(slug==\"CF2001B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=permutation_equal_directional_typewriter_resets(n);if(!p)std::cout<<\"NO\\\
    n\";else{detail::permutation(*p);V pos(n);for(int i=0;i<n;++i)pos[(*p)[i]]=i;int\
    \ d=0;for(int i=1;i<n;++i)d+=pos[i-1]>pos[i];assert(2*d==n-1);std::cout<<\"YES\\\
    n\";}}}\n    else if(slug==\"CF1937A\"){std::cin>>t;while(t--){U x;std::cin>>x;std::cout<<divisor_swap_position_of_one(x)<<'\\\
    n';}}\n    else if(slug==\"CF1930B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=divisibility_antichain_neighbor_permutation(n);perm1(p);for(int i=0;i+1<n;++i)for(int\
    \ j=0;j+1<n;++j)if(i!=j)assert(p[j]%p[i]||p[j+1]%p[i+1]);std::cout<<\"YES\\n\"\
    ;}}\n    else if(slug==\"CF1918B\"){std::cin>>t;while(t--){std::cin>>n;auto a=read(n,1),b=read(n,1);auto\
    \ r=minimize_total_inversions_of_two_permutations(a,b);detail::permutation(r.source_order);V\
    \ x,y;for(int i:r.source_order){x.push_back(a[i]);y.push_back(b[i]);}assert(inv(x)+inv(y)==r.inversions);std::cout<<r.inversions<<'\\\
    n';}}\n    else if(slug==\"CF1899E\"){std::cin>>t;while(t--){std::cin>>n;std::cout<<queue_front_reinsert_sort_rounds(read(n)).value_or(-1)<<'\\\
    n';}}\n    else if(slug==\"CF1838B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ p=read(n,1);auto[i,j]=minimum_standard_permutation_subarrays_one_swap(p);std::swap(p[i],p[j]);int\
    \ z=0;for(int l=0;l<n;++l){int mx=-1;for(int u=l;u<n;++u){mx=std::max(mx,p[u]);z+=mx==u-l;}}std::cout<<z<<'\\\
    n';}}\n    else if(slug==\"CF1768B\"){std::cin>>t;while(t--){std::cin>>n>>k;auto\
    \ p=read(n,1);auto r=batched_sorted_move_to_end_plan(p,k);for(auto& group:r){assert(int(group.size())==k&&std::adjacent_find(group.begin(),group.end())==group.end());V\
    \ q;for(int x:p)if(!std::binary_search(group.begin(),group.end(),x))q.push_back(x);q.insert(q.end(),group.begin(),group.end());p.swap(q);}assert(std::is_sorted(p.begin(),p.end()));std::cout<<r.size()<<'\\\
    n';}}\n    else if(slug==\"CF1712B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ r=maximize_index_value_lcm_sum(n);perm1(r.permutation);U z=0;for(int i=0;i<n;++i)z+=std::lcm(U(i+1),U(r.permutation[i]));assert(z==r.cost);std::cout<<z<<'\\\
    n';}}\n    else if(slug==\"CF1671F\"){std::cin>>t;SmallInversionDescentPermutationIndex\
    \ idx;while(t--){int d;std::cin>>n>>k>>d;std::cout<<idx.count(n,k,d)<<'\\n';}}\n\
    \    else if(slug==\"CF1470E\"){std::cin>>t;while(t--){std::cin>>n>>k>>m;DisjointReversalRankIndex\
    \ idx(read(n,1),k);while(m--){int i;U j;std::cin>>i>>j;auto v=idx.at(j-1,i-1);std::cout<<(v?*v+1:-1)<<'\\\
    n';}}}\n    else if(slug==\"CF1754B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ r=maximize_minimum_neighbor_gap(n);perm1(r.permutation);int z=n;for(int i=1;i<n;++i)z=std::min(z,std::abs(r.permutation[i]-r.permutation[i-1]));assert(U(z)==r.cost);std::cout<<z<<'\\\
    n';}}\n    else if(slug==\"CF484C\"){std::string s;std::cin>>s>>m;std::vector<char>a(s.begin(),s.end());while(m--){int\
    \ d;std::cin>>k>>d;a=rolling_residue_window_shuffle(a,k,d);std::cout<<std::string(a.begin(),a.end())<<'\\\
    n';}}\n    else if(slug==\"CF818B\"){std::cin>>n>>m;auto p=read(m,1);auto r=circular_leader_walk_step_permutation(n,p);if(!r)std::cout<<\"\
    NO\";else{perm1(*r);for(int i=1;i<m;++i)assert((p[i-1]+(*r)[p[i-1]])%n==p[i]);std::cout<<\"\
    YES\";}}\n    else if(slug==\"CF1867A\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=read(n);auto p=assign_permutation_for_distinct_differences(a);perm1(p);std::set<I>\
    \ s;for(int i=0;i<n;++i)s.insert(I(a[i])-p[i]);std::cout<<s.size()<<'\\n';}}\n\
    \    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationRoundAndWeightedTransforms.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationArithmeticConstructions.hpp
  - daily/algorithm/PermutationRestrictedRankStatistics.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_13_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:10:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_13_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_13_samples.cpp
- /library/tests/sequence_perm2_13_samples.cpp.html
title: tests/sequence_perm2_13_samples.cpp
---
