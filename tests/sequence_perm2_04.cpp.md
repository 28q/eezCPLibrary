---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstructiveProfiles.hpp
    title: "\u5C40\u6240\u6761\u4EF6\u30FB\u8F9E\u66F8\u9806\u30FBLIS/LDS \u306B\u3088\
      \u308B\u9806\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationStructuralOptimization.hpp
    title: "\u30D6\u30ED\u30C3\u30AF\u30FB\u65B9\u5411\u4ED8\u304D\u56DE\u8EE2\u30FB\
      \u30B5\u30A4\u30AF\u30EB\u9078\u629E\u306E\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PermutationWeightedCounting.hpp
    title: "\u90E8\u5206\u7F6E\u63DB\u306E\u88DC\u5B8C\u30FB\u5B89\u5B9A\u30BD\u30FC\
      \u30C8\u64CD\u4F5C\u5217\u30FB\u8EE2\u5012\u6570\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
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
    \ daily/algorithm/PermutationStructuralOptimization.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationStructuralOptimization.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationWeightedCounting.hpp\"\n#include \"../daily/algorithm/PermutationConstructiveProfiles.hpp\"\
    \n#include <algorithm>\n#include <cmath>\n#include <cstdint>\n#include <iostream>\n\
    #include <map>\n#include <numeric>\n#include <random>\n#include <set>\n#include\
    \ <vector>\nusing namespace eez::daily::arrangement;\nusing V=std::vector<int>;using\
    \ U=std::uint64_t;using I=std::int64_t;using M=std::uint32_t;\nstatic U checks=0;\n\
    #define CHECK(...) do{++checks;if(!(__VA_ARGS__)){std::cerr<<\"check at \"<<__LINE__<<\"\
    \ failed\\n\";std::abort();}}while(false)\nV identity(int n){V a(n);std::iota(a.begin(),a.end(),0);return\
    \ a;}\nint roll(std::mt19937& r,int n){return int(r()%unsigned(n));}\nV perm(std::mt19937&\
    \ r,int n){auto a=identity(n);std::shuffle(a.begin(),a.end(),r);return a;}\nU\
    \ inv(const V& a,bool weighted=false){U ret=0;for(int i=0;i<int(a.size());++i)for(int\
    \ j=i+1;j<int(a.size());++j)if(a[i]>a[j])ret+=weighted?j-i:1;return ret;}\nint\
    \ lis(const V& a){V d;for(int x:a){auto it=std::lower_bound(d.begin(),d.end(),x);if(it==d.end())d.push_back(x);else\
    \ *it=x;}return int(d.size());}\nint gap_lis(const V& a){V d;for(int i=1;i<int(a.size());++i)d.push_back(std::abs(a[i]-a[i-1]));return\
    \ lis(d);}\nint beauty(const V&a){V b=a;std::reverse(b.begin(),b.end());return\
    \ std::min(lis(a),lis(b));}\nV records(const V& a){int n=int(a.size());V out;for(int\
    \ t=0;t<n;++t){int max=-1,c=0;for(int j=0;j<n;++j){int x=a[(n-t+j)%n];if(x>max){max=x;++c;}}out.push_back(c);}return\
    \ out;}\nint main(){\n    std::mt19937 rng(218379);\n    // Literal cut count\
    \ of each source-index order (all possible final arrangements).\n    for(int t=0;t<160;++t){\n\
    \        int n=roll(rng,8),c=roll(rng,16);std::vector<I> a(n),b(n);\n        for(auto&\
    \ x:a)x=roll(rng,21)-10;\n        for(auto& x:b)x=roll(rng,21)-10;\n        V\
    \ p=identity(n);I best=1000000;\n        do{I cost=0;for(int i=0;i<n;++i){cost+=std::abs(a[p[i]]-b[i]);if(i>0&&p[i]!=p[i-1]+1)cost+=c;}best=std::min(best,cost);}while(std::next_permutation(p.begin(),p.end()));\n\
    \        auto result=minimum_cut_reorder_edit_cost(a,b,c);CHECK(result.cost==best);\n\
    \        V positions;for(auto [l,r]:result.block_order){CHECK(0<=l&&l<r&&r<=n);for(int\
    \ i=l;i<r;++i)positions.push_back(i);}\n        auto sorted=positions;std::sort(sorted.begin(),sorted.end());CHECK(sorted==identity(n));\n\
    \        I witness=I(std::max(0,int(result.block_order.size())-1))*c;\n      \
    \  for(int i=0;i<n;++i)witness+=std::abs(a[positions[i]]-b[i]);\n        CHECK(witness==best);\n\
    \    }\n    // Directed edges for rotating any interval by exactly one step, computed\n\
    \    // across the entire permutation graph by reverse-direction Bellman-Ford.\n\
    \    for(int n=1;n<=6;++n)for(int trial=0;trial<4;++trial){\n        U ca=roll(rng,9),cb=roll(rng,9);std::map<V,U>\
    \ dist;V p=identity(n);\n        do{dist[p]=p==identity(n)?0:1000000;}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(std::size_t rep=0;rep<dist.size();++rep){bool change=false;\n   \
    \         for(auto& [v,d]:dist)for(int l=0;l<n;++l)for(int r=l+2;r<=n;++r){\n\
    \                V b=v;std::rotate(b.begin()+l,b.begin()+l+1,b.begin()+r);U next=dist[b]+ca;\n\
    \                if(next<d){d=next;change=true;}\n                b=v;std::rotate(b.begin()+l,b.begin()+r-1,b.begin()+r);next=dist[b]+cb;\n\
    \                if(next<d){d=next;change=true;}\n            }\n            if(!change)break;\n\
    \        }\n        for(auto const& [v,d]:dist){auto result=minimum_directional_rotation_sort(v,ca,cb);CHECK(result.cost==d);\n\
    \            CHECK(std::is_sorted(result.unmoved_values.begin(),result.unmoved_values.end()));}\n\
    \    }\n    for(int t=0;t<300;++t){\n        int n=roll(rng,8);V p=perm(rng,n),q=perm(rng,n);std::vector<V>\
    \ aa,bb;V x=identity(n);\n        do{\n            bool a=true,b=true;for(int\
    \ i=0;i<n;++i){a&=x[i]==i||x[i]==p[i];b&=x[i]==i||x[i]==q[i];}if(a)aa.push_back(x);if(b)bb.push_back(x);\n\
    \        }while(std::next_permutation(x.begin(),x.end()));\n        int best=0;for(auto&\
    \ a:aa)for(auto& b:bb){int c=0;for(int i=0;i<n;++i)c+=a[i]!=b[i];best=std::max(best,c);}\n\
    \        auto out=maximum_cycle_choice_hamming_distance(p,q);CHECK(out.distance==best);\n\
    \        CHECK(std::find(aa.begin(),aa.end(),out.first)!=aa.end());CHECK(std::find(bb.begin(),bb.end(),out.second)!=bb.end());\n\
    \        int c=0;for(int i=0;i<n;++i)c+=out.first[i]!=out.second[i];CHECK(c==best);\n\
    \    }\n    for(int n=1;n<=7;++n){\n        std::vector<std::pair<V,int>> goals;\n\
    \        for(unsigned mask=0;mask<(1U<<(n-1));++mask){V a;for(int x=0;x<n-1;++x)if(mask>>x&1U)a.push_back(x);int\
    \ peak=int(a.size());a.push_back(n-1);\n            for(int x=n-2;x>=0;--x)if(!(mask>>x&1U))a.push_back(x);\n\
    \            goals.emplace_back(a,peak);\n        }\n        V p=identity(n);\n\
    \        do{\n            std::vector<U> best(n,1000000);U min=1000000;\n    \
    \        for(auto& [a,k]:goals){V pos(n),relative(n);for(int i=0;i<n;++i)pos[a[i]]=i;for(int\
    \ i=0;i<n;++i)relative[i]=pos[p[i]];\n                U d=inv(relative);best[k]=std::min(best[k],d);min=std::min(min,d);}\n\
    \            auto out=minimum_adjacent_mountain_swaps(p);CHECK(out.count==min);\n\
    \            for(int k=0;k<n;++k){auto m=minimum_adjacent_mountain_swaps(p,k);CHECK(m.count==best[k]);\n\
    \                V pos(n),relative(n);for(int i=0;i<n;++i)pos[m.mountain[i]]=i;for(int\
    \ i=0;i<n;++i)relative[i]=pos[p[i]];CHECK(inv(relative)==m.count);\n         \
    \       CHECK(m.mountain[k]==n-1);\n            }\n        }while(std::next_permutation(p.begin(),p.end()));\n\
    \    }\n    for(int n=1;n<=7;++n){\n        std::map<V,int> d;std::vector<V> q;\n\
    \        for(int s=0;s<n;++s){auto p=identity(n);std::rotate(p.begin(),p.begin()+s,p.end());d[p]=0;q.push_back(p);}\n\
    \        for(std::size_t h=0;h<q.size();++h)for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){auto\
    \ p=q[h];std::swap(p[i],p[j]);if(d.try_emplace(p,d[q[h]]+1).second)q.push_back(p);}\n\
    \        for(auto a:q){auto result=minimum_circular_arbitrary_sort(a);CHECK(result.swaps.size()==unsigned(d[a]));\n\
    \            for(auto [i,j]:result.swaps){CHECK(i>=0&&i<n&&j>=0&&j<n&&i!=j);std::swap(a[i],a[j]);}\n\
    \            for(int i=0;i<n;++i)CHECK(a[i]==(i+result.shift)%n);\n        }\n\
    \    }\n    for(int n=1;n<=10;++n)for(int t=0;t<80;++t){\n        V a(n);for(int&\
    \ x:a)x=roll(rng,41)-20;int sum=std::accumulate(a.begin(),a.end(),0);\n      \
    \  bool feasible=false;\n        for(int op=0;op<=1;++op)feasible|=(sum+op*n*(n+1)/2)%n==0;\n\
    \        auto out=equalize_by_permutation_additions(a);CHECK(bool(out)==feasible);\n\
    \        if(out){std::vector<I> b(a.begin(),a.end());for(auto p:*out){auto s=p;std::sort(s.begin(),s.end());auto\
    \ goal=identity(n);for(int& x:goal)++x;CHECK(s==goal);for(int i=0;i<n;++i)b[i]+=p[i];}\n\
    \            CHECK(std::all_of(b.begin(),b.end(),[&](I x){return x==b[0];}));}\n\
    \    }\n    for(int t=0;t<250;++t){\n        int n=roll(rng,9);V a=perm(rng,n);for(int&\
    \ x:a)if(roll(rng,2))x=-1;\n        V p=identity(n);int best=n+1;\n        do{bool\
    \ ok=true;for(int i=0;i<n;++i)if(a[i]>=0&&a[i]!=p[i])ok=false;if(ok){int c=0;for(int\
    \ i=1;i<n;++i)c+=(p[i]^p[i-1])&1;best=std::min(best,c);}}while(std::next_permutation(p.begin(),p.end()));\n\
    \        auto out=minimum_parity_change_completion(a);CHECK(out&&out->changes==best);auto\
    \ s=out->permutation;std::sort(s.begin(),s.end());CHECK(s==identity(n));\n   \
    \     int c=0;for(int i=0;i<n;++i){CHECK(a[i]<0||a[i]==out->permutation[i]);if(i)c+=(out->permutation[i]^out->permutation[i-1])&1;}CHECK(c==best);\n\
    \    }\n    // Explicitly enumerate every source, sweep once, and count compatible\
    \ observations.\n    for(int n=0;n<=8;++n){\n        std::vector<V> after;V p=identity(n);\n\
    \        do{V q=p;for(int i=1;i<n;++i)if(q[i]<q[i-1])std::swap(q[i],q[i-1]);after.push_back(q);}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(int t=0;t<100;++t){V q=perm(rng,n);for(int& x:q)if(roll(rng,2))x=-1;U\
    \ expected=0;\n            for(auto& a:after){bool ok=true;for(int i=0;i<n;++i)ok&=q[i]==-1||q[i]==a[i];expected+=ok;}\n\
    \            for(M mod:{1U,6U,998244353U,~0U})CHECK(count_partial_bubble_sweep_preimages(q,mod)==expected%mod);\n\
    \        }\n    }\n    // Every completion produces a projected vector of pair\
    \ minima; deduplicate explicitly.\n    for(int n=0;n<=4;++n)for(int t=0;t<130;++t){\n\
    \        V a=perm(rng,2*n),p=identity(2*n);for(int& x:a)if(roll(rng,3))x=-1;\n\
    \        std::set<V> outputs;\n        do{bool ok=true;for(int i=0;i<2*n;++i)ok&=a[i]<0||a[i]==p[i];if(ok){V\
    \ b;for(int i=0;i<2*n;i+=2)b.push_back(std::min(p[i],p[i+1]));outputs.insert(b);}}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(M mod:{6U,998244353U,1000000007U})CHECK(count_partial_pair_minimum_projections(a,mod)==outputs.size()%mod);\n\
    \    }\n    for(int n=0;n<=6;++n)for(int t=0;t<50;++t){\n        V a=perm(rng,n);int\
    \ steps=roll(rng,4);\n        auto dfs=[&](auto&& self,V p,int k)->U{if(!k)return\
    \ inv(p,true);U ans=0;\n            for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){V\
    \ q=p;std::reverse(q.begin()+l,q.begin()+r);ans+=self(self,q,k-1);}\n        \
    \    return ans;};\n        U expected=dfs(dfs,a,steps);\n        for(M mod:{1U,2U,6U,998244353U,~0U})CHECK(summed_distance_weighted_inversions_after_reversals(a,steps,mod)==expected%mod);\n\
    \    }\n    for(int t=0;t<350;++t){\n        int n=roll(rng,8),k=1+roll(rng,4),steps=roll(rng,7);std::vector<U>\
    \ a(n),b;\n        int range=1;for(int j=0;j<k;++j)range*=10;\n        for(auto&\
    \ x:a)x=roll(rng,range);\n        if(n>1&&roll(rng,3)==0)a[1]=a[0];\n        b=a;std::shuffle(b.begin(),b.end(),rng);\n\
    \        auto sort_digit=[](std::vector<U>& x,int d){U power=1;while(d--)power*=10;std::stable_sort(x.begin(),x.end(),[&](U\
    \ a,U b){return a/power%10<b/power%10;});};\n        if(t%2){b=a;for(int j=0;j<steps;++j)sort_digit(b,roll(rng,k));}\n\
    \        auto dfs=[&](auto&& self,std::vector<U> p,int count)->U{\n          \
    \  if(!count)return p==b;\n            U sum=0;for(int j=0;j<k;++j){auto q=p;sort_digit(q,j);sum+=self(self,q,count-1);}return\
    \ sum;\n        };\n        U expected=dfs(dfs,a,steps);\n        for(M mod:{2U,6U,998244353U,~0U})CHECK(count_stable_digit_sort_schedules(a,b,k,steps,mod)==expected%mod);\n\
    \    }\n    for(int n=0;n<=11;++n)for(int t=0;t<50;++t){\n        V p=perm(rng,n);U\
    \ expected=0;\n        for(unsigned mask=0;mask<(1U<<n);++mask){V q=p,sub;for(int\
    \ i=0;i<n;++i)if(mask>>i&1U)sub.push_back(p[i]);\n            std::sort(sub.begin(),sub.end());int\
    \ k=0;for(int i=0;i<n;++i)if(mask>>i&1U)q[i]=sub[k++];expected+=inv(q);}\n   \
    \     CHECK(summed_inversions_after_all_subsequence_sorts(p)==expected%998244353);\n\
    \    }\n    for(int t=0;t<400;++t){\n        int n=roll(rng,200);auto p=perm(rng,n);U\
    \ expected=0;\n        for(int i=0;i<n;++i)for(int j=i;j<n;++j)expected+=std::gcd(i+1,j+1)>1&&std::gcd(p[i]+1,p[j]+1)>1;\n\
    \        CHECK(count_index_value_non_coprime_pairs(p)==expected);\n    }\n   \
    \ for(int t=0;t<200;++t){\n        int n=roll(rng,8);std::vector<U> a(n);for(U&\
    \ x:a)x=roll(rng,100000);\n        if(n&&t%4==0)a[0]=~U(0);\n        V p=identity(n);U\
    \ sum=0;constexpr U mod=998244353;\n        do{U value=0;for(int i:p){auto s=std::to_string(a[i]);for(char\
    \ c:s)value=(value*10+unsigned(c-'0'))%mod;}sum=(sum+value)%mod;}while(std::next_permutation(p.begin(),p.end()));\n\
    \        CHECK(sum_decimal_concatenations_over_all_orders(a)==sum);\n    }\n \
    \   for(int t=0;t<200;++t){\n        int n=roll(rng,8);std::vector<U> a(n);for(U&\
    \ x:a)x=roll(rng,8);V p=identity(n);U count=0;\n        do{bool ok=true;for(int\
    \ i=1;i<n;++i){U l=~U(0),r=~U(0);for(int j=0;j<i;++j)l&=a[p[j]];for(int j=i;j<n;++j)r&=a[p[j]];ok&=l==r;}count+=ok;}while(std::next_permutation(p.begin(),p.end()));\n\
    \        CHECK(count_balanced_and_split_reorders(a)==count);\n    }\n    for(int\
    \ n=0;n<=8;++n){\n        V p=identity(n);std::vector<int> best(n);\n        do{\n\
    \            if(n)best[p[0]]=std::max(best[p[0]],gap_lis(p));\n            std::vector<U>\
    \ sums(n);\n            for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(p[j]<p[i])sums[i]+=p[j]+1;\n\
    \            CHECK(permutation_from_smaller_predecessor_sums(sums)==p);\n    \
    \    }while(std::next_permutation(p.begin(),p.end()));\n        for(int i=0;i<n;++i){auto\
    \ a=maximize_gap_lis_permutation(n,i);CHECK(a.front()==i&&gap_lis(a)==best[i]);std::sort(a.begin(),a.end());CHECK(a==identity(n));}\n\
    \    }\n    for(int t=0;t<300;++t){\n        int n=1+roll(rng,9);V a=perm(rng,n),b=perm(rng,n);for(int&\
    \ x:a)x=2*x;for(int& x:b)x=2*x+1;U cost=1000000;\n        for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)if(a[i]<b[j])cost=std::min(cost,U(i+j));\n        auto actual=minimum_two_row_adjacent_swaps_for_lex_order(a,b);CHECK(actual&&actual->count==cost);CHECK(a[actual->first_index]<b[actual->second_index]);\n\
    \    }\n    for(int t=0;t<180;++t){\n        int n=roll(rng,8);V a(n);for(int&\
    \ x:a)x=1+roll(rng,16);auto b=a;std::sort(b.begin(),b.end());U best=0;int best_beauty=0;\n\
    \        auto score=[](const V& a){U x=0;for(int i=0;i<int(a.size());++i)for(int\
    \ j=i+1;j<int(a.size());++j)x+=std::gcd(a[i],2*a[j])>1;return x;};\n        do{best=std::max(best,score(b));best_beauty=std::max(best_beauty,beauty(b));}while(std::next_permutation(b.begin(),b.end()));\n\
    \        auto result=maximum_directed_gcd_pair_reorder(a);CHECK(result.score==best&&score(result.values)==best);\n\
    \        auto m=maximum_balanced_lis_lds_reorder(a);CHECK(m.score==best_beauty&&beauty(m.values)==best_beauty);\n\
    \        std::sort(m.values.begin(),m.values.end());std::sort(a.begin(),a.end());CHECK(m.values==a);\n\
    \    }\n    for(int t=0;t<300;++t){\n        int n=roll(rng,12),k=1+roll(rng,80);auto\
    \ p=perm(rng,n),q=perm(rng,n);V x=p,y=q;\n        if(k==1)CHECK(inverse_compose_recurrence(p,q,k)==p);\n\
    \        else{for(int s=2;s<k;++s){V z(n);for(int i=0;i<n;++i)z[x[i]]=y[i];x=y;y=z;}CHECK(inverse_compose_recurrence(p,q,k)==y);}\n\
    \    }\n    for(int t=0;t<250;++t){\n        int n=1+roll(rng,8),q=roll(rng,8);V\
    \ p=perm(rng,n);std::vector<ProbabilisticPrefixSort> steps;\n        for(int j=0;j<q;++j)steps.push_back({roll(rng,n+1),roll(rng,5)/4.L});\n\
    \        long double expected=0;\n        for(unsigned mask=0;mask<(1U<<q);++mask){V\
    \ a=p;long double prob=1;for(int i=0;i<q;++i)if(mask>>i&1U){prob*=steps[i].probability;std::sort(a.begin(),a.begin()+steps[i].length);}else\
    \ prob*=1-steps[i].probability;\n            if(std::is_sorted(a.begin(),a.end()))expected+=prob;}\n\
    \        CHECK(std::abs(probability_sorted_after_prefix_sorts(p,steps)-expected)<1e-15L);\n\
    \        I best=std::int64_t(p.back())-p.front();for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r)for(int\
    \ k=0;k<r-l;++k){V a=p;std::rotate(a.begin()+l,a.begin()+l+k,a.begin()+r);best=std::max(best,I(a.back())-a.front());}\n\
    \        auto out=maximum_endpoint_difference_after_rotation(p);CHECK(out.difference==best);auto\
    \ [l,r]=out.interval;std::rotate(p.begin()+l,p.begin()+l+out.left_shift,p.begin()+r);CHECK(I(p.back())-p.front()==best);\n\
    \        if(n>1){std::vector<Swap> pairs;for(int i=1;i<n;++i)pairs.emplace_back(p[i-1]-100,p[i]-100);\n\
    \            std::shuffle(pairs.begin(),pairs.end(),rng);for(auto& e:pairs)if(roll(rng,2))std::swap(e.first,e.second);\n\
    \            auto path=restore_distinct_path_from_adjacent_pairs(pairs);CHECK(bool(path));for(int&\
    \ x:*path)x+=100;\n            auto reverse=p;std::reverse(reverse.begin(),reverse.end());CHECK(*path==p||*path==reverse);}\n\
    \    }\n    for(int n=1;n<=6;++n){\n        V p=identity(n);std::set<V> valid;do{valid.insert(records(p));}while(std::next_permutation(p.begin(),p.end()));\n\
    \        V a(n,1);for(;;){auto out=permutation_from_cyclic_record_counts(a);CHECK(bool(out)==valid.contains(a));if(out){CHECK(records(*out)==a);auto\
    \ s=*out;std::sort(s.begin(),s.end());CHECK(s==identity(n));}\n            int\
    \ i=0;while(i<n&&a[i]==n)a[i++]=1;if(i==n)break;++a[i];}\n    }\n    CHECK(!restore_distinct_path_from_adjacent_pairs({{1,2},{2,3},{3,1}}));\n\
    \    CHECK(!permutation_from_smaller_predecessor_sums({1,0}));\n    CHECK(!minimum_parity_change_completion({0,0}));\n\
    \    std::cout<<\"perm2_04 independent assertions: \"<<checks<<\"\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PermutationStructuralOptimization.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/PermutationConstructiveProfiles.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_04.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:04:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_04.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_04.cpp
- /library/tests/sequence_perm2_04.cpp.html
title: tests/sequence_perm2_04.cpp
---
