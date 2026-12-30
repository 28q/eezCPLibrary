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
    path: daily/algorithm/PermutationConstructsAndGames.hpp
    title: "\u30D4\u30DC\u30C3\u30C8\u4EA4\u63DB\u30FB\u6761\u4EF6\u4ED8\u304D\u69CB\
      \u6210\u30FB\u5BFE\u6226\u30B2\u30FC\u30E0"
  - icon: ':warning:'
    path: daily/algorithm/PermutationInsertionCounting.hpp
    title: "\u633F\u5165\u64CD\u4F5C\u30FB\u90E8\u5206\u8EE2\u5012\u8868\u30FB\u7F6E\
      \u63DB\u7D71\u8A08\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationInversionCodeIndex.hpp
    title: "\u52D5\u7684\u8EE2\u5012\u8868\u5FA9\u5143\u30FB\u5024\u57DF\u533A\u9593\
      \u30FB\u8EE2\u5012\u8FBA\u4EA4\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRankPlacement.hpp
    title: "\u5358\u4E00\u30B5\u30A4\u30AF\u30EB\u5272\u5F53\u30FB\u5C0F\u898F\u6A21\
      \u9806\u4F4D\u5DEE\u5206\u914D\u7F6E"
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
    \ daily/algorithm/PermutationInsertionCounting.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PermutationInsertionCounting.hpp\"\n#include\
    \ \"../daily/algorithm/PermutationInversionCodeIndex.hpp\"\n#include \"../daily/algorithm/PermutationConstructsAndGames.hpp\"\
    \n#include \"../daily/algorithm/PermutationRankPlacement.hpp\"\n#include <cstdlib>\n\
    #include <iostream>\n#include <map>\n#include <queue>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily::arrangement;\nusing V=std::vector<int>;using\
    \ U=std::uint64_t;using I=std::int64_t;\nstatic U checks=0;\n#define CHECK(x)\
    \ do{++checks;if(!(x)){std::cerr<<\"failed line \"<<__LINE__<<\": \"<<#x<<'\\\
    n';std::abort();}}while(false)\nstatic V id(int n){V a(n);std::iota(a.begin(),a.end(),0);return\
    \ a;}\nstatic I inv(const V& a){I z=0;for(int i=0;i<int(a.size());++i)for(int\
    \ j=i+1;j<int(a.size());++j)z+=a[i]>a[j];return z;}\nstatic V pivot(V a,int i){V\
    \ p(a.begin()+i+1,a.end());p.push_back(a[i]);p.insert(p.end(),a.begin(),a.begin()+i);return\
    \ p;}\nstatic V inversion_code(const V& p){V v(p.size());for(int i=0;i<int(p.size());++i)for(int\
    \ j=0;j<i;++j)v[i]+=p[j]>p[i];return v;}\nstatic V diag(const V& p){V r(p.size());for(int\
    \ i=0;i<int(p.size());++i)for(int j=0;j<=i;++j)r[i]+=p[j]<=i;return r;}\nstatic\
    \ bool stack_sortable(const V&p){V stack;int t=0;for(int x:p){stack.push_back(x);while(!stack.empty()&&stack.back()==t){stack.pop_back();++t;}}return\
    \ t==int(p.size());}\nstatic UnlockSortGameOutcome unlock_oracle(const V& p){\n\
    \    int n=int(p.size()),asc=0,desc=0;for(int i=0;i<n;++i){if(p[i]!=i)asc|=1<<i;if(p[i]!=n-1-i)desc|=1<<i;}\n\
    \    if(!asc)return UnlockSortGameOutcome::ascending;\n    if(!desc)return UnlockSortGameOutcome::descending;\n\
    \    std::vector<std::array<int,2>> f(1<<n);\n    for(int m=(1<<n)-1;m>=0;--m){\n\
    \        if((asc&m)==asc)f[m][0]=1;\n        if((desc&m)==desc)f[m][1]=1;\n  \
    \      for(int iter=0;iter<4;++iter)for(int t=0;t<2;++t)if(!f[m][t]){\n      \
    \      bool win=f[m][1-t]==-1,lose=f[m][1-t]==1;\n            for(int j=0;j<n;++j)if(!(m>>j&1)){int\
    \ v=f[m|1<<j][1-t];win|=v==-1;lose&=v==1;}\n            if(win)f[m][t]=1;else\
    \ if(lose)f[m][t]=-1;\n        }\n    }\n    return f[0][0]==1?UnlockSortGameOutcome::ascending:f[0][0]==-1?UnlockSortGameOutcome::descending:UnlockSortGameOutcome::draw;\n\
    }\nstatic int bad_triples(const V&p){int z=0;for(int i=2;i<int(p.size());++i){int\
    \ a=p[i-2]+1,b=p[i-1]+1,c=p[i]+1;z+=std::gcd(a,b)==1&&std::gcd(a,c)==1&&std::gcd(b,c)==1;}return\
    \ z;}\nstatic V around(V p,int k){std::sort(p.begin(),p.begin()+k);std::sort(p.begin()+k+1,p.end());return\
    \ p;}\nstatic int pivot_around_oracle(V p,int cap){if(std::is_sorted(p.begin(),p.end()))return\
    \ 0;if(!cap)return 100;int n=int(p.size()),best=100;for(int k=0;k<n;++k){auto\
    \ q=around(p,k);if(q!=p)best=std::min(best,1+pivot_around_oracle(q,cap-1));}return\
    \ best;}\nstatic int forward_match_oracle(V a,const V& b,int i=0){if(i+1>=int(a.size())){int\
    \ z=0;for(int j=0;j<int(a.size());++j)z+=a[j]==b[j];return z;}int best=0;for(int\
    \ j=i+1;j<int(a.size());++j){std::swap(a[i],a[j]);best=std::max(best,forward_match_oracle(a,b,i+1));std::swap(a[i],a[j]);}return\
    \ best;}\nstatic U mixed_color_oracle(const V& a,const V& c){\n    using State=std::pair<U,V>;int\
    \ n=int(a.size());V p=id(n);std::priority_queue<State,std::vector<State>,std::greater<State>>q;q.emplace(0,p);std::map<V,U>d{{p,0}};\n\
    \    while(!q.empty()){auto [w,x]=q.top();q.pop();if(d[x]!=w)continue;bool sorted=true;for(int\
    \ i=1;i<n;++i)sorted&=a[x[i-1]]<=a[x[i]];\n        if(sorted)return w;\n     \
    \   for(int i=1;i<n;++i){V y=x;std::swap(y[i-1],y[i]);U cost=w+(c[x[i-1]]!=c[x[i]]);auto\
    \ it=d.find(y);if(it==d.end()||cost<it->second){d[y]=cost;q.emplace(cost,y);}}\n\
    \    }std::abort();\n}\nint main(){\n    std::mt19937 rng(555933);\n    {std::set<V>\
    \ cur{{0,1}};auto profile=inversion_count_insertion_profile(9);\n     for(int\
    \ n=2;n<=9;++n){CHECK(profile[n]==cur.size());if(n==9)break;std::set<V> next;\n\
    \        for(auto& a:cur)for(int i=0;i<=n;++i){auto b=a;b.insert(b.begin()+i,int(inv(a)));next.insert(b);}\n\
    \        cur.swap(next);\n     }}\n    for(int n=1;n<=4;++n)for(int m=1;m<=4;++m){\n\
    \        using State=std::pair<V,V>;std::set<State> seen{{id(n),id(m)}};std::queue<State>q;q.emplace(id(n),id(m));\n\
    \        while(!q.empty()){auto [a,b]=q.front();q.pop();for(int i=0;i<n;++i)for(int\
    \ j=0;j<m;++j){State x{pivot(a,i),pivot(b,j)};if(seen.insert(x).second)q.push(x);}}\n\
    \        V a=id(n);do{V b=id(m);do{auto plan=synchronous_pivot_block_swap_sort(a,b);CHECK(bool(plan)==bool(seen.count({a,b})));\n\
    \            if(plan){V x=a,y=b;for(auto[i,j]:*plan){CHECK(i>=0&&i<n&&j>=0&&j<m);x=pivot(x,i);y=pivot(y,j);}CHECK(x==id(n)&&y==id(m));}\n\
    \        }while(std::next_permutation(b.begin(),b.end()));}while(std::next_permutation(a.begin(),a.end()));\n\
    \    }\n    for(int tr=0;tr<500;++tr){int n=1+rng()%40,m=1+rng()%40;auto a=id(n),b=id(m);std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);auto\
    \ r=synchronous_pivot_block_swap_sort(a,b);\n        CHECK(bool(r)==(n%2||m%2||inv(a)%2==inv(b)%2));\n\
    \        if(r){CHECK(r->size()<=std::size_t(3*std::max(n,m)));for(auto[i,j]:*r){a=pivot(a,i);b=pivot(b,j);}CHECK(a==id(n)&&b==id(m));}\n\
    \    }\n    for(int n=1;n<=7;++n)for(int k=0;k<=n+1;++k){\n        std::map<V,U>\
    \ exact;V p=id(n);do{auto a=p;for(int j=0;j<k;++j)for(int i=1;i<n;++i)if(a[i]<a[i-1])std::swap(a[i],a[i-1]);++exact[inversion_code(a)];}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(auto& [code,count]:exact)CHECK(count_bubble_preimages_from_partial_inversion_code(code,k)==count);\n\
    \        for(int t=0;t<200;++t){V code(n);for(int i=0;i<n;++i)code[i]=int(rng()%(i+2))-1;U\
    \ count=0;\n            for(const auto& [x,w]:exact){bool ok=true;for(int i=0;i<n;++i)if(code[i]!=-1&&x[i]!=code[i])ok=false;if(ok)count+=w;}\n\
    \            CHECK(count_bubble_preimages_from_partial_inversion_code(code,k)==count);\n\
    \        }\n    }\n    for(int n=1;n<=200;++n){V code(n);for(int i=0;i<n;++i)code[i]=rng()%(i+1);OnlineInversionCodePermutation\
    \ q(code,1+rng()%n);\n        for(int tr=0;tr<100;++tr){int i=rng()%n,x=rng()%(i+1);code[i]=x;q.set(i,x);V\
    \ free=id(n),p(n);for(int j=n-1;j>=0;--j){int k=j-code[j];p[j]=free[k];free.erase(free.begin()+k);}\n\
    \            for(int z=0;z<3;++z){int j=rng()%n;CHECK(q.at(j)==p[j]);}\n     \
    \   }\n    }\n    for(int n=0;n<=8;++n){std::map<V,U> count;V p=id(n);do{++count[diag(p)];}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(const auto& [x,c]:count)for(unsigned mod:{1U,6U,998244353U})CHECK(count_diagonal_prefix_square_overlaps(x,mod)==c%mod);\n\
    \        for(int tr=0;tr<100;++tr){V x(n);for(int&z:x)z=rng()%(n+1);CHECK(count_diagonal_prefix_square_overlaps(x)==count[x]);}\n\
    \    }\n    for(int tr=0;tr<15000;++tr){int n=rng()%16;V a(n);for(int&x:a)x=1+rng()%(n+2);U\
    \ z=0;\n        for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){V x(a.begin()+l,a.begin()+r);std::sort(x.begin(),x.end());bool\
    \ ok=true;for(int j=0;j<r-l;++j)ok&=x[j]==j+1;z+=ok;}\n        CHECK(count_standard_permutation_subarrays(a)==z);\n\
    \    }\n    for(int n=0;n<=8;++n){V p=id(n);do{U z=0;for(int l=0;l<n;++l){int\
    \ m=p[l];for(int r=l+1;r<n;++r){m=std::max(m,p[r]);z+=p[l]+p[r]+1==m;}}CHECK(count_endpoint_sum_maximum_segments(p)==z);}while(std::next_permutation(p.begin(),p.end()));}\n\
    \    for(int n=0;n<=7;++n){V p=id(n);do{std::vector<std::vector<char>> e(n,std::vector<char>(n));for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(p[i]<p[j])e[p[i]][p[j]]=e[p[j]][p[i]]=1;CHECK(permutation_from_complete_pair_order(e)==p);if(n<=6)CHECK(ascending_descending_unlock_game(p)==unlock_oracle(p));}while(std::next_permutation(p.begin(),p.end()));}\n\
    \    for(int mask=0;mask<64;++mask){std::vector<std::vector<char>> e(4,std::vector<char>(4));int\
    \ t=0;for(int i=0;i<4;++i)for(int j=i+1;j<4;++j)e[i][j]=e[j][i]=(mask>>t++)&1;bool\
    \ possible=false;auto p=id(4);do{bool ok=true;for(int i=0;i<4;++i)for(int j=i+1;j<4;++j)ok&=bool(e[p[i]][p[j]])==(p[i]<p[j]);possible|=ok;}while(std::next_permutation(p.begin(),p.end()));CHECK(bool(permutation_from_complete_pair_order(e))==possible);}\n\
    \    for(int n=0;n<=7;++n){V a(n);do{auto plan=parity_pair_copy_sort_plan(a);auto\
    \ b=a;CHECK(int(plan.size())<=n);\n        for(auto [i,j]:plan){CHECK(i<j&&i>=0&&j<n);if((b[i]+b[j])&1)b[j]=b[i];else\
    \ b[i]=b[j];}CHECK(std::is_sorted(b.begin(),b.end()));\n        std::set<Swap>\
    \ expected;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(a[i]>a[j])expected.emplace(i,j);\n\
    \        auto r=sort_by_all_original_inversion_swaps(a);b=a;\n        for(auto\
    \ s:r){CHECK(expected.erase(s)==1);std::swap(b[s.first],b[s.second]);}\n     \
    \   CHECK(expected.empty()&&std::is_sorted(b.begin(),b.end()));\n        int i=0;for(;i<n&&a[i]==3;++i)a[i]=0;if(i==n)break;++a[i];\n\
    \    }while(true);}\n    for(int n=1;n<=3000;++n){auto p=permutation_with_few_coprime_triples(n);detail::permutation(p);CHECK(bad_triples(p)<=6);}\n\
    \    for(int tr=0;tr<50;++tr){int n=3001+rng()%196999;auto p=permutation_with_few_coprime_triples(n);detail::permutation(p);CHECK(bad_triples(p)<=6);}\n\
    \    for(int n=0;n<=7;++n){std::map<V,V> best;std::set<V> pref;auto p=id(n);do{\n\
    \        bool ok=stack_sortable(p);for(int k=0;k<=n;++k){V x(p.begin(),p.begin()+k);pref.insert(x);if(ok)best[x]=p;}\n\
    \    }while(std::next_permutation(p.begin(),p.end()));\n       for(auto& x:pref){auto\
    \ got=lex_max_stack_sortable_completion(n,x);auto it=best.find(x);CHECK(bool(got)==(it!=best.end()));if(got)CHECK(*got==it->second);}\n\
    \    }\n    {V counts(9);for(int n=1;n<=8;++n){auto p=id(n);do{\n        bool\
    \ ok=true;for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)if(r-l+1<n){auto [lo,hi]=std::minmax_element(p.begin()+l,p.begin()+r+1);if(*hi-*lo==r-l)ok=false;}\n\
    \        counts[n]+=ok;\n    }while(std::next_permutation(p.begin(),p.end()));}\n\
    \    for(unsigned mod:{1U,6U,1000000007U}){auto r=simple_interval_free_permutation_counts(8,mod);for(int\
    \ n=1;n<=8;++n)CHECK(r[n]==unsigned(counts[n])%mod);}}\n    for(int n=0;n<=40;++n)for(int\
    \ a=1;a<=n+1;++a)for(int b=1;b<=n+1;++b){bool ok=false;for(int x=0;x*a<=n;++x)for(int\
    \ y=0;x*a+y*b<=n;++y)ok|=x*a+y*b==n;\n        auto p=permutation_cycles_of_two_lengths(n,a,b);CHECK(bool(p)==ok);if(p){detail::permutation(*p);std::vector<char>\
    \ seen(n);for(int i=0;i<n;++i)if(!seen[i]){int len=0;for(int j=i;!seen[j];j=(*p)[j]){seen[j]=1;++len;}CHECK(len==a||len==b);}}\n\
    \    }\n    for(int n=1;n<=9;++n){auto p=id(n);int best=0;do{int z=0;for(int i=0;i<n;++i){if(i%2)z|=p[i]+1;else\
    \ z&=p[i]+1;}best=std::max(best,z);}while(std::next_permutation(p.begin(),p.end()));\n\
    \        auto r=maximize_alternating_and_or_fold(n);CHECK(r.value==best);auto\
    \ x=r.permutation;for(int&v:x)--v;detail::permutation(x);\n    }\n    for(int\
    \ n=5;n<=1000;++n){auto r=maximize_alternating_and_or_fold(n);CHECK(r.value==(n%2?n:2*int(std::bit_floor(unsigned(n)))-1));}\n\
    \    for(int tr=0;tr<2000;++tr){int n=rng()%13,k=1+rng()%5;V a(n);for(int& x:a)x=int(rng()%21)-10;auto\
    \ got=geometric_increasing_window_counts(a,k);\n        for(int len=1;len<=n;++len){U\
    \ z=0;for(int l=0;l+len<=n;++l){bool ok=true;I prev=a[l],pow=1;for(int j=l+1;j<l+len;++j){pow*=k;I\
    \ x=pow*a[j];ok&=prev<x;prev=x;}z+=ok;}CHECK(got[len-1]==z);}\n    }\n    for(int\
    \ mask=0;mask<32768;++mask){std::vector<unsigned> allowed;for(unsigned i=1;i<=15;++i)if(mask>>(i-1)&1)allowed.push_back(i);unsigned\
    \ best=1;\n        for(unsigned n:{2U,4U,8U,16U}){std::vector<char> seen(n);V\
    \ q{0};seen[0]=1;for(std::size_t i=0;i<q.size();++i)for(unsigned x:allowed){unsigned\
    \ v=unsigned(q[i])^x;if(v<n&&!seen[v]){seen[v]=1;q.push_back(int(v));}}if(q.size()==n)best=n;}\n\
    \        auto p=longest_allowed_xor_gray_permutation(allowed,4);CHECK(p.size()==best);std::set<unsigned>\
    \ s(p.begin(),p.end());CHECK(s.size()==best&&*s.rbegin()==best-1);for(unsigned\
    \ i=1;i<p.size();++i)CHECK(std::binary_search(allowed.begin(),allowed.end(),p[i]^p[i-1]));\n\
    \    }\n    for(int n=3;n<=7;++n){V p=id(n);do{auto r=minimum_excluded_pivot_sort_plan(p);CHECK(int(r.size())==pivot_around_oracle(p,3));V\
    \ x=p;for(int k:r)x=around(x,k);CHECK(x==id(n));}while(std::next_permutation(p.begin(),p.end()));}\n\
    \    for(int tr=0;tr<1000;++tr){int n=1+rng()%8;V a(n),b(n);for(int&x:a)x=rng()%5;for(int&x:b)x=rng()%5;auto\
    \ r=maximize_forced_forward_swap_matches(a,b);CHECK(r.matches==forward_match_oracle(a,b));\n\
    \        CHECK(r.partner.size()==std::size_t(n-1));for(int i=0;i<n-1;++i){int\
    \ j=r.partner[i];CHECK(j>i&&j<n);std::swap(a[i],a[j]);}int z=0;for(int i=0;i<n;++i)z+=a[i]==b[i];CHECK(z==r.matches);\n\
    \    }\n    for(int tr=0;tr<1000;++tr){int n=rng()%9,d=rng()%5;V a(n);for(int&x:a)x=rng()%7;std::sort(a.begin(),a.end());V\
    \ p=a;U count=0;do{bool ok=true;for(int i=1;i<n;++i)ok&=p[i]+d>=p[i-1];count+=ok;}while(std::next_permutation(p.begin(),p.end()));CHECK(count_bounded_adjacent_drop_rearrangements(a,d)==count);}\n\
    \    for(int tr=0;tr<500;++tr){int n=1+rng()%8;V p=id(n);std::shuffle(p.begin(),p.end(),rng);std::vector<std::array<int,3>>\
    \ c;\n        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(rng()%4==0)c.push_back({i,j,p[i]-p[j]});\n\
    \        if(n>=2&&rng()%4==0)c.push_back({0,1,int(rng()%(2*n-1))-(n-1)});\n  \
    \      std::vector<unsigned> wanted(n);V q=id(n);bool any=false;do{bool ok=true;for(auto[i,j,d]:c)ok&=q[i]-q[j]==d;if(ok){any=true;for(int\
    \ i=0;i<n;++i)wanted[i]|=1U<<q[i];}}while(std::next_permutation(q.begin(),q.end()));\n\
    \        auto r=possible_ranks_from_differences(n,c);CHECK(bool(r)==any);if(r)CHECK(*r==wanted);\n\
    \    }\n    for(int tr=0;tr<1000;++tr){int n=rng()%9;auto p=id(n);std::shuffle(p.begin(),p.end(),rng);for(int&x:p)if(rng()%3)x=-1;\n\
    \        std::set<int> used;for(int x:p)if(x>=0)used.insert(x);V free;for(int\
    \ i=0;i<n;++i)if(!used.count(i))free.push_back(i);U z=0;\n        do{V a=p;int\
    \ j=0;for(int&x:a)if(x<0)x=free[j++];U v=inv(a);z=(z+v*v)%998244353;}while(std::next_permutation(free.begin(),free.end()));CHECK(sum_squared_inversions_over_partial_completions(p)==z);\n\
    \    }\n    for(int tr=0;tr<300;++tr){int n=1+rng()%7,k=rng()%(std::min(n,5)+1);V\
    \ a=id(n),b=id(n);std::shuffle(a.begin(),a.end(),rng);std::shuffle(b.begin(),b.end(),rng);a.resize(k);b.resize(k);std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());std::string\
    \ x(n,'0'),y=x;for(int i:a)x[i]='1';for(int i:b)y[i]='1';U z=0;\n        do{do{auto\
    \ s=x;for(int i=0;i<k;++i)std::swap(s[a[i]],s[b[i]]);z+=s==y;}while(std::next_permutation(b.begin(),b.end()));}while(std::next_permutation(a.begin(),a.end()));CHECK(count_ordered_one_position_swap_matchings(x,y)==z);\n\
    \    }\n    for(int tr=0;tr<300;++tr){int n=rng()%7;V a(n),c(n);for(int&x:a)x=rng()%5;for(int&x:c)x=rng()%3;CHECK(minimum_different_color_adjacent_sort_cost(a,c)==mixed_color_oracle(a,c));}\n\
    \    std::cout<<\"perm2_10 independent assertions: \"<<checks<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/PermutationInsertionCounting.hpp
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationInversionCodeIndex.hpp
  - daily/algorithm/PermutationConstructsAndGames.hpp
  - daily/algorithm/PermutationRankPlacement.hpp
  - daily/graph/EulerTrailCover.hpp
  isVerificationFile: false
  path: tests/sequence_perm2_10.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_perm2_10.cpp
layout: document
redirect_from:
- /library/tests/sequence_perm2_10.cpp
- /library/tests/sequence_perm2_10.cpp.html
title: tests/sequence_perm2_10.cpp
---
