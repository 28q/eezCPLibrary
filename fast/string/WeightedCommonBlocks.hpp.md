---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/weighted_common_blocks.cpp
    title: benchmarks/weighted_common_blocks.cpp
  - icon: ':warning:'
    path: tests/weighted_common_blocks.cpp
    title: tests/weighted_common_blocks.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/WeightedCommonBlocks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/WeightedCommonBlocks.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/string/WeightedCommonBlocks.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/string/WeightedCommonBlocks.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/string/WeightedCommonBlocks.hpp\n\
    #pragma once\n#include <algorithm>\n#include <cstdint>\n#include <deque>\n#include\
    \ <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Select ordered, nonoverlapping equal substrings (length k..u) in two\
    \ sequences.\n// Score = sum of selected site weights on BOTH axes + a signed\
    \ bonus per block.\nstruct WeightedCommonBlocks {\n    using I64=std::int64_t;\n\
    \    using Wide=__int128_t;\n    using Seq=std::span<const I64>;\n    enum class\
    \ Method { automatic, sparse, dense, trivial };\n    struct Options {\n      \
    \  Method method=Method::automatic;\n        bool restore=true;\n        std::uint64_t\
    \ max_sparse_matches=3'000'000, max_dense_cells=32'000'000;\n    };\n    struct\
    \ Block { int row, col, length; };\n    struct Result { Wide score=0; std::vector<Block>\
    \ blocks; Method method=Method::trivial; };\n\nprivate:\n    static bool possible(std::size_t\
    \ n,std::size_t m,int k,int u,Options opt) {\n        if(k<1 || u<k || (opt.method!=Method::automatic\
    \ && opt.method!=Method::sparse && opt.method!=Method::dense))\n            throw\
    \ std::invalid_argument(\"invalid common-block bounds or method\");\n        constexpr\
    \ auto limit=std::size_t(std::numeric_limits<int>::max());\n        if(n>=limit\
    \ || m>=limit || n+m>=limit) throw std::length_error(\"common-block sequences\
    \ too long\");\n        return std::size_t(k)<=std::min(n,m);\n    }\n    static\
    \ std::vector<I64> byte_symbols(std::string_view s) {\n        std::vector<I64>\
    \ out; out.reserve(s.size());\n        for(unsigned char c:s) out.push_back(c);\n\
    \        return out;\n    }\n    // Exact K-window classes, no hashes. Pair two\
    \ equal-length ranked prefixes;\n    // the last doubling may overlap to cover\
    \ exactly k positions.\n    static std::vector<int> window_ids(Seq a,Seq b,int\
    \ k) {\n        int n=int(a.size()), z=n+int(b.size());\n        std::vector<int>\
    \ perm(z), rank(z), tmp(z), nr(z), count(std::size_t(z)+1);\n        std::iota(perm.begin(),perm.end(),0);\n\
    \        auto symbol=[&](int i){return i<n?a[i]:b[i-n];};\n        std::sort(perm.begin(),perm.end(),[&](int\
    \ i,int j){return symbol(i)<symbol(j);});\n        int classes=0;\n        for(int\
    \ i=0;i<z;++i) {\n            if(!i || symbol(perm[i])!=symbol(perm[i-1])) ++classes;\n\
    \            rank[perm[i]]=classes;\n        }\n        for(int len=1;len<k &&\
    \ classes<z;) {\n            int shift=std::min(len,k-len);\n            auto\
    \ second=[&](int i){return i<z-shift ? rank[i+shift]:0;};\n            auto sort_key=[&](const\
    \ std::vector<int>& in,std::vector<int>& out,auto key){\n                std::fill_n(count.begin(),std::size_t(classes)+1,0);\n\
    \                for(int i:in) ++count[key(i)];\n                int sum=0;\n\
    \                for(int c=0;c<=classes;++c){int v=count[c];count[c]=sum;sum+=v;}\n\
    \                for(int i:in) out[count[key(i)]++]=i;\n            };\n     \
    \       sort_key(perm,tmp,second);\n            sort_key(tmp,perm,[&](int i){return\
    \ rank[i];});\n            classes=0;\n            for(int j=0;j<z;++j){\n   \
    \             int i=perm[j];\n                if(!j || rank[i]!=rank[perm[j-1]]\
    \ || second(i)!=second(perm[j-1])) ++classes;\n                nr[i]=classes;\n\
    \            }\n            rank.swap(nr); len+=shift;\n        }\n        return\
    \ rank;\n    }\n    template<class T> static std::vector<T> prefix(Seq a) {\n\
    \        std::vector<T> p(a.size()+1);\n        for(std::size_t i=0;i<a.size();++i)\
    \ p[i+1]=p[i]+a[i];\n        return p;\n    }\n    template<class T> static Result\
    \ dense(Seq a,Seq b,Seq wa,Seq wb,int k,int u,I64 bonus,bool restore) {\n    \
    \    int n=int(a.size()),m=int(b.size()), pitch=m+1;\n        auto pa=prefix<T>(wa),pb=prefix<T>(wb);\n\
    \        // K-back DP rows are needed at proposed block starts. Store signed moves\n\
    \        // separately only for traceback (>0=take length, 0=up, -1=left).\n \
    \       std::vector<T> history(std::size_t(k+1)*pitch);\n        std::vector<int>\
    \ move(restore?(std::size_t(n)+1)*pitch:0);\n        std::vector<std::deque<std::pair<T,int>>>\
    \ diagonals(pitch);\n        std::vector<int> run(pitch);\n        for(int i=1;i<=n;++i){\n\
    \            int row=i%(k+1);\n            auto cur=history.data()+std::size_t(row)*pitch;\n\
    \            auto prev=history.data()+std::size_t(row?row-1:k)*pitch;\n      \
    \      auto base=history.data()+std::size_t(row==k?0:row+1)*pitch;\n         \
    \   int d=pitch-i%pitch, previous_run=0;\n            int* moves=restore?move.data()+std::size_t(i)*pitch:nullptr;\n\
    \            for(int j=1;j<=m;++j){\n                if(++d>=pitch) d-=pitch;\n\
    \                T v=prev[j]; int step=0;\n                if(cur[j-1]>v){v=cur[j-1];step=-1;}\n\
    \                int before=run[j];\n                run[j]=a[i-1]==b[j-1]?previous_run+1:0;\n\
    \                previous_run=before;\n                if(run[j]>=k){\n      \
    \              auto& q=diagonals[d];\n                    if(run[j]==k)q.clear();\n\
    \                    while(!q.empty() && q.front().second<i-u) q.pop_front();\n\
    \                    T candidate=base[j-k]-pa[i-k]-pb[j-k]+T(bonus);\n       \
    \             while(!q.empty() && q.back().first<=candidate) q.pop_back();\n \
    \                   q.emplace_back(candidate,i-k);\n                    T take=q.front().first+pa[i]+pb[j];\n\
    \                    if(take>v){v=take; step=i-q.front().second;}\n          \
    \      }\n                cur[j]=v;\n                if(moves)moves[j]=step;\n\
    \            }\n        }\n        Result out{history[std::size_t(n%(k+1))*pitch+m],{},Method::dense};\n\
    \        if(restore){\n            for(int i=n,j=m;i && j;){\n               \
    \ int step=move[std::size_t(i)*pitch+j];\n                if(step==0) --i;\n \
    \               else if(step<0) --j;\n                else {i-=step;j-=step;out.blocks.push_back({i,j,step});}\n\
    \            }\n            std::reverse(out.blocks.begin(),out.blocks.end());\n\
    \        }\n        return out;\n    }\n    template<class T> static Result sparse(Seq\
    \ wa,Seq wb,int k,int u,I64 bonus,bool restore,\n             const std::vector<int>&\
    \ id,const std::vector<int>& offset,const std::vector<int>& positions,\n     \
    \        std::size_t h) {\n        int n=int(wa.size()),m=int(wb.size());\n  \
    \      auto pa=prefix<T>(wa),pb=prefix<T>(wb);\n        struct Node {T key,value;\
    \ int row,col,back,next;};\n        struct Link {int start,parent;};\n       \
    \ struct Diag {int last=-2,front=-1,back=-1;};\n        std::vector<Node> nodes;\
    \ nodes.reserve(h);\n        std::vector<Link> links; if(restore)links.reserve(h);\n\
    \        std::vector<Diag> diag(n+m);\n        std::vector<int> bit(std::size_t(m)+1,-1),rows(n-k+2);\n\
    \        auto better=[&](int p,int q){\n            if(p<0) return q;\n      \
    \      if(q<0) return p;\n            return nodes[p].value>=nodes[q].value?p:q;\n\
    \        };\n        auto query=[&](int j){int ret=-1;for(;j;j&=j-1)ret=better(ret,bit[j]);return\
    \ ret;};\n        auto add=[&](int i){\n            if(nodes[i].value<=0) return;\n\
    \            for(std::size_t j=std::size_t(nodes[i].col+k);j<bit.size();j+=j&-j)\n\
    \                bit[j]=better(bit[j],i);\n        };\n        int end=-1;\n \
    \       for(int i=0;i<=n-k;++i){\n            if(i>=k) for(int z=rows[i-k];z<rows[i-k+1];++z)\
    \ add(z);\n            for(int pos=offset[id[i]];pos<offset[id[i]+1];++pos){\n\
    \                int j=positions[pos],p=query(j),here=int(nodes.size());\n   \
    \             T key=(p<0?T(0):nodes[p].value)-pa[i]-pb[j]+T(bonus);\n        \
    \        auto& d=diag[n-i-1+j];\n                if(d.last!=i-1) d.front=d.back=-1;\n\
    \                d.last=i;\n                while(d.back>=0 && nodes[d.back].key<=key)\
    \ d.back=nodes[d.back].back;\n                if(d.back<0) d.front=here; else\
    \ nodes[d.back].next=here;\n                nodes.push_back({key,0,i,j,d.back,-1});d.back=here;\n\
    \                while(nodes[d.front].row<i-(u-k)){\n                    d.front=nodes[d.front].next;nodes[d.front].back=-1;\n\
    \                }\n                nodes[here].value=nodes[d.front].key+pa[i+k]+pb[j+k];\n\
    \                if(restore)links.push_back({d.front,p});\n                if(nodes[here].value>0)end=better(end,here);\n\
    \            }\n            rows[i+1]=int(nodes.size());\n        }\n        Result\
    \ out{end<0?0:Wide(nodes[end].value),{},Method::sparse};\n        if(restore)\
    \ {\n            while(end>=0){\n                int source=links[end].start;\n\
    \                const auto& s=nodes[source];\n                out.blocks.push_back({s.row,s.col,nodes[end].row-s.row+k});\n\
    \                end=links[source].parent;\n            }\n            std::reverse(out.blocks.begin(),out.blocks.end());\n\
    \        }\n        return out;\n    }\n\npublic:\n    static Result solve(Seq\
    \ a,Seq b,Seq wa,Seq wb,int k,int u,I64 bonus,Options opt) {\n        if(wa.size()!=a.size()\
    \ || wb.size()!=b.size()) throw std::invalid_argument(\"weight lengths do not\
    \ match\");\n        if(!possible(a.size(),b.size(),k,u,opt))return {};\n    \
    \    constexpr auto imax=std::size_t(std::numeric_limits<int>::max());\n     \
    \   bool flip=a.size()<b.size();\n        if(flip){std::swap(a,b);std::swap(wa,wb);}\n\
    \        int n=int(a.size()),m=int(b.size());\n        u=std::min(u,m);\n    \
    \    auto ab=[](I64 x)->Wide{return x<0?-Wide(x):Wide(x);};\n        Wide bound=ab(bonus)*(m/k);\n\
    \        for(I64 x:wa)bound+=ab(x);\n        for(I64 x:wb)bound+=ab(x);\n    \
    \    bool narrow=bound<=Wide(std::numeric_limits<I64>::max())/4;\n        const\
    \ std::uint64_t grid=std::uint64_t(n)*m;\n        bool allow_dense=grid<=opt.max_dense_cells;\n\
    \        std::vector<int> id,off,positions;\n        std::uint64_t h=0;\n    \
    \    bool use_dense=opt.method==Method::dense || (opt.method==Method::automatic\
    \ && grid<=2048 && allow_dense);\n        if(!use_dense){\n            id=window_ids(a,b,k);\n\
    \            off.assign(std::size_t(*std::max_element(id.begin(),id.end()))+2,0);\n\
    \            for(int j=0;j<=m-k;++j)++off[id[n+j]+1];\n            std::partial_sum(off.begin(),off.end(),off.begin());\n\
    \            for(int i=0;i<=n-k;++i)h+=std::uint64_t(off[id[i]+1]-off[id[i]]);\n\
    \            if(!h)return {};\n            bool ok=h<=opt.max_sparse_matches &&\
    \ h<imax;\n            use_dense=opt.method==Method::automatic && allow_dense\
    \ && (!ok || h>grid/12);\n            if(!use_dense){\n                if(!ok)throw\
    \ std::length_error(\"too many equal windows for sparse common blocks\");\n  \
    \              auto next=off; positions.resize(m-k+1);\n                for(int\
    \ j=0;j<=m-k;++j)positions[next[id[n+j]]++]=j;\n            }\n        }\n   \
    \     Result out;\n        if(use_dense){\n            if(!allow_dense) throw\
    \ std::length_error(\"dense common-block grid exceeds limit\");\n            out=narrow?dense<I64>(a,b,wa,wb,k,u,bonus,opt.restore):dense<Wide>(a,b,wa,wb,k,u,bonus,opt.restore);\n\
    \        } else {\n            out=narrow?sparse<I64>(wa,wb,k,u,bonus,opt.restore,id,off,positions,h):\n\
    \                       sparse<Wide>(wa,wb,k,u,bonus,opt.restore,id,off,positions,h);\n\
    \        }\n        if(flip)for(auto& x:out.blocks) std::swap(x.row,x.col);\n\
    \        return out;\n    }\n    static Result solve(Seq a,Seq b,Seq wa,Seq wb,int\
    \ k,int u,I64 bonus=0) {\n        return solve(a,b,wa,wb,k,u,bonus,Options{});\n\
    \    }\n    static Result solve(std::string_view a,std::string_view b,Seq wa,Seq\
    \ wb,int k,int u,I64 bonus,Options opt) {\n        if(wa.size()!=a.size() || wb.size()!=b.size())\
    \ throw std::invalid_argument(\"weight lengths do not match\");\n        if(!possible(a.size(),b.size(),k,u,opt))return\
    \ {};\n        return solve(byte_symbols(a),byte_symbols(b),wa,wb,k,u,bonus,opt);\n\
    \    }\n    static Result solve(std::string_view a,std::string_view b,Seq wa,Seq\
    \ wb,int k,int u,I64 bonus=0) {\n        return solve(a,b,wa,wb,k,u,bonus,Options{});\n\
    \    }\n    // Unit reward per matched position, zero opening bonus. Returned\
    \ score is\n    // the largest total block length, not the number of blocks.\n\
    \    static Result longest(Seq a,Seq b,int k,int u,Options opt) {\n        if(!possible(a.size(),b.size(),k,u,opt))return\
    \ {};\n        return solve(a,b,std::vector<I64>(a.size(),1),std::vector<I64>(b.size(),0),k,u,0,opt);\n\
    \    }\n    static Result longest(Seq a,Seq b,int k,int u) { return longest(a,b,k,u,Options{});\
    \ }\n    static Result longest(std::string_view a,std::string_view b,int k,int\
    \ u,Options opt) {\n        if(!possible(a.size(),b.size(),k,u,opt))return {};\n\
    \        return longest(byte_symbols(a),byte_symbols(b),k,u,opt);\n    }\n   \
    \ static Result longest(std::string_view a,std::string_view b,int k,int u) {\n\
    \        return longest(a,b,k,u,Options{});\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/string/WeightedCommonBlocks.hpp
  requiredBy:
  - benchmarks/weighted_common_blocks.cpp
  - tests/weighted_common_blocks.cpp
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/string/WeightedCommonBlocks.hpp
layout: document
title: "\u9577\u3055\u5236\u9650\u3064\u304D\u5171\u901A\u30D6\u30ED\u30C3\u30AF\u90E8\
  \u5206\u5217\uFF08\u4F4D\u7F6E\u91CD\u307F\u30FB\u5FA9\u5143\uFF09"
---

## 問題

2列 $A,B$ が与えられる。両方の列で同じ順に現れる、長さ $K$ 以上 $U$ 以下の**一致する連続区間**をいくつか選び、得点を最大化する。区間同士はどちらの列でも重ならない。隣り合う区間を別のブロックとして選んでもよい。

$A[i,i+\ell)=B[j,j+\ell)$ を選ぶと、次の得点を得る。

$$
c+\sum_{t=0}^{\ell-1}(w_A[i+t]+w_B[j+t]).
$$

位置重みとブロック当たりの加点 $c$ は負でもよく、空解の得点は $0$。例えば `xabcyde` と `abcZZde` からは、長さ2〜3の共通ブロック `abc`・`de` をこの順で選べる。

## API

`S = eez::fast::WeightedCommonBlocks` とする。

| 呼び出し・結果 | 意味 |
| --- | --- |
| `S::longest(a,b,k,u)` | 選んだブロックの**長さの合計**を最大化。 |
| `S::solve(a,b,wa,wb,k,u,bonus=0)` | 指定した位置重みとブロック当たり加点で最大得点を計算。 |
| `result.score` | 最大得点（符号付き128ビット）。 |
| `result.blocks` | 選んだ順に `Block{row,col,length}` を返す。開始位置は0始まり。 |
| `result.method` | 実行した方式 `sparse`、`dense`、または自明なケースを即答した `trivial`。 |

入力列は文字列（`std::string_view`、バイト単位）または `std::span<const std::int64_t>`。位置重み列も同じ整数型で、長さを各入力列とそろえる。$1\le K\le U$ が必要。$K>\min(N,M)$ の場合は空解。異なる最適解のどれを返すかは方式により変わる。

最後に `S::Options` を渡すと、復元の有無（`restore`）と `S::Method::automatic / sparse / dense` を選べる。`solve` ではその前の `bonus` も明示する。`restore=false` は得点だけを返す。

## 疎な場合と密な場合

長さを $N,M$、両列で等しい長さ $K$ の区間の**開始位置対の個数**を $H$、短い列の長さを $m=\min(N,M)$ とする。$K=1$ なら $H$ は等しい1文字の位置対の個数。長いブロックだけを許すほど $H$ は減りやすい。

- **疎な場合**：長さ $K$ の区間を完全に一致するもの同士でグループ化する。ハッシュは使わず、短い区間の順位を組み合わせる。開始位置対を行順に走査し、そのブロックより前に置ける解を Fenwick 木で得る。同じ対角線上で一致が途切れず長さ条件を満たす開始位置の中から、単調キューで最良のものを選ぶ。
- **密な場合**：格子を行順に走査し、左・上からの遷移と「ここで一致ブロックを終える」遷移を比較する。ブロック長を全列挙せず、対角線ごとの単調キューで同時に扱う。

| 方式 | 時間 | 追加領域 |
| --- | --- | --- |
| 疎 | $O((N+M)\log(N+M)+H\log m)$ | $O(N+M+H)$ |
| 密 | $O(NM)$ | 得点だけなら $O(N+M+m\min(U,m))$、復元ありなら $O(NM)$ |

空の列があれば定数時間で空解を返す。$m=1$ での疎方式の一致対処理は $O(H)$ で、前処理の上界に含まれる。自動選択では、小さい入力を除き $H$ を数えてから方式を決める。密方式に切り替える場合も、この前処理に $O((N+M)\log(N+M))$ 時間を要する。疎方式が密方式に常勝するわけではない。

**上限**：既定では疎方式は300万の一致対、密方式は3,200万格子セルまで。許された方式の上限を超える場合は、答えを切り詰めず `std::length_error` を投げる。必要に応じて `max_sparse_matches`・`max_dense_cells` を変更可能。これは演算対象の個数の上限であり、バイト単位のメモリ上限ではない。$N+M$ と疎方式の $H$ は `INT_MAX` 未満。負・逆順の長さ条件や重み列の長さ不一致は `std::invalid_argument`。

## 使用例

~~~cpp
#include "fast/string/WeightedCommonBlocks.hpp"
#include <cassert>
int main() {
    using S = eez::fast::WeightedCommonBlocks;
    auto r=S::longest("xabcyde","abcZZde",2,3);
    assert(r.score==5 && r.blocks.size()==2);
    // 隣接するブロックを許す。3文字を1文字ずつ選ぶと加点を3回得る。
    std::vector<std::int64_t> zero(3);
    auto count=S::solve("aaa","aaa",zero,zero,1,3,1);
    assert(count.score==3 && count.blocks.size()==3);
}
~~~

## 実測

独立の密な $O(NM)$ DP（64ビット、復元なし）と同じ得点を確認。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、交互5回の中央値。`benchmarks/weighted_common_blocks.cpp` で再現できる。

| 両列の長さ・記号数・最短長 | 密DP | 自動選択 |
| --- | ---: | ---: |
| 9,000・4記号・$K=5$ | 384 ms | 8.12 ms（疎） |
| 9,000・16記号・$K=3$ | 305 ms | 5.93 ms（疎） |
| 5,000・4記号・$K=3$ | 133 ms | 35.5 ms（疎） |
| 1,500・4記号・$K=1$ | 25.0 ms | 32.5 ms（密） |
| 4,000・全て同じ記号・$K=4$ | 247 ms | 225 ms（密） |
