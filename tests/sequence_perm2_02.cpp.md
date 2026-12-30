---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdvancedMoves.hpp
    title: "\u9006\u8EE2\u5BFE\u4EA4\u63DB\u30FB\u95BE\u5024\u4ED8\u304D\u4EA4\u63DB\
      \u30FB\u633F\u5165\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationScheduledTransformations.hpp
    title: "\u4EA4\u63DB\u5217\u30FB\u5DE1\u56DE\u30B7\u30D5\u30C8\u30FB\u9006\u7F6E\
      \u63DB\u306E\u6642\u7CFB\u5217\u30AF\u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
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
    \ daily/algorithm/PermutationAdvancedMoves.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationAdvancedMoves.hpp\"\n#include \"\
    ../daily/algorithm/PermutationScheduledTransformations.hpp\"\n#include \"../daily/algorithm/PermutationArrangementCounting.hpp\"\
    \n#include <algorithm>\n#include <cstdlib>\n#include <iostream>\n#include <map>\n\
    #include <numeric>\n#include <queue>\n#include <random>\n#include <set>\n#include\
    \ <vector>\nusing namespace eez::daily::arrangement;\nusing V=std::vector<int>;using\
    \ U=std::uint64_t;\nstatic U checks=0;\n#define OK(x) do{++checks;if(!(x)){std::cerr<<\"\
    line \"<<__LINE__<<\": \"<<#x<<\"\\n\";std::abort();}}while(false)\nstatic V id(int\
    \ n){V p(n);std::iota(p.begin(),p.end(),0);return p;}\nstatic std::vector<V> perms(int\
    \ n){std::vector<V> v;auto p=id(n);do{v.push_back(p);}while(std::next_permutation(p.begin(),p.end()));return\
    \ v;}\nstatic U inv(const V& p){U ans=0;for(std::size_t i=0;i<p.size();++i)for(std::size_t\
    \ j=i+1;j<p.size();++j)ans+=p[i]>p[j];return ans;}\nstatic V rotate_left(V p,int\
    \ k){if(!p.empty())std::rotate(p.begin(),p.begin()+k%int(p.size()),p.end());return\
    \ p;}\nstatic U gaps(const V&p){U s=0;for(int i=1;i<int(p.size());++i)s+=std::abs(p[i]-p[i-1]);return\
    \ s;}\nstatic V omitted(int n,const std::vector<Swap>& sw,int l,int r){V p=id(n);for(int\
    \ t=0;t<int(sw.size());++t)if(t<l||t>=r)std::swap(p[sw[t].first],p[sw[t].second]);return\
    \ p;}\nstatic std::map<V,int> arbitrary_distances(const V&s){\n    std::map<V,int>d{{s,0}};std::queue<V>\
    \ q;q.push(s);int n=int(s.size());\n    while(!q.empty()){auto a=q.front();q.pop();for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j){V b=a;std::swap(b[i],b[j]);if(d.emplace(b,d.at(a)+1).second)q.push(b);}}return\
    \ d;\n}\nstatic std::set<V> inversion_reaches(const V&s){\n    std::set<V>d{s};std::queue<V>q;q.push(s);int\
    \ n=int(s.size());\n    while(!q.empty()){auto a=q.front();q.pop();for(int i=0;i<n;++i)for(int\
    \ j=i+1;j<n;++j)if(a[i]>a[j]){auto b=a;std::swap(b[i],b[j]);if(d.insert(b).second)q.push(b);}}return\
    \ d;\n}\nstatic int capacity_bfs(const V&s,const V&cap,const V&weight){\n    std::map<V,int>d{{s,0}};std::queue<V>q;q.push(s);int\
    \ n=int(s.size());\n    while(!q.empty()){auto a=q.front();q.pop();int dist=d.at(a);if(a==id(n))return\
    \ dist;\n        for(int i=0;i<n;++i)if(weight[a[i]]<cap[i])for(int j=i+1;j<n;++j)if(weight[a[j]]<cap[j]){auto\
    \ b=a;std::swap(b[i],b[j]);if(d.emplace(b,dist+1).second)q.push(b);}}\n    return\
    \ -1;\n}\nstatic std::uint64_t weighted_reinsert_dijkstra(const V&s,const V&any,const\
    \ V&front,const V&back){\n    using Q=std::pair<U,V>;std::priority_queue<Q,std::vector<Q>,std::greater<>>pq;std::map<V,U>d{{s,0}};pq.push({0,s});\n\
    \    int n=int(s.size());while(!pq.empty()){\n        auto [c,p]=pq.top();pq.pop();if(c!=d.at(p))continue;if(p==id(n))return\
    \ c;\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(i!=j){\n            V\
    \ v=p;int x=v[i],w=any[x];if(j==0)w=std::min(w,front[x]);if(j==n-1)w=std::min(w,back[x]);v.erase(v.begin()+i);v.insert(v.begin()+j,x);\n\
    \            if(!d.contains(v)||d[v]>c+unsigned(w)){d[v]=c+unsigned(w);pq.push({d[v],v});}\n\
    \        }\n    }std::abort();\n}\nstatic std::set<V> rotations(const V&s){\n\
    \    std::set<V>d{s};std::queue<V>q;q.push(s);int n=int(s.size());\n    while(!q.empty()){auto\
    \ a=q.front();q.pop();for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(a[i]==a[j]){\n\
    \        auto b=a;std::rotate(b.begin()+i,b.begin()+i+1,b.begin()+j+1);if(d.insert(b).second)q.push(b);}}\n\
    \    return d;\n}\nstatic void enumerate_disjoint(V p,int i,int budget,V&best,std::vector<std::set<V>>*\
    \ results=nullptr,int used=0,int count=0) {\n    int n=int(p.size());\n    while(i<n&&(used>>i&1))++i;\n\
    \    if(i>=n){best=std::min(best,p);if(results)(*results)[count].insert(p);return;}\n\
    \    enumerate_disjoint(p,i+1,budget,best,results,used,count);\n    if(budget)for(int\
    \ j=i+1;j<n;++j)if(!(used>>j&1)){V q=p;std::swap(q[i],q[j]);enumerate_disjoint(q,i+1,budget-1,best,results,used|(1<<i)|(1<<j),count+1);}\n\
    }\nstatic std::uint64_t brute_merge(const V&a,const V&b,const V&pref,int i,int\
    \ j) {\n    if(i==int(a.size())&&j==int(b.size()))return inv(pref);\n    U best=~U{0};if(i<int(a.size())){auto\
    \ v=pref;v.push_back(a[i]);best=std::min(best,brute_merge(a,b,v,i+1,j));}\n  \
    \  if(j<int(b.size())){auto v=pref;v.push_back(b[j]);best=std::min(best,brute_merge(a,b,v,i,j+1));}return\
    \ best;\n}\nstatic U brute_swap_score(const V&p,int t){\n    if(!t)return gaps(p);\n\
    \    U s=0;for(int i=0;i<int(p.size());++i)for(int j=i+1;j<int(p.size());++j){auto\
    \ q=p;std::swap(q[i],q[j]);s+=brute_swap_score(q,t-1);}return s;\n}\nint main(){\n\
    \    std::mt19937 rng(752726);\n    for(int n=0;n<=6;++n){\n        auto all=perms(n);\n\
    \        for(const auto&p:all) {\n            if(n<=5){\n                auto\
    \ reach=inversion_reaches(p);auto dist=arbitrary_distances(p);\n             \
    \   for(const auto&q:all){\n                    OK(arbitrary_inversion_swaps_reachable(p,q)==reach.contains(q));\n\
    \                    auto z=arbitrary_inversion_swap_plan(p,q);OK(z.reachable==reach.contains(q)&&z.complete);\n\
    \                    if(z.reachable){V a=p;for(auto[i,j]:z.moves){OK(i<j&&a[i]>a[j]);std::swap(a[i],a[j]);}OK(a==q);}\n\
    \                    int best=n+1;for(const auto&[x,c]:dist)if(x<q)best=std::min(best,c);\n\
    \                    auto lex=minimum_arbitrary_swaps_below_lex_bound(p,q);OK(bool(lex)==(best<=n));if(lex){\n\
    \                        OK(lex->result<q&&int(lex->swaps.size())==best);\n  \
    \                      auto a=p;for(auto[i,j]:lex->swaps)std::swap(a[i],a[j]);OK(a==lex->result);\n\
    \                    }\n                }\n            }\n            if(n<=5)for(int\
    \ k=0;k<=n/2;++k){\n                V best=p;enumerate_disjoint(p,0,k,best);\n\
    \                auto z=least_permutation_disjoint_swap_budget(p,k);OK(z.permutation==best);\n\
    \                V a=p;int used=0;for(auto[i,j]:z.swaps){OK(!(used>>i&1)&&!(used>>j&1)&&i!=j);used|=(1<<i)|(1<<j);std::swap(a[i],a[j]);}OK(a==best&&int(z.swaps.size())<=k);\n\
    \            }\n        }\n        if(n<=5)for(int t=0;t<100;++t){\n         \
    \   V a=all[rng()%all.size()],cap(n),w(n),x(n),y(n),z(n);\n            for(int\
    \ i=0;i<n;++i){cap[i]=rng()%8;w[i]=rng()%8;x[i]=1+rng()%9;y[i]=1+rng()%9;z[i]=1+rng()%9;}\n\
    \            int want=capacity_bfs(a,cap,w);auto r=minimum_capacity_guarded_sort(a,cap,w);\n\
    \            OK(bool(r)==(want>=0));if(r){OK(int(r->size())==want);V p=a;for(auto[i,j]:*r){OK(w[p[i]]<cap[i]&&w[p[j]]<cap[j]);std::swap(p[i],p[j]);}OK(p==id(n));}\n\
    \            auto b=minimum_weighted_reinsertion_sort(a,x,y,z);OK(b.cost==std::int64_t(weighted_reinsert_dijkstra(a,x,y,z)));\n\
    \            if(n)OK(!b.kept.empty());\n            U price=0;int last=-1;\n \
    \           for(int v:b.kept){int pos=int(std::find(a.begin(),a.end(),v)-a.begin());OK(pos>last);last=pos;}\n\
    \            for(int v=0;v<n;++v)if(std::find(b.kept.begin(),b.kept.end(),v)==b.kept.end()){\n\
    \                int w0=x[v];if(v<b.kept.front())w0=std::min(w0,y[v]);if(v>b.kept.back())w0=std::min(w0,z[v]);price+=w0;}\n\
    \            OK(price==U(b.cost));\n        }\n        if(n<=5)for(int mask=0;mask<(1<<n);++mask){\n\
    \            V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1;\n            auto reach=rotations(a);\n\
    \            for(int bm=0;bm<(1<<n);++bm){V b(n);for(int i=0;i<n;++i)b[i]=bm>>i&1;\n\
    \                OK(equal_endpoint_left_rotations_reachable(a,b)==reach.contains(b));}\n\
    \            int best=n+1;\n            for(auto&[v,d]:arbitrary_distances(a)){bool\
    \ good=true;for(int i=1;i<n;++i)good&=v[i]!=v[i-1];if(good)best=std::min(best,d);}\n\
    \            auto plan=minimum_binary_alternating_arbitrary_swaps(a);OK(bool(plan)==(best<=n));if(plan){OK(int(plan->size())==best);V\
    \ v=a;for(auto[i,j]:*plan)std::swap(v[i],v[j]);for(int i=1;i<n;++i)OK(v[i]!=v[i-1]);}\n\
    \        }\n        // Enumerate actual insertion operations rather than greedy\
    \ reverse rules.\n        std::set<V> reachable{{}};\n        for(int i=0;i<n;++i){std::set<V>\
    \ next;for(const auto&p:reachable)for(int j=0;j<=i;++j){auto q=p;q.insert(q.begin()+j,j);next.insert(q);}reachable.swap(next);}\n\
    \        for(const auto&p:reachable){auto z=position_valued_insertion_history(p);OK(z&&z->size()==p.size());V\
    \ q;for(int v:*z){OK(v>=0&&v<=int(q.size()));q.insert(q.begin()+v,v);}OK(q==p);}\n\
    \        for(int t=0;t<300;++t){V p(n);for(int&v:p)v=int(rng()%(n+2))-1;OK(bool(position_valued_insertion_history(p))==reachable.contains(p));}\n\
    \    }\n    for(int t=0;t<550;++t){\n        int n=rng()%8,m=rng()%7;V a(n),b(m);for(int&x:a)x=int(rng()%7)-3;for(int&x:b)x=int(rng()%7)-3;\n\
    \        auto z=minimum_inversion_stable_merge(a,b);OK(z.inversions==brute_merge(a,b,{},0,0));\n\
    \        V merged;int i=0,j=0;for(bool s:z.from_second){if(s)merged.push_back(b[j++]);else\
    \ merged.push_back(a[i++]);}OK(i==n&&j==m&&inv(merged)==z.inversions);\n     \
    \   if(n){\n            auto cost=minimum_rotation_inversions_all_strides(a);\n\
    \            for(int k=1;k<=n;++k){U best=inv(a);auto p=a;do{p=rotate_left(p,k);best=std::min(best,inv(p));}while(p!=a);OK(cost[k-1]==best);}\n\
    \            auto p=id(n),q=p;std::shuffle(p.begin(),p.end(),rng);std::shuffle(q.begin(),q.end(),rng);\n\
    \            int best=0;\n            for(int k=0;k<n;++k){int same=0;auto v=rotate_left(p,k);for(int\
    \ i=0;i<n;++i)same+=v[i]==q[i];best=std::max(best,same);}\n            auto c=maximum_cyclic_permutation_matches(p,q);int\
    \ got=0;auto v=rotate_left(p,c.left_shift);for(int i=0;i<n;++i)got+=v[i]==q[i];OK(c.matches==best&&got==best);\n\
    \            std::vector<Swap> sw;int count=rng()%12;for(int i=0;i<count;++i)sw.emplace_back(rng()%n,rng()%n);\n\
    \            OmittedSwapIntervalIndex index(n,sw);\n            for(int l=0;l<=count;++l)for(int\
    \ r=l;r<=count;++r){auto v=omitted(n,sw,l,r);for(int i=0;i<n;++i){int at=int(std::find(v.begin(),v.end(),i)-v.begin());OK(index.position(i,l,r)==at);}}\n\
    \            std::vector<Swap> pairs;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)pairs.emplace_back(i,j);\n\
    \            for(unsigned l=0;l<=pairs.size();++l)for(unsigned r=l;r<=pairs.size();++r){auto\
    \ v=p;for(unsigned i=l;i<r;++i)std::swap(v[pairs[i].first],v[pairs[i].second]);OK(apply_lexicographic_pair_swap_interval(p,l,r)==v);}\n\
    \            V len;for(int i=0;i<15;++i)len.push_back(rng()%(n+1));std::sort(len.begin(),len.end());\n\
    \            auto profile=nondecreasing_prefix_bubble_inversions(p,len);v=p;\n\
    \            for(int t=0;t<int(len.size());++t){for(int j=0;j+1<len[t];++j)if(v[j]>v[j+1])std::swap(v[j],v[j+1]);OK(profile[t]==inv(v));}\n\
    \            InverseSwapPermutation state(p);v=p;\n            for(int t=0;t<20;++t){if(rng()%2){int\
    \ i=rng()%n,j=rng()%n;state.swap_positions(i,j);std::swap(v[i],v[j]);}else{state.invert();V\
    \ w(n);for(int i=0;i<n;++i)w[v[i]]=i;v=w;}OK(state.current()==v);for(int i=0;i<n;++i)OK(state.value_at(i)==v[i]&&v[state.position_of(i)]==i);}\n\
    \            IntervalExtremaSwapPermutation ext(p);v=p;\n            for(int t=0;t<20;++t){int\
    \ l=rng()%(n+1),r=l+rng()%(n-l+1);auto op=ext.swap_extrema(l,r);if(r-l>=2){\n\
    \                int i=int(std::min_element(v.begin()+l,v.begin()+r)-v.begin()),j=int(std::max_element(v.begin()+l,v.begin()+r)-v.begin());OK(op&&op->first==i&&op->second==j);std::swap(v[i],v[j]);}else\
    \ OK(!op);\n                OK(ext.current()==v);}\n        }\n        U total=0;\n\
    \        for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){V p=a;std::reverse(p.begin()+l,p.begin()+r);total+=inv(p);}\n\
    \        OK(summed_inversions_of_all_single_reversals(a,79)==total%79);\n    }\n\
    \    for(int n=0;n<=8;++n){\n        auto all=perms(n);\n        std::vector<U>\
    \ displacement(n*n+1),pattern(1<<std::max(0,n-1));\n        V band(6);\n     \
    \   for(const auto& p:all){\n            int dist=0,signs=0;for(int i=0;i<n;++i){dist+=std::abs(p[i]-i);if(i&&p[i-1]<p[i])\
    \ signs|=1<<(i-1);}\n            ++displacement[dist];++pattern[signs];\n    \
    \        for(int x=1;x<=5;++x){bool ok=true;for(int i=0;i<n;++i)ok&=std::abs(p[i]-i)>=x;band[x]+=ok;}\n\
    \        }\n        for(int d=0;d<=n*n;++d)OK(count_permutations_absolute_displacement(n,d,97)==displacement[d]%97);\n\
    \        for(int x=1;x<=5;++x)OK(count_band_avoiding_permutations(n,x,97)==unsigned(band[x]%97));\n\
    \        if(n)for(int k=0;k<n;++k){U total=0;for(unsigned x=0;x<pattern.size();++x)for(unsigned\
    \ y=0;y<pattern.size();++y)if(n-1-std::popcount(x^y)==k)total+=pattern[x]*pattern[y];OK(count_permutation_pairs_comparison_agreement(n,k,97)==total%97);}\n\
    \        std::vector<std::set<V>> results(n/2+1);V b=id(n);\n        enumerate_disjoint(id(n),0,n/2,b,&results);\n\
    \        auto round=count_disjoint_swap_round_outcomes(n,n/2,97);\n        for(int\
    \ k=0;k<=n/2;++k)OK(round[k]==results[k].size()%97);\n        if(n<=6)for(int\
    \ t=0;t<100;++t){\n            const auto&p=all[rng()%all.size()];const auto&q=all[rng()%all.size()];\n\
    \            int valid=0;for(const auto&r:all){bool ok=true;for(int i=0;i<n;++i)ok&=r[i]!=p[i]&&r[i]!=q[i];valid+=ok;}\n\
    \            OK(count_permutations_avoiding_two_permutations(p,q,99)==unsigned(valid%99));\n\
    \            int alphabet=1+rng()%4;V a(n);U count=0;\n            int words=1;for(int\
    \ i=0;i<n;++i)words*=alphabet;\n            for(int w=0;w<words;++w){int x=w;for(int&v:a){v=x%alphabet;x/=alphabet;}V\
    \ b(n);for(int i=0;i<n;++i)b[i]=a[p[i]];count+=a<b;}\n            OK(count_lex_smaller_than_permutation_image(p,alphabet,98)==count%98);\n\
    \            if(n<=5){int steps=rng()%4;OK(summed_neighbor_differences_after_swaps(p,steps,97)==brute_swap_score(p,steps)%97);}\n\
    \        }\n        if(n<=7){\n            std::map<V,U> schedules{{id(n),1}};\n\
    \            auto sorted=all;std::sort(sorted.begin(),sorted.end(),[](const V&a,const\
    \ V&b){return inv(a)<inv(b);});\n            for(const auto&p:sorted)for(int i=0;i+1<n;++i)if(p[i]<p[i+1]){auto\
    \ q=p;std::swap(q[i],q[i+1]);schedules[q]+=schedules[p];}\n            for(int\
    \ t=0;t<100;++t){const auto&p=all[rng()%all.size()];OK(count_shortest_adjacent_sort_schedules(p,97)==schedules[p]%97);}\n\
    \        }\n    }\n    // Published statement samples.\n    OK(position_valued_insertion_history({0,1,0}));OK(!position_valued_insertion_history({1,1}));\n\
    \    OK(minimum_capacity_guarded_sort({2,3,1,0},{3,4,8,6},{5,3,1,3})->size()==3);\n\
    \    OK(!minimum_capacity_guarded_sort({3,2,1,0},{1,2,3,4},{4,3,2,1}));\n    OK(count_lex_smaller_than_permutation_image({3,0,2,1},2)==6);\n\
    \    OK(equal_endpoint_left_rotations_reachable({1,2,3,3,2},{1,3,3,2,2}));\n \
    \   OK(!equal_endpoint_left_rotations_reachable({2,4,5,5,2},{2,2,4,5,5}));\n \
    \   OK(apply_lexicographic_pair_swap_interval(id(5),2,6)==V({4,0,1,2,3}));\n \
    \   OK(minimum_weighted_reinsertion_sort({2,0,1},{9,8,9},{3,6,4},{5,4,6}).cost==6);\n\
    \    OK(nondecreasing_prefix_bubble_inversions({2,1,3,0,5,4},{4,6})==std::vector<U>({3,1}));\n\
    \    OK(count_permutations_absolute_displacement(39,14)==74764168U);\n    OK(count_band_avoiding_permutations(98,5)==809422418U);\n\
    \    OK(count_permutation_pairs_comparison_agreement(50,25)==131276976U);\n  \
    \  OK(count_permutations_avoiding_two_permutations({0,1,2,3},{1,0,3,2})==4);\n\
    \    OK(summed_neighbor_differences_after_swaps({2,4,0,3,1},2)==833U);\n    auto\
    \ p=id(200000);std::reverse(p.begin(),p.end());\n    OK(arbitrary_inversion_swaps_reachable(p,id(int(p.size()))));\n\
    \    OK(nondecreasing_prefix_bubble_inversions(p,{200000})[0]==U(200000)*199999/2-199999);\n\
    \    OK(apply_lexicographic_pair_swap_interval(id(200000),0,U(200000)*199999/2)==p);\n\
    \    auto budget=arbitrary_inversion_swap_plan({2,1,0},{0,1,2},0);OK(budget.reachable&&!budget.complete);\n\
    \    std::cout<<checks<<\" independent assertions\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PermutationAdvancedMoves.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  - daily/algorithm/PermutationScheduledTransformations.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_02.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:17:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_02.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_02.cpp
- /library/tests/sequence_perm2_02.cpp.html
title: tests/sequence_perm2_02.cpp
---
