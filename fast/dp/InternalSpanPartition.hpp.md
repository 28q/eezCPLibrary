---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/internal_span_partition.cpp
    title: benchmarks/internal_span_partition.cpp
  - icon: ':warning:'
    path: tests/internal_span_partition.cpp
    title: tests/internal_span_partition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/InternalSpanPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/InternalSpanPartition.hpp
  bundledCode: "#line 2 \"fast/dp/InternalSpanPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/InternalSpanPartition.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Partition\
    \ [0,n) into nonempty segments. Opening a segment at l costs fee[l].\n// Each\
    \ listed pair pays its signed weight iff both endpoints share a segment.\nclass\
    \ InternalSpanPartition {\npublic:\n    using Wide = __int128_t;\n    struct Span\
    \ { int first, last; std::int64_t weight; };  // inclusive endpoints\n    struct\
    \ Result { Wide cost; std::vector<int> cuts; };\nprivate:\n    struct Event {\
    \ int first; std::int64_t weight; };\n    int n_{};\n    bool narrow_{};\n   \
    \ std::vector<std::int64_t> fee_;\n    std::vector<int> offset_;\n    std::vector<Event>\
    \ events_;\n\n    // Tags are relative to children; query carries ancestor tags.\
    \ A new leaf\n    // l is installed before events with last=l and gives no contribution\
    \ to\n    // any previous prefix update (whose end is at most l).\n    template<class\
    \ T> class Tree {\n        static constexpr T inf = std::numeric_limits<T>::max();\n\
    \        using Z = std::size_t;\n        struct Node { T value=inf, tag=0; int\
    \ arg=-1; };\n        std::vector<Node> a_;\n        int n_;\n        void pull(Z\
    \ p) {\n            const Node &l=a_[2*p], &r=a_[2*p+1];\n            const Node\
    \ &b=l.value<=r.value?l:r;\n            a_[p].value=b.arg<0?inf:b.value+a_[p].tag;\n\
    \            a_[p].arg=b.arg;\n        }\n        void insert(Z p,int l,int r,int\
    \ x,T cost) {\n            if(r-l==1) { a_[p]={cost,0,x}; return; }\n        \
    \    const int m=l+(r-l)/2;\n            if(x<m) insert(2*p,l,m,x,cost);\n   \
    \         else insert(2*p+1,m,r,x,cost);\n            pull(p);\n        }\n  \
    \      void add(Z p,int l,int r,int end,T w) {\n            if(a_[p].arg<0) return;\n\
    \            if(r<=end) { a_[p].value+=w; a_[p].tag+=w; return; }\n          \
    \  const int m=l+(r-l)/2;\n            add(2*p,l,m,end,w);\n            if(end>m)\
    \ add(2*p+1,m,r,end,w);\n            pull(p);\n        }\n        void read(Z\
    \ p,int l,int r,int lo,int hi,T extra,T& best,int& arg) const {\n            if(a_[p].arg<0)\
    \ return;\n            if(lo<=l && r<=hi) {\n                const T cur=a_[p].value+extra;\n\
    \                if(cur<best) { best=cur; arg=a_[p].arg; }\n                return;\n\
    \            }\n            extra+=a_[p].tag;\n            const int m=l+(r-l)/2;\n\
    \            if(lo<m) read(2*p,l,m,lo,hi,extra,best,arg);\n            if(hi>m)\
    \ read(2*p+1,m,r,lo,hi,extra,best,arg);\n        }\n    public:\n        explicit\
    \ Tree(int n): n_(n) {\n            const Z z=std::bit_ceil(Z(n));\n         \
    \   if(z>a_.max_size()/2) throw std::length_error(\"internal span tree size\"\
    );\n            a_.resize(2*z);\n        }\n        void clear() { std::fill(a_.begin(),a_.end(),Node{});\
    \ }\n        void insert(int x,T cost) { insert(1,0,n_,x,cost); }\n        void\
    \ add(int end,T v) { if(v) add(1,0,n_,end,v); }\n        std::pair<T,int> read(int\
    \ lo,int hi) const {\n            T best=inf; int arg=-1;\n            read(1,0,n_,lo,hi,0,best,arg);\n\
    \            return {best,arg};\n        }\n    };\n    template<class T> Result\
    \ run(int k,int lo,int hi,bool restore) const {\n        constexpr T inf=std::numeric_limits<T>::max();\n\
    \        const int layers=k<0?1:k;\n        // A short maximum length or many\
    \ events favors a simple contiguous scan.\n        const bool direct=std::int64_t(n_)*std::min(n_,hi)\
    \ <=\n            2*(std::int64_t(n_)+std::int64_t(events_.size()))*std::bit_width(unsigned(n_));\n\
    \        std::optional<Tree<T>> tree;\n        std::vector<T> endpoint_cost;\n\
    \        if(direct) endpoint_cost.resize(n_);\n        else tree.emplace(n_);\n\
    \        std::vector<T> prev, dp(std::size_t(n_)+1, inf);\n        std::vector<std::vector<int>>\
    \ parent;\n        if(restore) parent.resize(layers);\n        dp[0]=0;\n    \
    \    if(k>=0) prev=dp;\n        for(int t=0;t<layers;++t) {\n            if(t)\
    \ {\n                if(direct) std::fill(endpoint_cost.begin(),endpoint_cost.end(),T{});\n\
    \                else tree->clear();\n            }\n            if(restore) parent[t].resize(std::size_t(n_)+1);\n\
    \            if(k>=0) dp[0]=inf;\n            for(int j=0;j<n_;++j) {\n      \
    \          const auto& base=k<0?dp:prev;\n                const int r=j+1, start=std::max(0,r-hi);\n\
    \                std::pair<T,int> best{inf,-1};\n                if(direct) {\n\
    \                    for(int e=offset_[j];e<offset_[j+1];++e)\n              \
    \          endpoint_cost[events_[e].first]+=T(events_[e].weight);\n          \
    \          T inside=0;\n                    for(int l=j;l>=start;--l) {\n    \
    \                    inside+=endpoint_cost[l];\n                        if(r-l>=lo\
    \ && base[l]!=inf) {\n                            const T v=base[l]+T(fee_[l])+inside;\n\
    \                            if(v<=best.first) best={v,l};\n                 \
    \       }\n                    }\n                } else {\n                 \
    \   if(base[j]!=inf) tree->insert(j,base[j]+T(fee_[j]));\n                   \
    \ for(int e=offset_[j];e<offset_[j+1];++e)\n                        tree->add(events_[e].first+1,T(events_[e].weight));\n\
    \                    if(r>=lo) best=tree->read(start,r-lo+1);\n              \
    \  }\n                dp[r]=best.first;\n                if(restore) parent[t][r]=best.second;\n\
    \            }\n            if(k>=0 && t+1<layers) prev.swap(dp);\n        }\n\
    \        Result ans{Wide(dp[n_]),{}};\n        if(restore) {\n            int\
    \ t=layers-1;\n            for(int r=n_;r;) {\n                ans.cuts.push_back(r);\n\
    \                r=parent[t][r];\n                if(k>=0) --t;\n            }\n\
    \            ans.cuts.push_back(0);\n            std::reverse(ans.cuts.begin(),ans.cuts.end());\n\
    \        }\n        return ans;\n    }\n    std::optional<Result> solve(int k,int\
    \ lo,int hi,bool restore) const {\n        if(lo<1 || lo>hi) throw std::invalid_argument(\"\
    internal span segment lengths\");\n        if(n_==0) {\n            if(k>0) return\
    \ std::nullopt;\n            return Result{0,restore?std::vector<int>{0}:std::vector<int>{}};\n\
    \        }\n        const int minimum=n_/hi+(n_%hi!=0), maximum=n_/lo;\n     \
    \   if(minimum>maximum || (k>=0 && (k<minimum || k>maximum))) return std::nullopt;\n\
    \        return narrow_?run<std::int64_t>(k,lo,hi,restore):run<Wide>(k,lo,hi,restore);\n\
    \    }\npublic:\n    InternalSpanPartition(std::span<const std::int64_t> opening_fee,\n\
    \                          std::span<const Span> spans) {\n        if(opening_fee.size()>=INT_MAX\
    \ || spans.size()>=INT_MAX)\n            throw std::length_error(\"internal span\
    \ partition size\");\n        n_=int(opening_fee.size());\n        fee_.assign(opening_fee.begin(),opening_fee.end());\n\
    \        offset_.assign(std::size_t(n_)+1,0);\n        const auto abs=[](Wide\
    \ x){return x<0?-x:x;};\n        Wide bound=0;\n        for(auto x:fee_) bound+=abs(x);\n\
    \        for(auto [first,last,w]:spans) {\n            if(first<0 || first>last\
    \ || last>=n_)\n                throw std::out_of_range(\"internal span endpoints\"\
    );\n            ++offset_[last+1];\n            bound+=abs(w);\n        }\n  \
    \      narrow_=bound<Wide(std::numeric_limits<std::int64_t>::max());\n       \
    \ for(int i=0;i<n_;++i) offset_[i+1]+=offset_[i];\n        auto write=offset_;\n\
    \        events_.resize(spans.size());\n        for(auto [first,last,w]:spans)\
    \ events_[write[last]++]={first,w};\n    }\n    std::optional<Result> any_groups(int\
    \ min_length=1,int max_length=INT_MAX,\n                                     bool\
    \ restore=true) const {\n        return solve(-1,min_length,max_length,restore);\n\
    \    }\n    std::optional<Result> exact_groups(int k,int min_length=1,int max_length=INT_MAX,\n\
    \                                       bool restore=true) const {\n        if(k<0)\
    \ throw std::invalid_argument(\"negative group count\");\n        return solve(k,min_length,max_length,restore);\n\
    \    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/InternalSpanPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/InternalSpanPartition.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Partition\
    \ [0,n) into nonempty segments. Opening a segment at l costs fee[l].\n// Each\
    \ listed pair pays its signed weight iff both endpoints share a segment.\nclass\
    \ InternalSpanPartition {\npublic:\n    using Wide = __int128_t;\n    struct Span\
    \ { int first, last; std::int64_t weight; };  // inclusive endpoints\n    struct\
    \ Result { Wide cost; std::vector<int> cuts; };\nprivate:\n    struct Event {\
    \ int first; std::int64_t weight; };\n    int n_{};\n    bool narrow_{};\n   \
    \ std::vector<std::int64_t> fee_;\n    std::vector<int> offset_;\n    std::vector<Event>\
    \ events_;\n\n    // Tags are relative to children; query carries ancestor tags.\
    \ A new leaf\n    // l is installed before events with last=l and gives no contribution\
    \ to\n    // any previous prefix update (whose end is at most l).\n    template<class\
    \ T> class Tree {\n        static constexpr T inf = std::numeric_limits<T>::max();\n\
    \        using Z = std::size_t;\n        struct Node { T value=inf, tag=0; int\
    \ arg=-1; };\n        std::vector<Node> a_;\n        int n_;\n        void pull(Z\
    \ p) {\n            const Node &l=a_[2*p], &r=a_[2*p+1];\n            const Node\
    \ &b=l.value<=r.value?l:r;\n            a_[p].value=b.arg<0?inf:b.value+a_[p].tag;\n\
    \            a_[p].arg=b.arg;\n        }\n        void insert(Z p,int l,int r,int\
    \ x,T cost) {\n            if(r-l==1) { a_[p]={cost,0,x}; return; }\n        \
    \    const int m=l+(r-l)/2;\n            if(x<m) insert(2*p,l,m,x,cost);\n   \
    \         else insert(2*p+1,m,r,x,cost);\n            pull(p);\n        }\n  \
    \      void add(Z p,int l,int r,int end,T w) {\n            if(a_[p].arg<0) return;\n\
    \            if(r<=end) { a_[p].value+=w; a_[p].tag+=w; return; }\n          \
    \  const int m=l+(r-l)/2;\n            add(2*p,l,m,end,w);\n            if(end>m)\
    \ add(2*p+1,m,r,end,w);\n            pull(p);\n        }\n        void read(Z\
    \ p,int l,int r,int lo,int hi,T extra,T& best,int& arg) const {\n            if(a_[p].arg<0)\
    \ return;\n            if(lo<=l && r<=hi) {\n                const T cur=a_[p].value+extra;\n\
    \                if(cur<best) { best=cur; arg=a_[p].arg; }\n                return;\n\
    \            }\n            extra+=a_[p].tag;\n            const int m=l+(r-l)/2;\n\
    \            if(lo<m) read(2*p,l,m,lo,hi,extra,best,arg);\n            if(hi>m)\
    \ read(2*p+1,m,r,lo,hi,extra,best,arg);\n        }\n    public:\n        explicit\
    \ Tree(int n): n_(n) {\n            const Z z=std::bit_ceil(Z(n));\n         \
    \   if(z>a_.max_size()/2) throw std::length_error(\"internal span tree size\"\
    );\n            a_.resize(2*z);\n        }\n        void clear() { std::fill(a_.begin(),a_.end(),Node{});\
    \ }\n        void insert(int x,T cost) { insert(1,0,n_,x,cost); }\n        void\
    \ add(int end,T v) { if(v) add(1,0,n_,end,v); }\n        std::pair<T,int> read(int\
    \ lo,int hi) const {\n            T best=inf; int arg=-1;\n            read(1,0,n_,lo,hi,0,best,arg);\n\
    \            return {best,arg};\n        }\n    };\n    template<class T> Result\
    \ run(int k,int lo,int hi,bool restore) const {\n        constexpr T inf=std::numeric_limits<T>::max();\n\
    \        const int layers=k<0?1:k;\n        // A short maximum length or many\
    \ events favors a simple contiguous scan.\n        const bool direct=std::int64_t(n_)*std::min(n_,hi)\
    \ <=\n            2*(std::int64_t(n_)+std::int64_t(events_.size()))*std::bit_width(unsigned(n_));\n\
    \        std::optional<Tree<T>> tree;\n        std::vector<T> endpoint_cost;\n\
    \        if(direct) endpoint_cost.resize(n_);\n        else tree.emplace(n_);\n\
    \        std::vector<T> prev, dp(std::size_t(n_)+1, inf);\n        std::vector<std::vector<int>>\
    \ parent;\n        if(restore) parent.resize(layers);\n        dp[0]=0;\n    \
    \    if(k>=0) prev=dp;\n        for(int t=0;t<layers;++t) {\n            if(t)\
    \ {\n                if(direct) std::fill(endpoint_cost.begin(),endpoint_cost.end(),T{});\n\
    \                else tree->clear();\n            }\n            if(restore) parent[t].resize(std::size_t(n_)+1);\n\
    \            if(k>=0) dp[0]=inf;\n            for(int j=0;j<n_;++j) {\n      \
    \          const auto& base=k<0?dp:prev;\n                const int r=j+1, start=std::max(0,r-hi);\n\
    \                std::pair<T,int> best{inf,-1};\n                if(direct) {\n\
    \                    for(int e=offset_[j];e<offset_[j+1];++e)\n              \
    \          endpoint_cost[events_[e].first]+=T(events_[e].weight);\n          \
    \          T inside=0;\n                    for(int l=j;l>=start;--l) {\n    \
    \                    inside+=endpoint_cost[l];\n                        if(r-l>=lo\
    \ && base[l]!=inf) {\n                            const T v=base[l]+T(fee_[l])+inside;\n\
    \                            if(v<=best.first) best={v,l};\n                 \
    \       }\n                    }\n                } else {\n                 \
    \   if(base[j]!=inf) tree->insert(j,base[j]+T(fee_[j]));\n                   \
    \ for(int e=offset_[j];e<offset_[j+1];++e)\n                        tree->add(events_[e].first+1,T(events_[e].weight));\n\
    \                    if(r>=lo) best=tree->read(start,r-lo+1);\n              \
    \  }\n                dp[r]=best.first;\n                if(restore) parent[t][r]=best.second;\n\
    \            }\n            if(k>=0 && t+1<layers) prev.swap(dp);\n        }\n\
    \        Result ans{Wide(dp[n_]),{}};\n        if(restore) {\n            int\
    \ t=layers-1;\n            for(int r=n_;r;) {\n                ans.cuts.push_back(r);\n\
    \                r=parent[t][r];\n                if(k>=0) --t;\n            }\n\
    \            ans.cuts.push_back(0);\n            std::reverse(ans.cuts.begin(),ans.cuts.end());\n\
    \        }\n        return ans;\n    }\n    std::optional<Result> solve(int k,int\
    \ lo,int hi,bool restore) const {\n        if(lo<1 || lo>hi) throw std::invalid_argument(\"\
    internal span segment lengths\");\n        if(n_==0) {\n            if(k>0) return\
    \ std::nullopt;\n            return Result{0,restore?std::vector<int>{0}:std::vector<int>{}};\n\
    \        }\n        const int minimum=n_/hi+(n_%hi!=0), maximum=n_/lo;\n     \
    \   if(minimum>maximum || (k>=0 && (k<minimum || k>maximum))) return std::nullopt;\n\
    \        return narrow_?run<std::int64_t>(k,lo,hi,restore):run<Wide>(k,lo,hi,restore);\n\
    \    }\npublic:\n    InternalSpanPartition(std::span<const std::int64_t> opening_fee,\n\
    \                          std::span<const Span> spans) {\n        if(opening_fee.size()>=INT_MAX\
    \ || spans.size()>=INT_MAX)\n            throw std::length_error(\"internal span\
    \ partition size\");\n        n_=int(opening_fee.size());\n        fee_.assign(opening_fee.begin(),opening_fee.end());\n\
    \        offset_.assign(std::size_t(n_)+1,0);\n        const auto abs=[](Wide\
    \ x){return x<0?-x:x;};\n        Wide bound=0;\n        for(auto x:fee_) bound+=abs(x);\n\
    \        for(auto [first,last,w]:spans) {\n            if(first<0 || first>last\
    \ || last>=n_)\n                throw std::out_of_range(\"internal span endpoints\"\
    );\n            ++offset_[last+1];\n            bound+=abs(w);\n        }\n  \
    \      narrow_=bound<Wide(std::numeric_limits<std::int64_t>::max());\n       \
    \ for(int i=0;i<n_;++i) offset_[i+1]+=offset_[i];\n        auto write=offset_;\n\
    \        events_.resize(spans.size());\n        for(auto [first,last,w]:spans)\
    \ events_[write[last]++]={first,w};\n    }\n    std::optional<Result> any_groups(int\
    \ min_length=1,int max_length=INT_MAX,\n                                     bool\
    \ restore=true) const {\n        return solve(-1,min_length,max_length,restore);\n\
    \    }\n    std::optional<Result> exact_groups(int k,int min_length=1,int max_length=INT_MAX,\n\
    \                                       bool restore=true) const {\n        if(k<0)\
    \ throw std::invalid_argument(\"negative group count\");\n        return solve(k,min_length,max_length,restore);\n\
    \    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/InternalSpanPartition.hpp
  requiredBy:
  - tests/internal_span_partition.cpp
  - benchmarks/internal_span_partition.cpp
  timestamp: '2026-12-22 12:05:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/InternalSpanPartition.hpp
layout: document
title: "\u533A\u9593\u5206\u5272 DP\uFF08\u958B\u59CB\u8CBB\u7528\uFF0B\u533A\u9593\
  \u5185\u306E\u7AEF\u70B9\u5BFE\u306E\u91CD\u307F\u548C\u306E\u6700\u5C0F\u5316\uFF09"
---

## 問題

長さ $N$ の開始費用列 $c$ と添字対 $a,b$ の重み $w_{a,b}$ が与えられる。列を空でない半開区間 $[l,r)$ に分割する。各区間の費用を

$$c_l + \sum_{l \le a \le b < r} w_{a,b}$$

とし、全区間の費用の総和を最小化する。指定のない添字対の重みは 0 で、重複する添字対の重みは加算する。各区間の長さは $L$ 以上 $U$ 以下とし、区間数を自由にする場合と、ちょうど $K$ 個にする場合を扱う。

## API

`using Plan = eez::fast::InternalSpanPartition;`

- `Plan(fee, spans)`：長さ \\(N\\) の `span<const int64_t>` と `span<const Plan::Span>` を渡す。`Span{first,last,weight}` の両端は **0-based・両端を含む**。入力はコピーされる。
- `plan.any_groups(L=1, U=INT_MAX, restore=true)`：区間数を指定せずに解く。
- `plan.exact_groups(K, L=1, U=INT_MAX, restore=true)`：ちょうど \\(K\\) 区間で解く。
- 不可能なら `std::nullopt`。可能なら `.cost` は符号付き128ビット整数、`.cuts` は \\(0\\) および \\(N\\) を含む境界列。`restore=false` なら費用のみを計算し、境界列は空。費用が等しい遷移は最後の区間の開始位置が最小のものを選ぶ。

費用・重みは符号付き64ビット。負値・重複ペア・同じ位置のペアを許し、重複はそれぞれ課金する。
\\(0\\le a\\le b<N\\)、\\(1\\le L\\le U\\)、\\(K\\ge0\\) が必要。要素数とペア数は `INT_MAX` 未満。
空列の分割は0区間・費用0（境界は `{0}`）。

## 仕組みと計算量

右端 \\(r\\) を順に伸ばし、開始位置 \\(l\\) の候補値「直前までの費用＋開始費用＋区間 \\([l,r)\\) の重み」を管理する。
\\(b=r-1\\) の各ペア \\((a,b,w)\\) は、ちょうど \\(l\\le a\\) の候補に新しく含まれる。そこで候補の接頭辞に \\(w\\) を一括加算し、\\(\\max(0,r-U)\\le l\\le r-L\\) 上の最小値を取る。
区間数を固定するときは直前の層の費用から候補を作る。区間数が自由なら同じ層ですでに確定した接頭辞の費用を使う。

\\(M\\) ペアの分類は \\(O(N+M)\\)。\\(N\\ge2\\) のとき、区間数が自由なら \\(O((N+M)\\log N)\\) 時間、ちょうど \\(K\\) 個なら \\(O(K(N+M)\\log N)\\) 時間。
領域は \\(O(N+M)\\)。区間数固定で境界も復元する場合のみ \\(O(KN)\\) を追加する。
最大長が短い場合やペアが密な場合には、木の代わりに開始位置を後ろから走査する。右端が通過したペアの重みを左端別に足しておけば、区間内重みを接尾和で取得でき、1層 $$O(M+N\min(N,U))$$。どちらを使うかは $$N,M,U$$ から仕事量を見積もって決める。どちらでも結果と同点時の規則は同じ。

## ベンチマーク

`benchmarks/internal_span_partition.cpp` で、同じ入力の64ビット二次DPと照合できる。GCC 14、`-O3 -mno-avx -mno-avx2`、固定シード、5回交互に実行した中央値（構築を含む）の一例：

| 入力 | 二次DPに対する倍率 |
| --- | ---: |
| $$N=6144,M=12288$$、正負混在・区間数自由 | 8.85倍 |
| $$N=2048,M=4096,K=8$$ | 5.83倍 |
| $$N=4096,M=8192,U=7$$、短いペアが中心 | 4.64倍 |
| $$N=512,M=131072$$、密なペア | 0.70倍 |

密な入力では構築時間が支配的で、直接DPの方が速い場合がある。倍率は入力と環境に依存する。

## 使用例

~~~cpp
#include "fast/dp/InternalSpanPartition.hpp"
#include <cassert>
int main() {
    using Plan = eez::fast::InternalSpanPartition;
    std::vector<std::int64_t> fee{2,2,2,2};
    std::vector<Plan::Span> pairs{ {0,2,7},{1,3,8},{0,1,-3}};
    Plan plan(fee,pairs);
    auto r=plan.exact_groups(2);
    assert(r && r->cost==1 && r->cuts==std::vector<int>({0,2,4}));
    assert(plan.any_groups(1,4,false)->cost==1);
}
~~~
