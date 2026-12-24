---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SequenceOrderProcesses.hpp
    title: "\u6307\u5B9A\u30B9\u30B1\u30B8\u30E5\u30FC\u30EB\u30FB\u5411\u304D\u30FB\
      \u5024\u6761\u4EF6\u3092\u4F7F\u3046\u9806\u5E8F\u64CD\u4F5C10\u7A2E"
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
    \ daily/algorithm/SequenceOrderProcesses.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../../daily/algorithm/SequenceOrderProcesses.hpp\"\n#include <iostream>\n\
    #include <queue>\n#include <set>\nusing namespace eez::daily::arrangement;\nusing\
    \ V=std::vector<int>;using U=std::uint64_t;\nU checks=0;\n#define CHECK(e) do{++checks;if(!(e)){std::cerr<<\"\
    line \"<<__LINE__<<'\\n';std::abort();}}while(false)\nstatic V identity(int n){V\
    \ x(n);std::iota(x.begin(),x.end(),0);return x;}\nstatic std::vector<V> ws(int\
    \ n,int b){std::vector<V> out(1);while(n--){std::vector<V> next;\n    for(const\
    \ auto& p:out){for(int x=0;x<b;++x){auto q=p;q.push_back(x);next.push_back(q);}}out.swap(next);}return\
    \ out;}\ntemplate<class Moves>static std::map<V,int> states(const V& start,Moves\
    \ emit_next){\n    std::map<V,int>d;d[start]=0;std::queue<V> q;q.push(start);\n\
    \    while(!q.empty()){V p=q.front();q.pop();int cost=d.at(p);\n        emit_next(p,[&](V\
    \ v){if(d.emplace(v,cost+1).second)q.push(v);});}return d;\n}\nstatic void test_simple(int\
    \ n){\n const auto bin=ws(n,2);\n for(const auto& p:bin){\n    std::vector<Interval>\
    \ nodes;auto enumerate=[&](auto&& self,int l,int r)->void{if(l==r||(r-l)%2)return;nodes.emplace_back(l,r);\n\
    \        int m=l+(r-l)/2;self(self,l,m);self(self,m,r);};enumerate(enumerate,0,n);\n\
    \    std::set<V> poss;for(int mask=0;mask<(1<<(int)nodes.size());++mask){auto\
    \ v=p;\n        for(std::size_t i=0;i<nodes.size();++i)if(mask>>i&1){auto [l,r]=nodes[i];std::rotate(v.begin()+l,v.begin()+(l+r)/2,v.begin()+r);}\n\
    \        poss.insert(v);}\n    auto walks=states(p,[&](V v,auto em){if(v.empty())return;auto\
    \ b=v;std::reverse(b.begin(),b.end());em(b);\n        std::rotate(v.begin(),v.begin()+1,v.end());em(v);});\n\
    \    // Bidirectional unit rotations for shortest-length oracle, not only reachability.\n\
    \    walks=states(p,[&](V v,auto em){if(v.empty())return;auto b=v;std::reverse(b.begin(),b.end());em(b);\n\
    \        b=v;std::rotate(b.begin(),b.begin()+1,b.end());em(b);\n        std::rotate(v.begin(),v.end()-1,v.end());em(v);});\n\
    \    for(const auto& q:bin){\n        auto h=recursive_half_swaps(p,q);CHECK(bool(h)==poss.contains(q));\n\
    \        if(h){auto b=p;for(auto [l,r]:*h){CHECK(std::find(nodes.begin(),nodes.end(),Interval{l,r})!=nodes.end());\n\
    \            std::rotate(b.begin()+l,b.begin()+(l+r)/2,b.begin()+r);}CHECK(b==q);}\n\
    \        auto d=unit_rotations_and_reversal(p,q);CHECK(bool(d)==walks.contains(q));\n\
    \        if(d){CHECK(d->moves==walks.at(q));auto b=p;if(d->reverse_first)std::reverse(b.begin(),b.end());\n\
    \            if(n){std::rotate(b.begin(),b.begin()+(d->shift_left+n)%n,b.end());}CHECK(b==q);}\n\
    \    }\n }\n}\nstatic void test_three(int n){\n for(auto p:ws(n,3)){\n    auto\
    \ cuts=minimum_stable_thresholds(p);auto sorted=p;std::sort(sorted.begin(),sorted.end());\n\
    \    auto space=states(p,[&](const V& a,auto em){for(int x=0;x<3;++x){auto b=a;std::stable_partition(b.begin(),b.end(),[&](int\
    \ j){return j<=x;});em(b);}});\n    CHECK((int)cuts.size()==space.at(sorted));auto\
    \ v=p;\n    for(int x:cuts){std::stable_partition(v.begin(),v.end(),[&](int j){return\
    \ j<=x;});}CHECK(v==sorted);\n    for(int spare=0;spare<3;++spare){V init=p;init.push_back(spare);\n\
    \        auto all=states(init,[&](const V& a,auto em){for(int i=0;i<n;++i)if(a.back()<a[i]){V\
    \ b=a;std::swap(b[i],b.back());em(b);}});\n        int best=n+1;for(auto& [a,k]:all)if(std::is_sorted(a.begin(),a.end()-1))best=std::min(best,k);\n\
    \        auto ans=increasing_spare_sort(p,spare);CHECK(bool(ans)==(best<=n));\n\
    \        if(ans){auto b=p;int x=spare;for(int i:*ans){CHECK(b[i]>x);std::swap(b[i],x);}CHECK(std::is_sorted(b.begin(),b.end())&&(int)ans->size()==best);}\n\
    \    }\n }\n}\nstatic void columns(int n){\n std::vector<V> all;V order=identity(n);do{all.push_back(order);}while(std::next_permutation(order.begin(),order.end()));\n\
    \ for(auto a:ws(n,3))for(auto b:ws(n,3)){\n   int opt=n+1;\n   for(int mask=0;mask<(1<<n);++mask){auto\
    \ x=a,y=b;int cnt=0;for(int j=0;j<n;++j)if(mask>>j&1){std::swap(x[j],y[j]);++cnt;}\n\
    \    if(std::adjacent_find(x.begin(),x.end(),std::greater_equal<int>())==x.end()&&std::adjacent_find(y.begin(),y.end(),std::greater_equal<int>())==y.end())opt=std::min(opt,cnt);}\n\
    \   auto r=minimum_column_flips_to_increase(a,b);CHECK(bool(r)==(opt<=n));\n \
    \  if(r){auto x=a,y=b;for(int j:*r)std::swap(x[j],y[j]);CHECK((int)r->size()==opt);\n\
    \    CHECK(std::adjacent_find(x.begin(),x.end(),std::greater_equal<int>())==x.end()&&std::adjacent_find(y.begin(),y.end(),std::greater_equal<int>())==y.end());}\n\
    \   int best=1000;for(auto& o:all){auto valid=true;for(int i=1;i<n;++i)if(a[o[i-1]]>a[o[i]]||b[o[i-1]]>b[o[i]])valid=false;\n\
    \    if(valid){int inv=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)inv+=o[i]<o[j];best=std::min(best,inv);}}\n\
    \   auto d=double_sort_adjacent_columns(a,b);CHECK(bool(d)==(best<1000));if(d){CHECK(d->swaps==(U)best);auto\
    \ x=d->source_order;\n    auto y=x;std::sort(y.begin(),y.end());CHECK(y==identity(n));for(int\
    \ i=1;i<n;++i)CHECK(a[x[i-1]]<=a[x[i]]&&b[x[i-1]]<=b[x[i]]);}\n }\n}\nstatic void\
    \ permtests(int n){\n V goal=identity(n);std::vector<V> all;auto p=goal;do{all.push_back(p);}while(std::next_permutation(p.begin(),p.end()));\n\
    \ using Node=std::pair<U,V>;std::vector<std::uint32_t>w(n);for(int i=0;i<n;++i)w[i]=(i*i+7)%8;\n\
    \ std::map<V,U> d{{goal,0}};std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;q.push({0,goal});\n while(!q.empty()){auto [s,v]=q.top();q.pop();if(s!=d[v])continue;\n\
    \    for(int j=1;j<n;++j){auto b=v;std::swap(b[j],b[j-1]);U val=s+U(w[b[j]])*w[b[j-1]];\n\
    \        if(!d.contains(b)||val<d[b]){d[b]=val;q.emplace(val,b);}}}\n std::set<int>\
    \ costs;\n auto reversort=[&](V v){int total=0;\n    for(int i=0;i+1<n;++i){auto\
    \ it=std::min_element(v.begin()+i,v.end());total+=int(it-v.begin())-i+1;std::reverse(v.begin()+i,it+1);}return\
    \ total;};\n for(auto a:all){\n    CHECK(adjacent_crossing_product_cost(a,w)==d.at(a));costs.insert(reversort(a));\n\
    \    if(n>5)continue;\n    std::map<V,int> times;V cur=a;int t=0;\n    while(times.emplace(cur,t++).second){V\
    \ next,stack;for(int x:cur){if(!stack.empty()&&stack.back()<x){while(!stack.empty()){next.push_back(stack.back());stack.pop_back();}}\n\
    \        stack.push_back(x);}while(!stack.empty()){next.push_back(stack.back());stack.pop_back();}cur=next;}\n\
    \    for(auto b:all){auto z=forced_pop_stack_time(a,b);CHECK(bool(z)==times.contains(b));if(z)CHECK(*z==times.at(b));}\n\
    \ }\n if(n){for(int c=0;c<=n*n+2;++c){auto x=reversort_engineer(n,c);CHECK(bool(x)==costs.contains(c));if(x)CHECK(reversort(*x)==c);}}\n\
    }\nint main(){\n for(int n=0;n<=7;++n)test_simple(n);\n for(int n=0;n<=7;++n)test_three(n);\n\
    \ for(int n=0;n<=4;++n)columns(n);\n for(int n=0;n<=7;++n)permtests(n);\n for(int\
    \ n=1;n<=4;++n)for(auto p:ws(n,2)){for(int k=0;k<30;++k){std::vector<Swap> slots;\n\
    \    for(int i=0;i<7;++i)slots.emplace_back((k+i*5+i*i)%n,(k*7+i*3+1)%n);\n  \
    \  std::map<V,V> options;for(int t=0;t<7;++t){auto b=p;for(int j=0;j<7;++j)if(j!=t)std::swap(b[slots[j].first],b[slots[j].second]);\n\
    \        options[b].push_back(t);}for(auto target:ws(n,2)){CHECK(single_omission_swaps(p,target,slots)==options[target]);}}}\n\
    \ bool of=false;try{(void)adjacent_crossing_product_cost({2,1,0},{UINT32_MAX,UINT32_MAX,UINT32_MAX});}catch(const\
    \ std::overflow_error&){of=true;}CHECK(of);\n auto p=reversort_engineer(200000,19000000000ULL);CHECK(p&&p->size()==200000);\n\
    \ auto q=identity(200000);CHECK(unit_rotations_and_reversal(q,q)->moves==0);\n\
    \ std::cout<<checks<<\" checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SequenceOrderProcesses.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/sequence_order_processes.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:12:37+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/sequence_order_processes.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/sequence_order_processes.cpp
- /library/tests/sequence_transforms/sequence_order_processes.cpp.html
title: tests/sequence_transforms/sequence_order_processes.cpp
---
