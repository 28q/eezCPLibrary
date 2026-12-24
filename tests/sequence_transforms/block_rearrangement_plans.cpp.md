---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BlockRearrangementPlans.hpp
    title: "\u30D6\u30ED\u30C3\u30AF\u79FB\u52D5\u30FB\u914D\u7F6E\u5236\u7D04\u30FB\
      \u8DDD\u96E2\u8AB2\u91D1\u306E\u4E26\u3079\u66FF\u304810\u7A2E"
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
    \ daily/algorithm/BlockRearrangementPlans.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../../daily/algorithm/BlockRearrangementPlans.hpp\"\n#include\
    \ <iostream>\n#include <set>\nusing namespace eez::daily::arrangement;\nusing\
    \ V=std::vector<int>;using U=std::uint64_t;\nstatic U checks=0;\n#define CHECK(x)\
    \ do{++checks;if(!(x)){std::cerr<<\"line \"<<__LINE__<<'\\n';std::abort();}}while(false)\n\
    V identity(int n){V v(n);std::iota(v.begin(),v.end(),0);return v;}\nstd::vector<V>\
    \ words(int n,int d){std::vector<V> a(1);while(n--){std::vector<V> b;for(auto\
    \ x:a){x.push_back(0);for(int i=0;i<d;++i){x.back()=i;b.push_back(x);}}a.swap(b);}return\
    \ a;}\nstd::vector<V> perms(int n){std::vector<V> v;auto x=identity(n);do{v.push_back(x);}while(std::next_permutation(x.begin(),x.end()));return\
    \ v;}\nvoid block(int n,int base){\n auto all=words(n,base);\n for(auto p:all){\n\
    \    std::set<V> cut{p},equal{p},sub{p};\n    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)for(int\
    \ k=j+1;k<=n;++k){auto x=p;std::rotate(x.begin()+i,x.begin()+j,x.begin()+k);cut.insert(x);}\n\
    \    for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)for(int k=1;k<=std::min(r-l,n-r);++k){\n\
    \        auto x=p;for(int t=0;t<k;++t)std::swap(x[l+t],x[r+t]);equal.insert(x);}\n\
    \    for(unsigned mask=0;mask<(1u<<n);++mask){V seq;auto x=p;for(int i=0;i<n;++i)if(mask>>i&1)seq.push_back(i);\n\
    \        for(std::size_t i=0;i<seq.size();++i){x[seq[i]]=p[seq[seq.size()-1-i]];}sub.insert(x);}\n\
    \    for(const auto& q:all){\n        auto y=one_adjacent_block_interchange(p,q);CHECK((y.status==BlockDecision::yes)==cut.contains(q));\n\
    \        if(y.status==BlockDecision::yes){auto x=p;std::rotate(x.begin()+y.left,x.begin()+y.mid,x.begin()+y.right);CHECK(x==q);}\n\
    \        auto e=equal_length_block_exchange(p,q);CHECK(bool(e)==equal.contains(q));\n\
    \        if(e){auto x=p;for(int t=0;t<e->length;++t)std::swap(x[e->left+t],x[e->right+t]);CHECK(x==q);}\n\
    \        auto s=one_subsequence_reversal(p,q);CHECK(bool(s)==sub.contains(q));\n\
    \        if(s){auto x=p;for(std::size_t i=0;i<s->size();++i)x[(*s)[i]]=p[(*s)[s->size()-1-i]];CHECK(x==q);}\n\
    \    }\n }\n}\nint cycle_max(const V& v){int mx=0;V seen(v.size());for(int i=0;i<(int)v.size();++i)if(!seen[i]){int\
    \ k=0;for(int j=i;!seen[j];j=v[j])++k,seen[j]=1;mx=std::max(mx,k);}return mx;}\n\
    void cycles(int n){\n auto all=perms(n);using Node=std::pair<int,V>;std::map<V,int>\
    \ price;\n std::priority_queue<Node,std::vector<Node>,std::greater<Node>> pq;auto\
    \ id=identity(n);pq.push({0,id});price[id]=0;\n while(!pq.empty()){auto [c,v]=pq.top();pq.pop();if(c!=price.at(v))continue;\n\
    \    for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto b=v;std::swap(b[i],b[j]);int\
    \ d=c+i-j;\n        if(!price.contains(b)||d<price.at(b)){price[b]=d;pq.emplace(d,b);}}}\n\
    \ for(int k=1;k<=n+1;++k){\n    std::queue<V> q;std::map<V,int> dist;for(auto\
    \ p:all)if(cycle_max(p)<=k){dist[p]=0;q.push(p);}\n    while(!q.empty()){auto\
    \ p=q.front();q.pop();int d=dist.at(p);for(int i=0;i<n;++i)for(int j=0;j<i;++j){\n\
    \        auto b=p;std::swap(b[i],b[j]);if(dist.emplace(b,d+1).second)q.push(b);}}\n\
    \    for(auto p:all){auto w=bound_permutation_cycle_lengths(p,k);CHECK((int)w.size()==dist.at(p));for(auto\
    \ [i,j]:w)std::swap(p[i],p[j]);CHECK(cycle_max(p)<=k);}\n }\n for(auto p:all){U\
    \ c=0;auto a=distance_priced_swap_plan(p);CHECK(distance_priced_swap_cost(p)==(U)price.at(p));CHECK(a.size()<=(std::size_t)n);\n\
    \    for(auto [i,j]:a){c+=std::abs(i-j);std::swap(p[i],p[j]);}CHECK(p==id);\n\
    \    // Reconstruct the input from the plan and compare the Dijkstra answer.\n\
    \    for(auto it=a.rbegin();it!=a.rend();++it){std::swap(p[it->first],p[it->second]);}CHECK(c==(U)price.at(p));}\n\
    \ if(n>0){for(const auto& signs:words(n-1,3)){std::string s;for(int x:signs)s+=std::string(\"\
    <>?\")[x];\n    auto p=least_descent_pattern(s);bool found=false;for(auto v:all){bool\
    \ ok=true;for(int j=0;j<n-1;++j)if((s[j]=='<'&&v[j]>v[j+1])||(s[j]=='>'&&v[j]<v[j+1]))ok=false;\n\
    \        if(ok){CHECK(v==p);found=true;break;}}CHECK(found);}}\n}\nvoid misc(int\
    \ n){\n auto all=words(n,3);\n for(auto p:all){\n    int opt=0;for(int i=0;i<std::max(n,1);++i)for(int\
    \ j=0;j<=i;++j){auto b=p;if(n)std::swap(b[i],b[j]);int cnt=0,last=-1;for(int x:b){cnt=x==last?cnt+1:1;opt=std::max(opt,cnt);last=x;}}\n\
    \    CHECK(opt==longest_equal_run_one_swap(p));\n    auto sorted=p;std::sort(sorted.begin(),sorted.end());std::map<int,V>\
    \ valid;\n    do{int gap=n+1;V at(3,-n-1);for(int i=0;i<n;++i){gap=std::min(gap,i-at[sorted[i]]);at[sorted[i]]=i;}valid.emplace(gap,sorted);}while(std::next_permutation(sorted.begin(),sorted.end()));\n\
    \    for(int k=0;k<=n+1;++k){auto z=space_equal_labels(p,k);CHECK(bool(z)==(valid.lower_bound(k)!=valid.end()));\n\
    \        if(z){V seen(3,-n-2),b=*z;for(int i=0;i<n;++i){CHECK(i-seen[(*z)[i]]>=k);seen[(*z)[i]]=i;}std::sort(b.begin(),b.end());CHECK(b==sorted);}}\n\
    \    if(n>4)continue;\n    for(const auto& q:all){int wins=-1;bool ok=false;do{int\
    \ score=0;bool no=true;for(int i=0;i<n;++i){score+=sorted[i]>q[i];no&=sorted[i]!=q[i];}wins=std::max(wins,score);ok|=no;}\n\
    \        while(std::next_permutation(sorted.begin(),sorted.end()));\n        auto\
    \ av=avoid_forbidden_positions(p,q);CHECK(bool(av)==ok);if(av){V ind=*av;std::sort(ind.begin(),ind.end());CHECK(ind==identity(n));\n\
    \            for(int i=0;i<n;++i)CHECK(p[(*av)[i]]!=q[i]);}\n        auto w=advantage_permutation(p,q);int\
    \ score=0;auto ind=w.source_order;for(int i=0;i<n;++i)score+=p[ind[i]]>q[i];\n\
    \        std::sort(ind.begin(),ind.end());CHECK(ind==identity(n)&&score==wins&&w.wins==wins);}\n\
    \ }\n}\nint main(){\n for(int n=0;n<=7;++n){block(n,2);}for(int n=0;n<=5;++n){block(n,3);\
    \ }\n for(int n=0;n<=6;++n){cycles(n);}for(int n=0;n<=7;++n){misc(n);}\n CHECK(one_adjacent_block_interchange(V{0,1},V{1,0},0).status==BlockDecision::unknown);\n\
    \ auto p=identity(200000),q=p;std::rotate(q.begin(),q.begin()+23456,q.end());\n\
    \ auto cut=one_adjacent_block_interchange(p,q,1);CHECK(cut.status==BlockDecision::yes);\n\
    \ q=p;std::swap_ranges(q.begin(),q.begin()+40000,q.end()-40000);CHECK(equal_length_block_exchange(p,q)->length==40000);\n\
    \ CHECK(bound_permutation_cycle_lengths(p,1).empty());\n std::cout<<checks<<\"\
    \ checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BlockRearrangementPlans.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/block_rearrangement_plans.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:12:37+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/block_rearrangement_plans.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/block_rearrangement_plans.cpp
- /library/tests/sequence_transforms/block_rearrangement_plans.cpp.html
title: tests/sequence_transforms/block_rearrangement_plans.cpp
---
