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
    path: daily/algorithm/PermutationClassicConstructs.hpp
    title: "\u57FA\u672C\u69CB\u6210\u30FB\u7F6E\u63DB\u9806\u4F4D\u30FB\u56FA\u5B9A\
      \u56DE\u6570\u51E6\u7406"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstrainedOrderOptimization.hpp
    title: "\u88DC\u5B8C\u6570\u30FB\u8907\u6570\u9806\u4F4D\u30FB\u30B8\u30E3\u30F3\
      \u30D7\u6700\u77ED\u30FB\u671F\u5F85\u7D71\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationExplicitSwapSchedules.hpp
    title: "\u660E\u793A\u30B3\u30FC\u30C9\u30FB\u68EE\u6797\u4EA4\u63DB\u9806\u30FB\
      \u533A\u9593\u53CD\u8EE2\u6574\u5217"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationSearchAndRankCounts.hpp
    title: "\u4E8C\u5206\u63A2\u7D22\u4E00\u4EA4\u63DB\u30FB\u63A5\u982D\u30D0\u30D6\
      \u30EB\u30FB\u8F9E\u66F8\u9806\u4F4D\u3068\u88DC\u5B8C\u8A08\u6570"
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
    \ daily/algorithm/PermutationClassicConstructs.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationClassicConstructs.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationExplicitSwapSchedules.hpp\"\n#include \"../daily/algorithm/PermutationConstrainedOrderOptimization.hpp\"\
    \n#include <cstdlib>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::arrangement;\nusing V=std::vector<int>;using U=std::uint64_t;using\
    \ I=std::int64_t;\nstatic U checks=0;\n#define CHECK(x) do{++checks;if(!(x)){std::cerr<<\"\
    failed line \"<<__LINE__<<\": \"<<#x<<'\\n';std::abort();}}while(false)\nstatic\
    \ V id(int n){V p(n);std::iota(p.begin(),p.end(),0);return p;}\ntemplate<class\
    \ T>static U inv(const std::vector<T>&a){U z=0;for(int i=0;i<int(a.size());++i)for(int\
    \ j=i+1;j<int(a.size());++j)z+=a[i]>a[j];return z;}\nstatic bool gaps(const V&p){for(int\
    \ i=1;i<int(p.size());++i)if(std::abs(p[i]-p[i-1])==1)return false;return true;}\n\
    static bool prime(int x){if(x<2)return false;for(int i=2;i<=x/i;++i)if(x%i==0)return\
    \ false;return true;}\nstatic std::pair<int,int> monotone(V p){int n=int(p.size());V\
    \ a(n,1),b(n,1);int l=0,d=0;for(int i=0;i<n;++i){for(int j=0;j<i;++j){if(p[j]<p[i])a[i]=std::max(a[i],a[j]+1);if(p[j]>p[i])b[i]=std::max(b[i],b[j]+1);}l=std::max(l,a[i]);d=std::max(d,b[i]);}return\
    \ {l,d};}\nstatic V greedy_code(const V&p){int n=int(p.size());V v(n,-1),used(n);for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)if(!used[j]&&p[j]>p[i]){v[i]=j;used[j]=1;break;}return\
    \ v;}\nstatic bool first_hit_oracle(const V&q,const V& target,int k){int n=int(q.size());auto\
    \ p=id(n),rev=p;for(int i=0;i<n;++i)rev[q[i]]=i;if(p==target)return k==0;std::set<V>\
    \ cur{p};for(int t=1;t<=k;++t){std::set<V> next;for(auto&x:cur)for(auto& op:{q,rev}){auto\
    \ y=x;for(int i=0;i<n;++i)y[i]=x[op[i]];if(y==target){if(t==k)return true;}else\
    \ next.insert(y);}cur.swap(next);}return false;}\nstatic bool subseq(const V&a,const\
    \ V&b){int i=0;for(int x:b)if(i<int(a.size())&&x==a[i])++i;return i==int(a.size());}\n\
    static long double reversal_oracle(V p,int steps){if(!steps)return inv(p);long\
    \ double z=0;int n=int(p.size());for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){std::reverse(p.begin()+l,p.begin()+r);z+=reversal_oracle(p,steps-1);std::reverse(p.begin()+l,p.begin()+r);}return\
    \ z/(n*(n+1)/2);}\nstatic bool extrema_edge(const V&p,int i,int j){if(i>j)std::swap(i,j);auto[a,b]=std::minmax_element(p.begin()+i,p.begin()+j+1);return\
    \ std::min(p[i],p[j])==*a&&std::max(p[i],p[j])==*b;}\nstatic I cyclic_cost(const\
    \ V&p,const V&q){I z=0;for(int i=0;i<int(q.size());++i)z+=std::abs(q[i]-p[q[(i+1)%q.size()]]);return\
    \ z;}\nstatic void merge_limited(V& a,int l,int r,int d){if(!d||r-l<=1)return;int\
    \ m=l+(r-l+1)/2;merge_limited(a,l,m,d-1);merge_limited(a,m,r,d-1);V b;int i=l,j=m;while(i<m&&j<r)b.push_back(a[i]<a[j]?a[i++]:a[j++]);while(i<m)b.push_back(a[i++]);while(j<r)b.push_back(a[j++]);std::copy(b.begin(),b.end(),a.begin()+l);}\n\
    int main(){\n    std::mt19937 rng(182733);\n    for(int tr=0;tr<8000;++tr){int\
    \ n=rng()%40,k=rng()%60;V a(n);for(int&x:a)x=int(rng()%21)-10;auto b=a;for(int\
    \ r=0;r<k;++r)for(int i=1;i<n;++i)if(b[i]<b[i-1])std::swap(b[i],b[i-1]);CHECK(array_after_forward_bubble_rounds(a,k)==b);}\n\
    \    for(int n=0;n<=8;++n)for(int tr=0;tr<200;++tr){V a=id(n),b=a;std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);bool\
    \ ok=false;V p=id(n);do{bool good=true;for(int i=0;i<n;++i)good&=p[i]!=a[i]&&p[i]!=b[i];if(good){ok=true;break;}}while(std::next_permutation(p.begin(),p.end()));auto\
    \ r=third_permutation_avoiding_two_labels(a,b);CHECK(bool(r)==ok);if(r){detail::permutation(*r);for(int\
    \ i=0;i<n;++i)CHECK((*r)[i]!=a[i]&&(*r)[i]!=b[i]);}}\n    for(int n=1;n<=1000;++n){auto\
    \ p=permutation_prime_position_sums(n);for(int i=0;i<n;++i)CHECK(prime(i+1+p[i]));for(int&x:p)--x;detail::permutation(p);}\n\
    \    for(int n=0;n<=9;++n){V p=id(n);std::optional<V> want;U count=0;do{if(gaps(p)){if(!want)want=p;++count;}}while(std::next_permutation(p.begin(),p.end()));CHECK(lex_min_permutation_without_unit_gaps(n)==want);CHECK(count_permutations_without_unit_neighbor_gaps(n)==count%1000000007);}\n\
    \    for(int n=10;n<=300;++n){auto p=lex_min_permutation_without_unit_gaps(n);CHECK(bool(p));detail::permutation(*p);CHECK(gaps(*p));}\n\
    \    for(int n=0;n<=8;++n){auto p=id(n);U rank=0;do{\n        CHECK(permutation_lex_rank_uint64(p)==rank);CHECK(permutation_from_lex_rank_uint64(n,rank)==p);++rank;\n\
    \        V q=id(n);int t=0;do{for(int& x:q)x=p[x];++t;}while(q!=id(n));CHECK(permutation_positive_return_rounds_mod(p)==unsigned(t));\n\
    \    }while(std::next_permutation(p.begin(),p.end()));CHECK(!permutation_from_lex_rank_uint64(n,rank));}\n\
    \    {auto p=id(21);std::reverse(p.begin(),p.end());CHECK(!permutation_lex_rank_uint64(p));auto\
    \ q=permutation_from_lex_rank_uint64(100,std::numeric_limits<U>::max());CHECK(q&&permutation_lex_rank_uint64(*q)==std::numeric_limits<U>::max());}\n\
    \    for(int n=1;n<=8;++n){std::set<std::pair<int,int>> possible;auto p=id(n);do{possible.insert(monotone(p));}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(int l=1;l<=n;++l)for(int d=1;d<=n;++d){auto p=permutation_with_lis_lds_lengths(n,l,d);CHECK(bool(p)==bool(possible.count({l,d})));if(p)CHECK(monotone(*p)==std::pair(l,d));}\n\
    \        for(int k=1;k<=n;++k){bool ok=false;for(auto [l,d]:possible)ok|=std::max(l,d)==k;auto\
    \ p=permutation_with_longest_monotone_length(n,k);CHECK(bool(p)==ok);if(p){auto\
    \ [l,d]=monotone(*p);CHECK(std::max(l,d)==k);}}\n    }\n    for(int n=0;n<=8;++n){V\
    \ p=id(n);do{auto r=bounded_reversal_sort_plan(p);CHECK(r.size()<=p.size());auto\
    \ a=p;for(auto[l,r]:r){CHECK(l>=0&&l<r&&r<=n);std::reverse(a.begin()+l,a.begin()+r);}CHECK(a==id(n));}while(std::next_permutation(p.begin(),p.end()));}\n\
    \    for(int tr=0;tr<300;++tr){int n=1+rng()%200;auto p=id(n);std::shuffle(p.begin(),p.end(),rng);V\
    \ a=p;auto r=bounded_reversal_sort_plan(a);for(auto[l,r]:r)std::reverse(a.begin()+l,a.begin()+r);CHECK(a==id(n));}\n\
    \    for(int tr=0;tr<1200;++tr){int n=1+rng()%100;V p=id(n);std::shuffle(p.begin(),p.end(),rng);auto\
    \ a=p;std::vector<Swap>s;for(int i=0;i<n;++i)if(a[i]!=i){int j=int(std::find(a.begin(),a.end(),i)-a.begin());s.emplace_back(i,j);std::swap(a[i],a[j]);}\n\
    \        std::shuffle(s.begin(),s.end(),rng);auto r=order_forest_swaps_to_sort(p,s);CHECK(bool(r));detail::permutation(*r);for(int\
    \ i:*r)std::swap(p[s[i].first],p[s[i].second]);CHECK(p==id(n));\n    }\n    for(int\
    \ n=1;n<=5;++n){auto p=id(n);std::map<V,V> possible;do{possible[greedy_code(p)]=p;}while(std::next_permutation(p.begin(),p.end()));\n\
    \        V code(n,-1);do{auto r=permutation_from_greedy_unused_larger_code(code);CHECK(bool(r)==bool(possible.count(code)));if(r)CHECK(greedy_code(*r)==code);int\
    \ i=0;for(;i<n&&code[i]==n-1;++i)code[i]=-1;if(i==n)break;++code[i];}while(true);\n\
    \    }\n    for(int tr=0;tr<1000;++tr){int n=1+rng()%100;auto p=id(n);std::shuffle(p.begin(),p.end(),rng);auto\
    \ code=greedy_code(p);auto r=permutation_from_greedy_unused_larger_code(code);CHECK(bool(r));detail::permutation(*r);CHECK(greedy_code(*r)==code);}\n\
    \    for(int tr=0;tr<2000;++tr){int n=1+rng()%8,k=rng()%15;auto q=id(n),p=q;std::shuffle(q.begin(),q.end(),rng);if(rng()%2){for(int\
    \ t=0;t<int(rng()%15);++t)for(int&x:p)x=q[x];}else std::shuffle(p.begin(),p.end(),rng);CHECK(first_hit_under_permutation_or_inverse(q,p,k)==first_hit_oracle(q,p,k));}\n\
    \    for(int n=1;n<=100;++n){auto r=all_pair_swaps_return_plan(n);CHECK(bool(r)==(n%4==0||n%4==1));if(r){CHECK(r->size()==std::size_t(n*(n-1)/2));auto\
    \ p=id(n);std::set<Swap>seen;for(auto [i,j]:*r){CHECK(i<j&&i>=0&&j<n&&seen.emplace(i,j).second);std::swap(p[i],p[j]);}CHECK(p==id(n));}}\n\
    \    for(int tr=0;tr<1200;++tr){int n=rng()%9;V p=id(n);std::shuffle(p.begin(),p.end(),rng);for(int&\
    \ x:p)if(rng()%2)x=-1;U count=0;\n        auto a=id(n);do{bool ok=true;for(int\
    \ i=0;i<n;++i)ok&=a[i]!=i&&(p[i]==-1||p[i]==a[i]);count+=ok;}while(std::next_permutation(a.begin(),a.end()));CHECK(count_derangement_completions(p)==count);\n\
    \    }\n    for(int tr=0;tr<500;++tr){int n=rng()%11,k=1+rng()%6;std::vector<V>\
    \ p(k,id(n));for(auto& q:p)std::shuffle(q.begin(),q.end(),rng);int best=0;\n \
    \       for(int mask=0;mask<(1<<n);++mask){V q;for(int i=0;i<n;++i)if(mask>>i&1)q.push_back(p[0][i]);bool\
    \ ok=true;for(auto& a:p)ok&=subseq(q,a);if(ok)best=std::max(best,int(q.size()));}\n\
    \        auto r=longest_common_subsequence_many_permutations(p);CHECK(int(r.size())==best);for(auto&\
    \ a:p)CHECK(subseq(r,a));\n    }\n    for(int n=1;n<=5;++n){V p=id(n);for(int\
    \ tr=0;tr<100;++tr){std::shuffle(p.begin(),p.end(),rng);int k=rng()%4;CHECK(std::abs(expected_inversions_after_random_interval_reversals(p,k)-reversal_oracle(p,k))<1e-12L);}}\n\
    \    CHECK(std::abs(expected_inversions_after_random_interval_reversals({2,1,0},1000000000ULL)-1.5L)<1e-12L);\n\
    \    for(int n=1;n<=8;++n){V p=id(n);do{V d(n,-1),q{0};d[0]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int j=0;j<n;++j)if(d[j]<0&&extrema_edge(p,q[i],j)){d[j]=d[q[i]]+1;q.push_back(j);}\n\
    \        auto r=endpoint_extrema_jump_path(p);CHECK(r.front()==0&&r.back()==n-1&&int(r.size())==d[n-1]+1);for(std::size_t\
    \ j=1;j<r.size();++j)CHECK(extrema_edge(p,r[j-1],r[j]));}while(std::next_permutation(p.begin(),p.end()));}\n\
    \    for(int n=1;n<=1500;++n){auto r=nonzero_neighbor_sum_permutation_array(n);CHECK(bool(r)==(n==2||n==4||n>=6));if(r){V\
    \ b(n);for(int i=0;i<n;++i){if(i)b[i]+=(*r)[i-1];if(i+1<n)b[i]+=(*r)[i+1];CHECK((*r)[i]!=0);}std::sort(b.begin(),b.end());std::sort(r->begin(),r->end());CHECK(*r==b);}}\n\
    \    for(int n=1;n<=60;++n)for(int k=0;k<=2*(n/2)*(n-n/2)+1;++k){auto p=permutation_with_exact_manhattan_displacement(n,k);CHECK(bool(p)==(!(k%2)&&k<=2*(n/2)*(n-n/2)));if(p){detail::permutation(*p);int\
    \ z=0;for(int i=0;i<n;++i)z+=std::abs(i-(*p)[i]);CHECK(z==k);}}\n    for(int n=1;n<=7;++n)for(int\
    \ x=1;x<=n+1;++x)for(int y=1;y<=n+1;++y){V p=id(n);I best=std::numeric_limits<I>::min();do{I\
    \ w=0;for(int i=1;i<=n;++i)w+=(p[i-1]+1)*((i%x==0)-(i%y==0));best=std::max(best,w);}while(std::next_permutation(p.begin(),p.end()));CHECK(maximum_divisibility_signed_permutation_weight(n,x,y)==best);}\n\
    \    for(int tr=0;tr<700;++tr){int n=1+rng()%8,k=rng()%n;V p=id(n),q=p;std::shuffle(p.begin(),p.end(),rng);U\
    \ best=std::numeric_limits<U>::max();do{bool ok=true;for(int i=0;i<n;++i)for(int\
    \ j=i+1;j<n;++j)ok&=p[q[i]]<=p[q[j]]+k;if(ok)best=std::min(best,inv(q));}while(std::next_permutation(q.begin(),q.end()));\n\
    \        auto r=minimum_inversions_for_globally_bounded_drops(p,k);CHECK(U(r.swaps)==best);detail::permutation(r.indices);CHECK(inv(r.indices)==best);for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)CHECK(p[r.indices[i]]<=p[r.indices[j]]+k);}\n\
    \    for(int tr=0;tr<500;++tr){int n=1+rng()%8;V p=id(n),q=p;std::shuffle(p.begin(),p.end(),rng);I\
    \ best=std::numeric_limits<I>::max();do{best=std::min(best,cyclic_cost(p,q));}while(std::next_permutation(q.begin(),q.end()));auto\
    \ r=minimum_cyclic_relative_permutation_weight(p);detail::permutation(r.order);CHECK(r.weight==best&&cyclic_cost(p,r.order)==best);}\n\
    \    constexpr U mod=998244353;auto power=[](U a,U k){U r=1;for(;k;k>>=1,a=a*a%mod)if(k&1)r=r*a%mod;return\
    \ r;};\n    for(int n=1;n<=8;++n)for(int k=0;k<=5;++k){auto p=id(n);U sum=0,count=0;do{V\
    \ a=p;merge_limited(a,0,n,k);sum=(sum+inv(a))%mod;++count;}while(std::next_permutation(p.begin(),p.end()));CHECK(expected_inversions_after_depth_limited_mergesort(n,k,mod)==sum*power(count,mod-2)%mod);}\n\
    \    for(int n=1;n<=500;++n){auto r=construct_modular_sum_permutation_triple(n);CHECK(bool(r)==bool(n%2));if(r){V\
    \ a,b,c;for(auto[x,y,z]:*r){a.push_back(x);b.push_back(y);c.push_back(z);CHECK((x+y)%n==z);}detail::permutation(a);detail::permutation(b);detail::permutation(c);}}\n\
    \    for(int tr=0;tr<1200;++tr){int n=1+rng()%8;V a(n);for(int&x:a)x=1+rng()%(4*n+5);V\
    \ p=id(n);int best=n+1;do{int d=0;bool ok=true;for(int i=0;i<n;++i){int x=p[i]+1;if(a[i]!=x){++d;ok&=a[i]>2*x;}}if(ok)best=std::min(best,d);}while(std::next_permutation(p.begin(),p.end()));auto\
    \ r=minimum_modulo_permutation_replacements(a);CHECK(bool(r)==(best<=n));if(r){CHECK(int(r->operations.size())==best);for(auto[i,m]:r->operations){CHECK(m>0);a[i]%=m;}CHECK(a==r->permutation);for(int&x:a)--x;detail::permutation(a);}}\n\
    \    std::cout<<\"perm2_12 independent assertions: \"<<checks<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/PermutationClassicConstructs.hpp
  - daily/algorithm/PermutationSearchAndRankCounts.hpp
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationExplicitSwapSchedules.hpp
  - daily/algorithm/PermutationConstrainedOrderOptimization.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_12.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_12.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_12.cpp
- /library/tests/sequence_perm2_12.cpp.html
title: tests/sequence_perm2_12.cpp
---
