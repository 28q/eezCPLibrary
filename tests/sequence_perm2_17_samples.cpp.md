---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CircularCardRankProcesses.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u9806\u4F4D\u6307\u5B9A\u524A\u9664\u30FB\u518D\
      \u914D\u7F6E\u30FB\u5206\u88C2\u904E\u7A0B"
  - icon: ':warning:'
    path: daily/algorithm/StructuredPermutationSortStatistics.hpp
    title: "\u6574\u5217\u624B\u9806\u30FB\u9806\u4F4D\u306E\u671F\u5F85\u5024\u3068\
      \u4EF6\u6570\u30FB\u4E8C\u7279\u5FB4\u306E\u7DDA\u5F62\u9806\u4F4D"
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
    \ daily/algorithm/CircularCardRankProcesses.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/CircularCardRankProcesses.hpp\"\n#include \"\
    ../daily/algorithm/StructuredPermutationSortStatistics.hpp\"\n#include <cassert>\n\
    #include <iomanip>\n#include <iostream>\n#include <string>\nusing namespace eez::daily::arrangement;\n\
    int main(int argc,char**argv){\n    assert(argc==2);std::string tag=argv[1];int\
    \ n=0,k=0,m=0,t=0;\n    if(tag==\"uva130\"){\n        while(std::cin>>n>>k&&n)std::cout<<1+start_for_ring_replacement_survivor(n,k)<<'\\\
    n';\n        return 0;\n    }\n    if(tag==\"uva133\"){\n        while(std::cin>>n>>k>>m&&n){\n\
    \            bool first=true;\n            for(auto [a,b]:two_cursor_ring_selection(n,k,m)){\n\
    \                if(!first){std::cout<<',';}first=false;\n                std::cout<<std::setw(3)<<a+1;if(a!=b)std::cout<<std::setw(3)<<b+1;\n\
    \            }\n            std::cout<<'\\n';\n        }\n        return 0;\n\
    \    }\n    if(tag==\"coconut\"){std::cin>>k>>n;std::cout<<1+split_hand_circle_winner(n,k)<<'\\\
    n';return 0;}\n    std::cin>>t;\n    for(int h=1;h<=t;++h){\n        std::cin>>n;\n\
    \        if(tag==\"cardtrick2\"){\n            for(int x:ranked_circular_reveal_deck(n,RevealRule::rotate_then_reveal))std::cout<<x<<'\
    \ ';\n            std::cout<<'\\n';continue;\n        }\n        std::cout<<\"\
    Case #\"<<h<<\":\";\n        if(tag==\"mousetrap\"){auto a=ranked_circular_reveal_deck(n);std::cin>>m;while(m--){std::cin>>k;std::cout<<'\
    \ '<<a.at(k-1);}}\n        else if(tag==\"gorosort\"||tag==\"kicksort\"){\n  \
    \          std::vector<int> a(n);for(int&v:a){std::cin>>v;--v;}\n            if(tag==\"\
    gorosort\")std::cout<<' '<<std::fixed<<std::setprecision(6)<<double(minimum_expected_freeze_shuffle_rounds(a));\n\
    \            else std::cout<<' '<<(all_stable_lower_middle_pivots_are_extreme(a)?\"\
    YES\":\"NO\");\n        }\n        else if(tag==\"your_rank_is_pure\")std::cout<<'\
    \ '<<pure_subset_rank_counts(n).at(n);\n        else if(tag==\"sherlock_and_permutation_sorting\"\
    ){std::cin>>m;std::cout<<' '<<squared_sortable_chunk_sum(n,m);}\n        else\
    \ if(tag==\"join_the_ranks\"){\n            std::cin>>m;std::vector<int> d(n*m);for(int\
    \ i=0;i<int(d.size());++i)d[i]=i%n;\n            auto ops=shortest_rank_deck_top_pile_swaps(n,m);for(auto\
    \ [a,b]:ops){assert(a>0&&b>0&&a+b<=n*m);std::rotate(d.begin(),d.begin()+a,d.begin()+a+b);}\n\
    \            assert(std::is_sorted(d.begin(),d.end()));std::cout<<' '<<ops.size();\n\
    \        }else if(tag==\"new_elements_part_1\"||tag==\"new_elements_part_2\"){\n\
    \            std::vector<std::pair<int,int>> points(n);for(auto& [x,y]:points)std::cin>>x>>y;\n\
    \            if(tag==\"new_elements_part_1\")std::cout<<' '<<count_strict_positive_feature_orders(points);\n\
    \            else{auto w=smallest_strict_feature_order_weights(points);if(w)std::cout<<'\
    \ '<<w->first<<' '<<w->second;else std::cout<<\" IMPOSSIBLE\";}\n        }else\
    \ return 2;\n        std::cout<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/algorithm/CircularCardRankProcesses.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/StructuredPermutationSortStatistics.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_17_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:48:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_17_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_17_samples.cpp
- /library/tests/sequence_perm2_17_samples.cpp.html
title: tests/sequence_perm2_17_samples.cpp
---
