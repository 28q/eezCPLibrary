---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/min_cost_backcopy_parse.cpp
    title: benchmarks/min_cost_backcopy_parse.cpp
  - icon: ':warning:'
    path: tests/min_cost_backcopy_parse.cpp
    title: tests/min_cost_backcopy_parse.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/MinCostBackcopyParse.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/MinCostBackcopyParse.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/string/MinCostBackcopyParse.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/string/MinCostBackcopyParse.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/string/MinCostBackcopyParse.hpp\n\
    #pragma once\n#include \"../../daily/string/SuffixIndex.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <deque>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Partition\
    \ a sequence into one-symbol literals and copies from earlier positions.\nstruct\
    \ MinCostBackcopyParse {\n    using I64=std::int64_t;\n    using Wide=__int128_t;\n\
    \    struct Tier {\n        int min_distance,max_distance,min_length,max_length;\n\
    \        I64 base,per_symbol;\n        bool allow_overlap=true;\n    };\n    //\
    \ Literals have source=tier=-1; copies use a zero-based original tier ID.\n  \
    \  struct Token { int start,length,source,tier; };\n    struct Result { Wide cost=0;\
    \ std::vector<Token> tokens; };\n    struct Options { bool restore=true; std::uint64_t\
    \ max_tier_starts=8'000'000; };\n\nprivate:\n    static constexpr int missing=std::numeric_limits<int>::max();\n\
    \    struct Reach { int end=0,source=-1; };\n    struct Active { Tier t; int id;\
    \ std::vector<Reach> reach; };\n    struct MinTree {\n        std::size_t z;\n\
    \        std::vector<int> a;\n        explicit MinTree(int n):z(std::bit_ceil(std::size_t(n))),a(2*z,missing)\
    \ {}\n        void set(int i,int v){\n            std::size_t p=z+std::size_t(i);\n\
    \            a[p]=v;\n            while(p>1){\n                p>>=1; int m=std::min(a[2*p],a[2*p+1]);\n\
    \                if(a[p]==m)break;\n                a[p]=m;\n            }\n \
    \       }\n        int min(int l,int r) const {\n            int v=missing;\n\
    \            for(std::size_t i=z+std::size_t(l),j=z+std::size_t(r);i<j;i>>=1,j>>=1){\n\
    \                if(i&1) v=std::min(v,a[i++]);\n                if(j&1) v=std::min(v,a[--j]);\n\
    \            }\n            return v;\n        }\n    };\n\n    template<class\
    \ Seq> static void narrow(Seq a,Active& d){\n        int n=int(a.size());\n  \
    \      const auto& t=d.t;\n        for(int dist=t.min_distance;dist<=t.max_distance;++dist){\n\
    \            const int limit=t.allow_overlap?t.max_length:std::min(t.max_length,dist);\n\
    \            int run=0;\n            for(int i=n-1;i>=dist;--i){\n           \
    \     run=a[i]==a[i-dist]?std::min(limit,run+1):0;\n                if(run>=t.min_length){\n\
    \                    Reach& r=d.reach[i-t.min_distance];\n                   \
    \ if(i+run>r.end)r={i+run,i-dist};\n                }\n            }\n       \
    \ }\n    }\n    static void wide(const eez::daily::SuffixIndex& sa,Active& d)\
    \ {\n        const auto suff=sa.suffix_array(), rank=sa.inverse_ranks();\n   \
    \     int n=sa.size(),right=0,witness=-1;\n        const auto& t=d.t;\n      \
    \  MinTree tree(n);\n        const int maxlen=t.allow_overlap?t.max_length:std::min(t.max_length,t.max_distance);\n\
    \        for(int i=t.min_distance;i<=n-t.min_length;++i){\n            tree.set(rank[i-t.min_distance],i-t.min_distance);\n\
    \            if(i>t.max_distance)tree.set(rank[i-t.max_distance-1],missing);\n\
    \            if(right>i)++witness;\n            else {right=i;witness=-1;}\n \
    \           const int far=i+std::min(maxlen,n-i);\n            int r=rank[i];\n\
    \            while(right<far){\n                int need=std::max(t.min_length,right-i+1);\n\
    \                int left=r,hi=r+1;\n                if(r && sa.lce(i,suff[r-1])>=need)\
    \ {\n                    int lo=0; --left;\n                    while(lo<left){int\
    \ m=lo+(left-lo)/2;if(sa.lce(i,suff[m])>=need)left=m;else lo=m+1;}\n         \
    \       }\n                if(hi<n && sa.lce(i,suff[hi])>=need) {\n          \
    \          int end=n;\n                    while(hi<end){int m=hi+(end-hi)/2;if(sa.lce(i,suff[m])>=need)hi=m+1;else\
    \ end=m;}\n                }\n                int src=tree.min(left,hi);\n   \
    \             if(src==missing || (!t.allow_overlap && i-src<need))break;\n   \
    \             int cap=std::min(far-i,sa.lce(i,src));\n                if(!t.allow_overlap)cap=std::min(cap,i-src);\n\
    \                right=i+cap;witness=src;\n            }\n            if(right-i>=t.min_length)d.reach[i-t.min_distance]={right,witness};\n\
    \        }\n    }\n\n    template<class T> static Result parse(std::span<const\
    \ I64> literal,const std::vector<Active>& a,bool restore) {\n        int n=int(literal.size());\n\
    \        std::vector<T> dp(std::size_t(n)+1);\n        std::vector<Token> parent(restore?std::size_t(n)+1:0);\n\
    \        std::vector<std::deque<std::pair<T,int>>> queues(a.size());\n       \
    \ for(int r=1;r<=n;++r){\n            T best=dp[r-1]+literal[r-1];\n         \
    \   Token move{r-1,1,-1,-1};\n            for(std::size_t h=0;h<a.size();++h)\
    \ {\n                const auto& d=a[h];\n                int i=r-d.t.min_length;\n\
    \                if(i<d.t.min_distance)continue;\n                auto& q=queues[h];\n\
    \                while(!q.empty() && d.reach[q.front().second-d.t.min_distance].end<r)q.pop_front();\n\
    \                const Reach pair=d.reach[i-d.t.min_distance];\n             \
    \   if(pair.end>=r){\n                    const T v=dp[i]+d.t.base-T(i)*d.t.per_symbol;\n\
    \                    while(!q.empty() && q.back().first>=v)q.pop_back();\n   \
    \                 q.emplace_back(v,i);\n                }\n                if(!q.empty()){\n\
    \                    T v=q.front().first+T(r)*d.t.per_symbol;\n              \
    \      if(v<best){\n                        best=v;\n                        if(restore){\n\
    \                            int start=q.front().second;\n                   \
    \         move={start,r-start,d.reach[start-d.t.min_distance].source,d.id};\n\
    \                        }\n                    }\n                }\n       \
    \     }\n            dp[r]=best;\n            if(restore)parent[r]=move;\n   \
    \     }\n        Result out{dp[n],{}};\n        if(restore){\n            for(int\
    \ end=n;end>0;){\n                out.tokens.push_back(parent[end]);end=parent[end].start;\n\
    \            }\n            std::reverse(out.tokens.begin(),out.tokens.end());\n\
    \        }\n        return out;\n    }\n\n    template<class Seq> static Result\
    \ solve_impl(Seq symbols,std::span<const I64> literal,\n                     \
    \ std::span<const Tier> tiers,Options opt) {\n        if(literal.size()!=symbols.size())throw\
    \ std::invalid_argument(\"literal count differs from sequence length\");\n   \
    \     if(symbols.size()>=std::size_t(missing) || tiers.size()>=std::size_t(missing))\n\
    \            throw std::length_error(\"backcopy parse indices exceed int\");\n\
    \        int n=int(symbols.size());\n        auto ab=[](I64 x)->Wide{return x<0?-Wide(x):x;};\n\
    \        std::vector<Active> active;\n        std::uint64_t starts=0;\n      \
    \  Wide bound=0,max_base=0,max_slope=0;\n        for(I64 v:literal)bound+=ab(v);\n\
    \        for(std::size_t i=0;i<tiers.size();++i){\n            Tier t=tiers[i];\n\
    \            if(t.min_distance<1 || t.min_distance>t.max_distance || t.min_length<1\
    \ || t.min_length>t.max_length)\n                throw std::invalid_argument(\"\
    invalid backcopy distance or length range\");\n            if(!t.allow_overlap)t.min_distance=std::max(t.min_distance,t.min_length);\n\
    \            t.max_distance=std::min(t.max_distance,n-1);\n            if(t.min_distance>t.max_distance\
    \ || t.min_length>n-t.min_distance)continue;\n            t.max_length=std::min(t.max_length,n-t.min_distance);\n\
    \            std::uint64_t z=std::uint64_t(n-t.min_distance-t.min_length)+1;\n\
    \            if(z>opt.max_tier_starts-starts)throw std::length_error(\"backcopy\
    \ tier start count exceeds limit\");\n            starts+=z;\n            active.push_back({t,int(i),{}});\n\
    \            max_base=std::max(max_base,ab(t.base));max_slope=std::max(max_slope,ab(t.per_symbol));\n\
    \        }\n        // Every parse uses at most n tokens and the sum of copied\
    \ lengths is at most n.\n        // The transformed keys temporarily include both\
    \ a slope*i and slope*r.\n        bound+=(Wide(n)+1)*(max_base+3*max_slope);\n\
    \        std::optional<eez::daily::SuffixIndex> index;\n        for(auto& d:active){\n\
    \            d.reach.resize(n-d.t.min_distance-d.t.min_length+1);\n          \
    \  if(d.t.max_distance-d.t.min_distance<16)narrow(symbols,d);\n            else\
    \ {\n                if(!index)index.emplace(symbols);\n                wide(*index,d);\n\
    \            }\n            if(std::none_of(d.reach.begin(),d.reach.end(),[](auto\
    \ r){return r.source>=0;}))d.reach.clear();\n        }\n        active.erase(std::remove_if(active.begin(),active.end(),[](const\
    \ auto& d){return d.reach.empty();}),active.end());\n        if(active.empty()){\n\
    \            Result out{0,{}};\n            for(int i=0;i<n;++i){\n          \
    \      out.cost+=literal[i];\n                if(opt.restore)out.tokens.push_back({i,1,-1,-1});\n\
    \            }\n            return out;\n        }\n        index.reset();\n \
    \       if(bound<=std::numeric_limits<I64>::max())return parse<I64>(literal,active,opt.restore);\n\
    \        return parse<Wide>(literal,active,opt.restore);\n    }\npublic:\n   \
    \ static Result solve(std::span<const I64> symbols,std::span<const I64> literal,\n\
    \                        std::span<const Tier> tiers,Options opt) {\n        return\
    \ solve_impl(symbols,literal,tiers,opt);\n    }\n    static Result solve(std::string_view\
    \ symbols,std::span<const I64> literal,\n                        std::span<const\
    \ Tier> tiers,Options opt) {\n        return solve_impl(symbols,literal,tiers,opt);\n\
    \    }\n    static Result solve(std::span<const I64> symbols,std::span<const I64>\
    \ literal,\n                        std::span<const Tier> tiers={}) { return solve(symbols,literal,tiers,Options{});\
    \ }\n    static Result solve(std::string_view symbols,std::span<const I64> literal,\n\
    \                        std::span<const Tier> tiers={}) { return solve(symbols,literal,tiers,Options{});\
    \ }\n};\n} // namespace eez::fast\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: fast/string/MinCostBackcopyParse.hpp
  requiredBy:
  - tests/min_cost_backcopy_parse.cpp
  - benchmarks/min_cost_backcopy_parse.cpp
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/string/MinCostBackcopyParse.hpp
layout: document
title: "\u8DDD\u96E2\u30FB\u9577\u3055\u5236\u9650\u4ED8\u304D\u306E\u6700\u5C0F\u8CBB\
  \u7528\u5F8C\u65B9\u30B3\u30D4\u30FC\u5206\u5272"
---

## 問題

長さ $N$ の列 $A$ を、左から順に次の操作で復元する。列全体を復元する費用の最小値を求める。

- **文字を書く**：位置 $i$ の値を1個書く。費用は $c_i$。
- **後方コピー**：現在位置 $i$ に、先に現れた位置 $j<i$ から $\ell$ 個コピーする。コピー方式ごとに距離 $i-j$ と長さ $\ell$ の許容範囲があり、費用は $b+s\ell$。元区間と先区間の重なりを許すかも方式ごとに指定する。

重なりを許した場合は、範囲を左から1個ずつコピーする。例えば先頭に `a` を書いた後、距離1で3個コピーすると `aaaa` を作れる。費用は負でもよい。どの操作も進むため、負費用があっても答えは有限。

これはトークン費用を固定した列分割の最適化であり、ビット列の生成や費用の推定は行わない。最長一致を貪欲に選ぶ通常のLZ分解は [LZFactorization](https://28q.github.io/eezCPLibrary/daily/string/LZFactorization.hpp.html) を使う。

## API

`S = eez::fast::MinCostBackcopyParse` とする。

| 呼び出し・型 | 意味 |
| --- | --- |
| `S::solve(sequence, literal_costs, tiers)` | 最小費用と操作列を返す。方式を省略すると1個ずつ書く。 |
| `S::Tier{min_distance,max_distance,min_length,max_length,base,per_symbol,allow_overlap}` | 両範囲は両端を含み、距離・長さとも1以上。費用は `base + length × per_symbol`。重なりは既定で許す。 |
| `result.cost` | 最小費用。符号付き128ビット整数。 |
| `result.tokens` | 順番に `Token{start,length,source,tier}`。すべて0始まり。1個書く操作は `length=1, source=tier=-1`。コピー元は条件を満たすものの1つ。 |

列は `std::string_view`（バイト単位）または `std::span<const std::int64_t>`。文字を書く費用は列と同じ長さの `std::span<const std::int64_t>`、コピー方式は `std::span<const S::Tier>`。各費用の入力は `int64_t`。

最後に `S::Options` を渡し、`restore=false` で操作列を省略できる。長さ・距離の範囲や費用列の長さが不正なら `std::invalid_argument`。C++20 と、128ビット整数を扱える GCC/Clang が必要。列長・方式数は `INT_MAX` 未満。各方式について、幾何的に可能な開始位置数の合計は既定で800万まで。超えたら `std::length_error` を投げる。`max_tier_starts` で変更可。これはバイト数の上限ではない。

## 計算量と仕組み

幾何的に使える方式の個数を $T$、そのうち距離候補が16個以下のものを $T_s$、残りを $T_b$ とする。入力の検査（列長と指定された方式数に線形）を除いた時間は、方式がなければ $O(N)$、狭い方式だけなら $O(NT_s)$、広い方式があれば $O(N\log N+NT_b\log N+NT_s)$。距離候補が少ない方式だけなら、接尾辞配列を構築しない。追加領域は $O(N+NT)$。全方式が狭い場合は接尾辞配列の領域が不要。広い方式がある場合、既存の `SuffixIndex` の LCP 補助表 $O((N/64)\log(N/64))$ が別途必要（ブロック数が2以上の場合）。

1. **コピーできる最大長**：距離範囲内から最大長を求める。距離候補が狭い場合は一定距離を保った一致長を後ろから数える。広い場合は接尾辞配列上で所定長以上一致する順位区間を取り、距離範囲に入る最も古い位置を区間最小値で探す。重なりを禁止する場合、最も古い位置で重なるなら他の候補でも重なる。
2. **右端の単調性**：開始位置を1つ進めても、元位置も1つ進めれば同じ距離のまま一致の末尾を引き継げる。結果の右端は後退しない。成功した試行は右端を進め、失敗は各開始位置で高々1回。
3. **最小費用**：開始位置 $i$ から終了位置 $r$ へのコピーの費用は、開始側の $dp[i]+b-si$ と終了側の $sr$ に分離できる。開始位置ごとの有効な終了位置も単調なので、方式ごとに単調キューで開始側の最小値を保つ。全ての長さを試す必要はない。

## 使用例

~~~cpp
#include "fast/string/MinCostBackcopyParse.hpp"
#include <cassert>
int main() {
    using S = eez::fast::MinCostBackcopyParse;
    std::vector<std::int64_t> literal(4,3);
    std::vector<S::Tier> copies{ {1,1,2,3,2,0,true} };
    auto r=S::solve("aaaa", literal, copies);
    assert(r.cost==5 && r.tokens.size()==2);
    assert(r.tokens[1].source==0 && r.tokens[1].length==3);
}
~~~

## 実測

範囲内の元位置を全探索してコピー可能長を求め、その長さまで全候補を試す独立の64ビットDPと比較した。接尾辞配列の構築を含め、復元なし、GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、交互5回の中央値。`benchmarks/min_cost_backcopy_parse.cpp` で再現できる。

| 入力長・記号数・距離 | 全探索DP | 本実装 |
| --- | ---: | ---: |
| 7,500・4記号・1〜7,500、重なり不可 | 331 ms | 2.88 ms |
| 12,000・4記号・1〜12,000、重なり可 | 853 ms | 5.16 ms |
| 12,000・単一記号・1〜12,000、重なり不可 | 52.6 ms | 6.53 ms |
| 12,000・4記号・8〜14、重なり不可 | 0.650 ms | 0.528 ms |
| 12,000・4記号・8固定、重なり不可 | 0.117 ms | 0.124 ms |

元位置がごく少なく、長さも短い場合は、全探索との差は小さく、上表のように増速しないこともある。
