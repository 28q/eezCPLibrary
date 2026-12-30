---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ContestPermutationMoves.hpp
    title: "\u8DDD\u96E2\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u7B26\u53F7\u53CD\
      \u8EE2\u30FB\u4E8C\u5024\u5217\u306E\u79FB\u52D5\u64CD\u4F5C"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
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
    \ daily/algorithm/ContestPermutationMoves.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../../daily/algorithm/ContestPermutationMoves.hpp\"\n#include\
    \ <iostream>\n#include <deque>\n#include <random>\nusing namespace eez::daily::arrangement;\n\
    using V=std::vector<int>;using U=std::uint64_t;static U checks=0;\n#define CHECK(e)\
    \ do{++checks;if(!(e)){std::cerr<<\"line \"<<__LINE__<<'\\n';std::abort();}}while(false)\n\
    V identity(int n){V v(n);std::iota(v.begin(),v.end(),0);return v;}\nstd::vector<V>\
    \ perms(int n){auto x=identity(n);std::vector<V> a;do{a.push_back(x);}while(std::next_permutation(x.begin(),x.end()));return\
    \ a;}\nstd::vector<V> words(int n,int d){std::vector<V> c(1);while(n--){std::vector<V>\
    \ a;for(auto v:c){v.push_back(0);for(int i=0;i<d;++i){v.back()=i;a.push_back(v);}}c.swap(a);}return\
    \ c;}\ntemplate<class Emit>auto bfs(const std::vector<V>& starts,Emit moves){\n\
    \ std::map<V,int>d;std::queue<V> q;for(auto s:starts)if(d.emplace(s,0).second)q.push(s);\n\
    \ while(!q.empty()){auto a=q.front();q.pop();int x=d.at(a);moves(a,[&](const V&\
    \ b){if(d.emplace(b,x+1).second)q.push(b);});}return d;}\nauto adjacent=[](V v,auto\
    \ emit){for(int i=1;i<(int)v.size();++i){std::swap(v[i],v[i-1]);emit(v);std::swap(v[i],v[i-1]);}};\n\
    void permlane(int n){\n auto all=perms(n);auto goal=identity(n);std::deque<V>\
    \ dq;dq.push_back(goal);std::map<V,int> rail{{goal,0}};\n while(!dq.empty()){auto\
    \ v=dq.front();dq.pop_front();int d=rail.at(v);for(int step:{1,2})for(int j=step;j<n;++j){auto\
    \ b=v;std::swap(b[j],b[j-step]);int c=d+int(step==1);\n    if(!rail.contains(b)||c<rail[b]){rail[b]=c;if(step==1)dq.push_back(b);else\
    \ dq.push_front(b);}}}\n auto pairReach=bfs(std::vector<V>{goal},[&](V v,auto\
    \ emit){for(int i=0;i+1<n;++i)for(int j=0;j<=n-2;++j){V w;\n    for(int t=0;t<n;++t){if(t!=i&&t!=i+1)w.push_back(v[t]);}w.insert(w.begin()+j,{v[i],v[i+1]});emit(w);}});\n\
    \ for(auto p:all){\n  auto rr=parity_rail_sort(p);CHECK(rr.costly_adjacent==rail.at(p));auto\
    \ v=p;int c=0;\n  for(auto [i,j]:rr.swaps){CHECK(j-i==1||j-i==2);c+=j-i==1;std::swap(v[i],v[j]);}CHECK(c==rr.costly_adjacent&&v==goal);\n\
    \  for(int phase=0;phase<2;++phase){auto alt=alternating_parity_swap_sort(p,phase);bool\
    \ possible=n!=2||p==goal||phase==0;CHECK(bool(alt)==possible);\n    if(alt){v=p;int\
    \ t=phase;for(int i:*alt){CHECK((i&1)==t);t^=1;std::swap(v[i],v[i+1]);}CHECK(v==goal);if(!phase)CHECK((int)alt->size()<=n*n);}}\n\
    \  auto a=sort_by_pair_reinsertion(p);CHECK(bool(a)==pairReach.contains(p));if(a){v=p;for(auto\
    \ [i,j]:*a){auto x=v[i],y=v[i+1];v.erase(v.begin()+i,v.begin()+i+2);v.insert(v.begin()+j,{x,y});}\n\
    \    CHECK(v==goal&&(int)a->size()<=2*n);}\n  auto r=sort_by_self_offset(p);v=p;int\
    \ k=0;\n  for(auto [i,reps]:r){for(int t=0;t<reps;++t){int j=(i+v[i])%n;std::swap(v[i],v[j]);}k+=reps;}CHECK(v==goal);CHECK(k<=n*n*n);\n\
    \ }\n for(int gap=0;gap<=n+1;++gap){std::set<V> seen;for(auto p:all)if(!seen.contains(p)){\n\
    \    auto group=bfs(std::vector<V>{p},[&](V b,auto emit){for(int j=0;j<n;++j)for(int\
    \ i=0;i<j;++i)if(j-i>=gap&&std::abs(b[i]-b[j])==1){\n        std::swap(b[i],b[j]);emit(b);std::swap(b[i],b[j]);}});\n\
    \    auto best=group.begin()->first;for(auto& [a,d]:group){seen.insert(a);CHECK(least_consecutive_value_wide_swaps(a,gap)==best);}}}\n\
    \ if(n<=6)for(int mask=0;mask<(1<<n);++mask){V side(n);for(int i=0;i<n;++i)side[i]=(mask>>i)&1;\n\
    \    auto d=bfs(std::vector<V>{goal},[&](V v,auto emit){for(int i=0;i<n;++i)for(int\
    \ j=0;j<i;++j)if(side[i]!=side[j]){std::swap(v[i],v[j]);emit(v);std::swap(v[i],v[j]);}});\n\
    \    for(auto p:all){auto z=complete_bipartite_swap_distance(p,side);CHECK(bool(z)==d.contains(p));if(z)CHECK(*z==(U)d[p]);}}\n\
    \ std::map<V,std::vector<OrderedPrefixGather>> g;for(auto p:all)g.emplace(p,gather_ordered_value_prefixes(p));\n\
    \ for(int k=1;k<=n;++k){std::map<V,int> best;for(int l=0;l+k<=n;++l){std::vector<V>\
    \ goals;for(const auto& x:all){bool ok=true;\n    for(int j=0;j<k;++j){ok&=x[l+j]==j;}if(ok)goals.push_back(x);}\n\
    \    auto d=bfs(goals,adjacent);for(const auto& [x,v]:d){if(!best.contains(x)||v<best[x])best[x]=v;\n\
    \        auto s=g.at(x)[k-1];if(s.target_left==l)CHECK((U)v==s.cost);}}\n    for(const\
    \ auto& [x,c]:best)CHECK(g.at(x)[k-1].cost==(U)c);}\n}\nvoid holes(int n){\n auto\
    \ bin=words(n,2);auto place=[](V v,int h){v.insert(v.begin()+h,{-1,-1});return\
    \ v;};\n for(auto p:bin)for(int h=0;h<=n;++h){\n    auto d=bfs(std::vector<V>{place(p,h)},[&](V\
    \ a,auto emit){int hole=int(std::find(a.begin(),a.end(),-1)-a.begin());\n    \
    \    for(int j=0;j<=n;++j)if(a[j]>=0&&a[j+1]>=0){auto b=a;std::swap(b[hole],b[j]);std::swap(b[hole+1],b[j+1]);emit(b);}});\n\
    \    for(auto q:bin)for(int k=0;k<=n;++k){auto r=move_pair_into_double_hole(p,q,h,k);auto\
    \ target=place(q,k);\n        CHECK((r.state==HoleState::yes)==d.contains(target)&&r.state!=HoleState::unknown);\n\
    \        if(r.state==HoleState::yes){auto a=place(p,h);int hh=h;\n           \
    \ for(int j:r.from){CHECK(a[j]!=-1&&a[j+1]!=-1);std::swap(a[hh],a[j]);std::swap(a[hh+1],a[j+1]);hh=j;}\n\
    \            CHECK(a==target&&(int)r.from.size()==d.at(a));}}\n }}\nvoid lex(int\
    \ n){\n for(auto p:words(n,3)){auto d=bfs(std::vector<V>{p},adjacent);for(int\
    \ m=0;m<=4;++m)for(auto q:words(m,3)){\n    int best=100;for(const auto& [x,c]:d)if(x<q)best=std::min(best,c);\n\
    \    auto v=adjacent_cost_to_beat_lexicographically(p,q);CHECK(bool(v)==(best<100));if(v)CHECK(*v==(U)best);}}\n\
    }\nvoid anchored(int n,int d){\n auto all=words(n,d);std::set<std::pair<V,V>>\
    \ source;\n for(const auto& v:all){V cnt(d);for(int x:v)++cnt[x];if(std::find(cnt.begin(),cnt.end(),0)!=cnt.end())continue;\n\
    \    auto go=[&](auto&& self,int j,V key)->void{if(j==d){source.emplace(cnt,key);return;}int\
    \ k=0;\n        for(int i=0;i<n;++i)if(v[i]==j){++k;auto next=key;next.push_back(k);next.push_back(i);self(self,j+1,next);}};go(go,0,{});}\n\
    \ std::set<V> counts;for(auto& entry:source)counts.insert(entry.first);\n for(const\
    \ auto& cnt:counts){\n    auto go=[&](auto&& self,int j,V key,std::vector<OccurrenceAnchor>\
    \ a)->void{\n        if(j<d){for(int k=1;k<=cnt[j];++k)for(int i=0;i<n;++i){auto\
    \ t=key;auto b=a;t.push_back(k);t.push_back(i);b.push_back({cnt[j],k,i});self(self,j+1,t,b);}return;}\n\
    \        auto v=arrange_anchored_occurrences(a);CHECK(bool(v)==source.contains({cnt,key}));\n\
    \        if(v){V k(d);for(int i=0;i<n;++i){int x=(*v)[i];++k[x];if(k[x]==a[x].rank)CHECK(i==a[x].position);}CHECK(k==cnt);}};\n\
    \    go(go,0,{},{});}\n}\nint main(){\n for(int n=0;n<=6;++n)permlane(n);\n for(int\
    \ n=0;n<=4;++n){holes(n);lex(n);}\n for(int n=2;n<=6;++n){anchored(n,2);if(n>=3)anchored(n,3);}\n\
    \ for(auto in:std::vector<V>{{0,3,1,2,4},{1,0},{2,3,0,1}}){auto w=sort_by_pair_reinsertion(in);CHECK(bool(w)==(in.size()!=2));}\n\
    \ auto x=identity(100);std::mt19937 rng(8912);std::shuffle(x.begin(),x.end(),rng);auto\
    \ r=sort_by_self_offset(x);U k=0;for(auto [i,c]:r){for(int t=0;t<c;++t)std::swap(x[i],x[(i+x[i])%100]);k+=c;}CHECK(k<200000&&x==identity(100));\n\
    \ auto big=identity(200000);std::reverse(big.begin(),big.end());CHECK(least_consecutive_value_wide_swaps(big,1)==identity(200000));CHECK(gather_ordered_value_prefixes(big).back().cost==19999900000ULL);\n\
    \ CHECK(move_pair_into_double_hole({1,0,1,0},{0,1,0,1},-1,-1,1).state==HoleState::unknown);\n\
    \ std::cout<<checks<<\" checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ContestPermutationMoves.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/contest_permutation_moves.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:12:37+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/contest_permutation_moves.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/contest_permutation_moves.cpp
- /library/tests/sequence_transforms/contest_permutation_moves.cpp.html
title: tests/sequence_transforms/contest_permutation_moves.cpp
---
