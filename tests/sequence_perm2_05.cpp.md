---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdvancedProcessQueries.hpp
    title: "\u9806\u5217\u306E\u64CD\u4F5C\u9006\u50CF\u6570\u30FB\u533A\u9593\u4E26\
      \u3079\u66FF\u3048\u30FB\u6BD4\u8F03\u4EA4\u63DB\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstructiveProfiles.hpp
    title: "\u5C40\u6240\u6761\u4EF6\u30FB\u8F9E\u66F8\u9806\u30FBLIS/LDS \u306B\u3088\
      \u308B\u9806\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PermutationLocalRearrangementQueries.hpp
    title: "\u5C40\u6240\u4EA4\u63DB\u30FB\u5FAA\u74B0\u6D88\u53BB\u30FB\u9806\u5E8F\
      \u306E\u5FA9\u5143\u3068\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRankAndMergePlans.hpp
    title: "\u9806\u4F4D\u6307\u5B9A\u30FB\u4E8C\u5217\u306E\u30DE\u30FC\u30B8\u30FB\
      \u9806\u5217\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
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
    \ daily/algorithm/PermutationAdvancedProcessQueries.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationAdvancedProcessQueries.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationRankAndMergePlans.hpp\"\n#include \"../daily/algorithm/PermutationLocalRearrangementQueries.hpp\"\
    \n#include <algorithm>\n#include <cstdint>\n#include <deque>\n#include <iostream>\n\
    #include <map>\n#include <numeric>\n#include <queue>\n#include <random>\n#include\
    \ <set>\n#include <vector>\nusing namespace eez::daily::arrangement;\nusing V=std::vector<int>;using\
    \ U=std::uint64_t;\nstatic U checks=0;\n#define CHECK(...) do{++checks;if(!(__VA_ARGS__)){std::cerr<<\"\
    check at \"<<__LINE__<<\" failed\\n\";std::abort();}}while(false)\nV id(int n){V\
    \ p(n);std::iota(p.begin(),p.end(),0);return p;}\nint roll(std::mt19937&r,int\
    \ n){return int(r()%unsigned(n));}\nV perm(std::mt19937& r,int n){V p=id(n);std::shuffle(p.begin(),p.end(),r);return\
    \ p;}\nU inv(const V&a){U v=0;for(int i=0;i<int(a.size());++i)for(int j=i+1;j<int(a.size());++j)v+=a[i]>a[j];return\
    \ v;}\nint main(){\n    std::mt19937 rng(489372);\n    for(int n=1;n<=7;++n)for(int\
    \ m=1;m<=n;++m){\n        V p=id(n);std::vector<V> states;do{states.push_back(p);}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(int step=0;step<=2*n+1;++step){\n            std::map<V,unsigned>\
    \ counts;for(auto& x:states)++counts[x];\n            do{CHECK(count_cyclic_window_sort_preimages(p,m,step)==counts[p]);}while(std::next_permutation(p.begin(),p.end()));\n\
    \            for(auto& x:states){V w;for(int j=0;j<m;++j)w.push_back(x[(step+j)%n]);std::sort(w.begin(),w.end());for(int\
    \ j=0;j<m;++j)x[(step+j)%n]=w[j];}\n        }\n    }\n    for(int n=1;n<=7;++n)for(int\
    \ t=0;t<8;++t){\n        ComparatorSortingInputCounter counter(n);V p=id(n);std::vector<V>\
    \ states;\n        do{states.push_back(p);}while(std::next_permutation(p.begin(),p.end()));\n\
    \        CHECK(counter.count()==1);\n        for(int q=0;q<80&&n>=2;++q){int l=roll(rng,n-1),r=l+1+roll(rng,n-l-1);U\
    \ expected=0;\n            for(auto& x:states){if(x[l]>x[r])std::swap(x[l],x[r]);expected+=std::is_sorted(x.begin(),x.end());}\n\
    \            CHECK(counter.compare_exchange(l,r)==expected);\n        }\n    }\n\
    \    for(int n=0;n<=6;++n){\n        V goal=id(n);std::map<V,U> d,dw;std::vector<V>\
    \ q{goal};d[goal]=0;\n        using State=std::pair<U,V>;std::priority_queue<State,std::vector<State>,std::greater<State>>\
    \ pq;pq.emplace(0,goal);dw[goal]=0;\n        auto legal=[](const V& v,int l,int\
    \ r){for(int i=l+1;i<r;++i)if(v[i]!=i)return false;return true;};\n        for(std::size_t\
    \ h=0;h<q.size();++h)for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)if(legal(q[h],l,r)){\n\
    \            auto v=q[h];std::swap(v[l],v[r]);if(d.try_emplace(v,d[q[h]]+1).second)q.push_back(v);\n\
    \        }\n        while(!pq.empty()){auto [cost,v]=pq.top();pq.pop();if(dw[v]!=cost)continue;\n\
    \            for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)if(legal(v,l,r)){auto x=v;std::swap(x[l],x[r]);U\
    \ c=cost+r-l;\n                if(!dw.contains(x)||c<dw[x]){dw[x]=c;pq.emplace(c,x);}}\n\
    \        }\n        for(auto a:q){auto costs=minimum_fixed_gap_swap_costs(a);CHECK(costs.count==d[a]&&costs.distance_cost==dw[a]);\n\
    \            auto moves=minimum_fixed_gap_sort(a);CHECK(moves.size()==costs.count);U\
    \ price=0;\n            for(auto [l,r]:moves){CHECK(legal(a,l,r));price+=r-l;std::swap(a[l],a[r]);}CHECK(a==goal&&price==costs.distance_cost);}\n\
    \    }\n    for(int n=1;n<=7;++n){\n        V p=id(n);do{\n            std::vector<V>\
    \ best(n+1);\n            for(unsigned mask=0;mask<(1U<<(n-1));++mask){\n    \
    \            std::vector<Interval> blocks;int l=0;for(int i=1;i<=n;++i)if(i==n||(mask>>(i-1)&1U)){blocks.emplace_back(l,i);l=i;}\n\
    \                std::sort(blocks.begin(),blocks.end(),[&](auto a,auto b){return\
    \ p[a.first]>p[b.first];});V values;\n                for(auto [l,r]:blocks)values.insert(values.end(),p.begin()+l,p.begin()+r);\n\
    \                int k=int(blocks.size());if(best[k].empty()||values<best[k])best[k]=values;\n\
    \            }\n            for(int k=1;k<=n;++k){auto x=minimum_worst_block_reorder(p,k);CHECK(x.values==best[k]);CHECK(x.block_starts.size()==unsigned(k)&&x.block_starts.front()==0);}\n\
    \        }while(std::next_permutation(p.begin(),p.end()));\n    }\n    for(int\
    \ n=2;n<=6;++n) {\n        V init(n);for(int i=0;i<n;++i)init[i]=1<<i;std::set<V>\
    \ states{init};\n        for(int len=n;len>1;--len){\n            std::set<V>\
    \ next;for(auto p:states)do{V x;for(int i=1;i<len;++i)x.push_back(p[i]^p[i-1]);std::sort(x.begin(),x.end());next.insert(x);}while(std::next_permutation(p.begin(),p.end()));\n\
    \            states=std::move(next);\n        }\n        for(int t=0;t<200;++t){std::vector<U>\
    \ a(n);for(U& x:a)x=rng();U expected=0;\n            for(auto& state:states){U\
    \ x=0;for(int i=0;i<n;++i)if(state[0]>>i&1)x^=a[i];expected=std::max(expected,x);}CHECK(maximum_rearranged_adjacent_xor_pyramid(a)==expected);}\n\
    \    }\n    for(int t=0;t<350;++t){\n        int n=roll(rng,8);std::vector<ArbitraryPairMaximumConstraint>\
    \ edges;auto p=perm(rng,n);\n        if(n>=2)for(int j=roll(rng,12);j--;){int\
    \ l=roll(rng,n-1),r=l+1+roll(rng,n-l-1),v=t%2?std::max(p[l],p[r]):roll(rng,n);edges.push_back({l,r,v});}\n\
    \        V q=id(n);U expected=0;auto good=[&](const V& a){for(auto [i,j,m]:edges)if(std::max(a[i],a[j])!=m)return\
    \ false;return true;};\n        do{expected+=good(q);}while(std::next_permutation(q.begin(),q.end()));\n\
    \        for(unsigned mod:{1U,6U,998244353U}){auto out=count_arbitrary_pair_maximum_permutations(n,edges,mod);CHECK(bool(out)==(expected!=0));if(out){CHECK(out->count==expected%mod&&good(out->permutation));auto\
    \ a=out->permutation;std::sort(a.begin(),a.end());CHECK(a==id(n));}}\n    }\n\
    \    for(int t=0;t<350;++t){\n        int n=roll(rng,10),q=roll(rng,20);V a(n);for(int&\
    \ x:a)x=roll(rng,6)-3;\n        std::vector<RangeThresholdShuffleQuery> queries;for(int\
    \ i=0;i<q;++i){int l=roll(rng,n+1),r=l+roll(rng,n-l+1);queries.push_back({l,r,roll(rng,10)-5});}\n\
    \        auto answer=range_threshold_shuffle_counts(a,queries);\n        for(int\
    \ i=0;i<q;++i){auto [l,r,x]=queries[i];V b;for(int j=l;j<r;++j)if(a[j]<x)b.push_back(a[j]);std::sort(b.begin(),b.end());U\
    \ c=0;do{++c;}while(std::next_permutation(b.begin(),b.end()));CHECK(answer[i]==c);}\n\
    \    }\n    for(int t=0;t<600;++t){\n        int n=1+roll(rng,9),m=1+roll(rng,9);V\
    \ a=perm(rng,12),b=perm(rng,12);a.resize(n);b.resize(m);\n        int period=std::lcm(n,m),k=1+roll(rng,100);V\
    \ miss;for(int i=0;i<period;++i)if(a[i%n]!=b[i%m])miss.push_back(i+1);\n     \
    \   auto got=kth_periodic_word_mismatch(a,b,k);CHECK(bool(got)==!miss.empty());if(got)CHECK(*got==U((k-1)/int(miss.size())*period+miss[(k-1)%miss.size()]));\n\
    \    }\n    for(int n=1;n<=8;++n){\n        std::map<std::pair<int,int>,U> counts;V\
    \ p=id(n);\n        do{\n            for(int x=0;x<n;++x){int l=0,r=n;\n     \
    \           while(l<r){int mid=l+(r-l)/2;if(p[mid]<=x)l=mid+1;else r=mid;}\n \
    \               if(l>0&&p[l-1]==x)++counts[{x,int(std::find(p.begin(),p.end(),x)-p.begin())}];}\n\
    \        }while(std::next_permutation(p.begin(),p.end()));\n        for(int x=0;x<n;++x)for(int\
    \ i=0;i<n;++i)CHECK(count_binary_search_success_permutations(n,x,i)==counts[{x,i}]);\n\
    \        U rank=0;do{bool ok=true;for(int i=1;i<n;++i)ok&=p[i]>=p[i-1]-1;if(ok){++rank;CHECK(kth_layered_almost_sorted_permutation(n,rank)==p);}}while(std::next_permutation(p.begin(),p.end()));\n\
    \        CHECK(!kth_layered_almost_sorted_permutation(n,rank+1));\n    }\n   \
    \ for(int n=2;n<=7;++n){\n        V sorted=id(n);std::map<V,int> d;std::vector<V>\
    \ q;\n        for(int i=0;i<n-1;++i){auto p=sorted;std::swap(p[i],p[i+1]);q.push_back(p);d[p]=0;}\n\
    \        for(std::size_t h=0;h<q.size();++h)for(int l=0;l<n;++l)for(int r=l+1;r<n;++r){auto\
    \ p=q[h];std::swap(p[l],p[r]);if(d.try_emplace(p,d[q[h]]+1).second)q.push_back(p);}\n\
    \        for(auto p:q){auto result=minimum_arbitrary_swaps_to_one_inversion(p);CHECK(result&&result->swaps.size()==unsigned(d[p]));\n\
    \            for(auto [l,r]:result->swaps)std::swap(p[l],p[r]);\n            CHECK(inv(p)==1);}\n\
    \    }\n    for(int n=1;n<=1000;++n){\n        V a=square_index_sum_permutation(n),b=maximize_distinct_circular_gcds(n),sorted=a;std::sort(sorted.begin(),sorted.end());CHECK(sorted==id(n));\n\
    \        for(int i=0;i<n;++i){int sum=i+a[i],root=int(std::sqrt(double(sum)));CHECK(root*root==sum);}\n\
    \        std::set<int> gcd;for(int i=0;i<n;++i)gcd.insert(std::gcd(b[i],b[(i+1)%n]));CHECK(gcd.size()==unsigned(std::max(1,n/2)));\n\
    \        std::sort(b.begin(),b.end());for(int i=0;i<n;++i)CHECK(b[i]==i+1);\n\
    \    }\n    for(int n=0;n<=8;++n){\n        V p=id(n);U mirror_total=0;int best=0;\n\
    \        auto reset=[](const V& a){int x=0;for(int p:a)x=x<p?x+p:0;return x;};\n\
    \        do{\n            auto schedule=increasing_suffix_add_sort_schedule(p);V\
    \ a=p;\n            for(int t=0;t<n;++t){CHECK(schedule[t]>=0&&schedule[t]<n);for(int\
    \ i=schedule[t];i<n;++i)a[i]+=t+1;}\n            CHECK(std::is_sorted(a.begin(),a.end()));\n\
    \            if(n){V a=p;for(int&x:a)++x;best=std::max(best,reset(a));}\n    \
    \        a=p;a.insert(a.end(),p.rbegin(),p.rend());mirror_total+=inv(a);\n   \
    \     }while(std::next_permutation(p.begin(),p.end()));\n        if(n)CHECK(reset(maximize_resetting_accumulator(n))==best);\n\
    \        for(unsigned mod:{1U,6U,1000000007U})CHECK(sum_reversed_concatenation_inversions(n,mod)==mirror_total%mod);\n\
    \    }\n    for(int t=0;t<200;++t){\n        int n=roll(rng,8);V a(n);for(int&\
    \ x:a)x=roll(rng,5);std::set<V> middle{V{}};\n        for(int i=n-1;i>=0;--i){std::set<V>\
    \ next;for(auto& v:middle){\n            int l=int(v.size()/2),r=int((v.size()+1)/2);for(int\
    \ j=l;j<=r;++j){auto w=v;w.insert(w.begin()+j,a[i]);next.insert(w);}}\n      \
    \      middle=std::move(next);}\n        std::set<V> outputs;\n        for(auto\
    \ b:middle){auto dfs=[&](auto&& self,V v,V prefix)->void{\n            if(v.empty()){outputs.insert(prefix);return;}\n\
    \            int l=int((v.size()-1)/2),r=int(v.size()/2);for(int i=l;i<=r;++i){V\
    \ q=v,p=prefix;p.push_back(q[i]);q.erase(q.begin()+i);self(self,q,p);}};\n   \
    \         dfs(dfs,b,{});\n        }\n        CHECK(least_middle_insert_extract_order(a)==*outputs.begin());\n\
    \        for(auto& p:outputs)CHECK(middle_insert_extract_reachable(a,p));\n  \
    \      auto b=a;std::shuffle(b.begin(),b.end(),rng);CHECK(middle_insert_extract_reachable(a,b)==outputs.contains(b));\n\
    \    }\n    for(int t=0;t<220;++t){\n        int n=roll(rng,8);std::vector<Swap>\
    \ a(n);for(auto& [x,y]:a){x=roll(rng,3);y=roll(rng,4);}V p=id(n);U expect=0;\n\
    \        do{bool first=true,second=true;for(int i=1;i<n;++i){first&=a[p[i-1]].first<=a[p[i]].first;second&=a[p[i-1]].second<=a[p[i]].second;}expect+=!first&&!second;}while(std::next_permutation(p.begin(),p.end()));\n\
    \        CHECK(count_orders_unsorted_in_both_coordinates(a)==expect);\n    }\n\
    \    for(int n=0;n<=8;++n)for(int t=0;t<100;++t){\n        V p=perm(rng,n);int\
    \ k=roll(rng,n+1);bool possible=false;\n        auto merge=[](const V& a,const\
    \ V& b){V out;std::size_t i=0,j=0;while(i<a.size()||j<b.size()){if(j==b.size()||(i<a.size()&&a[i]<b[j]))out.push_back(a[i++]);else\
    \ out.push_back(b[j++]);}return out;};\n        for(unsigned mask=0;mask<(1U<<n);++mask)if(std::popcount(mask)==k){V\
    \ a,b;for(int i=0;i<n;++i)((mask>>i&1U)?a:b).push_back(p[i]);possible|=merge(a,b)==p;}\n\
    \        auto answer=unmerge_by_smaller_head(p,k);CHECK(bool(answer)==possible);if(answer){CHECK(answer->first.size()==unsigned(k)&&merge(answer->first,answer->second)==p);}\n\
    \    }\n    for(int t=0;t<250;++t){\n        int n=2+roll(rng,5),m=2+roll(rng,n-1),d=1+roll(rng,n);auto\
    \ p=perm(rng,n),a=perm(rng,n);a.resize(m);\n        auto bad=[&](const V& v){for(int\
    \ i=1;i<m;++i){int l=int(std::find(v.begin(),v.end(),a[i-1])-v.begin()),r=int(std::find(v.begin(),v.end(),a[i])-v.begin());if(l>=r||r-l>d)return\
    \ true;}return false;};\n        std::map<V,int> dist;std::vector<V> q{p};dist[p]=0;int\
    \ goal=-1;\n        for(std::size_t h=0;h<q.size();++h){auto v=q[h];if(bad(v)){goal=dist[v];break;}for(int\
    \ i=0;i<n-1;++i){auto z=v;std::swap(z[i],z[i+1]);if(dist.try_emplace(z,dist[v]+1).second)q.push_back(z);}}\n\
    \        auto path=minimum_adjacent_swaps_to_break_bounded_subsequence(p,a,d);CHECK(path&&path->size()==unsigned(goal));\n\
    \        for(int i:*path)std::swap(p[i],p[i+1]);\n        CHECK(bad(p));\n   \
    \ }\n    for(int t=0;t<220;++t){\n        int n=roll(rng,8);auto p=perm(rng,n);V\
    \ flags(n),q=id(n);for(int& x:flags)x=roll(rng,2);\n        auto score=[&](const\
    \ V& q){int s=0;\n            for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(flags[i]>flags[j]&&q[i]<q[j])return\
    \ 1000000;\n            for(int i=0;i<n;++i)s+=std::abs(q[i]-p[i]);\n        \
    \    return s;};\n        int best=1000000;do{best=std::min(best,score(q));}while(std::next_permutation(q.begin(),q.end()));\n\
    \        auto got=minimum_l1_priority_reranking(p,flags);CHECK(score(got)==best);\n\
    \    }\n    for(int t=0;t<800;++t){\n        int n=roll(rng,13);V a(n);for(int&\
    \ x:a)x=1+roll(rng,20);auto alive=id(n);V out;std::size_t current=0;std::optional<int>\
    \ prev;int nochange=0;\n        while(!alive.empty()&&nochange<=int(alive.size())){\n\
    \            int i=alive[current],value=a[i];if(prev&&std::gcd(*prev,value)==1){out.push_back(i);alive.erase(alive.begin()+std::ptrdiff_t(current));if(alive.empty())break;current%=alive.size();prev.reset();nochange=0;}\n\
    \            else{prev=value;current=(current+1)%alive.size();++nochange;}\n \
    \       }\n        CHECK(circular_coprime_erasure_order(a)==out);\n    }\n   \
    \ for(int n=0;n<=10;++n){\n        std::set<V> valid;\n        for(int mask=0;mask<(1<<n);++mask){V\
    \ a(n),s(n);for(int i=0;i<n;++i)a[i]=(mask>>i)&1;\n            for(int k=1;k<=n;++k){V\
    \ b=a;std::sort(b.begin(),b.begin()+k);for(int i=0;i<n;++i)s[i]+=b[i];}\n    \
    \        valid.insert(s);CHECK(binary_array_from_prefix_sort_sums(s)==a);\n  \
    \      }\n        for(int t=0;t<60;++t){V s(n);for(int& x:s)x=roll(rng,n+1);CHECK(bool(binary_array_from_prefix_sort_sums(s))==valid.contains(s));}\n\
    \    }\n    for(int n=1;n<=8;++n){\n        V goal=id(2*n);std::map<V,int> d;std::vector<V>\
    \ q{goal};d[goal]=0;\n        auto move=[&](V p,int t){if(t==0){for(int i=0;i<2*n;i+=2)std::swap(p[i],p[i+1]);}else\
    \ for(int i=0;i<n;++i)std::swap(p[i],p[n+i]);return p;};\n        for(std::size_t\
    \ h=0;h<q.size();++h)for(int t=0;t<2;++t){auto p=move(q[h],t);if(d.try_emplace(p,d[q[h]]+1).second)q.push_back(p);}\n\
    \        for(int t=0;t<200;++t){V p=t%2?perm(rng,2*n):q[roll(rng,int(q.size()))];auto\
    \ out=minimum_global_pair_half_swap_sort(p);CHECK(bool(out)==d.contains(p));\n\
    \            if(out){CHECK(out->size()==unsigned(d[p]));for(int k:*out)p=move(p,k);CHECK(p==goal);}}\n\
    \    }\n    for(int t=0;t<250;++t){\n        int n=roll(rng,9);V a(n);for(int&\
    \ x:a)x=roll(rng,20)-10;std::sort(a.begin(),a.end());\n        auto cost=[](const\
    \ V& x){U ans=0;int l=100000000,r=-100000000;for(int v:x){l=std::min(l,v);r=std::max(r,v);ans+=r-l;}return\
    \ ans;};\n        U best=100000000;auto b=a;do{best=std::min(best,cost(b));}while(std::next_permutation(b.begin(),b.end()));\n\
    \        auto out=minimum_prefix_span_sum_reorder(a);CHECK(out.cost==best&&cost(out.values)==best);std::sort(out.values.begin(),out.values.end());CHECK(out.values==a);\n\
    \    }\n    std::cout<<\"perm2_05 independent assertions: \"<<checks<<\"\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/PermutationAdvancedProcessQueries.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationRankAndMergePlans.hpp
  - daily/algorithm/PermutationConstructiveProfiles.hpp
  - daily/algorithm/PermutationLocalRearrangementQueries.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_05.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_05.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_05.cpp
- /library/tests/sequence_perm2_05.cpp.html
title: tests/sequence_perm2_05.cpp
---
