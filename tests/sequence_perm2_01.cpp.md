---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationClueRecovery.hpp
    title: "\u96A3\u63A5\u5DEE\u30FB\u63A5\u982D\u8F9E\u6975\u5024\u30FB\u7D2F\u7A4D\
      \u548C\u306A\u3069\u304B\u3089\u306E\u9806\u5217\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderOptimization.hpp
    title: "\u540C\u6642\u4E26\u3079\u66FF\u3048\u30FB\u533A\u9593\u53CD\u8EE2\u306E\
      \u8F9E\u66F8\u9806\u4F4D\u30FB\u90E8\u5206\u5217\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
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
    ../daily/algorithm/PermutationRestrictedMovePlans.hpp\"\n#include \"../daily/algorithm/PermutationOrderOptimization.hpp\"\
    \n#include <algorithm>\n#include <cstdlib>\n#include <iostream>\n#include <map>\n\
    #include <numeric>\n#include <queue>\n#include <random>\n#include <set>\n#include\
    \ <vector>\nusing namespace eez::daily::arrangement;\nusing V=std::vector<int>;\n\
    using W=std::vector<std::int64_t>;\nusing U=std::uint64_t;\nstatic U checks=0;\n\
    #define OK(x) do{++checks;if(!(x)){std::cerr<<\"line \"<<__LINE__<<\": \"<<#x<<\"\
    \\n\";std::abort();}}while(false)\nstatic V id(int n){V p(n);std::iota(p.begin(),p.end(),0);return\
    \ p;}\nstatic std::vector<V> perms(int n){std::vector<V> v;auto p=id(n);do{v.push_back(p);}while(std::next_permutation(p.begin(),p.end()));return\
    \ v;}\nstatic bool isperm(V p){std::sort(p.begin(),p.end());return p==id(int(p.size()));}\n\
    static U inv(const V& p){U ans=0;for(std::size_t i=0;i<p.size();++i)for(std::size_t\
    \ j=i+1;j<p.size();++j)ans+=p[i]>p[j];return ans;}\nstatic V dif(const V&p){V\
    \ v;for(int i=1;i<int(p.size());++i)v.push_back(p[i]-p[i-1]);return v;}\nstatic\
    \ V absdif(const V&p){V v=dif(p);for(int&x:v)x=std::abs(x);return v;}\nstatic\
    \ V quotient(const V&p){V v;for(int i=0;i<int(p.size());++i)v.push_back((i+1)/(p[i]+1));return\
    \ v;}\nstatic std::pair<V,V> extrema(const V&p){V l,r;int mn=int(p.size()),mx=-1;for(int\
    \ x:p){mn=std::min(mn,x);mx=std::max(mx,x);l.push_back(mn);r.push_back(mx);}return\
    \ {l,r};}\nstatic V adjmax(const V&p){V a;for(int i=1;i<int(p.size());++i)a.push_back(std::max(p[i-1],p[i]));return\
    \ a;}\nstatic W prefixes(const V&p){W s;std::int64_t sum=0;for(int x:p){sum+=x+1;s.push_back(sum);}return\
    \ s;}\nstatic V mirror(const V&p){V s;int n=int(p.size());for(int i=0;i<n/2;++i)s.push_back(p[i]+p[n-1-i]);return\
    \ s;}\nstatic void show_missing(const W&s,const std::optional<MissingPrefixPermutation>&\
    \ z){\n    OK(z);OK(isperm(z->permutation));auto all=prefixes(z->permutation);\n\
    \    OK(z->missing_index>=0&&z->missing_index<int(all.size()));OK(all[z->missing_index]==z->missing_sum);\n\
    \    all.erase(all.begin()+z->missing_index);OK(all==s);\n}\nstatic V reinsert(V\
    \ a,int i,int j){if(i<0)return a;int x=a[i];a.erase(a.begin()+i);a.insert(a.begin()+j,x);return\
    \ a;}\nstatic int lis(const V&a){V f(a.size(),1);int ans=0;for(int i=0;i<int(a.size());++i){for(int\
    \ j=0;j<i;++j)if(a[j]<a[i])f[i]=std::max(f[i],f[j]+1);ans=std::max(ans,f[i]);}return\
    \ ans;}\nstatic bool paired(const V&a){for(int i=0;i<int(a.size());i+=2)if(a[i]!=a[i+1])return\
    \ false;return true;}\nstatic std::map<V,int> adjacent_bfs(const V& s) {\n   \
    \ std::map<V,int> d{{s,0}}; std::queue<V> q; q.push(s);\n    while(!q.empty()){auto\
    \ u=q.front();q.pop();for(int i=0;i+1<int(u.size());++i){auto v=u;std::swap(v[i],v[i+1]);if(d.emplace(v,d.at(u)+1).second)q.push(v);}}\n\
    \    return d;\n}\nstatic std::map<V,int> proper_distances(int n,const std::vector<V>&\
    \ all) {\n    std::map<V,std::vector<V>> rev;\n    for(const V&p:all) for(int\
    \ l=0;l<n;++l)for(int r=l+2;r<=n;++r)if(l||r<n){\n        auto q=p;std::sort(q.begin()+l,q.begin()+r);rev[q].push_back(p);}\n\
    \    std::map<V,int>d{{id(n),0}};std::queue<V> q;q.push(id(n));\n    while(!q.empty()){auto\
    \ u=q.front();q.pop();for(const auto&v:rev[u])if(d.emplace(v,d.at(u)+1).second)q.push(v);}\n\
    \    return d;\n}\nstatic std::map<V,int> bfs_and(int n,int k){\n    std::map<V,int>d{{id(n),0}};std::queue<V>\
    \ q;q.push(id(n));\n    while(!q.empty()){auto p=q.front();q.pop();for(int i=0;i<n;++i)for(int\
    \ j=i+1;j<n;++j)if((p[i]&p[j])==k){auto v=p;std::swap(v[i],v[j]);if(d.emplace(v,d.at(p)+1).second)q.push(v);}}\n\
    \    return d;\n}\nstatic int brute_locks(const V& p,int mask,int k){\n    using\
    \ S=std::pair<V,int>;std::map<S,int> dist;std::queue<S> q;S start{p,mask};\n \
    \   q.push(start);dist[start]=0;const int n=int(p.size()),initial=std::popcount(unsigned(mask));\n\
    \    while(!q.empty()){auto cur=q.front();q.pop();int d=dist[cur];auto [a,lock]=cur;if(std::is_sorted(a.begin(),a.end()))return\
    \ d;\n        auto add=[&](S s){if(dist.emplace(s,d+1).second)q.push(std::move(s));};\n\
    \        if(initial-std::popcount(unsigned(lock))<k)for(int i=0;i<n;++i)if(lock>>i&1)add({a,lock^(1<<i)});\n\
    \        for(int i=0;i+1<n;++i)if(!(lock&(3<<i))){auto b=a;std::swap(b[i],b[i+1]);add({b,lock});}\n\
    \    }return -1;\n}\nint main(){\n    std::mt19937 rng(62725);\n    for(int n=1;n<=8;++n){\n\
    \        auto all=perms(n);std::map<std::pair<V,V>,int> ext;\n        std::set<V>\
    \ gaps,absolute,quot,maxima,mirrors;std::set<W> missing;\n        std::set<std::pair<int,int>>\
    \ halves;\n        for(const auto& p:all) {\n            gaps.insert(dif(p));absolute.insert(absdif(p));quot.insert(quotient(p));maxima.insert(adjmax(p));\n\
    \            auto mm=extrema(p);++ext[mm];\n            if(n%2==0){mirrors.insert(mirror(p));halves.emplace(*std::min_element(p.begin(),p.begin()+n/2),*std::max_element(p.begin()+n/2,p.end()));}\n\
    \            auto x=permutation_from_adjacent_differences(dif(p));OK(x&&*x==p);\n\
    \            auto y=permutation_from_floor_quotients(quotient(p));OK(y&&isperm(*y)&&quotient(*y)==quotient(p));\n\
    \            auto z=permutation_from_adjacent_maxima(adjmax(p));OK(z&&isperm(*z)&&adjmax(*z)==adjmax(p));\n\
    \            auto allsum=prefixes(p);\n            for(int m=0;m<n;++m){auto s=allsum;s.erase(s.begin()+m);if(n<=6)missing.insert(s);show_missing(s,permutation_from_missing_prefix_sum(s));}\n\
    \            if(n<=7) {auto u=permutation_from_absolute_adjacent_gaps(absdif(p));OK(u&&isperm(*u)&&absdif(*u)==absdif(p));}\n\
    \            if(n%2==0&&n<=6){auto v=permutation_from_mirror_pair_sums(mirror(p));OK(v&&isperm(*v)&&mirror(*v)==mirror(p));}\n\
    \            for(int k=1;k<=n;++k){\n                int best=n;\n           \
    \     for(int v=0;v+k<=n;++v){int l=n,r=-1;for(int i=0;i<n;++i)if(p[i]>=v&&p[i]<v+k){l=std::min(l,i);r=std::max(r,i);}best=std::min(best,r-l);}\n\
    \                auto z=minimum_consecutive_value_span(p,k);OK(z&&z->width==best);auto\
    \ [l,r]=z->interval;OK(r-l-1==best);\n                for(int v=z->first_value;v<z->first_value+k;++v)OK(std::find(p.begin()+l,p.begin()+r,v)!=p.begin()+r);\n\
    \            }\n            if(n<=7){\n                std::vector<V> revs;\n\
    \                for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){auto v=p;std::reverse(v.begin()+l,v.begin()+r);revs.push_back(v);}\n\
    \                std::sort(revs.begin(),revs.end());\n                for(unsigned\
    \ k=0;k<revs.size();++k){auto v=ranked_single_reversal(p,k);OK(v&&v->permutation==revs[k]);auto\
    \ q=p;std::reverse(q.begin()+v->interval.first,q.begin()+v->interval.second);OK(q==v->permutation);}\n\
    \            }\n        }\n        for(const auto& [mm,c]:ext){auto z=permutation_from_prefix_extrema(mm.first,mm.second,97);OK(z&&isperm(z->permutation)&&extrema(z->permutation)==mm&&z->count==unsigned(c%97));}\n\
    \        if(n%2==0)for(int a=0;a<n;++a)for(int b=0;b<n;++b){auto z=permutation_from_half_extrema(n,a,b);OK(bool(z)==halves.contains({a,b}));if(z){OK(isperm(*z));OK(*std::min_element(z->begin(),z->begin()+n/2)==a&&*std::max_element(z->begin()+n/2,z->end())==b);}}\n\
    \        if(n<=7)for(int mask=0;mask<(1<<(n-1));++mask){\n            V s(n-1);for(int\
    \ i=0;i<n-1;++i)s[i]=(mask>>i&1)?1:-1;\n            auto z=minimum_alphabet_comparison_order(s);int\
    \ need=n;\n            for(int alph=1;alph<=n;++alph){\n                // Independent\
    \ feasibility by a DP over possible last ranks.\n                V dp(alph,1);\n\
    \                for(int sign:s){V ndp(alph);for(int a=0;a<alph;++a)for(int b=0;b<alph;++b)if((b-a)*sign>0)ndp[b]|=dp[a];dp=ndp;}\n\
    \                if(std::any_of(dp.begin(),dp.end(),[](int x){return x;})){need=alph;break;}\n\
    \            }\n            OK(z.alphabet_size==need);\n            for(int i=0;i<n-1;++i)OK((z.ranks[i+1]-z.ranks[i])*s[i]>0);\n\
    \        }\n        if(n<=6) {\n            for(int t=0;t<1200;++t){\n       \
    \         V x(n-1),y(n-1),z(n-1),b(n),lo(n),hi(n);\n                for(int&v:x)v=int(rng()%(2*n+1))-n;\n\
    \                for(int&v:y)v=rng()%(n+1);\n                for(int&v:z)v=rng()%n;\n\
    \                for(int&v:b)v=rng()%(n+1);\n                for(int i=0;i<n;++i){lo[i]=rng()%n;hi[i]=rng()%n;}\n\
    \                auto a=permutation_from_adjacent_differences(x);OK(bool(a)==gaps.contains(x));\n\
    \                auto c=permutation_from_absolute_adjacent_gaps(y);OK(bool(c)==absolute.contains(y));\n\
    \                auto d=permutation_from_adjacent_maxima(z);OK(bool(d)==maxima.contains(z));\n\
    \                auto e=permutation_from_floor_quotients(b);OK(bool(e)==quot.contains(b));\n\
    \                auto f=permutation_from_prefix_extrema(lo,hi);OK(bool(f)==ext.contains({lo,hi}));\n\
    \                W sums;for(int i=0;i<n-1;++i)sums.push_back(int(rng()%(n*(n+1)/2+2)));std::sort(sums.begin(),sums.end());\n\
    \                auto h=permutation_from_missing_prefix_sum(sums);OK(bool(h)==missing.contains(sums));\n\
    \                if(h)show_missing(sums,h);\n                if(n%2==0){V pair(n/2);for(int&v:pair)v=rng()%(2*n);auto\
    \ g=permutation_from_mirror_pair_sums(pair);OK(bool(g)==mirrors.contains(pair));}\n\
    \            }\n        }\n        if(n<=7) {\n            auto proper=proper_distances(n,all);\n\
    \            std::vector<std::map<V,int>> and_reach;\n            for(int k=0;k<n;++k)and_reach.push_back(bfs_and(n,k));\n\
    \            for(const auto&p:all){\n                auto z=minimum_proper_subarray_sorts(p);OK(bool(z)==proper.contains(p));\n\
    \                if(z){OK(int(z->size())==proper.at(p));auto a=p;for(auto[l,r]:*z){OK(0<=l&&l<r&&r<=n&&(l||r<n));std::sort(a.begin()+l,a.begin()+r);}OK(a==id(n));}\n\
    \                auto andplan=maximum_and_swap_sort(p);\n                int k=0;if(p!=id(n))for(int\
    \ i=0;i<n;++i)if(and_reach[i].contains(p))k=i;\n                OK(andplan.k==k);auto\
    \ a=p;\n                for(auto[i,j]:andplan.swaps){OK((a[i]&a[j])==k&&i!=j);std::swap(a[i],a[j]);}\n\
    \                OK(a==id(n));\n            }\n        }\n        if(n<=6) {\n\
    \            for(const auto&p:all){\n                V b=p;\n                auto\
    \ t=maximum_common_column_lis_sum(id(n),b);int best=0;\n                for(const\
    \ auto&ord:all){V seq;for(int i:ord)seq.push_back(b[i]);best=std::max(best,lis(ord)+lis(seq));}\n\
    \                OK(t.score==best&&isperm(t.column_order));\n                V\
    \ x,y;for(int i:t.column_order){x.push_back(i);y.push_back(b[i]);}OK(lis(x)+lis(y)==best);\n\
    \            }\n        }\n    }\n    for(int n=1;n<=6;++n){\n        auto all=perms(n);\n\
    \        for(int t=0;t<180;++t){\n            auto p=all[rng()%all.size()];V queries;\n\
    \            for(int q=0;q<25;++q)queries.push_back(rng()%n);\n            auto\
    \ v=p;\n            for(int x:queries){int i=int(std::find(v.begin(),v.end(),x)-v.begin());if(n>1)std::swap(v[i],v[i+1<n?i+1:i-1]);}\n\
    \            OK(run_named_neighbor_swaps(p,queries)==v);\n            auto q=all[rng()%all.size()];auto\
    \ z=longest_divisible_permutation_subsequence(p,q);std::vector<V> dp(n+1,V(n+1));\n\
    \            for(int i=0;i<n;++i)for(int j=0;j<n;++j)dp[i+1][j+1]=std::max({dp[i][j+1],dp[i+1][j],dp[i][j]+int((q[j]+1)%(p[i]+1)==0)});\n\
    \            OK(int(z.positions.size())==dp[n][n]);int i0=-1,j0=-1;\n        \
    \    for(auto[i,j]:z.positions){OK(i>i0&&j>j0&&(q[j]+1)%(p[i]+1)==0);i0=i;j0=j;}\n\
    \            int budget=rng()%n;auto plan=least_permutation_by_bounded_arbitrary_swaps(p,budget);\n\
    \            std::map<V,int> dist{{p,0}};std::queue<V> bfs;bfs.push(p);V best=p;\n\
    \            while(!bfs.empty()){auto a=bfs.front();bfs.pop();int d=dist[a];best=std::min(best,a);if(d==budget)continue;\n\
    \                for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){auto b=a;std::swap(b[i],b[j]);if(dist.emplace(b,d+1).second)bfs.push(b);}}\n\
    \            OK(plan.permutation==best&&plan.swaps.size()<=unsigned(budget));auto\
    \ a=p;for(auto[i,j]:plan.swaps)std::swap(a[i],a[j]);OK(a==best);\n           \
    \ if(n<=5){int mask=rng()%(1<<n),k=rng()%(n+1);std::vector<bool> locked(n);for(int\
    \ i=0;i<n;++i)locked[i]=mask>>i&1;\n                auto plan=minimum_unlock_adjacent_sort(p,locked,k);int\
    \ want=brute_locks(p,mask,k);OK(bool(plan)==(want>=0));if(plan)OK(plan->swaps+plan->unlock.size()==unsigned(want));}\n\
    \        }\n    }\n    for(int n=0;n<=4;++n){\n        const int m=1<<n;using\
    \ S=std::pair<int,int>;std::map<S,int>d;std::queue<S> q;\n        for(int i=0;i<m;++i){d[{i,i}]=0;q.push({i,i});}\n\
    \        auto flip=[](int x,int i,int j){return x^(((x>>i&1)^(x>>j&1))<<i)^(((x>>i&1)^(x>>j&1))<<j);};\n\
    \        while(!q.empty()){auto u=q.front();q.pop();\n            for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)for(int k=0;k<n;++k)if(i!=j&&j!=k&&k!=i){S v{flip(u.first,i,j),flip(u.second,i,k)};if(d.emplace(v,d.at(u)+1).second)q.push(v);}}\n\
    \        for(int x=0;x<m;++x)for(int y=0;y<m;++y){\n            V a(n),b(n);for(int\
    \ i=0;i<n;++i){a[i]=x>>i&1;b[i]=y>>i&1;}\n            auto plan=simultaneous_center_swap_plan(a,b);OK(bool(plan)==d.contains({x,y}));if(plan){for(auto[i,j,k]:*plan){OK(i!=j&&j!=k&&k!=i);std::swap(a[i],a[j]);std::swap(b[i],b[k]);}OK(a==b);}\n\
    \        }\n    }\n    for(int n=3;n<=8;++n)for(int t=0;t<1200;++t){auto a=id(n),b=id(n);std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);\n\
    \        auto z=simultaneous_center_swap_plan(a,b);OK(bool(z)==((inv(a)%2)==(inv(b)%2)));if(z){for(auto[i,j,k]:*z){OK(i!=j&&j!=k&&k!=i);std::swap(a[i],a[j]);std::swap(b[i],b[k]);}OK(a==b);}\n\
    \    }\n    for(int m=0;m<=4;++m){\n        V base;for(int i=0;i<m;++i){base.push_back(i);base.push_back(i);}\n\
    \        auto all=adjacent_bfs(base);std::map<V,int> d;std::queue<V> q;\n    \
    \    for(const auto&[a,k]:all){(void)k;if(paired(a)){d[a]=0;q.push(a);}}\n   \
    \     while(!q.empty()){auto a=q.front();q.pop();for(int i=0;i+1<int(a.size());++i){auto\
    \ b=a;std::swap(b[i],b[i+1]);if(d.emplace(b,d.at(a)+1).second)q.push(b);}}\n \
    \       for(const auto&[a,c]:d){auto z=minimum_pair_adjacent_swaps(a);OK(z&&z->swaps==unsigned(c));V\
    \ live=id(int(a.size()));unsigned counted=0;\n            for(auto step:z->moves){OK(live.front()==step.first&&a[step.first]==a[step.second]);int\
    \ at=int(std::find(live.begin(),live.end(),step.second)-live.begin());OK(at-1==step.swaps);counted+=step.swaps;live.erase(live.begin()+at);live.erase(live.begin());}\n\
    \            OK(live.empty()&&counted==z->swaps);}\n    }\n    for(int t=0;t<1400;++t){\n\
    \        int n=rng()%8;V a(n);for(int&v:a)v=int(rng()%5)-2;\n        auto z=minimum_inversions_after_reversal(a);auto\
    \ y=minimum_inversions_after_reinsertion(a);auto yr=minimum_inversions_after_reinsertion(a,true);\n\
    \        U r=inv(a),m=r,rm=r;\n        for(int l=0;l<n;++l)for(int h=l+1;h<=n;++h){auto\
    \ b=a;std::reverse(b.begin()+l,b.begin()+h);r=std::min(r,inv(b));}\n        for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j){U c=inv(reinsert(a,i,j));m=std::min(m,c);if(i<=j)rm=std::min(rm,c);}\n\
    \        OK(z.inversions==r&&y.inversions==m&&yr.inversions==rm);\n        V v=a;std::reverse(v.begin()+z.interval.first,v.begin()+z.interval.second);OK(inv(v)==r);OK(inv(reinsert(a,y.from,y.to))==m&&inv(reinsert(a,yr.from,yr.to))==rm);\n\
    \        std::set<V> changed;\n        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){auto\
    \ b=a;std::swap(b[i],b[j]);changed.insert(b);}\n        OK(count_distinct_single_swap_results(a)==changed.size());\n\
    \        if(n<=6){\n            int h=int(rng()%5)-2;std::map<V,int> dist{{a,0}};std::queue<V>\
    \ q;q.push(a);\n            while(!q.empty()){auto v=q.front();q.pop();for(int\
    \ i=0;i+1<n;++i){auto w=v;w[i]=v[i+1]+h;w[i+1]=v[i]-h;if(dist.emplace(w,dist.at(v)+1).second)q.push(w);}}\n\
    \            for(const auto&[b,c]:dist){auto p=minimum_drifting_adjacent_swaps(a,b,h);OK(p&&p->swaps==unsigned(c));}\n\
    \            auto b=a;if(n)b[0]+=100;OK(bool(minimum_drifting_adjacent_swaps(a,b,h))==dist.contains(b));\n\
    \            auto reachable=adjacent_bfs(a);int l=n?rng()%(n+1):0, rr=n?l+rng()%(n-l+1):0;\n\
    \            V target=a;std::shuffle(target.begin(),target.end(),rng);V front(target.begin(),target.begin()+l),back(target.begin()+rr,target.end());\n\
    \            if(!front.empty()&&rng()%4==0)front.front()+=100;\n            int\
    \ best=1e9;for(const auto&[p,c]:reachable)if(std::equal(front.begin(),front.end(),p.begin())&&std::equal(back.rbegin(),back.rend(),p.rbegin()))best=std::min(best,c);\n\
    \            auto plan=minimum_prefix_suffix_pack(a,front,back);OK(bool(plan)==(best<1e9));if(plan){OK(plan->swaps==unsigned(best));V\
    \ p(n);for(int i=0;i<n;++i)p[plan->destination[i]]=a[i];OK(std::equal(front.begin(),front.end(),p.begin())&&std::equal(back.rbegin(),back.rend(),p.rbegin()));}\n\
    \        }\n    }\n    // Official statement examples, values converted where\
    \ the API is zero based.\n    OK(minimum_drifting_adjacent_swaps({3,1,4},{6,2,0})->swaps==2);\n\
    \    OK(!minimum_drifting_adjacent_swaps({1,1,1},{1,1,2}));\n    OK(minimum_drifting_adjacent_swaps({8,5,4,7,4,5},{10,5,6,7,4,1})->swaps==7);\n\
    \    OK(maximum_common_column_lis_sum({4,1,0,3,2},{2,0,1,4,3}).score==8);\n  \
    \  OK(longest_divisible_permutation_subsequence({2,0,3,1},{3,1,0,2}).positions.size()==2);\n\
    \    OK(ranked_single_reversal({0,2,1},4)->permutation==V({1,2,0}));\n    OK(maximum_and_swap_sort({0,3,2,1}).k==1);\n\
    \    OK(minimum_unlock_adjacent_sort({1,0,2,3},{false,true,false,true},1)->swaps==1);\n\
    \    OK(!minimum_unlock_adjacent_sort({1,2,0},{true,false,false},0));\n    OK(!permutation_from_missing_prefix_sum({1,2,100}));\n\
    \    show_missing({6,8,12,15},permutation_from_missing_prefix_sum({6,8,12,15}));\n\
    \    // Large cases for asymptotic paths.\n    int n=200000;auto a=id(n),b=a;std::reverse(a.begin(),a.end());\n\
    \    OK(minimum_consecutive_value_span(a,n/2)->width==n/2-1);\n    OK(minimum_unlock_adjacent_sort(a,std::vector<bool>(n,true),n)->swaps==std::uint64_t(n)*(n-1)/2);\n\
    \    OK(maximum_and_swap_sort(a).k==0);\n    OK(ranked_single_reversal(b,std::uint64_t(n)*(n+1)/2-1)->permutation==a);\n\
    \    OK(maximum_common_column_lis_sum(a,b).score==n+1);\n    std::cout<<checks<<\"\
    \ independent assertions\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PermutationClueRecovery.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationOrderOptimization.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_01.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:17:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_01.cpp
- /library/tests/sequence_perm2_01.cpp.html
title: tests/sequence_perm2_01.cpp
---
