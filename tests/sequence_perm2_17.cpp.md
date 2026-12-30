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
    #include <cstdlib>\n#include <deque>\n#include <iostream>\n#include <map>\n#include\
    \ <random>\n#include <set>\nusing namespace eez::daily::arrangement;\nusing std::vector;\n\
    using std::pair;\nstatic int checks=0;\nstatic void ck(bool x){++checks;if(!x){std::cerr<<\"\
    check \"<<checks<<'\\n';std::abort();}}\nstatic void circles(){\n    for(int n=0;n<=85;++n){\n\
    \        for(int extra:{0,1}){\n            auto deck=ranked_circular_reveal_deck(n,extra?RevealRule::rotate_then_reveal:RevealRule::count_top);\n\
    \            std::deque<int> q(deck.begin(),deck.end());\n            for(int\
    \ v=1;v<=n;++v){\n                for(int j=1;j<v+extra;++j){int x=q.front();q.pop_front();q.push_back(x);}\n\
    \                ck(q.front()==v);q.pop_front();\n            }\n        }\n \
    \   }\n    for(int n=1;n<=13;++n){\n        for(int k=1;k<=16;++k){\n        \
    \    for(int m=1;m<=15;++m){\n                auto rounds=two_cursor_ring_selection(n,k,m);\n\
    \                vector<bool> live(n,true);int a=n-1,b=0,left=n,i=0;\n       \
    \         while(left){\n                    for(int j=0;j<k;++j){do{a=(a+1)%n;}while(!live[a]);}\n\
    \                    for(int j=0;j<m;++j){do{b=(b+n-1)%n;}while(!live[b]);}\n\
    \                    ck(rounds.at(i++)==std::make_pair(a,b));live[a]=live[b]=false;left-=1+(a!=b);\n\
    \                }\n                ck(int(rounds.size())==i);\n            }\n\
    \            for(int st=0;st<n;++st){\n                std::deque<int> q;for(int\
    \ i=0;i<n;++i)q.push_back((i+st)%n);\n                while(q.size()>1){\n   \
    \                 for(int j=1;j<k;++j){int x=q.front();q.pop_front();q.push_back(x);}\n\
    \                    q.pop_front();auto i=(k-1)%q.size();int v=q[i];q.erase(q.begin()+static_cast<std::ptrdiff_t>(i));q.push_back(v);\n\
    \                }\n                ck(start_for_ring_replacement_survivor(n,k,q.front())==st);\n\
    \            }\n            std::deque<pair<int,int>> h;for(int i=0;i<n;++i)h.emplace_back(i,0);\n\
    \            while(!std::all_of(h.begin(),h.end(),[&](auto x){return x.first==h.front().first;})){\n\
    \                for(int j=1;j<k;++j){auto x=h.front();h.pop_front();h.push_back(x);}\n\
    \                auto [i,t]=h.front();h.pop_front();if(!t){h.emplace_front(i,1);h.emplace_front(i,1);}else\
    \ if(t==1)h.emplace_back(i,2);\n            }\n            ck(split_hand_circle_winner(n,k)==h.front().first);\n\
    \        }\n    }\n}\nstatic bool split(const vector<int>& p){\n    if(p.size()<2)return\
    \ true;\n    int x=p[(p.size()-1)/2];vector<int> a,b;\n    for(int y:p){if(y<x)a.push_back(y);else\
    \ if(y>x)b.push_back(y);}\n    return (a.empty()||b.empty())&&split(a)&&split(b);\n\
    }\nstatic void ranks(){\n    for(int n=0;n<=8;++n){\n        vector<int> p(n);std::iota(p.begin(),p.end(),0);long\
    \ long sum=0;\n        do{\n            ck(all_stable_lower_middle_pivots_are_extreme(p)==split(p));\n\
    \            int c=0,u=-1;for(int i=0;i<n;++i){u=std::max(u,p[i]);c+=u==i;}sum+=c*c;\n\
    \            if(n<=5){\n                int best=minimum_expected_freeze_shuffle_rounds(p);bool\
    \ equal=!best;\n                for(int m=1;m<(1<<n);++m){\n                 \
    \   vector<int> pos,val;for(int i=0;i<n;++i)if(m&(1<<i)){pos.push_back(i);val.push_back(p[i]);}\n\
    \                    std::sort(val.begin(),val.end());int sum2=0,k=0;\n      \
    \              do{\n                        auto q=p;for(int i=0;i<int(pos.size());++i)q[pos[i]]=val[i];\n\
    \                        sum2+=minimum_expected_freeze_shuffle_rounds(q);++k;\n\
    \                    }while(std::next_permutation(val.begin(),val.end()));\n \
    \                   ck(k+sum2>=k*best);equal|=k+sum2==k*best;\n              \
    \  }\n                ck(equal);\n            }\n        }while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(int m:{1,2,7,31,1000,1000000000})ck(squared_sortable_chunk_sum(n,m)==sum%m);\n\
    \    }\n    auto f=pure_subset_rank_counts(18);\n    for(int n=2;n<=18;++n){\n\
    \        int cnt=0;for(int m=0;m<(1<<(n-2));++m){\n            vector<int> s;for(int\
    \ i=2;i<n;++i)if(m&(1<<(i-2)))s.push_back(i);s.push_back(n);int x=n;\n       \
    \     while(x>1){auto it=std::find(s.begin(),s.end(),x);if(it==s.end())break;x=int(it-s.begin())+1;}\n\
    \            cnt+=x==1;\n        }\n        ck(cnt%100003==f[n]);\n    }\n   \
    \ for(int r=1;r<=8;++r){\n        for(int s=1;s<=8;++s){\n            int n=r*s;vector<int>\
    \ a(n);for(int i=0;i<n;++i)a[i]=i%r;auto d=a;\n            auto ops=shortest_rank_deck_top_pile_swaps(r,s);\n\
    \            for(auto [x,y]:ops){ck(x>0&&y>0&&x+y<=n);std::rotate(d.begin(),d.begin()+x,d.begin()+x+y);}\n\
    \            ck(std::is_sorted(d.begin(),d.end()));\n            if(n<=9){\n \
    \               std::deque<pair<vector<int>,int>> q{{a,0}};std::set<vector<int>>\
    \ seen{a};int best=-1;\n                while(!q.empty()){\n                 \
    \   auto [p,c]=q.front();q.pop_front();if(p==d){best=c;break;}\n             \
    \       for(int i=1;i<n;++i){for(int j=i+1;j<=n;++j){auto v=p;std::rotate(v.begin(),v.begin()+i,v.begin()+j);if(seen.insert(v).second)q.emplace_back(v,c+1);}}\n\
    \                }\n                ck(best==int(ops.size()));\n            }\n\
    \        }\n    }\n    std::mt19937 gen(20261228);\n    for(int test=0;test<3500;++test){\n\
    \        int n=int(gen()%8);vector<pair<int,int>> a(n);for(auto& [x,y]:a){x=int(gen()%7);y=int(gen()%7);}\n\
    \        std::optional<pair<std::int64_t,std::int64_t>> best;std::set<vector<int>>\
    \ orders;\n        for(int u=1;u<=13;++u){\n            for(int v=1;v<=13;++v){\n\
    \                vector<pair<int,int>> b;for(int i=0;i<n;++i)b.emplace_back(u*a[i].first+v*a[i].second,i);std::sort(b.begin(),b.end());\n\
    \                bool strict=true;vector<int> order;for(int i=0;i<n;++i){order.push_back(b[i].second);if(i&&b[i].first==b[i-1].first)strict=false;}\n\
    \                if(strict){orders.insert(order);if(!best&&std::is_sorted(order.begin(),order.end()))best={u,v};}\n\
    \            }\n        }\n        ck(count_strict_positive_feature_orders(a)==static_cast<std::int64_t>(orders.size()));ck(smallest_strict_feature_order_weights(a)==best);\n\
    \    }\n    auto large=smallest_strict_feature_order_weights({ {999999999,0},{0,1},{1000000000,0}\
    \ });\n    ck(large && *large==std::make_pair(std::int64_t(2),std::int64_t(1999999999)));\n\
    }\nint main(){circles();ranks();std::cout<<checks<<\" independent comparisons\
    \ passed\\n\";}\n"
  dependsOn:
  - daily/algorithm/CircularCardRankProcesses.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/StructuredPermutationSortStatistics.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_17.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:48:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_17.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_17.cpp
- /library/tests/sequence_perm2_17.cpp.html
title: tests/sequence_perm2_17.cpp
---
