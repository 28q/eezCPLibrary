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
    path: daily/algorithm/PermutationExactReordering.hpp
    title: "\u533A\u9593\u4EA4\u63DB\u30FB\u9806\u4F4D\u69CB\u6210\u30FB\u6307\u5B9A\
      \u6574\u5217\u30D7\u30ED\u30BB\u30B9"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationSearchAndRankCounts.hpp
    title: "\u4E8C\u5206\u63A2\u7D22\u4E00\u4EA4\u63DB\u30FB\u63A5\u982D\u30D0\u30D6\
      \u30EB\u30FB\u8F9E\u66F8\u9806\u4F4D\u3068\u88DC\u5B8C\u8A08\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationSwapCostProfiles.hpp
    title: "\u5883\u754C\u8CBB\u7528\u30FB\u7B26\u53F7\u5909\u66F4\u30FB\u9023\u7D9A\
      \u533A\u9593\u8EE2\u5012\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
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
    \ daily/algorithm/PermutationSearchAndRankCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationSearchAndRankCounts.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationExactReordering.hpp\"\n#include \"../daily/algorithm/PermutationSwapCostProfiles.hpp\"\
    \n#include <cstdlib>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;using\
    \ I=std::int64_t;\nstatic U checks=0;\n#define CHECK(x) do{++checks;if(!(x)){std::cerr<<\"\
    failed line \"<<__LINE__<<\": \"<<#x<<'\\n';std::abort();}}while(false)\nstatic\
    \ V id(int n){V a(n);std::iota(a.begin(),a.end(),0);return a;}\ntemplate<class\
    \ T>static U inv(const std::vector<T>&a){U z=0;for(int i=0;i<int(a.size());++i)for(int\
    \ j=i+1;j<int(a.size());++j)z+=a[i]>a[j];return z;}\nstatic int bubble_rounds(V\
    \ p){int r=0;while(!std::is_sorted(p.begin(),p.end())){for(int i=1;i<int(p.size());++i)if(p[i-1]>p[i])std::swap(p[i-1],p[i]);++r;}return\
    \ r;}\nstatic int records_to_tail_rounds(V p){int r=0;while(!std::is_sorted(p.begin(),p.end())){V\
    \ a,b;int m=-1;for(int x:p)if(x>m){a.push_back(x);m=x;}else b.push_back(x);b.insert(b.end(),a.begin(),a.end());p=std::move(b);++r;}return\
    \ r;}\nstatic V swap_blocks(const V&a,TwoBlocks q){auto[l,m,r,s]=q;int n=int(a.size());CHECK(0<=l&&l<m&&m<=r&&r<s&&s<=n);\n\
    \    V b(a.begin(),a.begin()+l);b.insert(b.end(),a.begin()+r,a.begin()+s);b.insert(b.end(),a.begin()+m,a.begin()+r);b.insert(b.end(),a.begin()+l,a.begin()+m);b.insert(b.end(),a.begin()+s,a.end());return\
    \ b;\n}\nstatic int wordmask(const V&a){int m=0;for(int i=0;i<int(a.size());++i)m|=a[i]<<i;return\
    \ m;}\nstatic V word(int n,int mask){V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1;return\
    \ a;}\nstatic bool valid_segments(const V&p,const std::vector<V>& segments){\n\
    \    int n=int(p.size());std::multiset<V> sets;for(auto s:segments){std::sort(s.begin(),s.end());sets.insert(s);}\n\
    \    auto go=[&](auto&& self,int r)->bool{if(r==n)return sets.empty();for(int\
    \ l=0;l<r;++l){V s(p.begin()+l,p.begin()+r+1);std::sort(s.begin(),s.end());auto\
    \ it=sets.find(s);if(it!=sets.end()){sets.erase(it);if(self(self,r+1))return true;sets.insert(s);}}return\
    \ false;};\n    return go(go,1);\n}\nstatic int cycle_distance(const V&p){int\
    \ n=int(p.size()),d=n;V seen(n);for(int i=0;i<n;++i)if(!seen[i]){--d;for(int j=i;!seen[j];j=p[j])seen[j]=1;}return\
    \ d;}\nstatic V complete_perm(V p,V missing){for(int& x:p)if(x==-1){x=missing.back();missing.pop_back();}return\
    \ p;}\nstatic I maximum_subarray(const V&a){I best=std::numeric_limits<I>::min(),sum=0;for(int\
    \ x:a){sum=std::max<I>(x,sum+x);best=std::max(best,sum);}return best;}\nstatic\
    \ bool and_deranged_possible(int n,bool nonzero){std::vector<char> reach(1<<n);reach[0]=1;for(int\
    \ m=0;m<(1<<n);++m)if(reach[m]){int i=std::popcount(unsigned(m))+1;if(i>n)continue;for(int\
    \ j=1;j<=n;++j)if(j!=i&&!(m>>(j-1)&1)&&bool(i&j)==nonzero)reach[m|1<<(j-1)]=1;}return\
    \ reach.back();}\nint main(){\n    std::mt19937 rng(661952);\n    for(int n=0;n<=85;++n){V\
    \ a=id(n);std::vector<U> count(n+1);\n        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){std::swap(a[i],a[j]);int\
    \ z=0;for(int x=0;x<n;++x){int l=0,r=n-1;while(l<=r){int m=(l+r)/2;if(a[m]==x){++z;break;}if(a[m]<x)l=m+1;else\
    \ r=m-1;}}++count[z];std::swap(a[i],a[j]);}\n        CHECK(binary_search_hit_counts_after_one_swap(n)==count);\n\
    \    }\n    for(int n=1;n<=8;++n){std::vector<V> records;V p=id(n);do{V r;for(int\
    \ i=1;i<=n;++i)r.push_back(bubble_rounds(V(p.begin(),p.begin()+i)));records.push_back(std::move(r));}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(int tr=0;tr<100;++tr){std::vector<std::array<int,3>> c;for(int j=0;j<int(rng()%6);++j){int\
    \ k=rng()%n,l=rng()%(n+1),r=rng()%(n+1);if(l>r)std::swap(l,r);c.push_back({k,l,r});}\n\
    \            U want=0;for(auto& a:records){bool ok=true;for(auto[k,l,r]:c){int\
    \ x=int(std::count_if(a.begin(),a.end(),[&](int y){return y<=k;}));if(x<l||x>r)ok=false;}want+=ok;}CHECK(count_prefix_bubble_round_constraints(n,c)==want);\n\
    \        }\n    }\n    for(int tr=0;tr<1200;++tr){int n=1+rng()%60;V p=id(n);std::shuffle(p.begin(),p.end(),rng);std::vector<V>\
    \ seg;\n        for(int r=1;r<n;++r){int l=rng()%r;V s(p.begin()+l,p.begin()+r+1);std::sort(s.begin(),s.end());seg.push_back(s);}std::shuffle(seg.begin(),seg.end(),rng);\n\
    \        auto z=permutation_from_unordered_ending_segments(n,seg);CHECK(bool(z));detail::permutation(*z);CHECK(valid_segments(*z,seg));\n\
    \    }\n    for(int tr=0;tr<2000;++tr){int n=rng()%10;V a(n),b(n);for(int&x:a)x=rng()%5;for(int&x:b)x=rng()%5;bool\
    \ want=false;\n        for(int mask=0;mask<(1<<n);++mask){auto x=a,y=b;for(int\
    \ i=0;i<n;++i)if(mask>>i&1)std::swap(x[i],y[i]);std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());if(x==y){want=true;break;}}\n\
    \        auto z=equal_multisets_by_column_swaps(a,b);CHECK(bool(z)==want);if(z){std::set<int>s;for(int\
    \ i:*z){CHECK(i>=0&&i<n&&s.insert(i).second);std::swap(a[i],b[i]);}std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());CHECK(a==b);}\n\
    \    }\n    for(int n=1;n<=8;++n){std::map<V,V> best;V p=id(n);do{V d(n,1);int\
    \ len=0;for(int i=0;i<n;++i){for(int j=0;j<i;++j)if(p[j]<p[i])d[i]=std::max(d[i],d[j]+1);len=std::max(len,d[i]);}\n\
    \        for(int mask=1;mask<(1<<n);++mask)if(std::popcount(unsigned(mask))==len){V\
    \ q;for(int i=0;i<n;++i)if(mask>>i&1)q.push_back(p[i]);if(std::is_sorted(q.begin(),q.end()))best.try_emplace(q,p);}\n\
    \    }while(std::next_permutation(p.begin(),p.end()));\n        for(auto&[q,p0]:best)CHECK(lex_min_permutation_with_fixed_lis(n,q)==p0);\n\
    \    }\n    for(int n=0;n<=8;++n){auto p=id(n);do{CHECK(prefix_records_to_tail_sort_rounds(p)==records_to_tail_rounds(p));}while(std::next_permutation(p.begin(),p.end()));}\n\
    \    for(int n=1;n<=7;++n){std::vector<std::uint32_t> cost(n-1);for(int i=0;i<n-1;++i)cost[i]=i*i+2*i+1;V\
    \ p=id(n);\n        using State=std::pair<U,V>;std::priority_queue<State,std::vector<State>,std::greater<State>>q;q.emplace(0,p);std::map<V,U>d{{p,0}};\n\
    \        while(!q.empty()){auto [w,x]=q.top();q.pop();if(d[x]!=w)continue;CHECK(minimum_increasing_edge_price_adjacent_sort(x,cost)==w);for(int\
    \ i=0;i<n-1;++i){auto y=x;std::swap(y[i],y[i+1]);U z=w+cost[i];auto it=d.find(y);if(it==d.end()||z<it->second){d[y]=z;q.emplace(z,y);}}}\n\
    \    }\n    for(int n=1;n<=7;++n)for(bool equal:{false,true}){\n        int S=1<<n;std::vector<int>\
    \ comp(S,-1);int group=0;\n        for(int mask=0;mask<S;++mask)if(comp[mask]<0){\n\
    \            V q{mask};comp[mask]=group;for(std::size_t j=0;j<q.size();++j){auto\
    \ x=word(n,q[j]);\n                for(int l=0;l<n;++l)for(int m=l+1;m<n;++m)for(int\
    \ r=m;r<n;++r)for(int s=r+1;s<=n;++s){\n                    if(equal&&m-l!=s-r)continue;\n\
    \                    if(std::accumulate(x.begin()+l,x.begin()+m,0)!=std::accumulate(x.begin()+r,x.begin()+s,0))continue;\n\
    \                    int y=wordmask(swap_blocks(x,{l,m,r,s}));if(comp[y]<0){comp[y]=group;q.push_back(y);}\n\
    \                }\n            }++group;\n        }\n        for(int a=0;a<S;++a)for(int\
    \ b=0;b<S;++b){V x=word(n,a),y=word(n,b);auto z=equal?equal_length_equal_sum_binary_swap_plan(x,y):equal_sum_variable_length_binary_swap_plan(x,y);CHECK(bool(z)==(comp[a]==comp[b]));\n\
    \            if(z){if(equal)CHECK(z->size()<=std::size_t(n/2));for(auto op:*z){auto[l,m,r,s]=op;CHECK(!equal||m-l==s-r);CHECK(std::accumulate(x.begin()+l,x.begin()+m,0)==std::accumulate(x.begin()+r,x.begin()+s,0));x=swap_blocks(x,op);}CHECK(x==y);}\n\
    \        }\n    }\n    for(int n=0;n<=8;++n){std::vector<V> ps;auto p=id(n);do{ps.push_back(p);}while(std::next_permutation(p.begin(),p.end()));int\
    \ m=int(ps.size());U sum=0;\n        for(auto& x:ps){sum+=inv(x);CHECK(sum_inversions_of_lexicographic_prefix(x)==sum%1000000007);}\n\
    \        for(int tr=0;tr<500;++tr){int i=rng()%m,j=rng()%m;CHECK(add_lexicographic_permutation_ranks(ps[i],ps[j])==ps[(i+j)%m]);}\n\
    \    }\n    for(int tr=0;tr<2000;++tr){int n=1+rng()%40,m=rng()%40;auto p=id(n);std::vector<std::pair<U,U>>\
    \ sw;for(int i=0;i<m;++i){int x=rng()%n,y=rng()%n;sw.emplace_back(x+1,y+1);std::swap(p[x],p[y]);}CHECK(infinite_identity_swap_inversions(sw)==inv(p));}\n\
    \    for(int n=1;n<=90;++n)for(int calls=1;calls<=2*n;++calls){auto p=permutation_with_early_stop_mergesort_calls(n,calls);CHECK(bool(p)==(calls%2&&calls<=2*n-1));if(p){detail::permutation(*p);auto\
    \ solve=[&](auto&& self,int l,int r)->int{if(std::is_sorted(p->begin()+l,p->begin()+r))return\
    \ 1;int m=(l+r)/2;int count=1+self(self,l,m)+self(self,m,r);std::inplace_merge(p->begin()+l,p->begin()+m,p->begin()+r);return\
    \ count;};CHECK(solve(solve,0,n)==calls);}}\n    for(int n=1;n<=7;++n){int trials=n<=4?1:500;if(n<=4)for(int\
    \ i=0;i<n;++i)trials*=n;for(int tr=0;tr<trials;++tr){V a(n);int z=tr;for(int&x:a){if(n<=4){x=z%n;z/=n;}else\
    \ x=rng()%n;}V p=id(n),best;int count=n+1;do{int d=0;for(int i=0;i<n;++i)d+=a[i]!=p[i];if(d<count){count=d;best=p;}}while(std::next_permutation(p.begin(),p.end()));auto\
    \ r=minimum_replacements_lex_min_permutation(a);CHECK(r.replacements==count&&r.permutation==best);}}\n\
    \    for(int tr=0;tr<1000;++tr){V p(rng()%50);for(int&x:p)x=int(rng()%20)-10;auto\
    \ a=p;std::vector<V> want;\n        while(!a.empty()){V pile,remain;int mx=std::numeric_limits<int>::min();for(int\
    \ x:a){if(pile.empty()||x>mx){pile.push_back(x);mx=x;}else remain.push_back(x);}want.push_back(pile);a=std::move(remain);}CHECK(extract_repeated_prefix_record_piles(p)==want);\n\
    \    }\n    for(int tr=0;tr<1200;++tr){int n=1+rng()%7;auto a=id(n),b=id(n);std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);\n\
    \        for(int&x:a)if(rng()%2)x=-1;\n        for(int&x:b)if(rng()%2)x=-1;\n\
    \        V x,y;for(int i=0;i<n;++i){if(std::find(a.begin(),a.end(),i)==a.end())x.push_back(i);if(std::find(b.begin(),b.end(),i)==b.end())y.push_back(i);}\n\
    \        std::vector<std::uint32_t>want(n);\n        do{auto pa=complete_perm(a,x);do{auto\
    \ pb=complete_perm(b,y);V pos(n),c(n);for(int i=0;i<n;++i)pos[pb[i]]=i;for(int\
    \ i=0;i<n;++i)c[i]=pos[pa[i]];++want[cycle_distance(c)];}while(std::next_permutation(y.begin(),y.end()));}while(std::next_permutation(x.begin(),x.end()));\n\
    \        CHECK(count_partial_permutation_pairs_by_swap_distance(a,b)==want);\n\
    \    }\n    for(int n=0;n<=8;++n){auto p=id(n);std::vector<V> fixed;do{V flat,seen(n);\n\
    \        std::vector<V> cycles;std::fill(seen.begin(),seen.end(),0);for(int i=0;i<n;++i)if(!seen[i]){V\
    \ c;for(int j=i;!seen[j];j=p[j]){c.push_back(j);seen[j]=1;}std::rotate(c.begin(),std::max_element(c.begin(),c.end()),c.end());cycles.push_back(c);}std::sort(cycles.begin(),cycles.end());for(auto&c:cycles)flat.insert(flat.end(),c.begin(),c.end());if(flat==p)fixed.push_back(p);\n\
    \    }while(std::next_permutation(p.begin(),p.end()));\n        for(int i=0;i<int(fixed.size());++i)CHECK(kth_self_cycle_flattened_permutation(n,i+1)==fixed[i]);\n\
    \        CHECK(!kth_self_cycle_flattened_permutation(n,fixed.size()+1));\n   \
    \ }\n    for(int n=1;n<=7;++n){V p=id(n);do{for(int target=0;target<n;++target){auto\
    \ r=lex_min_swap_plan_for_exact_sort_distance(p,target);V a=p;CHECK(r.size()==std::size_t(std::abs(cycle_distance(p)-target)));\n\
    \       for(auto s:r){int d=cycle_distance(a);std::optional<Swap> want;for(int\
    \ i=0;i<n&&!want;++i)for(int j=i+1;j<n;++j){std::swap(a[i],a[j]);int x=cycle_distance(a);std::swap(a[i],a[j]);if(std::abs(x-target)<std::abs(d-target)){want=Swap(i,j);break;}}CHECK(s==want);std::swap(a[s.first],a[s.second]);}CHECK(cycle_distance(a)==target);}\n\
    \    }while(std::next_permutation(p.begin(),p.end()));}\n    for(int tr=0;tr<800;++tr){int\
    \ n=1+rng()%7,k=rng()%3;V a(n);for(int&x:a)x=int(rng()%21)-10;std::set<V> cur{a};for(int\
    \ i=0;i<k;++i){auto next=cur;for(auto x:cur)for(int l=0;l<n;++l)for(int r=l+1;r<n;++r){std::swap(x[l],x[r]);next.insert(x);std::swap(x[l],x[r]);}cur.swap(next);}I\
    \ best=std::numeric_limits<I>::min();for(auto& x:cur)best=std::max(best,maximum_subarray(x));CHECK(maximum_subarray_sum_after_bounded_arbitrary_swaps(a,k)==best);}\n\
    \    for(int n=1;n<=200;++n)for(int k=0;k<=n;++k){auto p=permutation_with_exact_gcd_aligned_count(n,k);CHECK(bool(p)==(k<n));if(p){detail::permutation(*p);int\
    \ z=0;for(int i=0;i<n;++i)z+=std::gcd(i+1,(*p)[i]+1)>1;CHECK(z==k);}}\n    for(int\
    \ tr=0;tr<2000;++tr){int n=rng()%11;V a(n);for(int&x:a)x=int(rng()%11)-5;U best=std::numeric_limits<U>::max();for(int\
    \ mask=0;mask<(1<<n);++mask){V p=a;for(int i=0;i<n;++i)if(mask>>i&1)p[i]=-p[i];best=std::min(best,inv(p));}auto\
    \ r=minimum_signed_inversions_with_equal_magnitudes(a);CHECK(r.inversions==best&&inv(r.signed_values)==best);for(int\
    \ i=0;i<n;++i)CHECK(std::abs(r.signed_values[i])==std::abs(a[i]));}\n    for(int\
    \ n=0;n<=8;++n){auto p=id(n);std::vector<std::uint32_t>want(n+1);do{int z=0;for(int\
    \ i=0;i<n;++i)z+=std::abs(p[i]-i)==1;++want[z];}while(std::next_permutation(p.begin(),p.end()));CHECK(count_unit_displacement_permutations(n)==want);}\n\
    \    for(int tr=0;tr<6000;++tr){int n=rng()%20;V a(n);for(int&x:a)x=rng()%10;U\
    \ k=rng()%50,z=0;for(int l=0;l<n;++l)for(int r=l+1;r<n;++r){V b(a.begin(),a.begin()+l+1);b.insert(b.end(),a.begin()+r,a.end());z+=inv(b)<=k;}CHECK(count_middle_excisions_under_inversion_budget(a,k)==z);}\n\
    \    for(int n=1;n<=7;++n)for(int k=1;k<=n;++k){V p=id(n);std::map<V,V> best;do{V\
    \ c(n);for(int i=0;i<n;++i)for(int j=0;j<i;++j)c[p[i]]+=p[j]>=p[i]+k;best.try_emplace(c,p);}while(std::next_permutation(p.begin(),p.end()));for(auto&\
    \ [c,a]:best)CHECK(lex_min_permutation_from_gap_predecessor_counts(c,k)==a);}\n\
    \    for(int n=1;n<=400;++n){auto r=construct_and_constrained_derangements(n);if(n<=12){CHECK(bool(r.zero)==and_deranged_possible(n,false));CHECK(bool(r.nonzero)==and_deranged_possible(n,true));}for(bool\
    \ type:{false,true}){auto p=type?r.nonzero:r.zero;if(p){auto a=*p;for(int& x:a)--x;detail::permutation(a);for(int\
    \ i=1;i<=n;++i)CHECK((*p)[i-1]!=i&&bool((*p)[i-1]&i)==type);}}}\n    std::cout<<\"\
    perm2_11 independent assertions: \"<<checks<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/PermutationSearchAndRankCounts.hpp
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationExactReordering.hpp
  - daily/graph/EulerTrailCover.hpp
  - daily/algorithm/PermutationSwapCostProfiles.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_11.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_11.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_11.cpp
- /library/tests/sequence_perm2_11.cpp.html
title: tests/sequence_perm2_11.cpp
---
