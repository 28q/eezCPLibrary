---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/ntt998.hpp
    title: "NTT \u3068\u591A\u9805\u5F0F\u7573\u307F\u8FBC\u307F\uFF08mod 998244353\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/alignment_hamming_binary.cpp
    title: benchmarks/alignment_hamming_binary.cpp
  - icon: ':warning:'
    path: benchmarks/alignment_hamming_profile.cpp
    title: benchmarks/alignment_hamming_profile.cpp
  - icon: ':warning:'
    path: tests/alignment_hamming_profile.cpp
    title: tests/alignment_hamming_profile.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/AlignmentHammingProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/AlignmentHammingProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 400, in update\n    raise BundleErrorAt(path, i + 1, \"unable to process\
    \ #include in #if / #ifdef / #ifndef other than include guards\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/string/AlignmentHammingProfile.hpp: line 6: unable to process #include\
    \ in #if / #ifdef / #ifndef other than include guards\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/AlignmentHammingProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/string/AlignmentHammingProfile.hpp.html\n\
    #if defined(__GNUC__) && !defined(__clang__) && defined(__AVX2__) && defined(__BMI__)\
    \ && defined(__BMI2__) && defined(__LZCNT__) && defined(__POPCNT__)\n#include\
    \ <bits/stdc++.h>\n#pragma GCC push_options\n#include \"../convolution/ntt998.hpp\"\
    \n#pragma GCC pop_options\n#else\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#endif\n#include <algorithm>\n#include <bit>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <type_traits>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nstruct AlignmentHammingStats {\n    bool direct=false,\
    \ homogeneous=false;\n    int sparse_symbols=0, dense_symbols=0;\n};\n\nnamespace\
    \ alignment_hamming_detail {\n#if defined(__GNUC__) && !defined(__clang__) &&\
    \ defined(__AVX2__) && defined(__BMI__) && defined(__BMI2__) && defined(__LZCNT__)\
    \ && defined(__POPCNT__)\nusing Mint=eez::ntt998::mint;\ninline void forward(std::vector<Mint>&\
    \ v) { eez::ntt998::forward(v); }\ninline void inverse(std::vector<Mint>& v) {\
    \ eez::ntt998::inverse(v); }\ninline constexpr int pair_factor=2;\n#else\nusing\
    \ Mint=eez::daily::ntt998::mint;\n// Reuse the portable kernel's matching internal\
    \ DIF/DIT ordering, avoiding a\n// permutation pass. All calls here enforce its\
    \ power-of-two length contract.\ninline void forward(std::vector<Mint>& v) { eez::daily::ntt998::detail::transform<false>(v);\
    \ }\ninline void inverse(std::vector<Mint>& v) { eez::daily::ntt998::detail::transform<true>(v);\
    \ }\ninline constexpr int pair_factor=8;\n#endif\ntemplate<std::integral T>\n\
    std::vector<int> solve(std::span<const T> t,std::span<const T> p,AlignmentHammingStats&\
    \ stats) {\n    if(t.size()>(1u<<23)) throw std::length_error(\"alignment Hamming\
    \ text exceeds 2^23\");\n    if(p.size()>t.size()) return {};\n    const int n=int(t.size()),\
    \ m=int(p.size()), shifts=n-m+1;\n    if(m==0) return std::vector<int>(shifts,0);\n\
    \    std::vector<int> dist(shifts,m);\n    if(std::int64_t(shifts)*m<=16LL*(n+m))\
    \ {\n        stats.direct=true;\n        for(int s=0;s<shifts;++s) {\n       \
    \     int d=0;\n            for(int j=0;j<m;++j) d+=t[s+j]!=p[j];\n          \
    \  dist[s]=d;\n        }\n        return dist;\n    }\n    if(std::all_of(p.begin()+1,p.end(),[c=p[0]](T\
    \ x){return c==x;})) {\n        stats.homogeneous=true;\n        int d=0;\n  \
    \      for(int j=0;j<m;++j) d+=t[j]!=p[0];\n        dist[0]=d;\n        for(int\
    \ s=1;s<shifts;++s)\n            dist[s]=d+=(t[s+m-1]!=p[0])-(t[s-1]!=p[0]);\n\
    \        return dist;\n    }\n\n    const int count=n+m;\n    auto symbol=[&](int\
    \ i){return i<n?t[i]:p[i-n];};\n    std::vector<int> order(count);\n    const\
    \ auto [tmin,tmax]=std::minmax_element(t.begin(),t.end());\n    const auto [pmin,pmax]=std::minmax_element(p.begin(),p.end());\n\
    \    const T base=std::min(*pmin,*tmin), top=std::max(*pmax,*tmax);\n    const\
    \ auto key=[&](T x){ return std::uint64_t(x)-std::uint64_t(base); };\n    if(key(top)<=std::uint64_t(std::max(256,2*count)))\
    \ {\n        std::vector<int> start(std::size_t(key(top))+2);\n        for(int\
    \ i=0;i<count;++i) ++start[std::size_t(key(symbol(i)))+1];\n        std::partial_sum(start.begin(),start.end(),start.begin());\n\
    \        for(int i=0;i<count;++i) order[start[std::size_t(key(symbol(i)))]++]=i;\n\
    \    } else {\n        std::iota(order.begin(),order.end(),0);\n        std::sort(order.begin(),order.end(),[&](int\
    \ a,int b) {\n            const T x=symbol(a), y=symbol(b);\n            return\
    \ x!=y?x<y:a<b;\n        });\n    }\n    // At output indices [m-1,n), cyclic\
    \ convolution of length q>=n\n    // equals linear convolution: indices i+q exceed\
    \ the last term n+m-2.\n    const int q=int(std::bit_ceil(unsigned(n)));\n   \
    \ const auto cap=std::int64_t(pair_factor)*q*int(std::bit_width(unsigned(q))-1);\n\
    \    std::vector<Mint> x,y,acc;\n    for(int first=0,last;first<count;first=last)\
    \ {\n        const T c=symbol(order[first]);\n        last=first+1;\n        while(last<count\
    \ && symbol(order[last])==c) ++last;\n        const int split=int(std::lower_bound(order.begin()+first,order.begin()+last,n)-order.begin());\n\
    \        if(split==first || split==last) continue;\n        int lo=first, hi=first;\n\
    \        auto band=[&](int j) {\n            while(lo<split && order[lo]<j) ++lo;\n\
    \            if(hi<lo) hi=lo;\n            while(hi<split && order[hi]<j+shifts)\
    \ ++hi;\n        };\n        std::int64_t work=0;\n        for(int k=split;k<last\
    \ && work<=cap;++k) {\n            band(order[k]-n); work+=hi-lo;\n        }\n\
    \        if(work<=cap) {\n            ++stats.sparse_symbols;\n            lo=hi=first;\n\
    \            for(int k=split;k<last;++k) {\n                const int j=order[k]-n;\n\
    \                band(j);\n                for(int u=lo;u<hi;++u) --dist[order[u]-j];\n\
    \            }\n        } else {\n            ++stats.dense_symbols;\n       \
    \     x.assign(q,Mint{}); y.assign(q,Mint{});\n            for(int u=first;u<split;++u)\
    \ x[order[u]]=1;\n            for(int k=split;k<last;++k) y[m-1-(order[k]-n)]=1;\n\
    \            forward(x); forward(y);\n            if(acc.empty()) acc.resize(q);\n\
    \            for(int i=0;i<q;++i) acc[i]+=x[i]*y[i];\n        }\n    }\n    if(!acc.empty())\
    \ {\n        inverse(acc);\n        for(int s=0;s<shifts;++s) dist[s]-=int(acc[s+m-1].val());\n\
    \    }\n    return dist;\n}\n} // namespace alignment_hamming_detail\n\ntemplate<class\
    \ T,std::size_t E,class U,std::size_t F>\nrequires std::integral<T> && std::same_as<std::remove_cv_t<T>,std::remove_cv_t<U>>\
    \ &&\n         (!std::is_volatile_v<T> && !std::is_volatile_v<U> && sizeof(T)<=sizeof(std::uint64_t))\n\
    std::vector<int> alignment_hamming_profile(std::span<T,E> text,std::span<U,F>\
    \ pattern,\n                                          AlignmentHammingStats* stats=nullptr)\
    \ {\n    AlignmentHammingStats tmp;\n    auto out=alignment_hamming_detail::solve<std::remove_cv_t<T>>(text,pattern,tmp);\n\
    \    if(stats) *stats=tmp;\n    return out;\n}\ntemplate<std::integral T> requires\
    \ (!std::same_as<T,bool> && sizeof(T)<=sizeof(std::uint64_t))\nstd::vector<int>\
    \ alignment_hamming_profile(const std::vector<T>& text,const std::vector<T>& pattern,\n\
    \                                          AlignmentHammingStats* stats=nullptr)\
    \ {\n    return alignment_hamming_profile(std::span{text},std::span{pattern},stats);\n\
    }\ninline std::vector<int> alignment_hamming_profile(std::string_view text,std::string_view\
    \ pattern,\n                                                  AlignmentHammingStats*\
    \ stats=nullptr) {\n    return alignment_hamming_profile(std::span{text},std::span{pattern},stats);\n\
    }\n} // namespace eez::fast\n"
  dependsOn:
  - fast/convolution/ntt998.hpp
  isVerificationFile: false
  path: fast/string/AlignmentHammingProfile.hpp
  requiredBy:
  - tests/alignment_hamming_profile.cpp
  - benchmarks/alignment_hamming_binary.cpp
  - benchmarks/alignment_hamming_profile.cpp
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/string/AlignmentHammingProfile.hpp
layout: document
title: "\u5168\u4F4D\u7F6E\u306E\u30CF\u30DF\u30F3\u30B0\u8DDD\u96E2\uFF08\u51FA\u73FE\
  \u5BFE\u5217\u6319\uFF0B\u7573\u307F\u8FBC\u307F\uFF09"
---

## 問題

長さ $N$ の列 $T$ と長さ $M$ の列 $P$ に対し、各開始位置 $s$ で $T[s,s+M)$ と $P$ が異なる位置数を求める。距離の上限を事前に与える必要はない。

## API

- `eez::fast::alignment_hamming_profile(text, pattern)` は `vector<int>` を返す。文字列（`std::string_view`）、同じ64ビット以下の整数型の2つの `std::span` または `std::vector` に対応する（`vector<bool>` は除く）。文字列はバイト単位で、文字コードの変換は行わない。
- 第3引数に `AlignmentHammingStats*` を渡すと、直接比較か（`direct`）、単一記号窓か（`homogeneous`）、疎・密経路で処理した共有記号種類数（`sparse_symbols,dense_symbols`）を返す。
- 長さは $N\le 2^{23}$。超過時は `std::length_error`。$M>N$ なら空、$M=0$ なら長さ $N+1$ の零列。

同じ文字列の**特定の2区間**について、小さな上限までの距離や不一致位置だけを調べる場合は [HammingIndex](https://28q.github.io/eezCPLibrary/daily/string/HammingMatching.hpp.html) を使う。

## 仕組み

距離は「パターン長 − 一致数」。共有記号 $c$ ごとに、テキスト側の出現位置 $i$ とパターン側の出現位置 $j$ で、$0\le i-j\le N-M$ となる対を数える。

- **疎**：有効な $i$ の範囲を尺取りで求め、各対で $s=i-j$ の一致数を増やす。
- **密**：出現位置の0/1列と逆順にしたパターン側の0/1列をNTTで畳み込む。シフト $s$ は係数 $s+M-1$。長さ $Q\ge N$ の巡回畳み込みで、それより $Q$ 大きい添字は線形畳み込みの最大添字 $N+M-2$ を超えるため、この部分に折り返しは混ざらない。密な記号の周波数領域の積を加算してから一度だけ逆変換する。各シフトの一致数は $M<998244353$ なので法による誤差はない。

疎・密は有効な対の個数を基に選ぶ。出力シフトまたはパターンが短ければ直接比較、パターンが単一記号なら窓の不一致数を線形更新できる。

## 計算量

$1\le M\le N, N\ge2$ とし、$Q$ を $N$ 以上の最小の2冪、$E_c$ を記号 $c$ の有効な出現対数とする。
記号集約の後の時間は $O(N+M+\sum_c\min(E_c,Q\log Q))$、領域は $O(N+M+Q)$。
記号集約は記号値の幅が $O(N+M)$ なら線形、それ以外はソートで $O((N+M)\log(N+M))$。
出現数 $t_c,p_c$ に対し $E_c\le t_cp_c$ なので、和の項は Cauchy–Schwarz より $O(\sqrt{N M Q\log Q})$。共有記号が少ない場合は記号数を掛けた $O(Q\log Q)$ も上界になる。

GCCでAVX2・BMI・BMI2・LZCNT・POPCNTすべてを有効にしたビルドでは高速NTTを使い、それ以外はポータブルNTTを使う。実行時のCPU判定は行わない。

## 速度の目安

`benchmarks/alignment_hamming_profile.cpp` で素朴な全シフト比較と全出力を照合した。GCC 14 `-O3`、固定シード、5回の中央値。倍率は入力・CPU依存。

| テキスト長 / パターン長・入力 | ポータブル | 高速NTTを有効化 |
| --- | ---: | ---: |
| 32768 / 12000、4記号 | 1.43倍 | 13.19倍 |
| 24000 / 9500、広い値域の整数 | 8.55倍 | 6.02倍 |
| 20480 / 7200、一頻出記号＋多種の低頻度記号 | 6.25倍 | 20.29倍 |
| 64 / 17、4記号 | 0.85倍 | 0.94倍 |

**入力が 0/1 のみなら**、特に短いパターンでは [PackedBinaryHamming](https://28q.github.io/eezCPLibrary/daily/string/PackedBinaryHamming.hpp.html) のワード単位の比較も候補になる。全シフトの距離を求め、ビット列の構築も含めた比較では、$N=32768,M=1024$ のポータブル版は packed 比 0.21–0.26 倍、AVX2 版は 1.47–1.61 倍だった。$M=12000$ ではそれぞれ 2.14–3.30 倍、8.59–8.85 倍。値の範囲は等確率・偏りありの2入力で、どちらも POPCNT を有効にした5回の中央値。再現用：`benchmarks/alignment_hamming_binary.cpp`。

## 使用例

~~~cpp
#include "fast/string/AlignmentHammingProfile.hpp"
#include <cassert>
int main() {
    auto d=eez::fast::alignment_hamming_profile("abacaba","aba");
    assert(d==std::vector<int>({0,3,1,3,0}));
    const std::vector<long long> t{-9,30,-9,28}, p{-9,28};
    assert(eez::fast::alignment_hamming_profile(t,p)==std::vector<int>({1,2,0}));
}
~~~
