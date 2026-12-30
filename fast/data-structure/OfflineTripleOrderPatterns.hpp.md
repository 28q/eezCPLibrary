---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_triple_order_patterns.cpp
    title: benchmarks/offline_triple_order_patterns.cpp
  - icon: ':warning:'
    path: tests/offline_triple_order_patterns.cpp
    title: tests/offline_triple_order_patterns.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineTripleOrderPatterns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineTripleOrderPatterns.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/OfflineTripleOrderPatterns.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineTripleOrderPatterns.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineTripleOrderPatterns.hpp\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <bit>\n#include\
    \ <cmath>\n#include <concepts>\n#include <cstdint>\n#include <cstdlib>\n#include\
    \ <functional>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::fast {\n\n// For each range,\
    \ count triples i<j<k from the six strict value orderings.\n// Answer order: 123,\
    \ 132, 213, 231, 312, 321. Tied values never count.\nstruct OfflineTripleOrderPatterns\
    \ {\n    using Wide=__int128_t;\n    using Counts=std::array<Wide,6>;\n    struct\
    \ Query { int l,r; };\n    enum class Method { automatic, direct, mo };\n\nprivate:\n\
    \    using I64=std::int64_t;\n    struct Request { int l,r,id,block=0; };\n  \
    \  static I64 pairs(I64 x){return x*(x-1)/2;}\n\n    struct Stat {\n        I64\
    \ freq=0,equal=0,first=0,last=0;\n        Stat& operator+=(const Stat& x) {\n\
    \            freq+=x.freq;equal+=x.equal;first+=x.first;last+=x.last;return *this;\n\
    \        }\n    };\n    class Window {\n        struct Node { Stat s;I64 first_tag=0,last_tag=0;\
    \ };\n        std::vector<Node> v;\n        std::size_t base;\n        Stat below,above,equal;\n\
    \        void apply(std::size_t i,I64 a,I64 b){\n            Node& x=v[i];\n \
    \           // Exact pair totals fit int64; widen the multiplication before\n\
    \            // adding a deferred tag that may contain a long history.\n     \
    \       x.s.first=I64(Wide(x.s.first)+Wide(a)*x.s.freq);\n            x.s.last=I64(Wide(x.s.last)+Wide(b)*x.s.freq);\n\
    \            x.first_tag+=a;x.last_tag+=b;\n        }\n        void push(std::size_t\
    \ i){\n            Node& x=v[i];\n            if(x.first_tag || x.last_tag){\n\
    \                apply(2*i,x.first_tag,x.last_tag);apply(2*i+1,x.first_tag,x.last_tag);\n\
    \                x.first_tag=x.last_tag=0;\n            }\n        }\n       \
    \ void mutate(std::size_t i,std::size_t l,std::size_t r,std::size_t at,bool front,int\
    \ d){\n            Node& x=v[i];\n            if(r-l==1){\n                equal=x.s;\n\
    \                x.s.freq+=d;x.s.equal=pairs(x.s.freq);\n                if(front)x.s.first+=d*above.freq;else\
    \ x.s.last+=d*below.freq;\n                x.first_tag=x.last_tag=0;\n       \
    \         return;\n            }\n            push(i);\n            const std::size_t\
    \ m=l+(r-l)/2;\n            if(at<m){\n                above+=v[2*i+1].s;\n  \
    \              if(front)apply(2*i+1,0,d);\n                mutate(2*i,l,m,at,front,d);\n\
    \            }else{\n                below+=v[2*i].s;\n                if(!front)apply(2*i,d,0);\n\
    \                mutate(2*i+1,m,r,at,front,d);\n            }\n            x.s=v[2*i].s;x.s+=v[2*i+1].s;\n\
    \        }\n    public:\n        Counts answer{};\n        explicit Window(int\
    \ sigma):base(std::bit_ceil(std::size_t(sigma))){\n            if(base>v.max_size()/2)throw\
    \ std::length_error(\"triple-order value tree too large\");\n            v.resize(2*base);\n\
    \        }\n        void move(int at,bool front,int d){\n            below=above=equal={};\n\
    \            mutate(1,0,base,std::size_t(at),front,d);\n            const I64\
    \ a=below.last,b=above.first,c=above.last-above.first-equal.first;\n         \
    \   const I64 x=pairs(below.freq)-below.equal-a,y=pairs(above.freq)-above.equal-b;\n\
    \            const I64 z=below.freq*above.freq-c;\n            if(front){\n  \
    \              answer[4]+=d*a;answer[0]+=d*b;answer[2]+=d*c;\n               \
    \ answer[5]+=d*x;answer[1]+=d*y;answer[3]+=d*z;\n            }else{\n        \
    \        answer[0]+=d*a;answer[3]+=d*b;answer[1]+=d*c;\n                answer[2]+=d*x;answer[5]+=d*y;answer[4]+=d*z;\n\
    \            }\n        }\n    };\n\n    static Counts tiny(const std::vector<int>&\
    \ a,int l,int r){\n        Counts out{};\n        for(int i=l;i<r;++i)for(int\
    \ j=i+1;j<r;++j){\n            const int x=a[i],y=a[j];\n            if(x==y)continue;\n\
    \            for(int k=j+1;k<r;++k){\n                const int z=a[k];\n    \
    \            if(x==z || y==z)continue;\n                int p=x<y?(y<z?0:x<z?1:3):(x<z?2:y<z?4:5);\n\
    \                ++out[p];\n            }\n        }\n        return out;\n  \
    \  }\n    struct Three {\n        I64 count=0,equal=0,cross=0;\n        Three&\
    \ operator+=(const Three& x){\n            count+=x.count;equal+=x.equal;cross+=x.cross;return\
    \ *this;\n        }\n        Three operator-(const Three& x) const {\n       \
    \     return {count-x.count,equal-x.equal,cross-x.cross};\n        }\n    };\n\
    \    class PerRange {\n        struct Cell { Three data;int stamp=0; };\n    \
    \    std::vector<Cell> bit;\n        std::vector<int> total,seen,stamp,before,touched;\n\
    \    public:\n        explicit PerRange(int sigma):bit(std::size_t(sigma)+1),total(sigma),seen(sigma),stamp(sigma),before(sigma){}\n\
    \        Counts count(const std::vector<int>& a,const Request& q,int now){\n \
    \           const int l=q.l,r=q.r;\n            if(r-l<=14)return tiny(a,l,r);\n\
    \            touched.clear();\n            for(int i=l;i<r;++i){\n           \
    \     const int x=a[i];\n                if(stamp[x]!=now){stamp[x]=now;total[x]=1;seen[x]=0;touched.push_back(x);}\n\
    \                else ++total[x];\n            }\n            std::sort(touched.begin(),touched.end());\n\
    \            int sum=0;\n            for(int x:touched){before[x]=sum;sum+=total[x];}\n\
    \            auto prefix=[&](int k){\n                Three out;\n           \
    \     for(;k;k&=k-1)if(bit[k].stamp==now)out+=bit[k].data;\n                return\
    \ out;\n            };\n            Counts out{};Three all;\n            for(int\
    \ i=l;i<r;++i){\n                int x=a[i];\n                auto below=prefix(x),above=all-prefix(x+1);\n\
    \                const I64 a0=below.count,b0=above.count,a1=before[x]-a0,b1=r-l-before[x]-total[x]-b0;\n\
    \                const I64 up=a0*b1,down=b0*a1,xy=pairs(a0)-below.equal-up,yx=pairs(b0)-above.equal-down;\n\
    \                out[0]+=up;out[5]+=down;out[2]+=xy;out[3]+=yx;\n            \
    \    out[1]+=a0*a1-below.cross-yx;out[4]+=b0*b1-above.cross-xy;\n            \
    \    const I64 f=seen[x]++;\n                const Three change{1,f,total[x]-2*f-1};\n\
    \                for(std::size_t j=std::size_t(x)+1;j<bit.size();j+=j&-j){\n \
    \                   if(bit[j].stamp!=now)bit[j]={{},now};\n                  \
    \  bit[j].data+=change;\n                }\n                all+=change;\n   \
    \         }\n            return out;\n        }\n    };\n\n    static void monotone(const\
    \ std::vector<int>& a,const std::vector<Request>& q,\n                       \
    \  bool ascending,std::vector<Counts>& out) {\n        const int n=int(a.size());\n\
    \        std::vector<int> member(n),starts,ends;\n        std::vector<Wide> square{0},cube{0};\n\
    \        for(int i=0;i<n;){\n            const int first=i,g=int(starts.size());\n\
    \            do {member[i++]=g;}while(i<n && a[i]==a[first]);\n            starts.push_back(first);ends.push_back(i);\n\
    \            const Wide w=i-first;\n            square.push_back(square.back()+w*w);cube.push_back(cube.back()+w*w*w);\n\
    \        }\n        for(auto x:q){\n            int l=member[x.l],r=member[x.r-1];\n\
    \            if(r-l<2)continue;\n            Wide a0=ends[l]-x.l,b0=x.r-starts[r],w=x.r-x.l;\n\
    \            Wide s2=a0*a0+b0*b0+square[r]-square[l+1];\n            Wide s3=a0*a0*a0+b0*b0*b0+cube[r]-cube[l+1];\n\
    \            out[x.id][ascending?0:5]=(w*w*w-3*w*s2+2*s3)/6;\n        }\n    }\n\
    \npublic:\n    template<std::integral T,std::size_t Extent>\n        requires\
    \ (sizeof(T)<=sizeof(std::uint64_t))\n    static std::vector<Counts> solve(std::span<T,Extent>\
    \ values,std::span<const Query> queries,\n                                   \
    \   Method method=Method::automatic) {\n        constexpr auto max=std::size_t(std::numeric_limits<int>::max());\n\
    \        if(values.size()>=max || queries.size()>=max)throw std::length_error(\"\
    triple-order input too large\");\n        if(method!=Method::automatic && method!=Method::direct\
    \ && method!=Method::mo)\n            throw std::invalid_argument(\"invalid triple-order\
    \ processing mode\");\n        std::vector<Request> q;\n        std::vector<Counts>\
    \ out(queries.size());\n        int lo=int(values.size()),hi=0;\n        for(int\
    \ i=0;i<int(queries.size());++i){\n            auto [l,r]=queries[i];\n      \
    \      if(l<0 || r<l || r>int(values.size()))throw std::out_of_range(\"triple-order\
    \ position window\");\n            if(r-l<3)continue;\n            q.push_back({l,r,i});lo=std::min(lo,l);hi=std::max(hi,r);\n\
    \        }\n        if(q.empty())return out;\n        const int n=hi-lo;\n   \
    \     const auto [mn,mx]=std::minmax_element(values.begin()+lo,values.begin()+hi);\n\
    \        const Wide range=Wide(*mx)-*mn;\n        int sigma=0;\n        std::vector<int>\
    \ a(n);\n        if(range<4*Wide(n) && range<std::numeric_limits<int>::max()){\n\
    \            std::vector<int> key(std::size_t(range)+1,-1);\n            for(int\
    \ i=lo;i<hi;++i)key[std::size_t(Wide(values[i])-*mn)]=0;\n            for(auto&\
    \ x:key)if(!x)x=sigma++;\n            for(int i=0;i<n;++i)a[i]=key[std::size_t(Wide(values[lo+i])-*mn)];\n\
    \        }else{\n            std::vector<int> order(n);std::iota(order.begin(),order.end(),lo);\n\
    \            std::sort(order.begin(),order.end(),[&](int l,int r){return values[l]<values[r];});\n\
    \            for(int i=0;i<n;++i){\n                if(!i || values[order[i]]!=values[order[i-1]])++sigma;\n\
    \                a[order[i]-lo]=sigma-1;\n            }\n        }\n        if(sigma<3)return\
    \ out;\n        for(auto& w:q){w.l-=lo;w.r-=lo;}\n        if(method==Method::automatic){\n\
    \            const bool increasing=std::is_sorted(a.begin(),a.end());\n      \
    \      if(increasing || std::is_sorted(a.rbegin(),a.rend())){\n              \
    \  if(sigma==n)for(auto x:q){\n                    Wide w=x.r-x.l;out[x.id][increasing?0:5]=w*(w-1)*(w-2)/6;\n\
    \                }\n                else monotone(a,q,increasing,out);\n     \
    \           return out;\n            }\n            q.erase(std::remove_if(q.begin(),q.end(),[&](const\
    \ Request& x){\n                if(x.r-x.l>14)return false;\n                out[x.id]=tiny(a,x.l,x.r);return\
    \ true;\n            }),q.end());\n        }\n        if(q.empty())return out;\n\
    \        bool direct=method==Method::direct;\n        if(!direct){\n         \
    \   int block=std::max(1,int(n/std::sqrt(static_cast<double>(q.size()))));\n \
    \           for(auto& x:q)x.block=x.l/block;\n            std::sort(q.begin(),q.end(),[](Request\
    \ x,Request y){\n                if(x.block!=y.block)return x.block<y.block;\n\
    \                if(x.r!=y.r)return x.block&1?x.r>y.r:x.r<y.r;\n             \
    \   return x.l<y.l;\n            });\n            if(method==Method::automatic){\n\
    \                std::uint64_t work=0,steps=0;\n                int l=q.front().l,r=l;\n\
    \                for(auto x:q){\n                    work+=x.r-x.l;steps+=std::abs(x.l-l);steps+=std::abs(x.r-r);l=x.l;r=x.r;\n\
    \                }\n                direct=Wide(work)<Wide(steps)*(sigma<=16?7:4);\n\
    \            }\n        }\n        if(direct){\n            PerRange scan(sigma);\n\
    \            for(auto x:q)out[x.id]=scan.count(a,x,x.id+1);\n        }else{\n\
    \            Window window(sigma);\n            int l=q.front().l,r=l;\n     \
    \       for(auto x:q){\n                while(l>x.l)window.move(a[--l],true,1);\n\
    \                while(r<x.r)window.move(a[r++],false,1);\n                while(l<x.l)window.move(a[l++],true,-1);\n\
    \                while(r>x.r)window.move(a[--r],false,-1);\n                out[x.id]=window.answer;\n\
    \            }\n        }\n        return out;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/OfflineTripleOrderPatterns.hpp
  requiredBy:
  - benchmarks/offline_triple_order_patterns.cpp
  - tests/offline_triple_order_patterns.cpp
  timestamp: '2026-12-22 13:43:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/OfflineTripleOrderPatterns.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u6DFB\u5B57\u4E09\u3064\u7D44\u306E6\u7A2E\u985E\u306E\
  \u72ED\u7FA9\u5927\u5C0F\u9806\u5E8F\u30D1\u30BF\u30FC\u30F3\u6570"
---

## 問題

整数列 $A$ が与えられる。各位置区間 $[l,r)$ について、$l\le i<j<k<r$ で、$A_i,A_j,A_k$ がすべて異なる三つ組を数える。3つの値の小さい方から1、2、3と順位をつけ、**123, 132, 213, 231, 312, 321** の6通りを別々に返す。連続する添字である必要はない。

例えば $A=(1,3,2,2)$ の区間全体には132が2組あり、他の5通りは0組。$(1,2,2)$ のように値が等しい三つ組はどの通りにも含めない。

## API

`S = eez::fast::OfflineTripleOrderPatterns` とする。

- `S::solve(a, queries)`：64ビット以下の整数型の `std::span` と `Query{l,r}` の列を渡す。位置は0始まりの半開区間。
- 戻り値はクエリ順の `vector<array<__int128_t,6>>`。6要素は上記の順序。個数は符号付き128ビット整数。要素が3個未満なら全て0。
- 最後に `S::Method::direct` または `S::Method::mo` を指定すると経路を固定できる。既定の `S::Method::automatic` では、短い区間を直接数え、残りは区間の総幅と Mo 法の実際の移動回数から選ぶ。単調列では、値ごとの頻度から直接閉形式で数える。
- 位置が範囲外、または逆順の場合は `std::out_of_range`。列長・クエリ数は `INT_MAX` 未満が必要。C++20 と128ビット整数に対応する GCC/Clang 向け。

2添字の転倒数だけが必要なら [OfflineRangeInversions](https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeInversions.hpp.html) を使う。

## 計算量

列長 $N$、クエリ数 $Q$、異なる値の種類数 $\sigma$、直接処理する区間の長さを $W$ とする。

| 方式 | 時間（値の圧縮を除く） |
| --- | --- |
| 直接 | 1区間 $O(W\log(\sigma+1))$。ごく短い区間は三つ組を直接列挙。 |
| Mo 法 | $O((N\sqrt Q+Q)\log(\sigma+1)+Q\log(Q+1))$ |
| 単調列 | $O(N+Q)$ |

値の圧縮は最大 $O(N\log N)$ 時間。領域は $O(N+Q)$。

## 仕組み

Mo 法で現在の区間の左右を1つずつ動かすと、新しく現れる三つ組、または消える三つ組は、その端の要素 $x$ を必ず含む。残る2要素について、増加対の「最初の値ごとの個数」と「最後の値ごとの個数」をセグメント木に持つと、両方が $x$ より小さい、両方が大きい、$x$ をまたぐ、という3種類を数えられる。減少対は値の異なる全対から増加対を引いて求める。

端を追加・削除したときの対の変化は、「指定値域の頻度に比例する加算」と「追加・削除した値での更新」。1回の木の降下で必要な値域を集計しながら更新する。条件はすべて狭義なので、同値の対は除かれる。

## 使用例

~~~cpp
#include "fast/data-structure/OfflineTripleOrderPatterns.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OfflineTripleOrderPatterns;
    const int a[]{1,3,2,2};
    const S::Query q[]{ {0,4}, {1,4} };
    auto ans=S::solve(std::span<const int>{a},q);
    assert(ans[0]==S::Counts({0,2,0,0,0,0}));
    assert(ans[1]==S::Counts{});
}
~~~

## 実測

`benchmarks/offline_triple_order_patterns.cpp` で、同じ6個の結果を返す、区間ごとの直接法と比較した。直接法も狭義の左右の頻度と同値対を Fenwick 木で集計し、三つ組を全列挙しない。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、座標圧縮込み、交互実行の中央値。

| 入力 | 直接法 | 自動選択 | Mo 法に固定 |
| --- | ---: | ---: | ---: |
| 18,000要素・広い区間4,200件 | 3,186 ms | 78.4 ms | 85.3 ms |
| 32,000要素・広い区間9,000件 | 4,108 ms | 123 ms | 129 ms |
| 18,000要素・幅12以下4,200件 | 2.22 ms | 2.12 ms | 8.55 ms |
| 26,000要素・5種類・幅256以下6,000件 | 20.6 ms | 14.3 ms | 21.6 ms |
| 18,000要素・広い区間6件 | 3.97 ms | 4.69 ms | 4.91 ms |

短い区間や少数のクエリには直接法が有利な場合がある。左端が共通の場合は Mo 法でも片側を順に延長するだけなので、共通端点専用の処理に対する速度差ではない。

`--stress` の合成入力（$N=100,000, Q=60,000$）では、乱数の位置区間で約6.4秒、増加列の閉形式で約30 ms、最大RSSは約15 MiB。乱数は23件を直接法でも照合し、増加列は全件を閉形式と照合した。一般の大規模入力で1〜2秒に収まるという意味ではない。
