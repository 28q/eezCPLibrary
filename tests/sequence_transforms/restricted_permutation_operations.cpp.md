---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/RestrictedPermutationOperations.hpp
    title: "\u4F7F\u3048\u308B\u4EA4\u63DB\u30FB\u56DE\u8EE2\u306B\u5236\u7D04\u306E\
      \u3042\u308B\u9806\u5217\u64CD\u4F5C10\u7A2E"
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
    \ daily/algorithm/RestrictedPermutationOperations.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../../daily/algorithm/RestrictedPermutationOperations.hpp\"\n\
    #include <iostream>\n#include <queue>\n#include <numeric>\n#include <set>\nusing\
    \ namespace eez::daily::arrangement;\nusing V=std::vector<int>;\nunsigned long\
    \ long checks=0;\n#define CHECK(expr) do{++checks;if(!(expr)){std::cerr<<__LINE__<<'\\\
    n';std::abort();}}while(false)\nV id(int n){V p(n);std::iota(p.begin(),p.end(),0);return\
    \ p;}\nstd::vector<V> perms(int n){V p=id(n);std::vector<V> a;do{a.push_back(p);}while(std::next_permutation(p.begin(),p.end()));return\
    \ a;}\nvoid rotate(V& v,Rotation3 t){auto [x,y,z]=t;int tmp=v[z];v[z]=v[y];v[y]=v[x];v[x]=tmp;}\n\
    template<class Moves> auto bfs(const std::vector<V>& roots,Moves moves){\n   \
    \ std::map<V,int> d;std::map<V,unsigned long long> ways;std::queue<V> qu;for(auto\
    \ r:roots){d[r]=0;ways[r]=1;qu.push(r);}\n    while(!qu.empty()){V v=qu.front();qu.pop();int\
    \ level=d.at(v);auto count=ways.at(v);\n        moves(v,[&](const V& w){auto [it,ok]=d.emplace(w,level+1);if(ok)qu.push(w);if(it->second==level+1)ways[w]+=count;});}\n\
    \    return std::pair(d,ways);\n}\nstatic bool deranged(const V& p){for(int i=0;i<(int)p.size();++i)if(p[i]==i)return\
    \ false;return true;}\nvoid test(int n){\n const V goal=id(n);const auto all=perms(n);\n\
    \ auto swaps=[&](V v,auto emit){for(int i=0;i<n;++i)for(int j=0;j<i;++j){std::swap(v[i],v[j]);emit(v);std::swap(v[i],v[j]);}};\n\
    \ auto [d,ways]=bfs(std::vector<V>{goal},swaps);\n std::vector<V> ders;for(auto\
    \ x:all)if(deranged(x))ders.push_back(x);\n auto der=bfs(ders,swaps).first;\n\
    \ auto rot=bfs(std::vector<V>{goal},[&](V v,auto emit){\n    for(int i=0;i<n;++i)for(int\
    \ j=0;j<i;++j)for(int k=0;k<j;++k){Rotation3 t{i,j,k};rotate(v,t);emit(v);rotate(v,t);emit(v);rotate(v,t);}}).first;\n\
    \ std::vector<std::set<V>> distant(n+2);\n for(int gap=0;gap<=n+1;++gap){auto\
    \ ds=bfs(std::vector<V>{goal},[&](V v,auto emit){\n    for(int i=0;i<n;++i)for(int\
    \ j=0;j<=i-gap&&j<i;++j){std::swap(v[i],v[j]);emit(v);std::swap(v[i],v[j]);}}).first;\n\
    \    for(auto& [key,val]:ds)distant[gap].insert(key);}\n std::set<V> once,full;auto\
    \ go=[&](auto&& self,V& p,int mask)->void{\n    once.insert(p);if(mask==(1<<std::max(n-1,0))-1)full.insert(p);\n\
    \    for(int j=0;j<n-1;++j)if(!(mask>>j&1)){std::swap(p[j],p[j+1]);self(self,p,mask|(1<<j));std::swap(p[j],p[j+1]);}};\n\
    \ V op=goal;go(go,op,0);\n for(auto p:all){\n    CHECK(shortest_swap_sequences(p)==ways.at(p)%998244353);\n\
    \    auto swap=minimum_deranging_swaps(p);CHECK(bool(swap)==der.contains(p));if(swap){auto\
    \ b=p;\n        for(auto [i,j]:*swap){std::swap(b[i],b[j]);}CHECK(deranged(b)&&(int)swap->size()==der.at(p));}\n\
    \    auto three=minimum_three_cycles(p);CHECK(bool(three)==rot.contains(p));if(three){auto\
    \ v=p;for(auto x:*three)rotate(v,x);\n        CHECK(v==goal&&(int)three->size()==rot.at(p));}\n\
    \    for(int gap=0;gap<=n+1;++gap){auto w=distant_swap_sort(p,gap);CHECK(bool(w)==distant[gap].contains(p));\n\
    \        if(w){V b=p;for(auto [i,j]:*w){CHECK(std::abs(i-j)>=gap);std::swap(b[i],b[j]);}CHECK(b==goal&&(int)w->size()<=5*n);}}\n\
    \    for(bool exact:{false,true}){auto w=single_use_boundary_sort(p,exact);CHECK(bool(w)==(exact?full:once).contains(p));\n\
    \        if(w){CHECK(std::set<int>(w->begin(),w->end()).size()==w->size());auto\
    \ v=p;for(int j:*w)std::swap(v[j],v[j+1]);CHECK(v==goal);}}\n    auto cut=choose_cut_for_adjacent_swaps(p);auto\
    \ shifted=p;std::uint64_t best=~std::uint64_t{0};\n    for(int k=0;k<std::max(1,n);++k){std::uint64_t\
    \ inv=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)inv+=shifted[j]>shifted[i];\n\
    \        if(k==cut.left_shift){CHECK(inv==cut.swaps);}best=std::min(best,inv);if(n)std::rotate(shifted.begin(),shifted.begin()+1,shifted.end());}CHECK(cut.swaps==best);\n\
    \    if(n<=5)for(const auto& b:all){auto v=mirrored_pair_order(p,b);bool exists=false;\n\
    \        for(const auto& ord:all){bool ok=true;for(int i=0;i<n;++i)ok&=p[ord[i]]==b[ord[n-1-i]];if(ok){exists=true;break;}}\n\
    \        CHECK(bool(v)==exists);if(v){V indices=*v;std::sort(indices.begin(),indices.end());CHECK(indices==goal);for(int\
    \ i=0;i<n;++i)CHECK(p[(*v)[i]]==b[(*v)[n-1-i]]);}}\n }\n}\nvoid sched(){\n for(int\
    \ n=2;n<=4;++n){int bound=1;for(int k=0;k<6;++k)bound*=n-1;\n  for(int code=0;code<bound;++code){V\
    \ e(6);int v=code;for(int &x:e){x=v%(n-1);v/=n-1;}\n    std::set<V> can;for(int\
    \ mask=0;mask<64;++mask){auto b=id(n);for(int t=6;t-->0;)if(mask>>t&1)std::swap(b[e[t]],b[e[t]+1]);can.insert(b);}\n\
    \    for(auto p:perms(n)){auto r=route_adjacent_schedule(p,e);CHECK(bool(r)==can.contains(p));if(r){int\
    \ before=-1;\n        for(int t:*r){CHECK(t>before);before=t;std::swap(p[e[t]],p[e[t]+1]);}CHECK(p==id(n));}}\n\
    \  }\n }\n for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){V p(n);for(int i=0;i<n;++i)p[i]=(a>>i)&1;\n\
    \  std::map<V,int> freq;for(int mask=0;mask<(1<<std::max(n-1,0));++mask){if(mask&(mask<<1))continue;\n\
    \    auto v=p;for(int i=1;i<n;++i)if(mask>>(i-1)&1)std::swap(v[i],v[i-1]);++freq[v];}\n\
    \  for(int b=0;b<(1<<n);++b){V q(n);for(int i=0;i<n;++i)q[i]=(b>>i)&1;\n    for(auto\
    \ mod:{1u,2u,3u,998244353u,UINT32_MAX})CHECK(one_round_adjacent_matchings(p,q,mod)==(unsigned)freq[q]%mod);}\n\
    \ }\n}\nvoid blocks(){\n using W=std::vector<V>;const W alphabet={{},{1},{1,2},{2,1}};\n\
    \ for(int n=0;n<=3;++n){std::vector<W> list(1);\n    for(int i=0;i<n;++i){std::vector<W>\
    \ x;for(auto a:list)for(auto b:alphabet){auto t=a;t.push_back(b);x.push_back(t);}list.swap(x);}\n\
    \    for(auto source:list){std::map<W,int> best;\n        for(const auto& order:perms(n))for(int\
    \ mask=0;mask<(1<<n);++mask){W target;int count=0;\n            for(int i:order){auto\
    \ b=source[i];if(mask>>i&1){++count;std::reverse(b.begin(),b.end());}target.push_back(b);}\n\
    \            auto [it,ok]=best.emplace(target,count);if(!ok)it->second=std::min(it->second,count);}\n\
    \        for(const auto& target:list){auto result=reorder_and_reverse_blocks(source,target);CHECK(bool(result)==best.contains(target));\n\
    \            if(result){CHECK(result->flips==best.at(target));W output;int flips=0;for(int\
    \ i=0;i<n;++i){auto b=source[result->source_order[i]];\n                if(result->reversed[i]){++flips;std::reverse(b.begin(),b.end());}output.push_back(b);}CHECK(output==target&&flips==result->flips);}}}}\n\
    }\nint main(){for(int n=0;n<=6;++n)test(n);sched();blocks();auto p=id(200000);\n\
    \ CHECK(shortest_swap_sequences(p)==1);CHECK(distant_swap_sort(p,INT32_MAX)->empty());\n\
    \ std::cout<<checks<<\" checks passed\\n\";}\n"
  dependsOn:
  - daily/algorithm/RestrictedPermutationOperations.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/restricted_permutation_operations.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:57:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/restricted_permutation_operations.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/restricted_permutation_operations.cpp
- /library/tests/sequence_transforms/restricted_permutation_operations.cpp.html
title: tests/sequence_transforms/restricted_permutation_operations.cpp
---
