---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_frequency_spectrum.cpp
    title: tests/daily_dynamic_frequency_spectrum.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicFrequencySpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicFrequencySpectrum.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicFrequencySpectrum.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicFrequencySpectrum.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Multiset with online keys; the histogram is indexed by frequencies,\n// not\
    \ by key values. Zero-frequency keys are not stored.\ntemplate<class Key,class\
    \ Less=std::less<Key>>\nclass DynamicFrequencySpectrum {\npublic:\n    using Count=std::size_t;\n\
    \    struct Mode { Count frequency; Key key; };\nprivate:\n    struct Order {\n\
    \        using is_transparent=void;\n        [[no_unique_address]] Less less;\n\
    \        bool operator()(const Mode& a,const Mode& b) const {\n            if\
    \ (a.frequency!=b.frequency) return a.frequency>b.frequency;\n            return\
    \ less(a.key,b.key);\n        }\n        bool operator()(const Mode& a,Count b)\
    \ const { return a.frequency>b; }\n        bool operator()(Count a,const Mode&\
    \ b) const { return a>b.frequency; }\n    };\n    using Counts=std::map<Key,Count,Less>;\n\
    \    Count capacity_,size_=0;\n    std::uint64_t pairs_=0;\n    Counts counts_;\n\
    \    std::set<Mode,Order> ranked_;\n    std::vector<std::uint32_t> bit_;\n\n \
    \   static Count check(Count limit) {\n        if (limit>std::numeric_limits<std::uint32_t>::max()\
    \ || limit==std::numeric_limits<Count>::max())\n            throw std::length_error(\"\
    frequency spectrum capacity\");\n        return limit;\n    }\n    static Count\
    \ lowbit(Count p) { return p&(0-p); }\n    static std::uint64_t choose_two(Count\
    \ f) {\n        return f?std::uint64_t(f)*(f-1)/2:0;\n    }\n    void change_bin(Count\
    \ p,bool add) {\n        // Called only for positive frequencies.\n        for\
    \ (;;) {\n            if (add) ++bit_[p]; else --bit_[p];\n            const auto\
    \ step=lowbit(p);\n            if (step>capacity_-p) break;\n            p+=step;\n\
    \        }\n    }\n    Count prefix(Count p) const {\n        Count sum=0;\n \
    \       for(;p;p-=lowbit(p)) sum+=bit_[p];\n        return sum;\n    }\n    Count\
    \ first_prefix(Count want,bool biased) const {\n        Count p=0;\n        std::uint64_t\
    \ sum=0;\n        for (auto step=std::bit_floor(capacity_);step;step/=2) {\n \
    \           if (step>capacity_-p) continue;\n            const auto q=p+step;\n\
    \            const auto next=sum+bit_[q];\n            if (next+(biased?q:0)<want)\
    \ { p=q; sum=next; }\n        }\n        return p+1;\n    }\n    void replace(typename\
    \ Counts::iterator it,const Key& key,Count value) {\n        const auto old=it==counts_.end()?0:it->second;\n\
    \        if (old==value) return;\n        if (old) {\n            auto node=ranked_.extract(Mode{old,it->first});\n\
    \            if (value) {\n                node.value().frequency=value;\n   \
    \             ranked_.insert(std::move(node));\n            }\n            change_bin(old,false);\n\
    \        } else {\n            it=counts_.emplace(key,value).first;\n        \
    \    ranked_.insert(Mode{value,it->first});\n        }\n        if (value) {\n\
    \            it->second=value;\n            change_bin(value,true);\n        }\
    \ else counts_.erase(it);\n        size_=size_-old+value;\n        pairs_=pairs_-choose_two(old)+choose_two(value);\n\
    \    }\npublic:\n    explicit DynamicFrequencySpectrum(Count capacity,Less less=Less{})\n\
    \        :capacity_(check(capacity)),counts_(less),ranked_(Order{std::move(less)}),bit_(capacity_+1)\
    \ {}\n    Count capacity() const { return capacity_; }\n    Count size() const\
    \ { return size_; }\n    Count distinct() const { return counts_.size(); }\n \
    \   Count frequency(const Key& key) const {\n        const auto it=counts_.find(key);\n\
    \        return it==counts_.end()?0:it->second;\n    }\n    void set_frequency(const\
    \ Key& key,Count value) {\n        auto it=counts_.find(key);\n        const auto\
    \ old=it==counts_.end()?0:it->second;\n        if (value>capacity_-(size_-old))\
    \ throw std::length_error(\"frequency spectrum capacity\");\n        replace(it,key,value);\n\
    \    }\n    void add(const Key& key,Count amount=1) {\n        if (amount>capacity_-size_)\
    \ throw std::length_error(\"frequency spectrum capacity\");\n        auto it=counts_.find(key);\n\
    \        const auto old=it==counts_.end()?0:it->second;\n        replace(it,key,old+amount);\n\
    \    }\n    bool erase(const Key& key,Count amount=1) {\n        auto it=counts_.find(key);\n\
    \        const auto old=it==counts_.end()?0:it->second;\n        if (amount>old)\
    \ return false;\n        replace(it,key,old-amount);\n        return true;\n \
    \   }\n    Count count_exactly(Count f) const {\n        return f && f<=capacity_?prefix(f)-prefix(f-1):0;\n\
    \    }\n    Count count_at_least(Count f) const {\n        if (!f) return distinct();\n\
    \        return f<=capacity_?distinct()-prefix(f-1):0;\n    }\n    std::optional<Count>\
    \ kth_frequency(Count k) const {\n        return k<distinct()?std::optional<Count>(first_prefix(k+1,false)):std::nullopt;\n\
    \    }\n    std::optional<Mode> mode() const {\n        if (ranked_.empty()) return\
    \ std::nullopt;\n        return *ranked_.begin();\n    }\n    template<class Emit>\n\
    \    void visit_keys(Count f,Emit emit) const {\n        const auto [a,b]=ranked_.equal_range(f);\n\
    \        for(auto it=a;it!=b;++it) emit(it->key);\n    }\n    std::uint64_t equal_pairs()\
    \ const { return pairs_; }\n    std::uint64_t square_sum() const { return size_+2*pairs_;\
    \ }\n    // h is feasible iff prefix(h-1)+(h-1) < distinct().\n    Count h_index()\
    \ const { return distinct()?first_prefix(distinct(),true):0; }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicFrequencySpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicFrequencySpectrum.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Multiset with online keys; the histogram is indexed by frequencies,\n// not\
    \ by key values. Zero-frequency keys are not stored.\ntemplate<class Key,class\
    \ Less=std::less<Key>>\nclass DynamicFrequencySpectrum {\npublic:\n    using Count=std::size_t;\n\
    \    struct Mode { Count frequency; Key key; };\nprivate:\n    struct Order {\n\
    \        using is_transparent=void;\n        [[no_unique_address]] Less less;\n\
    \        bool operator()(const Mode& a,const Mode& b) const {\n            if\
    \ (a.frequency!=b.frequency) return a.frequency>b.frequency;\n            return\
    \ less(a.key,b.key);\n        }\n        bool operator()(const Mode& a,Count b)\
    \ const { return a.frequency>b; }\n        bool operator()(Count a,const Mode&\
    \ b) const { return a>b.frequency; }\n    };\n    using Counts=std::map<Key,Count,Less>;\n\
    \    Count capacity_,size_=0;\n    std::uint64_t pairs_=0;\n    Counts counts_;\n\
    \    std::set<Mode,Order> ranked_;\n    std::vector<std::uint32_t> bit_;\n\n \
    \   static Count check(Count limit) {\n        if (limit>std::numeric_limits<std::uint32_t>::max()\
    \ || limit==std::numeric_limits<Count>::max())\n            throw std::length_error(\"\
    frequency spectrum capacity\");\n        return limit;\n    }\n    static Count\
    \ lowbit(Count p) { return p&(0-p); }\n    static std::uint64_t choose_two(Count\
    \ f) {\n        return f?std::uint64_t(f)*(f-1)/2:0;\n    }\n    void change_bin(Count\
    \ p,bool add) {\n        // Called only for positive frequencies.\n        for\
    \ (;;) {\n            if (add) ++bit_[p]; else --bit_[p];\n            const auto\
    \ step=lowbit(p);\n            if (step>capacity_-p) break;\n            p+=step;\n\
    \        }\n    }\n    Count prefix(Count p) const {\n        Count sum=0;\n \
    \       for(;p;p-=lowbit(p)) sum+=bit_[p];\n        return sum;\n    }\n    Count\
    \ first_prefix(Count want,bool biased) const {\n        Count p=0;\n        std::uint64_t\
    \ sum=0;\n        for (auto step=std::bit_floor(capacity_);step;step/=2) {\n \
    \           if (step>capacity_-p) continue;\n            const auto q=p+step;\n\
    \            const auto next=sum+bit_[q];\n            if (next+(biased?q:0)<want)\
    \ { p=q; sum=next; }\n        }\n        return p+1;\n    }\n    void replace(typename\
    \ Counts::iterator it,const Key& key,Count value) {\n        const auto old=it==counts_.end()?0:it->second;\n\
    \        if (old==value) return;\n        if (old) {\n            auto node=ranked_.extract(Mode{old,it->first});\n\
    \            if (value) {\n                node.value().frequency=value;\n   \
    \             ranked_.insert(std::move(node));\n            }\n            change_bin(old,false);\n\
    \        } else {\n            it=counts_.emplace(key,value).first;\n        \
    \    ranked_.insert(Mode{value,it->first});\n        }\n        if (value) {\n\
    \            it->second=value;\n            change_bin(value,true);\n        }\
    \ else counts_.erase(it);\n        size_=size_-old+value;\n        pairs_=pairs_-choose_two(old)+choose_two(value);\n\
    \    }\npublic:\n    explicit DynamicFrequencySpectrum(Count capacity,Less less=Less{})\n\
    \        :capacity_(check(capacity)),counts_(less),ranked_(Order{std::move(less)}),bit_(capacity_+1)\
    \ {}\n    Count capacity() const { return capacity_; }\n    Count size() const\
    \ { return size_; }\n    Count distinct() const { return counts_.size(); }\n \
    \   Count frequency(const Key& key) const {\n        const auto it=counts_.find(key);\n\
    \        return it==counts_.end()?0:it->second;\n    }\n    void set_frequency(const\
    \ Key& key,Count value) {\n        auto it=counts_.find(key);\n        const auto\
    \ old=it==counts_.end()?0:it->second;\n        if (value>capacity_-(size_-old))\
    \ throw std::length_error(\"frequency spectrum capacity\");\n        replace(it,key,value);\n\
    \    }\n    void add(const Key& key,Count amount=1) {\n        if (amount>capacity_-size_)\
    \ throw std::length_error(\"frequency spectrum capacity\");\n        auto it=counts_.find(key);\n\
    \        const auto old=it==counts_.end()?0:it->second;\n        replace(it,key,old+amount);\n\
    \    }\n    bool erase(const Key& key,Count amount=1) {\n        auto it=counts_.find(key);\n\
    \        const auto old=it==counts_.end()?0:it->second;\n        if (amount>old)\
    \ return false;\n        replace(it,key,old-amount);\n        return true;\n \
    \   }\n    Count count_exactly(Count f) const {\n        return f && f<=capacity_?prefix(f)-prefix(f-1):0;\n\
    \    }\n    Count count_at_least(Count f) const {\n        if (!f) return distinct();\n\
    \        return f<=capacity_?distinct()-prefix(f-1):0;\n    }\n    std::optional<Count>\
    \ kth_frequency(Count k) const {\n        return k<distinct()?std::optional<Count>(first_prefix(k+1,false)):std::nullopt;\n\
    \    }\n    std::optional<Mode> mode() const {\n        if (ranked_.empty()) return\
    \ std::nullopt;\n        return *ranked_.begin();\n    }\n    template<class Emit>\n\
    \    void visit_keys(Count f,Emit emit) const {\n        const auto [a,b]=ranked_.equal_range(f);\n\
    \        for(auto it=a;it!=b;++it) emit(it->key);\n    }\n    std::uint64_t equal_pairs()\
    \ const { return pairs_; }\n    std::uint64_t square_sum() const { return size_+2*pairs_;\
    \ }\n    // h is feasible iff prefix(h-1)+(h-1) < distinct().\n    Count h_index()\
    \ const { return distinct()?first_prefix(distinct(),true):0; }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicFrequencySpectrum.hpp
  requiredBy:
  - tests/daily_dynamic_frequency_spectrum.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicFrequencySpectrum.hpp
layout: document
title: "\u52D5\u7684\u591A\u91CD\u96C6\u5408\u306E\u983B\u5EA6\u5206\u5E03\u3068\u6700\
  \u983B\u5024"
---

多重集合の各値に対する個数の変更が与えられる。
各照会時点で、最頻値や、ある頻度以上で出現する異なる値の個数を求める。

## API

- `DynamicFrequencySpectrum<Key,Less>(capacity,less)`：総出現数の上限を指定する。値の事前登録は不要。
- `set_frequency(x,f)`、`add(x,k=1)`、`erase(x,k=1)`：個数の指定・追加・削除。削除が現在の個数を超える場合は状態を変えず `false`。
- `frequency(x)`、`size()`、`distinct()`：指定値の頻度、総出現数、異なる値の個数。
- `count_exactly(f)`、`count_at_least(f)`、`kth_frequency(k)`：頻度が条件を満たす異なる値の数、または頻度の昇順 $0$ 始まりの $k$ 番目。存在する値一種につき頻度を一つ入れて並べるので、同じ頻度が複数回現れてよい。
- `mode()`、`visit_keys(f,emit)`：最頻の `{frequency,key}`、または頻度が $f$ の値の比較順列挙。最頻値の同率では比較順で先の値を返す。
- `equal_pairs()`、`square_sum()`：同値の出現を二つ選ぶ組数 $\sum_x\binom{f_x}2$、および $\sum_x f_x^2$。
- `h_index()`：頻度が $h$ 以上の異なる値が $h$ 個以上存在する、最大の $h$。

頻度 $0$ の値は保存しない。count_exactly(0)=0、count_at_least(0)=distinct()。頻度の上限を超える条件では個数 0。
範囲外の順位と空集合の最頻値は `nullopt`。
上限は $2^{32}-1$ 以下で、かつ上限に $1$ を足した値が `size_t` に収まること。総出現数が上限を超える更新は std::length_error で、状態は変わらない。比較器は狭義弱順序。比較同値のキーは同じ値一種として数え、頻度が正である間は最初に登録したキーを返す。頻度が $0$ になった後で登録し直すと代表も更新される。
列挙中には集合を変更しない。Mo や尺取り法で区間の両端を動かすとき、現在区間の集計に使える。
静的な区間の最頻値だけを大量に求める場合は `RangeModeIndex` が適する。

## 計算量

上限を $C$、現在の種類数を $D$ とする。構築 $O(C)$、領域 $O(C+D)$。
更新は $O(1+\log(C+1)+\log(D+1))$、頻度分布・順位・H-index の照会は $O(\log(C+2))$。
変更なしや削除失敗では頻度木を更新しない。指定値の頻度は $O(\log(D+2))$、最頻値、総出現数、種類数、組数、二乗和は $O(1)$。指定頻度の列挙は $O(\log(D+2)+K)$（$K$ 個を出力）。
値の比較・コピーを定数時間とする。

頻度 $h$ 未満の値の種類数を $P(h-1)$ とすると、H-index の条件は $P(h-1)+(h-1)<D$。
頻度ごとに仮想的に $1$ を加えた累積数として扱えば、同じ Fenwick 木で順位と H-index を探索できる。
