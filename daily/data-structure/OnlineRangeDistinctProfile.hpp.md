---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_range_distinct_profile.cpp
    title: tests/daily_online_range_distinct_profile.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeDistinctProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeDistinctProfile.hpp
  bundledCode: "#line 2 \"daily/data-structure/OnlineRangeDistinctProfile.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeDistinctProfile.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Fully online point assignments and range counts of distinct/singleton\n\
    // keys. Blocks sort the first and second previous occurrence positions.\ntemplate<class\
    \ Key,class Less=std::less<Key>>\nclass OnlineRangeDistinctProfile {\npublic:\n\
    \    struct Stats {\n        int distinct=0,singletons=0,repeated=0;\n       \
    \ bool operator==(const Stats&) const=default;\n    };\nprivate:\n    using Positions=std::set<int>;\n\
    \    struct Block { std::vector<int> first,second; };\n    std::vector<Key> values_;\n\
    \    std::map<Key,Positions,Less> sets_;\n    int width_;\n    std::vector<int>\
    \ before_,before2_;\n    std::vector<Block> blocks_;\n\n    static std::vector<Key>\
    \ input(std::span<const Key> a) {\n        if (a.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"distinct profile length\");\n        return {a.begin(),a.end()};\n\
    \    }\n    static int block_width(int n,int width) {\n        if (width<0) throw\
    \ std::invalid_argument(\"distinct profile block length\");\n        return width?width:std::max(1,static_cast<int>(std::sqrt(n)));\n\
    \    }\n    static std::pair<int,int> previous(const Positions& a,Positions::const_iterator\
    \ i) {\n        if (i==a.begin()) return {-1,-1};\n        const auto j=std::prev(i);\n\
    \        return {*j,j==a.begin()?-1:*std::prev(j)};\n    }\n    static void edit(std::vector<int>&\
    \ sorted,int old,int value) {\n        if (old==value) return;\n        sorted.erase(std::lower_bound(sorted.begin(),sorted.end(),old));\n\
    \        sorted.insert(std::lower_bound(sorted.begin(),sorted.end(),value),value);\n\
    \    }\n    void refresh(const Positions& a,Positions::const_iterator it) {\n\
    \        if (it==a.end()) return;\n        const auto i=*it;\n        const auto\
    \ [x,y]=previous(a,it);\n        auto& b=blocks_[i/width_];\n        edit(b.first,before_[i],x);\n\
    \        edit(b.second,before2_[i],y);\n        before_[i]=x;\n        before2_[i]=y;\n\
    \    }\n    void refresh_two(const Positions& a,Positions::const_iterator it)\
    \ {\n        if (it==a.end()) return;\n        refresh(a,it);\n        refresh(a,std::next(it));\n\
    \    }\n    template<bool Both>\n    std::pair<int,int> scan(int l,int r) const\
    \ {\n        if (l<0 || l>r || r>size()) throw std::out_of_range(\"distinct profile\
    \ range\");\n        int first=0,second=0,i=l;\n        auto one=[&](int p) {\n\
    \            first+=before_[p]<l;\n            if constexpr (Both) second+=before2_[p]<l;\n\
    \        };\n        while (i<r && i%width_) one(i++);\n        while (r-i>=width_)\
    \ {\n            const auto& b=blocks_[i/width_];\n            first+=static_cast<int>(std::lower_bound(b.first.begin(),b.first.end(),l)-b.first.begin());\n\
    \            if constexpr (Both)\n                second+=static_cast<int>(std::lower_bound(b.second.begin(),b.second.end(),l)-b.second.begin());\n\
    \            i+=width_;\n        }\n        while (i<r) one(i++);\n        return\
    \ {first,second};\n    }\npublic:\n    explicit OnlineRangeDistinctProfile(std::span<const\
    \ Key> a,int width=0,Less less=Less{})\n        :values_(input(a)),sets_(std::move(less)),width_(block_width(size(),width)),\n\
    \         before_(a.size()),before2_(a.size()),blocks_(size()/width_+(size()%width_!=0))\
    \ {\n        for (int i=0;i<size();++i) {\n            auto& p=sets_[values_[i]];\n\
    \            const auto it=p.emplace_hint(p.end(),i);\n            const auto\
    \ [x,y]=previous(p,it);\n            before_[i]=x; before2_[i]=y;\n          \
    \  auto& b=blocks_[i/width_];\n            b.first.push_back(x);\n           \
    \ b.second.push_back(y);\n        }\n        for (auto& b:blocks_) {\n       \
    \     std::sort(b.first.begin(),b.first.end());\n            std::sort(b.second.begin(),b.second.end());\n\
    \        }\n    }\n    int size() const { return static_cast<int>(values_.size());\
    \ }\n    Key get(int i) const { return values_.at(i); }\n    bool set(int i,const\
    \ Key& x) {\n        auto& old=values_.at(i);\n        auto a=sets_.find(old);\n\
    \        auto b=sets_.try_emplace(x).first;\n        if (a==b) return false;\n\
    \        auto& previous_group=a->second;\n        const auto after=previous_group.erase(previous_group.find(i));\n\
    \        refresh_two(previous_group,after);\n        if (previous_group.empty())\
    \ sets_.erase(a);\n\n        auto& new_group=b->second;\n        const auto it=new_group.insert(i).first;\n\
    \        refresh(new_group,it);\n        refresh_two(new_group,std::next(it));\n\
    \        old=x;\n        return true;\n    }\n    int distinct(int l,int r) const\
    \ { return scan<false>(l,r).first; }\n    Stats query(int l,int r) const {\n \
    \       const auto [first,second]=scan<true>(l,r);\n        const auto repeat=second-first;\n\
    \        return {first,first-repeat,repeat};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeDistinctProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeDistinctProfile.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Fully online point assignments and range counts of distinct/singleton\n\
    // keys. Blocks sort the first and second previous occurrence positions.\ntemplate<class\
    \ Key,class Less=std::less<Key>>\nclass OnlineRangeDistinctProfile {\npublic:\n\
    \    struct Stats {\n        int distinct=0,singletons=0,repeated=0;\n       \
    \ bool operator==(const Stats&) const=default;\n    };\nprivate:\n    using Positions=std::set<int>;\n\
    \    struct Block { std::vector<int> first,second; };\n    std::vector<Key> values_;\n\
    \    std::map<Key,Positions,Less> sets_;\n    int width_;\n    std::vector<int>\
    \ before_,before2_;\n    std::vector<Block> blocks_;\n\n    static std::vector<Key>\
    \ input(std::span<const Key> a) {\n        if (a.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"distinct profile length\");\n        return {a.begin(),a.end()};\n\
    \    }\n    static int block_width(int n,int width) {\n        if (width<0) throw\
    \ std::invalid_argument(\"distinct profile block length\");\n        return width?width:std::max(1,static_cast<int>(std::sqrt(n)));\n\
    \    }\n    static std::pair<int,int> previous(const Positions& a,Positions::const_iterator\
    \ i) {\n        if (i==a.begin()) return {-1,-1};\n        const auto j=std::prev(i);\n\
    \        return {*j,j==a.begin()?-1:*std::prev(j)};\n    }\n    static void edit(std::vector<int>&\
    \ sorted,int old,int value) {\n        if (old==value) return;\n        sorted.erase(std::lower_bound(sorted.begin(),sorted.end(),old));\n\
    \        sorted.insert(std::lower_bound(sorted.begin(),sorted.end(),value),value);\n\
    \    }\n    void refresh(const Positions& a,Positions::const_iterator it) {\n\
    \        if (it==a.end()) return;\n        const auto i=*it;\n        const auto\
    \ [x,y]=previous(a,it);\n        auto& b=blocks_[i/width_];\n        edit(b.first,before_[i],x);\n\
    \        edit(b.second,before2_[i],y);\n        before_[i]=x;\n        before2_[i]=y;\n\
    \    }\n    void refresh_two(const Positions& a,Positions::const_iterator it)\
    \ {\n        if (it==a.end()) return;\n        refresh(a,it);\n        refresh(a,std::next(it));\n\
    \    }\n    template<bool Both>\n    std::pair<int,int> scan(int l,int r) const\
    \ {\n        if (l<0 || l>r || r>size()) throw std::out_of_range(\"distinct profile\
    \ range\");\n        int first=0,second=0,i=l;\n        auto one=[&](int p) {\n\
    \            first+=before_[p]<l;\n            if constexpr (Both) second+=before2_[p]<l;\n\
    \        };\n        while (i<r && i%width_) one(i++);\n        while (r-i>=width_)\
    \ {\n            const auto& b=blocks_[i/width_];\n            first+=static_cast<int>(std::lower_bound(b.first.begin(),b.first.end(),l)-b.first.begin());\n\
    \            if constexpr (Both)\n                second+=static_cast<int>(std::lower_bound(b.second.begin(),b.second.end(),l)-b.second.begin());\n\
    \            i+=width_;\n        }\n        while (i<r) one(i++);\n        return\
    \ {first,second};\n    }\npublic:\n    explicit OnlineRangeDistinctProfile(std::span<const\
    \ Key> a,int width=0,Less less=Less{})\n        :values_(input(a)),sets_(std::move(less)),width_(block_width(size(),width)),\n\
    \         before_(a.size()),before2_(a.size()),blocks_(size()/width_+(size()%width_!=0))\
    \ {\n        for (int i=0;i<size();++i) {\n            auto& p=sets_[values_[i]];\n\
    \            const auto it=p.emplace_hint(p.end(),i);\n            const auto\
    \ [x,y]=previous(p,it);\n            before_[i]=x; before2_[i]=y;\n          \
    \  auto& b=blocks_[i/width_];\n            b.first.push_back(x);\n           \
    \ b.second.push_back(y);\n        }\n        for (auto& b:blocks_) {\n       \
    \     std::sort(b.first.begin(),b.first.end());\n            std::sort(b.second.begin(),b.second.end());\n\
    \        }\n    }\n    int size() const { return static_cast<int>(values_.size());\
    \ }\n    Key get(int i) const { return values_.at(i); }\n    bool set(int i,const\
    \ Key& x) {\n        auto& old=values_.at(i);\n        auto a=sets_.find(old);\n\
    \        auto b=sets_.try_emplace(x).first;\n        if (a==b) return false;\n\
    \        auto& previous_group=a->second;\n        const auto after=previous_group.erase(previous_group.find(i));\n\
    \        refresh_two(previous_group,after);\n        if (previous_group.empty())\
    \ sets_.erase(a);\n\n        auto& new_group=b->second;\n        const auto it=new_group.insert(i).first;\n\
    \        refresh(new_group,it);\n        refresh_two(new_group,std::next(it));\n\
    \        old=x;\n        return true;\n    }\n    int distinct(int l,int r) const\
    \ { return scan<false>(l,r).first; }\n    Stats query(int l,int r) const {\n \
    \       const auto [first,second]=scan<true>(l,r);\n        const auto repeat=second-first;\n\
    \        return {first,first-repeat,repeat};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/OnlineRangeDistinctProfile.hpp
  requiredBy:
  - tests/daily_online_range_distinct_profile.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OnlineRangeDistinctProfile.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u30AA\u30F3\u30E9\u30A4\u30F3\u533A\u9593\
  \u7A2E\u985E\u6570\u3068\u4E00\u5EA6\u3060\u3051\u73FE\u308C\u308B\u5024"
---

ラベル列に点代入が加わる。
各照会時点の区間 $[l,r)$ に対し、異なるラベルの個数、一度だけ現れるラベルの個数、
二度以上現れるラベルの個数を求める。

## API

- `OnlineRangeDistinctProfile<Key,Less>(a,width,less)`：初期列とブロック長を指定する。既定の `width=0` は $\max(1,\lfloor\sqrt N\rfloor)$ を使う。正の幅は $N$ を超えてもよい。
- `set(i,x)`、`get(i)`：位置のラベルを代入・コピー取得する。比較上同じラベルへの代入では表現も更新せず `false`。別の位置にある比較同値な値は異なる表現を保持できる。
- `query(l,r)`：`{distinct,singletons,repeated}` の順に結果を返す。空区間はすべて $0$。
- `distinct(l,r)`：種類数のみを取得する。新しいラベルの事前登録は不要。
- `size()`：元の配列長。

ここで `repeated` は二度以上現れる**ラベルの種類数**であり、そうしたラベルの出現位置の総数ではない。
比較器は狭義弱順序で、互いを先行としない値を同じラベルとして数える。repeated + singletons = distinct。
位置と境界は 0 始まりで int の範囲内。逆転・範囲外の照会と範囲外の点操作は `std::out_of_range`、負のブロック長は `std::invalid_argument`、入力長が `INT_MAX` を超えると `std::length_error`。

前の答えに基づいて次の操作を復号する場合など、更新や照会を事前に読めない用途に使える。
更新・照会がすべて与えられる場合は `OfflineDynamicDistinctCount`、更新なしなら `OfflineDistinctCount` も使える。

## 計算量

$N>0$ 要素に対し、$B$ を設定した幅と $N$ の小さい方とする。構築 $O(N\log N)$、領域 $O(N)$。キーの比較・コピー・代入を定数時間とする。空列の構築・空区間の照会は定数時間。$N\le1$ の場合は定数時間。
点代入は $O(B+\log(N+1))$、長さ $L>0$ の区間照会は $O(\min(L,B)+(L/B)\log(B+1))$。端の部分だけ直接走査し、完全なブロックごとに二分探索する。
各位置の同値ラベルの直前と二つ前の位置を管理する。
照会区間の左端より前を指すものを数えると、各ラベルにつき最初の一件、または最初の二件だけが残り、両者の差が二度以上現れるラベルの個数になる。
