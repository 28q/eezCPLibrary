---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/subarray_integer_gap_histogram.cpp
    title: benchmarks/subarray_integer_gap_histogram.cpp
  - icon: ':warning:'
    path: tests/subarray_integer_gap_histogram.cpp
    title: tests/subarray_integer_gap_histogram.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/SubarrayIntegerGapHistogram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SubarrayIntegerGapHistogram.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/SubarrayIntegerGapHistogram.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/data-structure/SubarrayIntegerGapHistogram.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SubarrayIntegerGapHistogram.hpp\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Number of nonempty\
    \ subarrays by the number of missing integers between\n// their minimum and maximum,\
    \ supporting length and duplicate-surplus bounds.\nstruct SubarrayIntegerGapHistogram\
    \ {\n    using I64=std::int64_t;\n    using Wide=__int128_t;\n    using Seq=std::span<const\
    \ I64>;\n    struct Options {\n        int min_length=1, max_length=std::numeric_limits<int>::max();\n\
    \        int max_duplicate_surplus=std::numeric_limits<int>::max();\n        std::uint64_t\
    \ max_count_cells=32'000'000;\n    };\n\nprivate:\n    struct Tree {\n       \
    \ int stride;\n        std::vector<Wide> mn, lazy;\n        std::vector<int> freq;\n\
    \        Tree(int n,int k) : stride(k+1), mn(2*std::size_t(n)-1),\n          \
    \ lazy(mn.size()),freq(mn.size()*std::size_t(stride)) { init(0,0,n); }\n     \
    \   int* bins(std::size_t p) { return freq.data()+p*std::size_t(stride); }\n \
    \       static std::size_t right(std::size_t p,int l,int m) {\n            return\
    \ p+2*std::size_t(m-l);\n        }\n        void init(std::size_t p,int l,int\
    \ r){\n            bins(p)[0]=r-l;\n            if(r-l>1){\n                int\
    \ m=l+(r-l)/2;\n                init(p+1,l,m);init(right(p,l,m),m,r);\n      \
    \      }\n        }\n        void push(std::size_t p,std::size_t a,std::size_t\
    \ b){\n            Wide v=lazy[p];\n            if(v){mn[a]+=v;mn[b]+=v;lazy[a]+=v;lazy[b]+=v;lazy[p]=0;}\n\
    \        }\n        void pull(std::size_t p,std::size_t a,std::size_t b){\n  \
    \          Wide v=mn[p]=std::min(mn[a],mn[b]);\n            if(mn[a]>mn[b])std::swap(a,b);\n\
    \            int* out=bins(p);int* first=bins(a);int* second=bins(b);\n      \
    \      Wide shift=mn[b]-v;\n            if(shift>=stride)std::copy_n(first,stride,out);\n\
    \            else{\n                int d=int(shift);\n                std::copy_n(first,d,out);\n\
    \                for(int j=d;j<stride;++j)out[j]=first[j]+second[j-d];\n     \
    \       }\n        }\n        void add(std::size_t p,int l,int r,int a,int b,Wide\
    \ v) {\n            if(a<=l && r<=b){mn[p]+=v;lazy[p]+=v;return;}\n          \
    \  int m=l+(r-l)/2;std::size_t q=right(p,l,m);\n            push(p,p+1,q);\n \
    \           if(a<m)add(p+1,l,m,a,b,v);\n            if(m<b)add(q,m,r,a,b,v);\n\
    \            pull(p,p+1,q);\n        }\n        void accumulate(std::size_t p,int\
    \ l,int r,int a,int b,std::vector<I64>& out){\n            if(a<=l && r<=b){\n\
    \                if(mn[p]>=stride)return;\n                int shift=int(mn[p]);const\
    \ int* f=bins(p);\n                for(int j=shift;j<stride;++j)out[j]+=f[j-shift];\n\
    \                return;\n            }\n            int m=l+(r-l)/2;std::size_t\
    \ q=right(p,l,m);\n            push(p,p+1,q);\n            if(a<m)accumulate(p+1,l,m,a,b,out);\n\
    \            if(m<b)accumulate(q,m,r,a,b,out);\n        }\n    };\n\n    static\
    \ std::vector<I64> short_windows(Seq a,const std::vector<int>& ids,\n        \
    \  int domain,int k,const Options& o) {\n        int n=int(a.size());\n      \
    \  std::vector<I64> ans(std::size_t(k)+1);\n        std::vector<int> seen(domain,-1);\n\
    \        for(int r=0;r<n;++r) {\n            I64 low=a[r],high=low;int distinct=0;\n\
    \            for(int l=r;l>=std::max(0,r-o.max_length+1);--l) {\n            \
    \    int id=ids[l];\n                if(seen[id]!=r){seen[id]=r;++distinct;}\n\
    \                int len=r-l+1;\n                if(len-distinct>o.max_duplicate_surplus)break;\n\
    \                low=std::min(low,a[l]);high=std::max(high,a[l]);\n          \
    \      Wide gap=Wide(high)-low+1-distinct;\n                if(len>=o.min_length\
    \ && gap<=k)++ans[int(gap)];\n            }\n        }\n        return ans;\n\
    \    }\n\n    static std::vector<I64> small_domain(Seq a,const std::vector<int>&\
    \ ids,\n          int domain,int k,const Options& o) {\n        int n=int(a.size());std::vector<I64>\
    \ ans(std::size_t(k)+1),val(domain);\n        std::vector<int> recent,last(domain,-1);recent.reserve(domain);\n\
    \        for(int r=0;r<n;++r){\n            const int id=ids[r];val[id]=a[r];\n\
    \            auto it=std::find(recent.begin(),recent.end(),id);\n            if(it!=recent.end())recent.erase(it);\n\
    \            recent.insert(recent.begin(),id);last[id]=r;\n            int right_start=r-o.min_length+1;\n\
    \            int left_start=std::max(0,r-o.max_length+1);\n            I64 lo=a[r],hi=lo;\n\
    \            for(int j=0;j<int(recent.size());++j){\n                int x=recent[j],d=j+1;\n\
    \                lo=std::min(lo,val[x]);hi=std::max(hi,val[x]);\n            \
    \    Wide gap=Wide(hi)-lo+1-d;\n                if(gap>k)continue;\n         \
    \       int lower=std::max(left_start,r-o.max_duplicate_surplus+1-d);\n      \
    \          if(d<int(recent.size()))lower=std::max(lower,last[recent[d]]+1);\n\
    \                int upper=std::min(right_start,last[x]);\n                if(lower<=upper)ans[int(gap)]+=upper-lower+1;\n\
    \            }\n        }\n        return ans;\n    }\n\npublic:\n    static std::vector<I64>\
    \ solve(Seq a,int k,Options o){\n        constexpr int imax=std::numeric_limits<int>::max();\n\
    \        if(k<0 || o.min_length<1 || o.max_length<o.min_length || o.max_duplicate_surplus<0)\n\
    \            throw std::invalid_argument(\"invalid subarray integer gap options\"\
    );\n        if(a.size()>=std::size_t(imax) || k==imax)\n            throw std::length_error(\"\
    subarray integer gap index too large\");\n        int n=int(a.size());std::uint64_t\
    \ bins=std::uint64_t(k)+1;\n        if(bins>o.max_count_cells)throw std::length_error(\"\
    subarray gap output exceeds count-cell limit\");\n        if(o.min_length>n)return\
    \ std::vector<I64>(bins);\n        o.max_length=std::min(o.max_length,n);\n  \
    \      o.max_duplicate_surplus=std::min(o.max_duplicate_surplus,n);\n        const\
    \ auto [min_value,max_value]=std::minmax_element(a.begin(),a.end());\n       \
    \ const Wide span=Wide(*max_value)-*min_value;\n        const int effective=int(std::min(Wide(k),span));\n\
    \        std::vector<int> ids(n);\n        int domain=0;\n        if(span<3*Wide(n)\
    \ && span<std::numeric_limits<int>::max()){\n            std::vector<int> rank(std::size_t(span)+1,-1);\n\
    \            for(int i=0;i<n;++i){\n                int& d=rank[std::size_t(Wide(a[i])-*min_value)];\n\
    \                if(d<0)d=domain++;\n                ids[i]=d;\n            }\n\
    \        }else{\n            std::vector<int> order(n);std::iota(order.begin(),order.end(),0);\n\
    \            std::sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});\n\
    \            for(int j=0;j<n;++j){\n                if(!j || a[order[j]]!=a[order[j-1]])++domain;\n\
    \                ids[order[j]]=domain-1;\n            }\n        }\n        if(n<40\
    \ || o.max_length<=14)return short_windows(a,ids,domain,k,o);\n        if(domain<=12\
    \ || (domain<=64 && domain<=4*(Wide(effective)+1)+2*std::bit_width(unsigned(n))))\n\
    \            return small_domain(a,ids,domain,k,o);\n        const bool limit=o.max_duplicate_surplus<n;\n\
    \        const bool full=!limit && o.min_length==1 && o.max_length==n;\n     \
    \   std::vector<int> leftmost;\n        if(limit){\n            leftmost.resize(n);\n\
    \            std::vector<int> count(domain);\n            int l=0,excess=0;\n\
    \            std::uint64_t work=0;\n            for(int r=0;r<n;++r){\n      \
    \          if(++count[ids[r]]>1)++excess;\n                while(excess>o.max_duplicate_surplus)if(--count[ids[l++]]>0)--excess;\n\
    \                leftmost[r]=l;work+=std::min(o.max_length,r-l+1);\n         \
    \   }\n            if(work<=std::uint64_t(n)*(effective>=32?128:64))\n       \
    \         return short_windows(a,ids,domain,k,o);\n        }\n        if(2*std::uint64_t(n)-1>(o.max_count_cells-bins)/(std::uint64_t(effective)+1))\n\
    \            throw std::length_error(\"subarray gap histogram exceeds count-cell\
    \ limit\");\n        Tree t(n,effective);\n        std::vector<I64> ans(bins);\n\
    \        std::vector<int> high,low,last(domain,-1);\n        high.reserve(n);low.reserve(n);\n\
    \        for(int r=0;r<n;++r){\n            while(!high.empty() && a[high.back()]<=a[r]){\n\
    \                int p=high.back();high.pop_back();\n                Wide delta=Wide(a[r])-a[p];\n\
    \                if(delta)t.add(0,0,n,high.empty()?0:high.back()+1,p+1,delta);\n\
    \            }\n            high.push_back(r);\n            while(!low.empty()\
    \ && a[low.back()]>=a[r]){\n                int p=low.back();low.pop_back();\n\
    \                Wide delta=Wide(a[p])-a[r];\n                if(delta)t.add(0,0,n,low.empty()?0:low.back()+1,p+1,delta);\n\
    \            }\n            low.push_back(r);\n            int seen=last[ids[r]];last[ids[r]]=r;\n\
    \            if(seen+1<r)t.add(0,0,n,seen+1,r,-1);\n            if(full){\n  \
    \              for(int j=0;j<=effective;++j)ans[j]+=t.bins(0)[j];\n          \
    \      ans[0]-=n-r-1;\n            }else{\n                int l=std::max(limit?leftmost[r]:0,r-o.max_length+1),u=r-o.min_length+2;\n\
    \                if(l<u)t.accumulate(0,0,n,l,u,ans);\n            }\n        }\n\
    \        return ans;\n    }\n    static std::vector<I64> solve(Seq a,int k){ return\
    \ solve(a,k,Options{}); }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/SubarrayIntegerGapHistogram.hpp
  requiredBy:
  - tests/subarray_integer_gap_histogram.cpp
  - benchmarks/subarray_integer_gap_histogram.cpp
  timestamp: '2026-12-22 12:56:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/SubarrayIntegerGapHistogram.hpp
layout: document
title: "\u90E8\u5206\u914D\u5217\u306E min\uFF5Emax \u306B\u73FE\u308C\u306A\u3044\
  \u6574\u6570\u306E\u500B\u6570\u5206\u5E03"
---

## 問題

整数列 $A$ が与えられる。各空でない部分配列 $A[l,r)$ について、最小値と最大値の間にあるが、その部分配列には現れない整数の個数を

$$
g(l,r)=\max A[l,r)-\min A[l,r)+1-\#\{A_i:l\le i<r\}
$$

とする。$g=0,1,\dots,K$ それぞれを満たす区間の個数を求める。

例えば列 $(0,2,1)$ では、区間 $(0,2)$ に整数 $1$ が欠けている。他の5区間には欠けがないので、$K=2$ の答えは $(5,1,0)$。

値が重複してもよい。各区間の長さと、異なる値の個数を引いた **重複超過数** に上限を指定できる。例えば $(5,5,7)$ の欠け数は $1$、重複超過数も $1$。

## API

`S = eez::fast::SubarrayIntegerGapHistogram` とする。

| 呼び出し・設定 | 意味 |
| --- | --- |
| `S::solve(a,k)` | 長さ・重複の制限なしで、欠け数 $0,\dots,k$ の区間数を返す。 |
| `S::solve(a,k,options)` | 条件を指定した区間だけを数える。 |
| `options.min_length / max_length` | 許される長さの閉区間。最小長は1以上。 |
| `options.max_duplicate_surplus` | 重複超過数の上限。0なら全ての値が異なる区間だけを対象にする。 |
| `options.max_count_cells` | 出力と内部の集計欄の個数の上限。既定は3,200万。バイト数の上限ではない。 |

入力は `std::span<const std::int64_t>`、結果は `vector<int64_t>`。値の幅は符号付き64ビット全域に対応し、最小・最大の差は128ビットで取る。$N,K$ は `INT_MAX` 未満、$K\ge0$。C++20 と128ビット整数を扱える GCC/Clang が必要。条件違反は `std::invalid_argument`、添字または集計欄の上限超過は `std::length_error`。列が空、または最小長が列長を超える場合は長さ $K+1$ の零列。

## 計算量

$$K'=\min(K,\max A-\min A)$$、$D$ を異なる値の全体数、$U$ を最大長、$N\ge2$ とする。前処理の値の圧縮は $O(N\log N)$、元の値の幅が $O(N)$ で密な添字表を使える場合は $O(N)$。圧縮は同値判定だけに使い、元の値の間隔は保持する。出力の長さは $K+1$。

| 方式 | ソート・出力を除く時間 | 出力を除く追加領域 |
| --- | --- | --- |
| 一般 | $$O((K'+1)N\log N)$$ | $$O((K'+1)N)$$ |
| 短い区間を直接列挙 | $O(NU)$ | $O(N)$ |
| 異なる値が少ないとき | $O(ND)$ | $O(N)$ |

短い区間や、重複上限によって候補が少ない場合は直接列挙する。異なる値の種類が少ない場合は、左端を動かしても異なる値の集合が変わらない範囲をまとめて数える。順列だけを扱う専用アルゴリズムの代替ではない。

## 仕組み

右端を順に進め、各左端での欠け数を保つ。値を1つ足すと、最大値・最小値が変わる左端の区間を単調スタックで列挙できる。その値の直前の出現位置より右の左端では、異なる値の個数が1増える。

各セグメント木ノードは、最小欠け数と「最小値との差が $$0,\dots,K'$$」の個数を保持する。区間への一様な加算では差が変わらない。左右の子を結合するときだけ、最小値の差だけずらして足す。

重複超過数は左端を右に動かしても増えないので、上限を満たす左端は尺取り法で求まる。長さを満たす左端の範囲と交差させ、セグメント木から集計する。

## 使用例

~~~cpp
#include "fast/data-structure/SubarrayIntegerGapHistogram.hpp"
#include <cassert>
int main() {
    using S=eez::fast::SubarrayIntegerGapHistogram;
    std::vector<std::int64_t> a{0,2,1};
    assert(S::solve(a,2)==std::vector<std::int64_t>({5,1,0}));
    std::vector<std::int64_t> b{5,5,7};
    assert(S::solve(b,2,{2,3,0})==std::vector<std::int64_t>({0,1,0}));
}
~~~

## 実測

`benchmarks/subarray_integer_gap_histogram.cpp` では、区間の直接列挙と、最終出現順で左端をまとめる実装の両方と全ビンを比較した。表は比較側の速いほう。全方式で値の圧縮を含む。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、5回の中央値。

| 入力 | 速いほうの比較実装 | 本実装 |
| --- | ---: | ---: |
| 16,000要素・500種類・$K=0$ | 26.5 ms | 18.9 ms |
| 16,000要素・2,300種類・$K=5$ | 101 ms | 22.4 ms |
| 16,000要素・長さ 11〜1,800・重複超過数200以下・$K=6$ | 44.4 ms | 28.1 ms |
| 16,000要素・最大長12・$K=6$ | 0.52 ms | 0.59 ms |
| 6,000要素・3,000種類・$K=1,200$ | 37.9 ms | 185 ms |

$K$ が大きいとセグメント木の集計に時間・領域がかかり、直接列挙や出現順による集計のほうが速いことがある。
