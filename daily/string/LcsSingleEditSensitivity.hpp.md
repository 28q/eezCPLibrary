---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_lcs_single_edit_sensitivity.cpp
    title: tests/daily_lcs_single_edit_sensitivity.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LcsSingleEditSensitivity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LcsSingleEditSensitivity.hpp
  bundledCode: "#line 2 \"daily/string/LcsSingleEditSensitivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LcsSingleEditSensitivity.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass LcsSingleEditSensitivity {\npublic:\n    LcsSingleEditSensitivity(std::string_view\
    \ source,std::string_view target)\n        : n_(source.size()) {\n        const\
    \ Id m=target.size();\n        if (n_==std::numeric_limits<Id>::max() || m==std::numeric_limits<Id>::max()\
    \ ||\n            std::min(n_,m)>=std::numeric_limits<V>::max())\n           \
    \ throw std::length_error(\"LCS single-edit sensitivity length\");\n        symbol_.fill(none);\n\
    \        for (const unsigned char c:target) if (symbol_[c]==none) symbol_[c]=alphabet_++;\n\
    \        if (!alphabet_) return;\n\n        std::vector<V> pref;\n        if (n_+1>pref.max_size()/(m+1)\
    \ || n_+1>insert_.max_size()/alphabet_)\n            throw std::length_error(\"\
    LCS single-edit sensitivity storage\");\n        pref.resize((n_+1)*(m+1));\n\
    \        const auto f=[&](Id i,Id j)->V& {return pref[i*(m+1)+j];};\n        for\
    \ (Id i=0;i<n_;++i)\n            for (Id j=0;j<m;++j)\n                f(i+1,j+1)=std::max({f(i,j+1),f(i+1,j),V(f(i,j)+(source[i]==target[j]))});\n\
    \        baseline_=f(n_,m);\n        insert_.resize((n_+1)*alphabet_);\n     \
    \   replace_.resize(n_*alphabet_);\n        erase_.resize(n_);\n        std::vector<V>\
    \ suffix(m+1),cur(m+1);\n        for (Id i=n_+1;i-- >0;) {\n            if (i<n_)\
    \ {\n                auto& removed=erase_[i];\n                removed=f(i,m);\n\
    \                for (Id j=0;j<m;++j) {\n                    removed=std::max(removed,V(f(i,j)+suffix[j]));\n\
    \                    auto& cell=replace_[i*alphabet_+symbol_[static_cast<unsigned\
    \ char>(target[j])]];\n                    cell=std::max(cell,V(f(i,j)+1+suffix[j+1]));\n\
    \                }\n                for (Id j=m;j-- >0;)\n                   \
    \ cur[j]=std::max({suffix[j],cur[j+1],V(suffix[j+1]+(source[i]==target[j]))});\n\
    \                suffix.swap(cur);\n            }\n            for (Id j=0;j<m;++j)\
    \ {\n                auto& cell=insert_[i*alphabet_+symbol_[static_cast<unsigned\
    \ char>(target[j])]];\n                cell=std::max(cell,V(f(i,j)+1+suffix[j+1]));\n\
    \            }\n        }\n    }\n\n    std::size_t source_size() const { return\
    \ n_; }\n    std::uint32_t baseline() const { return baseline_; }\n\n    std::uint32_t\
    \ after_insert(std::size_t i,unsigned char c) const {\n        if (i>n_) throw\
    \ std::out_of_range(\"LCS single-edit insertion position\");\n        const auto\
    \ k=symbol_[c];\n        return k==none ? baseline_ : std::max(baseline_,insert_[i*alphabet_+k]);\n\
    \    }\n    std::uint32_t after_erase(std::size_t i) const {\n        if (i>=n_)\
    \ throw std::out_of_range(\"LCS single-edit deletion position\");\n        return\
    \ alphabet_ ? erase_[i] : 0;\n    }\n    std::uint32_t after_replace(std::size_t\
    \ i,unsigned char c) const {\n        const auto skipped=after_erase(i);\n   \
    \     const auto k=symbol_[c];\n        return k==none ? skipped : std::max(skipped,replace_[i*alphabet_+k]);\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using V=std::uint32_t;\n  \
    \  static constexpr Id none=256;\n    Id n_,alphabet_=0;\n    V baseline_=0;\n\
    \    std::array<Id,256> symbol_{};\n    std::vector<V> insert_,replace_,erase_;\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LcsSingleEditSensitivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LcsSingleEditSensitivity.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass LcsSingleEditSensitivity {\npublic:\n    LcsSingleEditSensitivity(std::string_view\
    \ source,std::string_view target)\n        : n_(source.size()) {\n        const\
    \ Id m=target.size();\n        if (n_==std::numeric_limits<Id>::max() || m==std::numeric_limits<Id>::max()\
    \ ||\n            std::min(n_,m)>=std::numeric_limits<V>::max())\n           \
    \ throw std::length_error(\"LCS single-edit sensitivity length\");\n        symbol_.fill(none);\n\
    \        for (const unsigned char c:target) if (symbol_[c]==none) symbol_[c]=alphabet_++;\n\
    \        if (!alphabet_) return;\n\n        std::vector<V> pref;\n        if (n_+1>pref.max_size()/(m+1)\
    \ || n_+1>insert_.max_size()/alphabet_)\n            throw std::length_error(\"\
    LCS single-edit sensitivity storage\");\n        pref.resize((n_+1)*(m+1));\n\
    \        const auto f=[&](Id i,Id j)->V& {return pref[i*(m+1)+j];};\n        for\
    \ (Id i=0;i<n_;++i)\n            for (Id j=0;j<m;++j)\n                f(i+1,j+1)=std::max({f(i,j+1),f(i+1,j),V(f(i,j)+(source[i]==target[j]))});\n\
    \        baseline_=f(n_,m);\n        insert_.resize((n_+1)*alphabet_);\n     \
    \   replace_.resize(n_*alphabet_);\n        erase_.resize(n_);\n        std::vector<V>\
    \ suffix(m+1),cur(m+1);\n        for (Id i=n_+1;i-- >0;) {\n            if (i<n_)\
    \ {\n                auto& removed=erase_[i];\n                removed=f(i,m);\n\
    \                for (Id j=0;j<m;++j) {\n                    removed=std::max(removed,V(f(i,j)+suffix[j]));\n\
    \                    auto& cell=replace_[i*alphabet_+symbol_[static_cast<unsigned\
    \ char>(target[j])]];\n                    cell=std::max(cell,V(f(i,j)+1+suffix[j+1]));\n\
    \                }\n                for (Id j=m;j-- >0;)\n                   \
    \ cur[j]=std::max({suffix[j],cur[j+1],V(suffix[j+1]+(source[i]==target[j]))});\n\
    \                suffix.swap(cur);\n            }\n            for (Id j=0;j<m;++j)\
    \ {\n                auto& cell=insert_[i*alphabet_+symbol_[static_cast<unsigned\
    \ char>(target[j])]];\n                cell=std::max(cell,V(f(i,j)+1+suffix[j+1]));\n\
    \            }\n        }\n    }\n\n    std::size_t source_size() const { return\
    \ n_; }\n    std::uint32_t baseline() const { return baseline_; }\n\n    std::uint32_t\
    \ after_insert(std::size_t i,unsigned char c) const {\n        if (i>n_) throw\
    \ std::out_of_range(\"LCS single-edit insertion position\");\n        const auto\
    \ k=symbol_[c];\n        return k==none ? baseline_ : std::max(baseline_,insert_[i*alphabet_+k]);\n\
    \    }\n    std::uint32_t after_erase(std::size_t i) const {\n        if (i>=n_)\
    \ throw std::out_of_range(\"LCS single-edit deletion position\");\n        return\
    \ alphabet_ ? erase_[i] : 0;\n    }\n    std::uint32_t after_replace(std::size_t\
    \ i,unsigned char c) const {\n        const auto skipped=after_erase(i);\n   \
    \     const auto k=symbol_[c];\n        return k==none ? skipped : std::max(skipped,replace_[i*alphabet_+k]);\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using V=std::uint32_t;\n  \
    \  static constexpr Id none=256;\n    Id n_,alphabet_=0;\n    V baseline_=0;\n\
    \    std::array<Id,256> symbol_{};\n    std::vector<V> insert_,replace_,erase_;\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LcsSingleEditSensitivity.hpp
  requiredBy:
  - tests/daily_lcs_single_edit_sensitivity.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LcsSingleEditSensitivity.hpp
layout: document
title: "\u4E00\u6587\u5B57\u306E\u633F\u5165\u30FB\u524A\u9664\u30FB\u7F6E\u63DB\u5F8C\
  \u306E\u6700\u9577\u5171\u901A\u90E8\u5206\u5217\u9577"
---

## 問題

2つの固定バイト列 $A,B$ に対して、$A$ に指定した1文字の挿入・削除・置換をした場合の最長共通部分列長を求める。
各照会の変更は独立で、別の照会に持ち越さない。

## API

- `eez::daily::LcsSingleEditSensitivity(source,target)`：基準列を前処理する。`source_size()` は変更対象の長さ、`baseline()` は変更前のLCS長。
- `after_insert(i,ch)`：0始まりの位置 $i$ の手前に1バイトを挿入。列長の位置への挿入は末尾追加。
- `after_erase(i)`、`after_replace(i,ch)`：元の 0-indexed 位置 $i$（$0\le i<N$）を削除・置換する。$B$ に現れないバイトの挿入では基準値と等しく、そのバイトへの置換では削除と同じ結果。
- 区間ではなく部分列への一致。値は `uint32_t`。位置が範囲外なら `out_of_range`。表の大きさや長さが型の上限を超えると `length_error`。

~~~cpp
#include "daily/string/LcsSingleEditSensitivity.hpp"
#include <cassert>
int main() {
    const eez::daily::LcsSingleEditSensitivity index("ac","abc");
    assert(index.baseline()==2 && index.after_insert(1,'b')==3);
    assert(index.after_erase(1)==1 && index.after_replace(1,'b')==2);
}
~~~

## 計算量

編集位置の前後と、$B$ の分割位置の前後を別々に照合する。
挿入・置換した文字を使う場合は、$B$ の対応文字ごとに前後のLCSを足す。使わない場合は、その文字を飛ばす。

長さ $N,M$、$B$ の異なるバイト数 $D$ に対して両方が非空なら前処理時間 $O(NM)$、ピーク領域も同じ。$N=0$ では $M$ に対して線形。
保存領域 $O((N+1)(D+1))$、各照会 $O(1)$。$B$ が空なら DP 表を作らず、構築・領域とも定数で、正しい位置への照会はすべて $0$。
