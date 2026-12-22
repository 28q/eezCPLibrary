---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_subarray_extrema_ranges.cpp
    title: benchmarks/offline_subarray_extrema_ranges.cpp
  - icon: ':warning:'
    path: tests/offline_subarray_extrema_ranges.cpp
    title: tests/offline_subarray_extrema_ranges.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineSubarrayExtremaRanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineSubarrayExtremaRanges.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/OfflineSubarrayExtremaRanges.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineSubarrayExtremaRanges.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineSubarrayExtremaRanges.hpp\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <bit>\n#include\
    \ <cstdint>\n#include <deque>\n#include <iterator>\n#include <limits>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::fast {\n\n// Exact minimum/maximum sums over nonempty subarrays in each\
    \ query range.\nstruct OfflineSubarrayExtremaRanges {\n    using Value = std::int64_t;\n\
    \    using Wide = __int128_t;\n    struct Query { int l, r; };\n    struct Result\
    \ {\n        Wide sum_minimum = 0, sum_maximum = 0;\n        [[nodiscard]] Wide\
    \ sum_spread() const { return sum_maximum-sum_minimum; }\n        bool operator==(const\
    \ Result&) const = default;\n    };\n    enum class Backend { Automatic, Direct,\
    \ Sweep };\n    struct Options {\n        int minimum_length = 1;\n        int\
    \ maximum_length = std::numeric_limits<int>::max();\n        Backend backend =\
    \ Backend::Automatic;\n    };\n    // Bounds all flat int indices and all signed\
    \ 128-bit tag/Fenwick moments.\n    static constexpr int max_size = 1 << 26;\n\
    \nprivate:\n    using W = Value;\n    using I = Wide;\n    using Ans = std::array<I,2>;\n\
    \    using Q = Query;\n    // Lazy tags integrate the old value before applying\
    \ any assignment.\n    class Tree{\n        struct St{\n            I cur=0,sum=0,kick=0;W\
    \ val=0;\n            int add=0;bool set=false;\n        };\n        int n=1;\n\
    \        std::vector<std::array<St,2>> d;\n        void tag(int i,int c,int size,bool\
    \ set,W val,int mult,I kick){\n            auto& x=d[i][c];x.sum+=x.cur*mult+kick*size;\n\
    \            if(x.set)x.kick+=I(mult)*x.val;else x.add+=mult;\n            x.kick+=kick;\n\
    \            if(set){x.cur=I(val)*size;x.set=true;x.val=val;}\n        }\n   \
    \     void push(int i,int l,int m,int r){\n            for(int c=0;c<2;++c){\n\
    \                auto& x=d[i][c];\n                if(x.set||x.add||x.kick){\n\
    \                    tag(i*2,c,m-l,x.set,x.val,x.add,x.kick);\n              \
    \      tag(i*2+1,c,r-m,x.set,x.val,x.add,x.kick);\n                    x.set=false;x.add=0;x.kick=0;\n\
    \                }\n            }\n        }\n        void pull(int i){for(int\
    \ c=0;c<2;++c){d[i][c].cur=d[i*2][c].cur+d[i*2+1][c].cur;d[i][c].sum=d[i*2][c].sum+d[i*2+1][c].sum;}}\n\
    \        void up(int i,int l,int r,int a,int b,int c,W x){\n            if(a<=l&&r<=b){\n\
    \                if(c>=0)tag(i,c,r-l,true,x,0,0);\n                else {tag(i,0,r-l,false,0,1,0);tag(i,1,r-l,false,0,1,0);}\n\
    \                return;\n            }\n            const int m=(l+r)/2;push(i,l,m,r);\n\
    \            if(a<m)up(i*2,l,m,a,b,c,x);\n            if(m<b)up(i*2+1,m,r,a,b,c,x);\n\
    \            pull(i);\n        }\n        Ans get(int x,int l,int r,int a,int\
    \ b){\n            if(a<=l&&r<=b)return {d[x][0].sum,d[x][1].sum};\n         \
    \   const int m=(l+r)/2;push(x,l,m,r);\n            Ans p{},q{};if(a<m)p=get(x*2,l,m,a,b);if(m<b)q=get(x*2+1,m,r,a,b);\n\
    \            return {p[0]+q[0],p[1]+q[1]};\n        }\n    public:\n        explicit\
    \ Tree(int s){while(n<s)n*=2;d.resize(2*n);}\n        void set(int l,int r,int\
    \ c,W x){if(l<r)up(1,0,n,l,r,c,x);}\n        void add(int l,int r){if(l<r)up(1,0,n,l,r,-1,0);}\n\
    \        Ans ask(int l,int r){return l<r?get(1,0,n,l,r):Ans{};}\n    };\n    static\
    \ std::vector<Ans> sweep(std::span<const W> a,std::span<const Q> qs,int K,int\
    \ U){\n        const int n=a.size();\n        std::vector<int> first(n+1,-1),next(qs.size(),-1);std::vector<Ans>\
    \ out(qs.size());\n        for(int i=0;i<static_cast<int>(qs.size());++i){const\
    \ auto [l,r]=qs[i];if(r-l>=K){next[i]=first[r];first[r]=i;}}\n        Tree st(n);std::vector<std::pair<W,int>>\
    \ s[2];\n        for(int r=0;r<n;++r){\n            const auto x=a[r];\n     \
    \       for(int c=0;c<2;++c){\n                int l=r;\n                while(!s[c].empty()&&(c?s[c].back().first<=x:s[c].back().first>=x)){l=s[c].back().second;s[c].pop_back();}\n\
    \                s[c].emplace_back(x,l);st.set(l,r+1,c,x);\n            }\n  \
    \          st.add(std::max(0,r+1-U),r-K+2);\n            for(int i=first[r+1];i>=0;i=next[i])out[i]=st.ask(qs[i].l,r+1);\n\
    \        }\n        return out;\n    }\n    static I tri(int n){return n<=0?0:I(n)*(I(n)+1)/2;}\n\
    \    // Each index owns the intervals for which it is the leftmost extremum.\n\
    \    static std::vector<Ans> owner(std::span<const W> a,std::span<const Q> qs,int\
    \ K,int U){\n        int width=0;\n        for(auto [l,r]:qs)width=std::max(width,r-l);\n\
    \        std::vector<Ans> out(qs.size());\n        std::vector<int> lo(width),hi(width),stk;stk.reserve(width);\n\
    \        for(int q=0;q<static_cast<int>(qs.size());++q){\n            const auto\
    \ [l,r]=qs[q];\n            const int m=r-l;\n            if(m<K)continue;\n \
    \           for(int c=0;c<2;++c){\n                stk.clear();\n            \
    \    std::fill_n(hi.begin(),m,m);\n                for(int j=0;j<m;++j){\n   \
    \                 while(!stk.empty()&&(c?a[l+stk.back()]<a[l+j]:a[l+stk.back()]>a[l+j])){\n\
    \                        hi[stk.back()]=j;stk.pop_back();\n                  \
    \  }\n                    lo[j]=stk.empty()?0:stk.back()+1;\n                \
    \    stk.push_back(j);\n                }\n                I sum=0;\n        \
    \        for(int j=0;j<m;++j){\n                    const int x=j-lo[j]+1,y=hi[j]-j;\n\
    \                    const auto f=[&](int t){return tri(t)-tri(t-x)-tri(t-y)+tri(t-x-y);};\n\
    \                    sum+=I(a[l+j])*(f(U)-f(K-1));\n                }\n      \
    \          out[q][c]=sum;\n            }\n        }\n        return out;\n   \
    \ }\n    static std::vector<Ans> fixed(std::span<const W> a,std::span<const Q>\
    \ qs,int K){\n        const int n=a.size();std::vector<Ans> p(n+1),out(qs.size());\n\
    \        for(int c=0;c<2;++c){\n           std::deque<int> z;\n           for(int\
    \ i=0;i<n;++i){\n              while(!z.empty()&&(c?a[z.back()]<=a[i]:a[z.back()]>=a[i]))z.pop_back();\n\
    \              z.push_back(i);\n              while(z.front()<=i-K)z.pop_front();\n\
    \              if(i+1>=K){const int j=i+1-K;p[j+1][c]=p[j][c]+a[z.front()];}\n\
    \           }\n        }\n        for(int i=0;i<static_cast<int>(qs.size());++i){\n\
    \           const auto [l,r]=qs[i];\n           if(r-l>=K){const int y=r-K+1;out[i]={p[y][0]-p[l][0],p[y][1]-p[l][1]};}\n\
    \        }\n        return out;\n    }\n    static std::vector<Ans> shared(std::span<const\
    \ W> a,std::span<const Q> qs,bool by_right){\n        const int n=static_cast<int>(a.size());\n\
    \        const auto value=[&](int i){return a[by_right?n-1-i:i];};\n        std::vector<Ans>\
    \ p(n+1),out(qs.size());\n        for(int c=0;c<2;++c){\n            std::vector<std::pair<W,int>>\
    \ s;I ending=0;\n            for(int i=0;i<n;++i){\n                const W x=value(i);\n\
    \                int cnt=1;\n                while(!s.empty()&&(c?s.back().first<=x:s.back().first>=x)){\n\
    \                   auto [w,k]=s.back();s.pop_back();ending-=I(w)*k;cnt+=k;\n\
    \                }\n                s.emplace_back(x,cnt);ending+=I(x)*cnt;p[i+1][c]=p[i][c]+ending;\n\
    \            }\n        }\n        for(int i=0;i<static_cast<int>(qs.size());++i)out[i]=p[by_right?n-qs[i].l:qs[i].r];\n\
    \        return out;\n    }\n    class Past{\n        struct E{I a=0,b=0;};std::vector<E>\
    \ v;\n        void add(int i,I z){const I p=z*i;for(++i;i<int(v.size());i+=i&-i){v[i].a+=z;v[i].b+=p;}}\n\
    \    public:\n        explicit Past(int n):v(n+2){}\n        void range(int l,int\
    \ r,I x){if(x){add(l,x);add(r,-x);}}\n        I pre(int t)const{E a;for(int i=t;i;i-=i&-i){a.a+=v[i].a;a.b+=v[i].b;}return\
    \ a.a*t-a.b;}\n    };\n    // Retired runs add their completed lifetime; live\
    \ runs use two prefix moments.\n    static std::vector<Ans> clock_fenwick(std::span<const\
    \ W> a,std::span<const Q> qs){\n       const int n=a.size();\n       struct Run{int\
    \ l,birth;W value;I pm,pt;};\n       std::vector<int> first(n+1,-1),next(qs.size(),-1);std::vector<Ans>\
    \ out(qs.size());\n       for(int i=0;i<static_cast<int>(qs.size());++i){const\
    \ auto [l,r]=qs[i];if(l<r){next[i]=first[r];first[r]=i;}}\n       for(int c=0;c<2;++c){\n\
    \          Past past(n);std::vector<Run> st;st.reserve(n);\n          for(int\
    \ r=0;r<n;++r){\n             int l=r;const auto x=a[r];\n             while(!st.empty()&&(c?st.back().value<=x:st.back().value>=x)){\n\
    \                 const auto z=st.back();st.pop_back();\n                 past.range(z.l,l,I(z.value)*(r-z.birth));l=z.l;\n\
    \             }\n             I pm=0,pt=0;\n             if(!st.empty()){\n  \
    \               const auto y=st.back();const I q=I(l-y.l)*y.value;pm=y.pm+q;pt=y.pt+q*y.birth;\n\
    \             }\n             st.push_back({l,r,x,pm,pt});\n             if(first[r+1]<0)continue;\n\
    \             const auto active=[&](Run h,int t){\n                 const I x=I(t-h.l)*h.value;\n\
    \                 return (r+1)*(h.pm+x)-h.pt-x*h.birth;\n             };\n   \
    \          const I total=past.pre(r+1)+active(st.back(),r+1);\n             for(int\
    \ i=first[r+1];i>=0;i=next[i]){\n                 const int lq=qs[i].l;\n    \
    \             auto it=std::prev(std::upper_bound(st.begin(),st.end(),lq,[](int\
    \ x,Run y){return x<y.l;}));\n                 out[i][c]=total-past.pre(lq)-active(*it,lq);\n\
    \             }\n          }\n       }\n       return out;\n    }\n\npublic:\n\
    \    [[nodiscard]] static std::vector<Result>\n    solve(std::span<const Value>\
    \ a, std::span<const Query> queries, Options options) {\n        if(a.size()>max_size\
    \ || queries.size()>max_size)\n            throw std::length_error(\"OfflineSubarrayExtremaRanges:\
    \ size\");\n        const int K=options.minimum_length;\n        if(K<1 || options.maximum_length<K)\n\
    \            throw std::invalid_argument(\"OfflineSubarrayExtremaRanges: length\
    \ interval\");\n        if(options.backend!=Backend::Automatic && options.backend!=Backend::Direct\
    \ &&\n           options.backend!=Backend::Sweep)\n            throw std::invalid_argument(\"\
    OfflineSubarrayExtremaRanges: backend\");\n\n        std::vector<Result> out(queries.size());\n\
    \        std::vector<int> ids;\n        std::vector<Query> work;\n        int\
    \ lo=static_cast<int>(a.size()), hi=0;\n        Wide width_sum=0;\n        const\
    \ int size=static_cast<int>(a.size());\n        for(int i=0;i<static_cast<int>(queries.size());++i){\n\
    \            auto [l,r]=queries[i];\n            if(l<0 || l>r || r>size)\n  \
    \              throw std::out_of_range(\"OfflineSubarrayExtremaRanges: query\"\
    );\n            if(r-l<K)continue;\n            lo=std::min(lo,l);hi=std::max(hi,r);\n\
    \            width_sum+=r-l;\n            ids.push_back(i);work.push_back({l,r});\n\
    \        }\n        if(work.empty())return out;\n        const int n=hi-lo,U=std::min(options.maximum_length,n);\n\
    \        const bool unbounded=K==1 && U==n;\n        bool same_left=true,same_right=true;\n\
    \        for(auto& [l,r]:work){\n            same_left &= l==lo;same_right &=\
    \ r==hi;\n            l-=lo;r-=lo;\n        }\n        const auto input=a.subspan(lo,n);\n\
    \        std::vector<Ans> got;\n        if(options.backend==Backend::Direct)\n\
    \            got=owner(input,work,K,U);\n        else if(options.backend==Backend::Sweep)\n\
    \            got=sweep(input,work,K,U);\n        else {\n            const Wide\
    \ linear_budget=Wide(n)+work.size();\n            const Wide sweep_budget=linear_budget*std::bit_width(static_cast<unsigned>(n));\n\
    \            if(width_sum <= ((K==U || (unbounded&&(same_left||same_right))) ?\n\
    \                             linear_budget : sweep_budget*(unbounded?1:2)))\n\
    \                got=owner(input,work,K,U);\n            else if(K==U)\n     \
    \           got=fixed(input,work,K);\n            else if(unbounded)\n       \
    \         got=(same_left||same_right)?shared(input,work,same_right&&!same_left):\n\
    \                                            clock_fenwick(input,work);\n    \
    \        else\n                got=sweep(input,work,K,U);\n        }\n       \
    \ for(std::size_t i=0;i<got.size();++i)\n            out[ids[i]]={got[i][0],got[i][1]};\n\
    \        return out;\n    }\n    [[nodiscard]] static std::vector<Result>\n  \
    \  solve(std::span<const Value> a,std::span<const Query> queries) {\n        return\
    \ solve(a,queries,Options{});\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/OfflineSubarrayExtremaRanges.hpp
  requiredBy:
  - benchmarks/offline_subarray_extrema_ranges.cpp
  - tests/offline_subarray_extrema_ranges.cpp
  timestamp: '2026-12-22 13:57:12+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/OfflineSubarrayExtremaRanges.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u90E8\u5206\u914D\u5217\u306E\u6700\u5C0F\u5024\u548C\
  \u30FB\u6700\u5927\u5024\u548C"
---

## 問題

整数列 $A$ と位置区間 $[l,r)$ のクエリが与えられる。
各クエリについて、区間内に完全に含まれる**連続な**非空部分配列をすべて取り、
それぞれの最小値の総和と最大値の総和を求める。

すべてのクエリに共通して、部分配列の長さを $K$ 以上 $U$ 以下に限定できる。
$A$ に同じ値が複数あっても、異なる添字区間は別々に数える。

## API

| API | 内容 |
| --- | --- |
| `solve(a, queries)` | 長さ制限なし。クエリ順の `vector<Result>` を返す。 |
| `solve(a, queries, {K,U,backend})` | 範囲 $[K,U]$ の長さだけ含める。方式は省略時 `Automatic`。 |
| `Query{l,r}` | 半開区間。空区間も指定できる。 |
| `result.sum_minimum`, `result.sum_maximum` | 符号付き128ビットの総和。該当する部分配列がないときはともに0。 |
| `result.sum_spread()` | 各部分配列の「最大値−最小値」の総和。 |

値の型は `std::int64_t`。$0\le l\le r\le |A|$、$1\le K\le U$ が必要。
クエリと列のサイズ上限はそれぞれ $2^{26}$ だが、
広い区間の強制 Sweep はそれよりかなり早くメモリ制限に達しうる。
`Direct` と `Sweep` は検証・比較用にも使える。

~~~cpp
#include <cassert>
#include <vector>
#include "fast/data-structure/OfflineSubarrayExtremaRanges.hpp"

int main() {
    using S = eez::fast::OfflineSubarrayExtremaRanges;
    const std::vector<S::Value> a{2,-1,3};
    const std::vector<S::Query> q{ {0,3},{1,2},{2,2}};
    const auto ans = S::solve(a,q,{2,3});
    assert(ans[0].sum_minimum == -3 && ans[0].sum_maximum == 8);
    assert(ans[0].sum_spread() == 11 && ans[1].sum_spread() == 0);
}
~~~

## 計算量

$Q$ をクエリ数、$N$ を長さ条件を満たすクエリ全体の左右端で切り出した列の長さとする。
$W$ は同じクエリの幅の総和。$N\le1$ なら照会あたり定数時間（$Q=0$ なら定数時間）。

| 経路 | 時間 | 領域 |
| --- | --- | --- |
| 直接法 | $O(Q+W)$ | $O(Q+\max(r-l))$ |
| 固定長、または長さ制限なし・共通左端／右端 | $O(N+Q)$ | $O(N+Q)$ |
| 一般の半開区間 | $O((N+Q)\log N)$ | $O(N+Q)$ |

固定長は単調キュー、共通端点は単調スタック。
一般の場合は右端 $e$ を順に進め、単調スタックで最小値・最大値が同一に変わる左端の区間を得る。
長さ条件を満たす左端だけ、現在の値を累積値に加える。
長さ制限なしなら、閉じた単調スタックのランの寄与を Fenwick 木に一括登録できる。

## 実測と使い分け

GCC C++20、ビルド処理込みの3回中央値。
$|A|=24{,}000$、広い区間5,200件で、長さ12〜950の直接法 2,245 ms → 自動 40.3 ms。
長さ制限なしでは 1,854 ms → 4.68 ms。
幅12以下では 1.33 ms → 1.62 ms で、短いクエリだけなら集計方法の選択自体が負担になる。
列全体に対する長さ別の集計だけでよければ `SubarrayExtremaProfile` が別にある。
