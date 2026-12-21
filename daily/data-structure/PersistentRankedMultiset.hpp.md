---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_temporal_rank_ranges.cpp
    title: tests/daily_temporal_rank_ranges.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRankedMultiset.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRankedMultiset.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentRankedMultiset.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRankedMultiset.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Key,class Less=std::less<Key>>\n\
    class PersistentRankedMultiset {\n    using S=std::size_t;\n    using I=std::uint32_t;\n\
    \    using U=std::uint64_t;\n    struct Node{U count=0;I left=0,right=0;};\n \
    \   std::vector<Key> keys_;\n    std::vector<Node> nodes_{Node{}};\n    std::vector<I>\
    \ roots_{0};\n    [[no_unique_address]] Less less_;\n\n    S rank(const Key& key)const{return\
    \ static_cast<S>(std::lower_bound(keys_.begin(),keys_.end(),key,less_)-keys_.begin());}\n\
    \    bool registered(S i,const Key& key)const{return i<keys_.size()&&!less_(key,keys_[i]);}\n\
    \    I save(Node a){\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentRankedMultiset nodes\");\n        nodes_.push_back(a);return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    I update(I p,S l,S r,S i,U amount,bool\
    \ less){\n        Node a=nodes_[p];a.count=less?a.count-amount:a.count+amount;\n\
    \        if(!a.count)return 0;\n        if(r-l>1){\n            S m=l+(r-l)/2;\n\
    \            if(i<m)a.left=update(a.left,l,m,i,amount,less);\n            else\
    \ a.right=update(a.right,m,r,i,amount,less);\n        }\n        return save(a);\n\
    \    }\n    U before(I p,S l,S r,S end)const{\n        if(!p||end<=l)return 0;\n\
    \        if(r<=end)return nodes_[p].count;\n        S m=l+(r-l)/2;\n        return\
    \ before(nodes_[p].left,l,m,end)+before(nodes_[p].right,m,r,end);\n    }\n   \
    \ U point(I p,S i)const{\n        for(S l=0,r=keys_.size();p&&r-l>1;){\n     \
    \       S m=l+(r-l)/2;\n            if(i<m){p=nodes_[p].left;r=m;}else{p=nodes_[p].right;l=m;}\n\
    \        }\n        return nodes_[p].count;\n    }\n\npublic:\n    using Version=S;\n\
    \    explicit PersistentRankedMultiset(std::vector<Key> keys,Less less={})\n \
    \       :keys_(std::move(keys)),less_(std::move(less)){\n        std::sort(keys_.begin(),keys_.end(),less_);\n\
    \        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key&a,const\
    \ Key&b){\n            return !less_(a,b)&&!less_(b,a);\n        }),keys_.end());\n\
    \    }\n    S versions()const{return roots_.size();}\n    U size(Version v)const{return\
    \ nodes_[roots_.at(v)].count;}\n    Version insert(Version v,const Key&key,U amount=1){\n\
    \        I p=roots_.at(v);\n        auto i=rank(key);\n        if(!registered(i,key))throw\
    \ std::invalid_argument(\"PersistentRankedMultiset key\");\n        if(amount>std::numeric_limits<U>::max()-nodes_[p].count)\n\
    \            throw std::overflow_error(\"PersistentRankedMultiset multiplicities\"\
    );\n        if(amount)p=update(p,0,keys_.size(),i,amount,false);\n        roots_.push_back(p);return\
    \ roots_.size()-1;\n    }\n    std::optional<Version> erase(Version v,const Key&key,U\
    \ amount=1){\n        I p=roots_.at(v);\n        auto i=rank(key);\n        if(!registered(i,key)||point(p,i)<amount)return\
    \ std::nullopt;\n        if(amount)p=update(p,0,keys_.size(),i,amount,true);\n\
    \        roots_.push_back(p);return roots_.size()-1;\n    }\n    U order_of_key(Version\
    \ v,const Key&key)const{return before(roots_.at(v),0,keys_.size(),rank(key));}\n\
    \    U count(Version v,const Key&key)const{\n        I p=roots_.at(v);auto i=rank(key);\n\
    \        return registered(i,key)?point(p,i):0;\n    }\n    std::optional<Key>\
    \ kth(Version v,U k)const{\n        I p=roots_.at(v);\n        if(k>=nodes_[p].count)return\
    \ std::nullopt;\n        S l=0,r=keys_.size();\n        while(r-l>1){\n      \
    \      S m=l+(r-l)/2;auto x=nodes_[p].left;U c=nodes_[x].count;\n            if(k<c){p=x;r=m;}else{k-=c;p=nodes_[p].right;l=m;}\n\
    \        }\n        return keys_[l];\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRankedMultiset.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRankedMultiset.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Key,class Less=std::less<Key>>\n\
    class PersistentRankedMultiset {\n    using S=std::size_t;\n    using I=std::uint32_t;\n\
    \    using U=std::uint64_t;\n    struct Node{U count=0;I left=0,right=0;};\n \
    \   std::vector<Key> keys_;\n    std::vector<Node> nodes_{Node{}};\n    std::vector<I>\
    \ roots_{0};\n    [[no_unique_address]] Less less_;\n\n    S rank(const Key& key)const{return\
    \ static_cast<S>(std::lower_bound(keys_.begin(),keys_.end(),key,less_)-keys_.begin());}\n\
    \    bool registered(S i,const Key& key)const{return i<keys_.size()&&!less_(key,keys_[i]);}\n\
    \    I save(Node a){\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentRankedMultiset nodes\");\n        nodes_.push_back(a);return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    I update(I p,S l,S r,S i,U amount,bool\
    \ less){\n        Node a=nodes_[p];a.count=less?a.count-amount:a.count+amount;\n\
    \        if(!a.count)return 0;\n        if(r-l>1){\n            S m=l+(r-l)/2;\n\
    \            if(i<m)a.left=update(a.left,l,m,i,amount,less);\n            else\
    \ a.right=update(a.right,m,r,i,amount,less);\n        }\n        return save(a);\n\
    \    }\n    U before(I p,S l,S r,S end)const{\n        if(!p||end<=l)return 0;\n\
    \        if(r<=end)return nodes_[p].count;\n        S m=l+(r-l)/2;\n        return\
    \ before(nodes_[p].left,l,m,end)+before(nodes_[p].right,m,r,end);\n    }\n   \
    \ U point(I p,S i)const{\n        for(S l=0,r=keys_.size();p&&r-l>1;){\n     \
    \       S m=l+(r-l)/2;\n            if(i<m){p=nodes_[p].left;r=m;}else{p=nodes_[p].right;l=m;}\n\
    \        }\n        return nodes_[p].count;\n    }\n\npublic:\n    using Version=S;\n\
    \    explicit PersistentRankedMultiset(std::vector<Key> keys,Less less={})\n \
    \       :keys_(std::move(keys)),less_(std::move(less)){\n        std::sort(keys_.begin(),keys_.end(),less_);\n\
    \        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key&a,const\
    \ Key&b){\n            return !less_(a,b)&&!less_(b,a);\n        }),keys_.end());\n\
    \    }\n    S versions()const{return roots_.size();}\n    U size(Version v)const{return\
    \ nodes_[roots_.at(v)].count;}\n    Version insert(Version v,const Key&key,U amount=1){\n\
    \        I p=roots_.at(v);\n        auto i=rank(key);\n        if(!registered(i,key))throw\
    \ std::invalid_argument(\"PersistentRankedMultiset key\");\n        if(amount>std::numeric_limits<U>::max()-nodes_[p].count)\n\
    \            throw std::overflow_error(\"PersistentRankedMultiset multiplicities\"\
    );\n        if(amount)p=update(p,0,keys_.size(),i,amount,false);\n        roots_.push_back(p);return\
    \ roots_.size()-1;\n    }\n    std::optional<Version> erase(Version v,const Key&key,U\
    \ amount=1){\n        I p=roots_.at(v);\n        auto i=rank(key);\n        if(!registered(i,key)||point(p,i)<amount)return\
    \ std::nullopt;\n        if(amount)p=update(p,0,keys_.size(),i,amount,true);\n\
    \        roots_.push_back(p);return roots_.size()-1;\n    }\n    U order_of_key(Version\
    \ v,const Key&key)const{return before(roots_.at(v),0,keys_.size(),rank(key));}\n\
    \    U count(Version v,const Key&key)const{\n        I p=roots_.at(v);auto i=rank(key);\n\
    \        return registered(i,key)?point(p,i):0;\n    }\n    std::optional<Key>\
    \ kth(Version v,U k)const{\n        I p=roots_.at(v);\n        if(k>=nodes_[p].count)return\
    \ std::nullopt;\n        S l=0,r=keys_.size();\n        while(r-l>1){\n      \
    \      S m=l+(r-l)/2;auto x=nodes_[p].left;U c=nodes_[x].count;\n            if(k<c){p=x;r=m;}else{k-=c;p=nodes_[p].right;l=m;}\n\
    \        }\n        return keys_[l];\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentRankedMultiset.hpp
  requiredBy:
  - tests/daily_temporal_rank_ranges.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/PersistentRankedMultiset.hpp
layout: document
title: "\u904E\u53BB\u7248\u304B\u3089\u5206\u5C90\u3059\u308B\u9806\u4F4D\u4ED8\u304D\
  \u591A\u91CD\u96C6\u5408"
---

登録済みキーに対し、過去の任意の多重集合の版から追加・削除して新しい版を作る。指定版で各キーの個数や指定順位の要素を求める。

## API

たとえば、同じ履歴から異なる荷物を追加した複数の分岐について、それぞれの重量中央値を求める。

- `PersistentRankedMultiset(keys,less)`：候補キーを登録し、空の版 $0$ を作る。
- `insert(v,key,amount=1)`：多重度を増やした新しい版番号を返します。未登録キーは `std::invalid_argument`、総数のあふれは `std::overflow_error`。
- `erase(v,key,amount=1)`：多重度を減らした新しい版番号を返します。個数不足・未登録なら `nullopt` で、版は作りません。
  どちらも登録済みキーへの `amount=0` は新しい版番号を発行し、多重集合は変えません。
- `size(v)` / `count(v,key)` / `order_of_key(v,key)`：要素総数・キーの個数・比較順で厳密に前の要素数。
- `kth(v,k)`：重複込みで $0$ 始まりの第 $k$ 要素。範囲外は `nullopt`。

`versions()` は初期版を含む版数。範囲外の版は `std::out_of_range`。版は番号だけなので、別インスタンスの版と取り違えないこと。内部ノードの番号が `uint32_t` を超える場合は `std::length_error`。
多重度・総数は `uint64_t`。比較は狭義弱順序で `const` から呼び出せること。比較上の同値を同じキーとし、`kth` は登録時に選んだ代表値を返します。
照会するキーは登録不要で、未登録キーの `count` は $0$。

## 計算量

登録に渡した候補数を $U$、異なるキー数を $V$ とすると、構築 $O(U\log U)$（$U\le1$ なら定数時間）。
更新は償却 $O(\log V)$、照会は $O(\log V)$（$V\le1$ なら定数時間）。
追加ノードは実際に多重度を変える成功更新あたり最大 $O(\log V)$（$V=1$ なら高々 1 個）。候補列に $O(U)$、各版番号の管理に $O(1)$ を使います。
