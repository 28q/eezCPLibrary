---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/OfflineDistinctCount.hpp
    title: "\u9759\u7684\u533A\u9593\u306E\u7570\u306A\u308B\u5024\u306E\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_distinct_substring_ranges.cpp
    title: benchmarks/offline_distinct_substring_ranges.cpp
  - icon: ':warning:'
    path: tests/offline_distinct_substring_ranges.cpp
    title: tests/offline_distinct_substring_ranges.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/OfflineDistinctSubstringRanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/OfflineDistinctSubstringRanges.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/string/OfflineDistinctSubstringRanges.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/string/OfflineDistinctSubstringRanges.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/string/OfflineDistinctSubstringRanges.hpp\n\
    #pragma once\n#include \"../../daily/data-structure/OfflineDistinctCount.hpp\"\
    \n#include \"../../daily/string/SuffixIndex.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <bit>\n#include <concepts>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string_view>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Distinct nonempty substrings (or contiguous subarrays)\
    \ inside each of\n// several positional windows, with an optional common length\
    \ band.\nstruct OfflineDistinctSubstringRanges {\n    using Count=std::int64_t;\n\
    \    using Wide=__int128_t;\n    struct Query { int l,r; };\n    struct Result\
    \ { Count count=0; Wide total_length=0; bool operator==(const Result&) const =\
    \ default; };\n    struct Options {\n        int min_length=1,max_length=std::numeric_limits<int>::max();\n\
    \        bool sum_lengths=true;\n        std::uint64_t max_states=4'000'000;\n\
    \    };\n\nprivate:\n    struct Request { int l,r,id; };\n    struct Symbols {\
    \ std::vector<int> ids;int count=0; };\n\n    template<bool Dense> class Sam {\n\
    \        using Next=std::conditional_t<Dense,std::array<int,26>,std::map<int,int>>;\n\
    \        struct Node { Next edges{}; int len=0,link=-1; };\n        std::vector<Node>\
    \ t;\n        int last=0;\n        int get(int p,int c) const {\n            if\
    \ constexpr(Dense)return t[p].edges[c];\n            else{\n                auto\
    \ it=t[p].edges.find(c);\n                return it==t[p].edges.end()?0:it->second;\n\
    \            }\n        }\n        void set(int p,int c,int v){\n            if\
    \ constexpr(Dense)t[p].edges[c]=v;\n            else t[p].edges.insert_or_assign(c,v);\n\
    \        }\n    public:\n        Sam(int n,std::uint64_t budget){\n          \
    \  std::uint64_t reserve=2*std::uint64_t(n)+1;\n            if(reserve>budget)throw\
    \ std::length_error(\"distinct substring automaton state budget exceeded\");\n\
    \            t.reserve(reserve);t.emplace_back();\n        }\n        void clear(){t.resize(1);t[0]=Node{};last=0;}\n\
    \        int size() const {return int(t.size());}\n        int len(int p) const\
    \ {return t[p].len;}\n        int link(int p) const {return t[p].link;}\n    \
    \    int add(int c){\n            int cur=int(t.size());t.emplace_back();t[cur].len=t[last].len+1;\n\
    \            int p=last;\n            while(p>=0 && !get(p,c)){set(p,c,cur);p=t[p].link;}\n\
    \            if(p<0)t[cur].link=0;\n            else{\n                int q=get(p,c);\n\
    \                if(t[p].len+1==t[q].len)t[cur].link=q;\n                else{\n\
    \                    int clone=int(t.size());t.push_back(t[q]);t[clone].len=t[p].len+1;\n\
    \                    while(p>=0 && get(p,c)==q){set(p,c,clone);p=t[p].link;}\n\
    \                    t[q].link=t[cur].link=clone;\n                }\n       \
    \     }\n            return last=cur;\n        }\n    };\n\n    template<bool\
    \ Lengths> class Fenwick {\n        struct Event { std::array<Wide,Lengths?4:2>\
    \ moment{}; };\n        std::vector<Event> tree;\n        static Wide tri(Wide\
    \ t){return t*(t-1)/2;}\n        void ev(int x,int end,int delta){\n         \
    \   Event d;\n            d.moment[0]=delta;d.moment[1]=Wide(delta)*x;\n     \
    \       if constexpr(Lengths){\n                d.moment[2]=Wide(delta)*(end+1);\n\
    \                d.moment[3]=Wide(delta)*(Wide(end+1)*x-tri(x));\n           \
    \ }\n            for(std::size_t i=std::size_t(x)+1;i<tree.size();i+=i&-i)\n \
    \               for(std::size_t k=0;k<d.moment.size();++k)tree[i].moment[k]+=d.moment[k];\n\
    \        }\n    public:\n        explicit Fenwick(int n):tree(std::size_t(n)+2){}\n\
    \        void add(int l,int r,int end,int delta){ev(l,end,delta);ev(r,end,-delta);}\n\
    \        Result prefix(int t) const {\n            Event p;\n            for(int\
    \ i=t;i;i&=i-1)\n                for(std::size_t k=0;k<p.moment.size();++k)p.moment[k]+=tree[i].moment[k];\n\
    \            Wide count=p.moment[0]*t-p.moment[1],len=0;\n            if constexpr(Lengths)len=-p.moment[0]*tri(t)+p.moment[2]*t-p.moment[3];\n\
    \            return {Count(count),len};\n        }\n    };\n\n    template<bool\
    \ Dense>\n    static void grouped(const std::vector<int>& a,std::vector<Request>&\
    \ q,bool reverse,\n                        const Options& o,std::vector<Result>&\
    \ out) {\n        const int n=int(a.size());int nmax=0;\n        for(auto& z:q){\n\
    \            if(reverse){int l=z.l;z.l=n-z.r;z.r=n-l;}\n            nmax=std::max(nmax,z.r-z.l);\n\
    \        }\n        std::sort(q.begin(),q.end(),[](Request x,Request y){return\
    \ x.l!=y.l?x.l<y.l:x.r<y.r;});\n        Sam<Dense> sam(nmax,o.max_states);\n \
    \       int l=-1,end=0;Result score;\n        for(auto z:q){\n            if(z.l!=l){sam.clear();l=end=z.l;score={};}\n\
    \            while(end<z.r){\n                int r=end++;int v=sam.add(a[reverse?n-1-r:r]);\n\
    \                int low=std::max(o.min_length,sam.len(sam.link(v))+1);\n    \
    \            int high=std::min(o.max_length,sam.len(v));\n                if(low<=high){\n\
    \                    score.count+=high-low+1;\n                    if(o.sum_lengths)score.total_length+=(Wide(low)+high)*(high-low+1)/2;\n\
    \                }\n            }\n            out[z.id]=score;\n        }\n \
    \   }\n    static void one_length(const std::vector<int>& a,const std::vector<Request>&\
    \ q,\n                           const Options& o,std::vector<Result>& out) {\n\
    \        const int n=int(a.size()),k=o.min_length;\n        std::vector<int> keys;\n\
    \        if(k==1)keys=a;\n        else{\n            const eez::daily::SuffixIndex\
    \ suffix(std::span<const int>{a});\n            auto order=suffix.suffix_array(),lcp=suffix.adjacent_lcp();\n\
    \            keys.resize(n-k+1);\n            int c=0;\n            for(int i=0;i<n;++i){\n\
    \                if(i && lcp[i-1]<k)++c;\n                if(order[i]<=n-k)keys[order[i]]=c;\n\
    \            }\n        }\n        std::vector<std::pair<std::size_t,std::size_t>>\
    \ windows;windows.reserve(q.size());\n        for(auto z:q)windows.emplace_back(z.l,z.r-k+1);\n\
    \        auto result=eez::daily::offline_distinct_count(keys,windows);\n     \
    \   for(std::size_t i=0;i<q.size();++i)\n            out[q[i].id]={Count(result[i]),o.sum_lengths?Wide(result[i])*k:0};\n\
    \    }\n    template<bool Dense,bool Lengths>\n    static void batched(const std::vector<int>&\
    \ a,const std::vector<Request>& q,\n                        const Options& o,std::vector<Result>&\
    \ out) {\n        const int n=int(a.size());\n        std::vector<int> terminal(n),len,link;\n\
    \        {\n            Sam<Dense> sam(n,o.max_states);\n            for(int i=0;i<n;++i)terminal[i]=sam.add(a[i]);\n\
    \            len.resize(sam.size());link.resize(sam.size());\n            for(int\
    \ i=0;i<sam.size();++i){len[i]=sam.len(i);link[i]=sam.link(i);}\n        }\n \
    \       const int m=int(len.size());\n        std::vector<int> ord{0},heavy(m,-1);\n\
    \        ord.reserve(m);\n        {\n            std::vector<int> first(m,-1),next(m,-1),size(m,1);\n\
    \            for(int i=1;i<m;++i){next[i]=first[link[i]];first[link[i]]=i;}\n\
    \            for(int i=0;i<m;++i)for(int v=first[ord[i]];v>=0;v=next[v])ord.push_back(v);\n\
    \            for(int i=m;i--;){\n                int v=ord[i];\n             \
    \   for(int c=first[v];c>=0;c=next[c]){\n                    size[v]+=size[c];\n\
    \                    if(heavy[v]<0 || size[c]>size[heavy[v]])heavy[v]=c;\n   \
    \             }\n            }\n        }\n        struct Color { int l,r,end;\
    \ };\n        struct Chain { int start,used; };\n        std::vector<Chain> chains;\n\
    \        std::vector<Color> data(m);\n        std::vector<int> flat,pos(m),chain_id(m);\n\
    \        flat.reserve(m);\n        for(int v:ord){\n            if(v && heavy[link[v]]==v)continue;\n\
    \            int start=int(flat.size()),id=int(chains.size());\n            for(;v>=0;v=heavy[v]){chain_id[v]=id;pos[v]=int(flat.size());flat.push_back(v);}\n\
    \            chains.push_back({start,1});\n            data[start]={start,int(flat.size()),-1};\n\
    \        }\n        std::vector<int> queries(n+1,-1),next(q.size(),-1);\n    \
    \    for(int i=0;i<int(q.size());++i){next[i]=queries[q[i].r];queries[q[i].r]=i;}\n\
    \        Fenwick<Lengths> bit(n);\n        auto update=[&](int end,int low,int\
    \ high,int delta){\n            low=std::max(low,o.min_length);high=std::min(high,o.max_length);\n\
    \            if(low<=high)bit.add(end-high+1,end-low+2,end,delta);\n        };\n\
    \        for(int r=0;r<n;++r){\n            for(int v=terminal[r];v>=0;){\n  \
    \              auto& c=chains[chain_id[v]];\n                const int stop=pos[v]+1,head=c.start;\n\
    \                while(c.used){\n                    auto& b=data[head+c.used-1];\n\
    \                    if(b.l>=stop)break;\n                    int end=std::min(b.r,stop);\n\
    \                    if(b.end>=0){\n                        int x=flat[b.l],y=flat[end-1];\n\
    \                        update(b.end,link[x]>=0?len[link[x]]+1:1,len[y],-1);\n\
    \                    }\n                    if(end==b.r)--c.used;\n          \
    \          else {b.l=end;break;}\n                }\n                data[head+c.used++]={head,stop,r};\n\
    \                v=link[flat[head]];\n            }\n            update(r,1,r+1,1);\n\
    \            if(queries[r+1]>=0){\n                auto hi=bit.prefix(r+1);\n\
    \                for(int i=queries[r+1];i>=0;i=next[i]){\n                   \
    \ auto lo=bit.prefix(q[i].l);\n                    out[q[i].id]={hi.count-lo.count,hi.total_length-lo.total_length};\n\
    \                }\n            }\n        }\n    }\n\n    template<class F> static\
    \ std::vector<Result> run(std::size_t size,std::span<const Query> q,\n       \
    \                                                const Options& o,F encode){\n\
    \        constexpr auto max=std::size_t(std::numeric_limits<int>::max());\n  \
    \      if(size>=max/2 || q.size()>=max)throw std::length_error(\"distinct substring\
    \ index too large\");\n        if(o.min_length<1 || o.max_length<o.min_length)throw\
    \ std::invalid_argument(\"invalid substring length band\");\n        std::vector<Result>\
    \ out(q.size());\n        std::vector<Request> active;\n        int lo=int(size),hi=0;\n\
    \        for(int i=0;i<int(q.size());++i){\n            auto x=q[i];\n       \
    \     if(x.l<0 || x.r<x.l || x.r>int(size))throw std::out_of_range(\"distinct\
    \ substring window\");\n            if(x.r-x.l<o.min_length)continue;\n      \
    \      active.push_back({x.l,x.r,i});lo=std::min(lo,x.l);hi=std::max(hi,x.r);\n\
    \        }\n        if(active.empty())return out;\n        const int n=hi-lo;\n\
    \        for(auto& x:active){x.l-=lo;x.r-=lo;}\n        auto [symbols,alphabet]=encode(lo,hi);\n\
    \        std::uint64_t left=0,right=0;\n        {\n            std::vector<int>\
    \ mx(n+1),mn(n+1);std::iota(mn.begin(),mn.end(),0);\n            for(auto x:active){mx[x.l]=std::max(mx[x.l],x.r-x.l);mn[x.r]=std::min(mn[x.r],x.l);}\n\
    \            for(int i=0;i<=n;++i){left+=mx[i];right+=i-mn[i];}\n        }\n \
    \       if(std::min(left,right)<=std::uint64_t(n)*(4+std::bit_width(unsigned(n)))){\n\
    \            if(alphabet<=26)grouped<true>(symbols,active,right<left,o,out);\n\
    \            else grouped<false>(symbols,active,right<left,o,out);\n        }else\
    \ if(o.min_length==o.max_length)one_length(symbols,active,o,out);\n        else\
    \ if(alphabet<=26){\n            if(o.sum_lengths)batched<true,true>(symbols,active,o,out);\n\
    \            else batched<true,false>(symbols,active,o,out);\n        }else{\n\
    \            if(o.sum_lengths)batched<false,true>(symbols,active,o,out);\n   \
    \         else batched<false,false>(symbols,active,o,out);\n        }\n      \
    \  return out;\n    }\n\npublic:\n    static std::vector<Result> solve(std::string_view\
    \ s,std::span<const Query> q,Options o){\n        return run(s.size(),q,o,[&](int\
    \ l,int r){\n            Symbols x;x.ids.resize(r-l);\n            std::array<int,256>\
    \ rank;rank.fill(-1);\n            for(int i=l;i<r;++i){\n                int&\
    \ c=rank[static_cast<unsigned char>(s[i])];if(c<0)c=x.count++;\n             \
    \   x.ids[i-l]=c;\n            }\n            return x;\n        });\n    }\n\
    \    static std::vector<Result> solve(std::string_view s,std::span<const Query>\
    \ q){\n        return solve(s,q,Options{});\n    }\n    template<std::integral\
    \ T,std::size_t Extent>\n        requires (sizeof(T)<=sizeof(std::uint64_t))\n\
    \    static std::vector<Result> solve(std::span<T,Extent> a,std::span<const Query>\
    \ q,Options o) {\n        return run(a.size(),q,o,[&](int l,int r){\n        \
    \    Symbols x; x.ids.resize(r-l);\n            const auto [lo,hi]=std::minmax_element(a.begin()+l,a.begin()+r);\n\
    \            const Wide spread=Wide(*hi)-*lo;\n            if(spread<Wide(r-l)*2){\n\
    \                std::vector<int> rank(std::size_t(spread)+1,-1);\n          \
    \      for(int i=l;i<r;++i){\n                    int& c=rank[std::size_t(Wide(a[i])-*lo)];if(c<0)c=x.count++;\n\
    \                    x.ids[i-l]=c;\n                }\n            }else{\n  \
    \              std::vector<int> order(r-l);std::iota(order.begin(),order.end(),l);\n\
    \                std::sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});\n\
    \                for(int i=0;i<r-l;++i){\n                    if(!i || a[order[i]]!=a[order[i-1]])++x.count;\n\
    \                    x.ids[order[i]-l]=x.count-1;\n                }\n       \
    \     }\n            return x;\n        });\n    }\n    template<std::integral\
    \ T,std::size_t Extent>\n        requires (sizeof(T)<=sizeof(std::uint64_t))\n\
    \    static std::vector<Result> solve(std::span<T,Extent> a,std::span<const Query>\
    \ q) {\n        return solve(a,q,Options{});\n    }\n};\n} // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/OfflineDistinctCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: fast/string/OfflineDistinctSubstringRanges.hpp
  requiredBy:
  - benchmarks/offline_distinct_substring_ranges.cpp
  - tests/offline_distinct_substring_ranges.cpp
  timestamp: '2026-12-22 13:29:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/string/OfflineDistinctSubstringRanges.hpp
layout: document
title: "\u5404\u4F4D\u7F6E\u533A\u9593\u306B\u73FE\u308C\u308B\u7570\u306A\u308B\u90E8\
  \u5206\u6587\u5B57\u5217\u306E\u500B\u6570\u3068\u9577\u3055\u306E\u548C"
---

## 問題

長さ $N$ の列 $A$ と位置区間 $[l,r)$ のクエリが与えられる。各クエリで、区間内に現れる異なる空でない連続部分列を数える。同じ値の並びが複数の位置に現れても1種類と数え、その長さも1回だけ和に加える。全クエリに共通する長さの範囲を指定できる。

例えば $A=\texttt{aaba}$、区間 $[1,4)$ では、対象は `a, b, ab, ba, aba` の5種類。長さの総和は9、長さ2に限ると2種類で総和4。

## API

`S = eez::fast::OfflineDistinctSubstringRanges` とする。

| 呼び出し・型 | 意味 |
| --- | --- |
| `S::solve(a, queries)` | 各クエリの答えを入力順に返す。`a` は `std::string_view`（バイト単位）または64ビット以下の整数型の `std::span`。 |
| `Query{l,r}` | 0始まりの位置の半開区間。 |
| `Result::count` | 異なる連続部分列の個数（`int64_t`）。 |
| `Result::total_length` | その長さの総和（符号付き128ビット）。 |
| `Options{min_length,max_length,sum_lengths,max_states}` | 共通の長さ範囲（両端を含む）、長さの和の有無、接尾辞オートマトンの確保状態数の上限。追加の最後の引数で渡す。 |

既定では長さ1以上、長さの和も求める。`sum_lengths=false` なら `total_length=0`。位置の範囲違反や逆順は `std::out_of_range`、不正な長さ範囲は `std::invalid_argument`。空区間や最短長より短い区間の答えは0。

列長は `INT_MAX/2` 未満、クエリ数は `INT_MAX` 未満。接尾辞オートマトン1つにつき、処理長 $n$ に対する最大状態数の見積もり $2n+1$ が既定400万を超えるなら `std::length_error`。C++20 と128ビット整数に対応する GCC/Clang 向け。

列全体だけの順位・選択には [DistinctSubstringIndex](https://28q.github.io/eezCPLibrary/daily/string/DistinctSubstringIndex.hpp.html)、記号単位の異なる値の個数には [OfflineDistinctCount](https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDistinctCount.hpp.html) を使える。

## 方式と計算量

有効なクエリがなければ、全クエリの検査だけで終了する。以下の索引を使う2方式は $N\ge2$ のときの計算量。長さ1の列では端点共有の方式が選ばれ、クエリの整列費用は残る。

- **広い区間が多数**：接尾辞オートマトンで、同じ位置に終わる連続部分列のグループを作る。各種類を「いままでで最後に現れた開始位置」に1回だけ計上すると、右端 $r$ まで処理した時点で、開始位置 $l$ 以降の集計がクエリの答えになる。最新位置の変更は suffix link 木の経路更新なので、重軽分解と Fenwick 木で更新する。時間 $O(N\log^2 N+Q\log N)$、領域 $O(N+Q)$。
- **短い区間・端点を共有するクエリが多い**：同じ左端（または右端）のクエリをまとめ、接尾辞オートマトンを必要な長さまで1回だけ延長する。まとめて処理する長さの総和を $M$ として、時間 $O(M\log(\sigma+1)+Q\log(Q+1))$、領域 $O(N+Q)$。左右のうち $M$ が少ない方を選ぶ。$\sigma$ は記号の種類数。
- **長さを1種類だけ指定し、広い区間が多数**：同じ長さの部分文字列を接尾辞配列の LCP でグループ化し、各位置区間で異なるグループの個数を求める。時間 $O((N+Q)\log N)$。長さ1では接尾辞配列が不要。長さ2以上ではさらに `SuffixIndex` の LCP 補助表が必要（64要素ごとのブロックについての疎テーブル）。

整数列の記号圧縮には別途最大 $O(N\log N)$ 時間。記号が26種類以下のときは、オートマトンの遷移で固定配列を使う。

## 使用例

~~~cpp
#include "fast/string/OfflineDistinctSubstringRanges.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OfflineDistinctSubstringRanges;
    std::vector<S::Query> q{ {1,4}, {2,2} };
    auto ans=S::solve("aaba",q);
    assert(ans[0].count==5 && ans[0].total_length==9);
    assert(ans[1].count==0);
    auto only_two=S::solve("aaba",q,{2,2});
    assert(only_two[0].count==2 && only_two[0].total_length==4);
}
~~~

[How Many Substrings?（HackerRank）](https://www.hackerrank.com/challenges/how-many-substrings/problem) の両端を含む入力は、右端に1を足して渡す。同問題のサンプルをローカルで照合した。

## 実測

`benchmarks/offline_distinct_substring_ranges.cpp` で、左右いずれかの端点を共有するクエリをまとめ、必要な長さだけ接尾辞オートマトンを延長する独立実装と比較した。個数と長さの和の両方を照合。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、前処理込み、交互5回の中央値。

| 入力 | 端点ごとの比較実装 | 本実装 |
| --- | ---: | ---: |
| 24,000要素・26種類・広いクエリ2,800件 | 704 ms | 15.2 ms |
| 24,000要素・4種類・長さ3〜1,200・広いクエリ2,800件 | 1,154 ms | 24.2 ms |
| 24,000要素・長さ7のみ・広いクエリ2,800件 | 989 ms | 7.85 ms |
| 24,000要素・クエリ幅12以下 | 0.635 ms | 0.671 ms |
| 60,000要素・左端が共通のクエリ35,000件 | 8.85 ms | 13.0 ms |

端点を共有しやすい入力では専用のまとめ処理が有利。本実装も自動でその方式を選ぶが、準備の違いで比較実装より遅い場合がある。`--stress` の合成入力では、$N=Q=200,000$ の英小文字乱数が約425 ms、周期3が約168 ms、最大RSSは約42 MiB。公式ジャッジに提出した結果ではない。
