---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementPlans.hpp
    title: "\u9806\u5217\u30FB\u4E26\u3079\u66FF\u3048\u306E\u56FA\u5B9A\u64CD\u4F5C\
      12\u7A2E"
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
    \ daily/algorithm/PermutationArrangementPlans.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../../daily/algorithm/PermutationArrangementPlans.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <queue>\n#include <string>\n\
    using namespace eez::daily::arrangement;\nusing V=std::vector<int>;\nusing U=std::uint64_t;\n\
    using Graph=std::map<V,int>;\nstatic U checks=0;\n#define CHECK(c) do { ++checks;\
    \ if(!(c)) {std::cerr<<\"failure at line \"<<__LINE__<<'\\n';std::abort();} }\
    \ while(false)\nstatic V ident(int n){V a(n);std::iota(a.begin(),a.end(),0);return\
    \ a;}\ntemplate<class Done,class Moves> Graph distances(const std::vector<V>&\
    \ space,Done done,Moves moves){\n    Graph dist;std::queue<V> qu;for(const auto&\
    \ a:space)if(done(a)){dist[a]=0;qu.push(a);}\n    while(!qu.empty()){auto a=qu.front();qu.pop();int\
    \ d=dist.at(a);\n        moves(a,[&](const V& b){if(dist.emplace(b,d+1).second)qu.push(b);});}\n\
    \    return dist;\n}\nstatic auto swap_moves=[](const V& a,auto emit){auto b=a;for(int\
    \ i=0;i<(int)a.size();++i)\n    for(int j=0;j<i;++j){std::swap(b[i],b[j]);emit(b);std::swap(b[i],b[j]);}};\n\
    static bool one_cycle(const V& a){\n    if(a.empty()) return true;\n    int i=a[0],k=1;while(i!=0){i=a[i];++k;}return\
    \ k==(int)a.size();\n}\nstatic bool paired(const V& a){for(int i=0;i<(int)a.size();i+=2)\
    \ if((a[i]^1)!=a[i+1])return false;return true;}\nstatic void test_perms(int n){\n\
    \    auto a=ident(n);std::vector<V> all;\n    do{all.push_back(a);}while(std::next_permutation(a.begin(),a.end()));\n\
    \    auto cyc=distances(all,one_cycle,swap_moves);\n    auto couples=(n%2==0)?distances(all,paired,swap_moves):Graph{};\n\
    \    // Reverse a complete optional-swap pass, obtaining all predecessors.\n \
    \   auto scan=distances(all,[&](const V& v){return v==ident(n);},[&](const V&\
    \ v,auto emit){\n        for(int mask=0;mask<(1<<std::max(0,n-1));++mask){\n \
    \           V b=v;for(int j=n-2;j>=0;--j)if((mask>>j)&1)std::swap(b[j],b[j+1]);emit(b);\n\
    \        }\n    });\n    for(auto p:all){\n        auto cp=n?join_permutation_cycles(p):std::vector<Swap>{};auto\
    \ b=p;\n        for(auto [i,j]:cp)std::swap(b[i],b[j]);\n        CHECK(one_cycle(b)&&(int)cp.size()==cyc.at(p));\n\
    \        if(n%2==0){auto ws=seat_couples(p);b=p;for(auto [i,j]:ws)std::swap(b[i],b[j]);CHECK(paired(b)&&(int)ws.size()==couples.at(p));}\n\
    \        CHECK(minimum_left_to_right_swap_passes(p)==scan.at(p));\n        auto\
    \ shifts=descending_prefix_rotations(p);b=p;\n        for(int k=n;k>0;--k){int\
    \ t=shifts[k-1];CHECK(0<=t&&t<k);std::rotate(b.begin(),b.begin()+k-t,b.begin()+k);}\n\
    \        CHECK(b==ident(n));\n        for(int mask=0;mask<(1<<n);++mask){b=p;for(int\
    \ i=0;i<n;++i)b[i]=(b[i]+1)*((mask>>i&1)?-1:1);\n            auto ops=burnt_pancake_plan(b);CHECK((int)ops.size()<=3*n);\n\
    \            for(int k:ops){CHECK(1<=k&&k<=n);std::reverse(b.begin(),b.begin()+k);for(int\
    \ j=0;j<k;++j)b[j]=-b[j];}\n            for(int i=0;i<n;++i)CHECK(b[i]==i+1);\n\
    \        }\n    }\n    for(int seed=0;seed<5;++seed){\n        using Node=std::pair<U,V>;std::vector<std::uint32_t>w(n);\n\
    \        for(int i=0;i<n;++i)w[i]=seed==4?UINT32_MAX-i:((i*i+3*i+seed*7)%(5+seed*3));\n\
    \        std::map<V,U> dist;auto init=ident(n);dist[init]=0;\n        std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;q.push({0,init});\n        while(!q.empty()){auto [d,b]=q.top();q.pop();if(d!=dist.at(b))continue;\n\
    \            for(int i=0;i<n;++i)for(int j=0;j<i;++j){\n                U c=d+U(w[b[i]])+w[b[j]];std::swap(b[i],b[j]);\n\
    \                if(!dist.count(b)||c<dist.at(b)){dist[b]=c;q.push({c,b});}std::swap(b[i],b[j]);}}\n\
    \        for(const auto& p:all)CHECK(minimum_weighted_swap_cost(p,w)==dist.at(p));\n\
    \    }\n}\nstatic std::vector<V> words(int n,int base){std::vector<V> curr{V{}};while(n--){std::vector<V>\
    \ next;for(auto a:curr){a.push_back(0);for(int x=0;x<base;++x){a.back()=x;next.push_back(a);}}curr.swap(next);}return\
    \ curr;}\nstatic bool wiggle(const V& v){for(int i=1;i<(int)v.size();++i)if(i%2?(v[i-1]>=v[i]):(v[i-1]<=v[i]))return\
    \ false;return true;}\nstatic void test_words(int n){\n    auto all=words(n,3);std::map<V,bool>\
    \ wig;\n    for(auto v:all){bool ok=wiggle(v);std::sort(v.begin(),v.end());wig[v]|=ok;}\n\
    \    for(auto p:all){\n        auto sorted=p;std::sort(sorted.begin(),sorted.end());auto\
    \ w=strict_wiggle(p);\n        CHECK(bool(w)==wig.at(sorted));if(w){CHECK(wiggle(*w));std::sort(w->begin(),w->end());CHECK(*w==sorted);}\n\
    \        V best=p;\n        for(int i=0;i<n;++i)for(int j=i+1;j<=n;++j){V v=p;std::reverse(v.begin()+i,v.begin()+j);best=std::min(best,v);}\n\
    \        auto [l,r]=lexicographic_one_reversal(p);auto v=p;std::reverse(v.begin()+l,v.begin()+r);CHECK(v==best);\n\
    \        auto ends=independent_sort_chunks(p);int chunks=0;\n        if(n)for(int\
    \ mask=0;mask<(1<<(n-1));++mask){auto b=p;int old=0,k=0;\n            for(int\
    \ j=1;j<=n;++j)if(j==n||(mask>>(j-1)&1)){std::sort(b.begin()+old,b.begin()+j);old=j;++k;}\n\
    \            if(b==sorted)chunks=std::max(chunks,k);}\n        CHECK(chunks==(int)ends.size());v=p;int\
    \ old=0;for(int j:ends){std::sort(v.begin()+old,v.begin()+j);old=j;}CHECK(v==sorted);\n\
    \        auto c=group_color_blocks(p,3);auto order=ident(3);U optimum=UINT64_MAX,own=0;\n\
    \        do {int rank[3]{};for(int j=0;j<3;++j)rank[order[j]]=j;U inv=0;\n   \
    \         for(int i=0;i<n;++i)for(int j=0;j<i;++j)inv+=rank[p[j]]>rank[p[i]];\n\
    \            if(order==c.order){own=inv;} optimum=std::min(optimum,inv);\n   \
    \     }while(std::next_permutation(order.begin(),order.end()));CHECK(c.cost==optimum&&own==optimum);\n\
    \        if(n>5)continue;\n        Graph d;V cur=p;\n        auto dfs=[&](auto&&\
    \ self,int i,int depth)->void{if(i==n){auto [it,ok]=d.emplace(cur,depth);if(!ok)it->second=std::min(it->second,depth);return;}\n\
    \            self(self,i+1,depth);\n            for(int end=i+2;end<=n;++end){std::reverse(cur.begin()+i,cur.begin()+end);self(self,end,depth+1);std::reverse(cur.begin()+i,cur.begin()+end);}};\n\
    \        dfs(dfs,0,0);\n        for(const auto& q:all){auto sol=minimum_disjoint_reversals(p,q);CHECK(bool(sol)==d.contains(q));\n\
    \            if(sol){CHECK((int)sol->size()==d.at(q));auto b=p;int j=0;for(auto\
    \ [i,e]:*sol){CHECK(j<=i&&i<e&&e<=n);std::reverse(b.begin()+i,b.begin()+e);j=e;}CHECK(b==q);}}\n\
    \    }\n}\nstatic void test_marks(int n){\n    auto all=words(n,2);\n    for(int\
    \ k=0;k<=n+1;++k){\n        auto goal=[&](const V& v){int run=0;if(k==0)return\
    \ true;for(int x:v){run=x?run+1:0;if(run>=k)return true;}return false;};\n   \
    \     auto graph=distances(all,goal,[&](const V& v,auto emit){V b=v;for(int i=1;i<n;++i){std::swap(b[i-1],b[i]);emit(b);std::swap(b[i-1],b[i]);}});\n\
    \        for(const auto& p:all){auto z=gather_k_marks(p,k);CHECK(bool(z)==graph.contains(p));\n\
    \            if(z){CHECK(z->cost==static_cast<U>(graph.at(p)));V marks;for(int\
    \ i=0;i<n;++i)if(p[i])marks.push_back(i);\n                U total=0;for(int i=0;i<k;++i)total+=std::abs(marks.at(z->first_mark+i)-(z->left+i));CHECK(total==z->cost);}}\n\
    \    }\n}\nint main(){\n    for(int n=0;n<=6;++n)test_perms(n);\n    for(int n=0;n<=7;++n)test_words(n);\n\
    \    for(int n=0;n<=9;++n)test_marks(n);\n    CHECK(!minimum_disjoint_reversals(V{1},V{}));\n\
    \    auto p=ident(200000);std::reverse(p.begin(),p.end());auto shifts=descending_prefix_rotations(p);\n\
    \    CHECK(shifts.size()==p.size()&&minimum_left_to_right_swap_passes(p)==199999);\n\
    \    CHECK(group_color_blocks({0,19,0,19},20).cost==1);\n    bool invalid=false;try{(void)burnt_pancake_plan({std::numeric_limits<int>::min()});}catch(const\
    \ std::invalid_argument&){invalid=true;}CHECK(invalid);\n    std::cout<<checks<<\"\
    \ checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementPlans.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/permutation_arrangements.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:57:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/permutation_arrangements.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/permutation_arrangements.cpp
- /library/tests/sequence_transforms/permutation_arrangements.cpp.html
title: tests/sequence_transforms/permutation_arrangements.cpp
---
