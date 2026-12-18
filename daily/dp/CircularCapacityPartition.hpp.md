---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cyclic_and_interval_dp.cpp
    title: tests/daily_cyclic_and_interval_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/CircularCapacityPartition.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nclass CircularCapacityPartition {\n  \
    \  std::size_t n_;\n    bool possible_=true;\n    std::vector<std::vector<std::size_t>>\
    \ jump_;\n    void check(std::size_t start)const{\n        if(start>=n_)throw\
    \ std::out_of_range(\"circular partition start\");\n    }\npublic:\n    CircularCapacityPartition(std::span<const\
    \ std::uint64_t> a,std::uint64_t capacity):n_(a.size()){\n        if(n_>(std::numeric_limits<std::size_t>::max()-1)/2)\n\
    \            throw std::length_error(\"circular partition size\");\n        for(auto\
    \ x:a)if(x>capacity){possible_=false;return;}\n        if(!n_)return;\n      \
    \  const auto end=2*n_;\n        jump_.emplace_back(end+1,end);\n        std::uint64_t\
    \ weight=0;\n        std::size_t r=0;\n        for(std::size_t l=0;l<end;++l){\n\
    \            const auto bound=l+std::min(n_,end-l);\n            while(r<bound\
    \ && a[r%n_]<=capacity-weight)weight+=a[r++%n_];\n            jump_[0][l]=r;\n\
    \            weight-=a[l%n_];\n        }\n        const auto levels=std::size_t(std::bit_width(n_));\n\
    \        for(std::size_t b=1;b<levels;++b){\n            std::vector<std::size_t>\
    \ row(end+1);\n            for(std::size_t j=0;j<=end;++j)row[j]=jump_[b-1][jump_[b-1][j]];\n\
    \            jump_.push_back(std::move(row));\n        }\n    }\n    std::optional<std::size_t>\
    \ minimum_parts(std::size_t start) const {\n        check(start);\n        if(!possible_)return\
    \ std::nullopt;\n        auto at=start;\n        const auto end=start+n_;\n  \
    \      std::size_t count=0;\n        for(auto b=jump_.size();b--;)if(jump_[b][at]<end){\n\
    \            at=jump_[b][at];count+=std::size_t{1}<<b;\n        }\n        return\
    \ count+1;\n    }\n    std::optional<std::pair<std::size_t,std::size_t>> best_start()\
    \ const {\n        if(!n_ || !possible_)return std::nullopt;\n        std::pair<std::size_t,std::size_t>\
    \ ans{*minimum_parts(0),0};\n        for(std::size_t i=1;i<n_;++i)ans=std::min(ans,std::pair{*minimum_parts(i),i});\n\
    \        return ans; // (part count, start)\n    }\n    std::optional<std::vector<std::size_t>>\
    \ lengths(std::size_t start) const{\n        check(start);\n        if(!possible_)return\
    \ std::nullopt;\n        std::vector<std::size_t> ans;\n        const auto end=start+n_;\n\
    \        for(auto curr=start;curr<end;){\n            const auto after=std::min(end,jump_[0][curr]);\n\
    \            ans.push_back(after-curr);curr=after;\n        }\n        return\
    \ ans;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass CircularCapacityPartition {\n    std::size_t n_;\n    bool possible_=true;\n\
    \    std::vector<std::vector<std::size_t>> jump_;\n    void check(std::size_t\
    \ start)const{\n        if(start>=n_)throw std::out_of_range(\"circular partition\
    \ start\");\n    }\npublic:\n    CircularCapacityPartition(std::span<const std::uint64_t>\
    \ a,std::uint64_t capacity):n_(a.size()){\n        if(n_>(std::numeric_limits<std::size_t>::max()-1)/2)\n\
    \            throw std::length_error(\"circular partition size\");\n        for(auto\
    \ x:a)if(x>capacity){possible_=false;return;}\n        if(!n_)return;\n      \
    \  const auto end=2*n_;\n        jump_.emplace_back(end+1,end);\n        std::uint64_t\
    \ weight=0;\n        std::size_t r=0;\n        for(std::size_t l=0;l<end;++l){\n\
    \            const auto bound=l+std::min(n_,end-l);\n            while(r<bound\
    \ && a[r%n_]<=capacity-weight)weight+=a[r++%n_];\n            jump_[0][l]=r;\n\
    \            weight-=a[l%n_];\n        }\n        const auto levels=std::size_t(std::bit_width(n_));\n\
    \        for(std::size_t b=1;b<levels;++b){\n            std::vector<std::size_t>\
    \ row(end+1);\n            for(std::size_t j=0;j<=end;++j)row[j]=jump_[b-1][jump_[b-1][j]];\n\
    \            jump_.push_back(std::move(row));\n        }\n    }\n    std::optional<std::size_t>\
    \ minimum_parts(std::size_t start) const {\n        check(start);\n        if(!possible_)return\
    \ std::nullopt;\n        auto at=start;\n        const auto end=start+n_;\n  \
    \      std::size_t count=0;\n        for(auto b=jump_.size();b--;)if(jump_[b][at]<end){\n\
    \            at=jump_[b][at];count+=std::size_t{1}<<b;\n        }\n        return\
    \ count+1;\n    }\n    std::optional<std::pair<std::size_t,std::size_t>> best_start()\
    \ const {\n        if(!n_ || !possible_)return std::nullopt;\n        std::pair<std::size_t,std::size_t>\
    \ ans{*minimum_parts(0),0};\n        for(std::size_t i=1;i<n_;++i)ans=std::min(ans,std::pair{*minimum_parts(i),i});\n\
    \        return ans; // (part count, start)\n    }\n    std::optional<std::vector<std::size_t>>\
    \ lengths(std::size_t start) const{\n        check(start);\n        if(!possible_)return\
    \ std::nullopt;\n        std::vector<std::size_t> ans;\n        const auto end=start+n_;\n\
    \        for(auto curr=start;curr<end;){\n            const auto after=std::min(end,jump_[0][curr]);\n\
    \            ans.push_back(after-curr);curr=after;\n        }\n        return\
    \ ans;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/CircularCapacityPartition.hpp
  requiredBy:
  - tests/daily_cyclic_and_interval_dp.cpp
  timestamp: '2026-12-19 02:31:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/CircularCapacityPartition.hpp
layout: document
title: "\u5BB9\u91CF\u5236\u7D04\u4ED8\u304D\u306E\u5186\u74B0\u5217\u306E\u6700\u5C11\
  \u533A\u9593\u5206\u5272"
---

非負整数の円環列と容量に対して、指定位置から1周を切り開き、各区間の和が容量を超えない最少区間分割を求める。

## API

- `CircularCapacityPartition(a,capacity)`：すべての開始位置を照会できるように前処理する。
- `minimum_parts(start)` は指定位置からの最少区間数、`lengths(start)` は分割された区間の長さ列。
- `best_start()` は全開始位置の中での最適な `(区間数,開始位置)`。区間数同値なら最小の開始位置。実現不能なら `nullopt`。空列の全開始位置照会も `nullopt`。

## 制約（適用条件）

- 列要素・容量は符号なし64ビット。全列の合計が64ビットに収まらない場合も処理できる。要素が容量を超える入力は実現不能。
- 列長 $N$ で前処理・空間 $O(N\log(N+1))$。開始位置ごとの個数は $O(\log(N+1))$、復元は出力長に比例。最適開始位置の照会は $O(N\log(N+1))$。

検索例：円環を容量以内の区間に切る、全始点の最少分割、circular partition minimum groups under capacity.
