---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationClueRecovery.hpp
    title: "\u9806\u5217\u306E\u5C40\u6240\u89B3\u6E2C\u304B\u3089\u306E\u5FA9\u5143\
      \u30FB\u914D\u7F6E\u5236\u7D04"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderOptimization.hpp
    title: "\u5171\u901A\u306E\u4E26\u3079\u66FF\u3048\u30FB\u53CD\u8EE2\u7D50\u679C\
      \u306E\u9806\u4F4D\u30FB\u90E8\u5206\u5217\u9078\u629E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u9806\u5217\u64CD\u4F5C\u30FB\u6700\u5C0F\u4EA4\
      \u63DB\u8A08\u753B"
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
    \ daily/algorithm/PermutationClueRecovery.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/PermutationClueRecovery.hpp\"\n#include \"\
    ../daily/algorithm/PermutationOrderOptimization.hpp\"\n#include \"../daily/algorithm/PermutationRestrictedMovePlans.hpp\"\
    \n#include <iostream>\n#include <string>\nusing namespace eez::daily::arrangement;\n\
    using V=std::vector<int>;\nstatic V read(int n,int shift=0){V a(n);for(int&x:a){std::cin>>x;x-=shift;}return\
    \ a;}\nstatic void print(const V&a,int shift=0){for(int x:a)std::cout<<x+shift<<'\
    \ ';std::cout<<'\\n';}\nint main(int argc,char**argv){\n    if(argc!=2)return\
    \ 1;\n    std::string slug=argv[1];int n,k,t;\n    if(slug==\"CF1141C\"){std::cin>>n;auto\
    \ z=permutation_from_adjacent_differences(read(n-1));if(z)print(*z,1);else std::cout<<-1;}\n\
    \    else if(slug==\"CF1851D\"){std::cin>>t;while(t--){std::cin>>n;std::vector<std::int64_t>s(n-1);for(auto&x:s)std::cin>>x;std::cout<<(permutation_from_missing_prefix_sum(s)?\"\
    YES\":\"NO\")<<'\\n';}}\n    else if(slug==\"CF1837B\"){std::cin>>t;while(t--){std::cin>>n;std::string\
    \ s;std::cin>>s;V a;for(char c:s)a.push_back(c=='<'?1:-1);std::cout<<minimum_alphabet_comparison_order(a).alphabet_size<<'\\\
    n';}}\n    else if(slug==\"CF1525B\"){std::cin>>t;while(t--){std::cin>>n;auto\
    \ a=minimum_proper_subarray_sorts(read(n,1));std::cout<<(a?int(a->size()):-1)<<'\\\
    n';}}\n    else if(slug==\"ABC250C\"){std::cin>>n>>k;V p(n);std::iota(p.begin(),p.end(),0);print(run_named_neighbor_swaps(p,read(k,1)),1);}\n\
    \    else if(slug==\"ABC296F\"){std::cin>>n;auto a=read(n),b=read(n);std::cout<<(simultaneous_center_swap_plan(a,b)?\"\
    Yes\":\"No\");}\n    else if(slug==\"ARC120C\"){std::cin>>n;auto a=read(n),b=read(n);auto\
    \ z=minimum_drifting_adjacent_swaps(a,b);if(z)std::cout<<z->swaps;else std::cout<<-1;}\n\
    \    else if(slug==\"ABC352D\"){std::cin>>n>>k;std::cout<<minimum_consecutive_value_span(read(n,1),k)->width;}\n\
    \    else if(slug==\"ARC149B\"){std::cin>>n;auto a=read(n,1),b=read(n,1);std::cout<<maximum_common_column_lis_sum(a,b).score;}\n\
    \    else if(slug==\"ARC133B\"){std::cin>>n;auto a=read(n,1),b=read(n,1);std::cout<<longest_divisible_permutation_subsequence(a,b).positions.size();}\n\
    \    else if(slug==\"ARC160A\"){std::uint64_t rank;std::cin>>n>>rank;print(ranked_single_reversal(read(n,1),rank-1)->permutation,1);}\n\
    \    else if(slug==\"ABC345C\"){std::string s;std::cin>>s;V a(s.begin(),s.end());std::cout<<count_distinct_single_swap_results(a);}\n\
    \    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationClueRecovery.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/PermutationOrderOptimization.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_01_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:17:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_01_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_01_samples.cpp
- /library/tests/sequence_perm2_01_samples.cpp.html
title: tests/sequence_perm2_01_samples.cpp
---
