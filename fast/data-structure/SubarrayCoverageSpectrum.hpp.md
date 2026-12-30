---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/subarray_coverage_spectrum.cpp
    title: benchmarks/subarray_coverage_spectrum.cpp
  - icon: ':warning:'
    path: tests/subarray_coverage_spectrum.cpp
    title: tests/subarray_coverage_spectrum.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/SubarrayCoverageSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SubarrayCoverageSpectrum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/SubarrayCoverageSpectrum.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/data-structure/SubarrayCoverageSpectrum.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SubarrayCoverageSpectrum.hpp\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// For each prefix\
    \ of distinct positive quotas, aggregate nonempty subarrays\n// containing at\
    \ least every required multiplicity from that prefix.\nstruct SubarrayCoverageSpectrum\
    \ {\n    using I64=std::int64_t;\n    using Wide=__int128_t;\n    using Seq=std::span<const\
    \ I64>;\n    struct Requirement { I64 symbol; int min_count; };\n    struct LengthMoments\
    \ { I64 count=0; Wide total_length=0,total_squared_length=0; };\n\nprivate:\n\
    \    struct Breaks {\n        std::vector<std::vector<std::uint64_t>> bits;\n\
    \        explicit Breaks(int n) {\n            for(int m=n;;){\n             \
    \   auto z=(std::size_t(m)+63)/64;\n                bits.emplace_back(z,~std::uint64_t(0));\n\
    \                if(m&63)bits.back().back()=(std::uint64_t(1)<<(m&63))-1;\n  \
    \              if(z==1)break;\n                m=int(z);\n            }\n    \
    \    }\n        template<bool next> int seek(int p) const {\n            for(int\
    \ h=0;h<int(bits.size());++h) {\n                if(p<0 || std::size_t(p/64)>=bits[h].size())return\
    \ -1;\n                const auto mask=next?~std::uint64_t(0)<<(p&63):\n     \
    \               ~std::uint64_t(0)>>(63-(p&63));\n                std::uint64_t\
    \ w=bits[h][p/64]&mask;\n                if(w){\n                    p=(p/64)*64+(next?std::countr_zero(w):63-std::countl_zero(w));\n\
    \                    while(h>0){\n                        w=bits[--h][p];\n  \
    \                      p=p*64+(next?std::countr_zero(w):63-std::countl_zero(w));\n\
    \                    }\n                    return p;\n                }\n   \
    \             p=p/64+(next?1:-1);\n            }\n            return -1;\n   \
    \     }\n        void mark(int p,bool active) {\n            for(auto& level:bits){\n\
    \                auto& w=level[p/64]; bool before=w!=0;\n                const\
    \ std::uint64_t mask=std::uint64_t(1)<<(p&63);\n                if(active)w|=mask;\n\
    \                else w&=~mask;\n                if(before==(w!=0))break;\n  \
    \              p/=64;\n            }\n        }\n    };\n\n    struct Layout {\
    \ std::vector<int> offset,position,need; };\n    static void check_size(std::size_t\
    \ n,std::size_t m) {\n        constexpr auto max=std::size_t(std::numeric_limits<int>::max());\n\
    \        if(n>=max || m>=max)throw std::length_error(\"subarray spectrum indices\
    \ exceed int\");\n    }\n    static Layout positions(Seq a,std::span<const Requirement>\
    \ req) {\n        check_size(a.size(),req.size());\n        Layout t; int m=int(req.size());\n\
    \        t.offset.resize(std::size_t(m)+1);t.need.resize(m);\n        if(!m)return\
    \ t;\n        std::vector<std::pair<I64,int>> lookup(m);\n        for(int k=0;k<m;++k)\
    \ {\n            if(req[k].min_count<1)throw std::invalid_argument(\"nonpositive\
    \ subarray coverage quota\");\n            lookup[k]={req[k].symbol,k};t.need[k]=req[k].min_count;\n\
    \        }\n        std::sort(lookup.begin(),lookup.end());\n        for(int i=1;i<m;++i)\
    \ if(lookup[i-1].first==lookup[i].first)\n            throw std::invalid_argument(\"\
    duplicate subarray coverage symbol\");\n        std::vector<int> group(a.size(),-1);\n\
    \        for(int i=0;i<int(a.size());++i){\n            auto x=std::lower_bound(lookup.begin(),lookup.end(),std::pair<I64,int>{a[i],-1});\n\
    \            if(x!=lookup.end() && x->first==a[i]) {group[i]=x->second;++t.offset[x->second+1];}\n\
    \        }\n        std::partial_sum(t.offset.begin(),t.offset.end(),t.offset.begin());\n\
    \        auto write=t.offset;t.position.resize(t.offset.back());\n        for(int\
    \ i=0;i<int(a.size());++i)if(group[i]>=0)t.position[write[group[i]]++]=i;\n  \
    \      return t;\n    }\n    static Layout mex_positions(Seq a) {\n        check_size(a.size(),0);\n\
    \        const int n=int(a.size());\n        Layout t;\n        if(std::find(a.begin(),a.end(),I64(0))==a.end())return\
    \ t;\n        t.offset.resize(std::size_t(n)+1);\n        for(I64 x:a)if(0<=x\
    \ && x<n)++t.offset[x+1];\n        int m=0;\n        while(m<n && t.offset[m+1])++m;\n\
    \        t.offset.resize(std::size_t(m)+1);t.need.assign(m,1);\n        if(!m)return\
    \ t;\n        std::partial_sum(t.offset.begin(),t.offset.end(),t.offset.begin());\n\
    \        auto write=t.offset;t.position.resize(t.offset.back());\n        for(int\
    \ i=0;i<n;++i)if(0<=a[i] && a[i]<m)t.position[write[a[i]]++]=i;\n        return\
    \ t;\n    }\n\n    struct Count {\n        using Value=I64;\n        int n;\n\
    \        I64 range(int l,int r,int right) const { return I64(r-l)*(n-right); }\n\
    \        I64 total() const { return I64(n)*(n+1)/2; }\n        static void add(I64&\
    \ x,I64 y){x+=y;}\n        static void subtract(I64& x,I64 y){x-=y;}\n    };\n\
    \    struct Moments {\n        using Value=LengthMoments;\n        int n;\n  \
    \      static Wide sum1(Wide x){return x*(x-1)/2;}\n        static Wide sum2(Wide\
    \ x){return x*(x-1)*(2*x-1)/6;}\n        Value range(int l,int r,int right) const\
    \ {\n            if(right==n)return {};\n            const Wide a=r-l,b=n-right;\n\
    \            const Wide a1=sum1(r)-sum1(l),b1=sum1(n+1)-sum1(right+1);\n     \
    \       const Wide a2=sum2(r)-sum2(l),b2=sum2(n+1)-sum2(right+1);\n          \
    \  return {I64(a*b),a*b1-a1*b,a*b2-2*a1*b1+a2*b};\n        }\n        Value total()\
    \ const {\n            Wide z=n;\n            return {Count{n}.total(),z*(z+1)*(z+2)/6,z*(z+1)*(z+1)*(z+2)/12};\n\
    \        }\n        static void add(Value& x,const Value& y){\n            x.count+=y.count;x.total_length+=y.total_length;x.total_squared_length+=y.total_squared_length;\n\
    \        }\n        static void subtract(Value& x,const Value& y){\n         \
    \   x.count-=y.count;x.total_length-=y.total_length;x.total_squared_length-=y.total_squared_length;\n\
    \        }\n    };\n    struct Weighted {\n        using Value=Wide;\n       \
    \ std::vector<Wide> left,right;\n        Weighted(std::size_t n,Seq a,Seq b) {\n\
    \            if(a.size()!=n || b.size()!=n)throw std::invalid_argument(\"endpoint\
    \ weight length mismatch\");\n            const auto abs=[](I64 x){return x<0?-Wide(x):Wide(x);};\n\
    \            Wide p=0,q=0;\n            for(I64 x:a)p+=abs(x);\n            for(I64\
    \ x:b)q+=abs(x);\n            constexpr Wide top=static_cast<Wide>((__uint128_t(1)<<127)-1);\n\
    \            if(p && q>top/p)throw std::overflow_error(\"subarray endpoint weight\
    \ envelope exceeds int128\");\n            left.resize(n+1);right.resize(n+1);\n\
    \            for(std::size_t i=0;i<n;++i){left[i+1]=left[i]+a[i];right[n-i-1]=right[n-i]+b[n-i-1];}\n\
    \        }\n        Wide range(int l,int r,int right_min) const {return (left[r]-left[l])*right[right_min];}\n\
    \        Wide total() const {\n            Wide ans=0;for(int i=0;i+1<int(left.size());++i)ans+=range(i,i+1,i);return\
    \ ans;\n        }\n        static void add(Wide& x,Wide y){x+=y;}\n        static\
    \ void subtract(Wide& x,Wide y){x-=y;}\n    };\n\n    template<class Aggregate>\n\
    \    static std::vector<typename Aggregate::Value> run(int n,const Layout& t,const\
    \ Aggregate& f) {\n        int m=int(t.need.size()),stop=0;\n        using V=typename\
    \ Aggregate::Value;\n        std::vector<V> out(std::size_t(m)+1);\n        out[0]=f.total();\n\
    \        bool full=true;\n        std::int64_t needs=0;\n        for(;stop<m;++stop){\n\
    \            int frequency=t.offset[stop+1]-t.offset[stop];\n            needs+=t.need[stop];\n\
    \            if(t.need[stop]>frequency || needs>n)break;\n            full &=\
    \ t.need[stop]==frequency;\n        }\n        if(!stop)return out;\n        if(full){\n\
    \            int first=n,last=-1;\n            for(int k=0;k<stop;++k){\n    \
    \            first=std::min(first,t.position[t.offset[k]]);\n                last=std::max(last,t.position[t.offset[k+1]-1]);\n\
    \                out[k+1]=f.range(0,first+1,last);\n            }\n          \
    \  return out;\n        }\n        if(stop==1) {\n            V total{};\n   \
    \         int k=t.need[0],last=t.offset[1]-k,l=0;\n            for(int j=0;j<=last;++j){\n\
    \                int r=t.position[j]+1;\n                f.add(total,f.range(l,r,t.position[j+k-1]));\n\
    \                l=r;\n            }\n            out[1]=total;\n            return\
    \ out;\n        }\n        if(stop<=4){\n            std::vector<int> frontier(n);std::iota(frontier.begin(),frontier.end(),0);\n\
    \            int end=n;\n            for(int k=0;k<stop;++k){\n              \
    \  int j=t.offset[k],shift=t.need[k]-1,last=t.offset[k+1]-t.need[k];\n       \
    \         end=std::min(end,t.position[last]+1);\n                V total{};int\
    \ l=0,v=-1;\n                for(int i=0;i<end;++i){\n                    if(i>t.position[j])++j;\n\
    \                    int u=frontier[i]=std::max(frontier[i],t.position[j+shift]);\n\
    \                    if(u!=v){\n                        if(i>l)f.add(total,f.range(l,i,v));\n\
    \                        l=i;v=u;\n                    }\n                }\n\
    \                f.add(total,f.range(l,end,v));out[k+1]=total;\n            }\n\
    \            return out;\n        }\n        Breaks b(n+1);\n        std::vector<int>\
    \ value(std::size_t(n)+1);std::iota(value.begin(),value.end(),0);\n        V total=out[0];\n\
    \        auto raise=[&](int l,int v){\n            if(l==n)return;\n         \
    \   int start=b.seek<false>(l);\n            if(value[start]>=v)return;\n    \
    \        int i=l;\n            // The boundary to the right of the updated group\
    \ is already >=v.\n            // Thus the loop stops by that boundary, with no\
    \ split needed there.\n            for(;;){\n                const int j=b.seek<true>(i+1);\n\
    \                f.subtract(total,f.range(i,j,value[start]));\n              \
    \  if(i!=l)b.mark(i,false);\n                i=start=j;\n                if(value[start]>=v)break;\n\
    \            }\n            f.add(total,f.range(l,i,v));\n            b.mark(l,true);value[l]=v;\n\
    \            if(i<n && value[i]==v)b.mark(i,false);\n        };\n        for(int\
    \ k=0;k<stop;++k){\n            const int base=t.offset[k],last=t.offset[k+1]-t.need[k];\n\
    \            raise(t.position[last]+1,n);\n            for(int j=last;j>=base;--j)\n\
    \                raise(j==base?0:t.position[j-1]+1,t.position[j+t.need[k]-1]);\n\
    \            out[k+1]=total;\n        }\n        return out;\n    }\n    template<class\
    \ X> static std::vector<X> histogram(std::vector<X> tail,int n) {\n        for(std::size_t\
    \ i=0;i+1<tail.size();++i)tail[i]-=tail[i+1];\n        tail.resize(std::size_t(n)+1);\n\
    \        return tail;\n    }\n\npublic:\n    static std::vector<I64> count(Seq\
    \ a,std::span<const Requirement> req) {\n        auto t=positions(a,req);const\
    \ int n=int(a.size());return run(n,t,Count{n});\n    }\n    static std::vector<LengthMoments>\
    \ moments(Seq a,std::span<const Requirement> req) {\n        auto t=positions(a,req);const\
    \ int n=int(a.size());return run(n,t,Moments{n});\n    }\n    static std::vector<Wide>\
    \ weighted(Seq a,std::span<const Requirement> req,Seq left,Seq right) {\n    \
    \    auto t=positions(a,req);return run(int(a.size()),t,Weighted(a.size(),left,right));\n\
    \    }\n    static std::vector<I64> mex_histogram(Seq a) {\n        auto t=mex_positions(a);const\
    \ int n=int(a.size());return histogram(run(n,t,Count{n}),n);\n    }\n    static\
    \ std::vector<Wide> mex_weighted_histogram(Seq a,Seq left,Seq right) {\n     \
    \   auto t=mex_positions(a);const int n=int(a.size());\n        return histogram(run(n,t,Weighted(a.size(),left,right)),n);\n\
    \    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/SubarrayCoverageSpectrum.hpp
  requiredBy:
  - benchmarks/subarray_coverage_spectrum.cpp
  - tests/subarray_coverage_spectrum.cpp
  timestamp: '2026-12-22 12:44:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/SubarrayCoverageSpectrum.hpp
layout: document
title: "\u90E8\u5206\u914D\u5217\u306E\u51FA\u73FE\u56DE\u6570\u6761\u4EF6\u5225\u306E\
  \u500B\u6570\u30FB\u9577\u3055\u7D71\u8A08\u30FBMEX \u5206\u5E03"
---

## 問題

整数列 $A$ と、順序付きの要求 $(x_0,d_0),\dots,(x_{M-1},d_{M-1})$ が与えられる。$k=0,\dots,M$ について、**最初の $k$ 個の要求をすべて満たす空でない部分配列**の個数を求める。要求 $(x,d)$ は「その区間に値 $x$ が $d$ 回以上現れる」ことを表す。

例えば $A=(2,0,2)$、要求 $(2,1),(0,1)$ なら、答えは $(6,5,3)$。最初からちょうど $k$ 個まで満たす区間数が必要なら、隣接する答えの差を取る。最後の要素はそのまま使う。

要求を $(0,1),(1,1),\dots$ とすると、$k$ 個まで満たす区間は $\mathrm{MEX}\ge k$ と同値。隣り合う個数の差から全 MEX の分布が得られる。

## API

`S = eez::fast::SubarrayCoverageSpectrum` とする。列は `std::span<const std::int64_t>`、要求は `std::span<const S::Requirement>`。C++20 と128ビット整数に対応する GCC/Clang が必要。

| 呼び出し | 結果 |
| --- | --- |
| `S::count(a, requirements)` | 各要求の接頭辞について、区間数（`int64_t`）。要素数は $M+1$。 |
| `S::moments(a, requirements)` | 各接頭辞について `{count,total_length,total_squared_length}`。長さ・長さの二乗の合計は符号付き128ビット。 |
| `S::weighted(a, requirements, left, right)` | 各接頭辞について、両端位置の重みの積の総和（符号付き128ビット）。 |
| `S::mex_histogram(a)` | $0,\dots,N$ をそれぞれ MEX に持つ区間の個数。 |
| `S::mex_weighted_histogram(a, left, right)` | MEX ごとの両端重みの積の総和。 |

`Requirement{symbol,min_count}` の `symbol` は重複不可、`min_count` は正。重みつきの場合、区間 $[l,r)$ の重みを $left[l]\cdot right[r-1]$ とする。両重み列は長さ $N$ の `int64_t` 列で、負可。どの方式でも空区間は数えず、負数は通常の MEX には影響しない。

$N,M$ は `INT_MAX` 未満。重みは $$\sum_i\lvert left[i]\rvert\cdot\sum_i\lvert right[i]\rvert\le 2^{127}-1$$ を要求する。この十分条件を満たさない場合は、答えが実際には小さくても `std::overflow_error`。違反した要求・重み列の長さは `std::invalid_argument`。

## 計算量

長さ $N$ に対し、64ビットの階層ビット集合の高さを $B$ とする（高々 $1+\lfloor\log_{64}(N+1)\rfloor$）。要求の値の照合は $M\ge2$ で $O((N+M)\log M)$、要求が1件なら列長に線形、要求がなければ不要。全要求の集計は $O((N+M)B)$ 時間、追加領域は $O(N+M)$。MEX 専用 API では値の照合が直接参照のため、全体で $O(NB)$ 時間・$O(N)$ 領域。列も要求も空なら定数。

最初の要求が列全体でも満たせないときは、すべての非空の要求接頭辞の答えは0。成立しうる要求が少なければ直接走査を使う。成立しうる各要求がその値の出現をすべて必要とする場合は、強制された位置の左端・右端だけで集計する。MEX の対象が順列の場合もこれに含まれる。

## 仕組み

各開始位置 $l$ について、条件を満たせる最小の終端を持つ。要求 $(x,d)$ を追加すると、$l$ 以降の $d$ 番目の $x$ までその終端を引き上げる。出現の間では引き上げ先が一定なので、出現数に比例する回数の区間更新で足りる。

引き上げを右から左に行うと、最小終端は常に非減少になる。一定値が続く区間の境界だけを管理し、更新で消える境界を順にたどる。全要求で新しく作る境界の個数は $O(N+M)$。同じ最小終端を持つ開始位置の区間と、有効な終了位置の区間の直積から、個数・長さの合計・重みの合計などを一括更新する。

## 使用例

~~~cpp
#include "fast/data-structure/SubarrayCoverageSpectrum.hpp"
#include <cassert>
int main() {
    using S = eez::fast::SubarrayCoverageSpectrum;
    std::vector<std::int64_t> a{2,0,2};
    std::vector<S::Requirement> q{ {2,1}, {0,1} };
    assert(S::count(a,q)==std::vector<std::int64_t>({6,5,3}));
    assert(S::mex_histogram(a)==std::vector<std::int64_t>({2,4,0,0}));
    auto stats=S::moments(a,q);
    assert(stats[2].count==3 && stats[2].total_length==7);
}
~~~

## 実測

`benchmarks/subarray_coverage_spectrum.cpp` で、各 MEX 条件ごとに尺取り法を適用する実装と全出力を比較した。比較側でも、各必要な値が1回しか現れない場合は左右端だけを更新する。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、前処理込み、交互5回の中央値。入力や環境で比は変わる。

| 入力 | 独立比較実装 | 本実装 |
| --- | ---: | ---: |
| 36,000要素、12,000種類が3回ずつ | 2,750 ms | 1.57 ms |
| 36,000要素、64種類 | 27.5 ms | 1.45 ms |
| 200,000要素の順列 | 3.35 ms | 4.62 ms |
| 200,000要素、列全体の MEX が0 | 0.82 ms | 0.84 ms |
| 200,000要素、列全体の MEX が1 | 3.75 ms | 3.32 ms |

多くの要求を同時に集計する場合に効果が大きい。用途専用の単一 MEX 問い合わせや、既に値が添字に変換されている場合の順列専用実装より常に速いわけではない。
