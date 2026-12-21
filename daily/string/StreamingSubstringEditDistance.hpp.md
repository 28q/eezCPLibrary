---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_streaming_substring_edit_distance.cpp
    title: tests/daily_streaming_substring_edit_distance.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/StreamingSubstringEditDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingSubstringEditDistance.hpp
  bundledCode: "#line 2 \"daily/string/StreamingSubstringEditDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/StreamingSubstringEditDistance.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class StreamingEditMode { any_suffix, entire_prefix\
    \ };\n\nclass StreamingSubstringEditDistance {\n    using Word=std::uint64_t;\n\
    \    std::size_t size_,words_,distance_,fed_=0;\n    StreamingEditMode mode_;\n\
    \    Word last_=0;\n    std::array<std::size_t,256> mask_index_{};\n    std::vector<Word>\
    \ masks_,pv_,mv_;\n\npublic:\n    explicit StreamingSubstringEditDistance(std::string_view\
    \ pattern,\n        StreamingEditMode mode=StreamingEditMode::any_suffix)\n  \
    \      : size_(pattern.size()),words_(size_/64+(size_%64!=0)),distance_(size_),mode_(mode)\
    \ {\n        if (!words_) return;\n        last_=Word{1}<<((size_-1)%64);\n  \
    \      std::size_t rows=1;\n        for (unsigned char c:pattern) if (!mask_index_[c])\
    \ mask_index_[c]=rows++;\n        if (words_>masks_.max_size()/rows) throw std::length_error(\"\
    edit distance masks too large\");\n        masks_.resize(rows*words_);\n     \
    \   for (std::size_t i=0;i<size_;++i)\n            masks_[mask_index_[static_cast<unsigned\
    \ char>(pattern[i])]*words_+i/64]|=Word{1}<<(i%64);\n        pv_.assign(words_,~Word{0});\n\
    \        mv_.assign(words_,0);\n    }\n    std::size_t distance() const { return\
    \ distance_; }\n    void reset() {\n        fed_=0;\n        distance_=size_;\n\
    \        std::fill(pv_.begin(),pv_.end(),~Word{0});\n        std::fill(mv_.begin(),mv_.end(),0);\n\
    \    }\n\n    std::size_t push(unsigned char c) {\n        const bool global=mode_==StreamingEditMode::entire_prefix;\n\
    \        if (global) {\n            if (fed_==std::numeric_limits<std::size_t>::max())\n\
    \                throw std::length_error(\"streamed prefix too long\");\n    \
    \        ++fed_;\n        }\n        if (!words_) return distance_=fed_;\n   \
    \     const auto mask=mask_index_[c]*words_;\n        Word carry=0,pos_carry=Word(global),neg_carry=0;\n\
    \        for (std::size_t i=0;i<words_;++i) {\n            const Word p=pv_[i],m=mv_[i],e=masks_[mask+i];\n\
    \            const Word xv=e|m;\n            const Word a=e&p,b=a+p,s=b+carry;\n\
    \            carry=Word(b<a || s<b);\n            const Word xh=(s^p)|e;\n   \
    \         Word ph=m|~(xh|p),mh=p&xh;\n            if (i+1==words_) {\n       \
    \         if (ph&last_) ++distance_;\n                if (mh&last_) --distance_;\n\
    \            }\n            const Word next_pos=ph>>63,next_neg=mh>>63;\n    \
    \        ph=(ph<<1)|pos_carry;\n            mh=(mh<<1)|neg_carry;\n          \
    \  pos_carry=next_pos; neg_carry=next_neg;\n            pv_[i]=mh|~(xv|ph);\n\
    \            mv_[i]=ph&xv;\n        }\n        return distance_;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingSubstringEditDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/StreamingSubstringEditDistance.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class StreamingEditMode { any_suffix, entire_prefix\
    \ };\n\nclass StreamingSubstringEditDistance {\n    using Word=std::uint64_t;\n\
    \    std::size_t size_,words_,distance_,fed_=0;\n    StreamingEditMode mode_;\n\
    \    Word last_=0;\n    std::array<std::size_t,256> mask_index_{};\n    std::vector<Word>\
    \ masks_,pv_,mv_;\n\npublic:\n    explicit StreamingSubstringEditDistance(std::string_view\
    \ pattern,\n        StreamingEditMode mode=StreamingEditMode::any_suffix)\n  \
    \      : size_(pattern.size()),words_(size_/64+(size_%64!=0)),distance_(size_),mode_(mode)\
    \ {\n        if (!words_) return;\n        last_=Word{1}<<((size_-1)%64);\n  \
    \      std::size_t rows=1;\n        for (unsigned char c:pattern) if (!mask_index_[c])\
    \ mask_index_[c]=rows++;\n        if (words_>masks_.max_size()/rows) throw std::length_error(\"\
    edit distance masks too large\");\n        masks_.resize(rows*words_);\n     \
    \   for (std::size_t i=0;i<size_;++i)\n            masks_[mask_index_[static_cast<unsigned\
    \ char>(pattern[i])]*words_+i/64]|=Word{1}<<(i%64);\n        pv_.assign(words_,~Word{0});\n\
    \        mv_.assign(words_,0);\n    }\n    std::size_t distance() const { return\
    \ distance_; }\n    void reset() {\n        fed_=0;\n        distance_=size_;\n\
    \        std::fill(pv_.begin(),pv_.end(),~Word{0});\n        std::fill(mv_.begin(),mv_.end(),0);\n\
    \    }\n\n    std::size_t push(unsigned char c) {\n        const bool global=mode_==StreamingEditMode::entire_prefix;\n\
    \        if (global) {\n            if (fed_==std::numeric_limits<std::size_t>::max())\n\
    \                throw std::length_error(\"streamed prefix too long\");\n    \
    \        ++fed_;\n        }\n        if (!words_) return distance_=fed_;\n   \
    \     const auto mask=mask_index_[c]*words_;\n        Word carry=0,pos_carry=Word(global),neg_carry=0;\n\
    \        for (std::size_t i=0;i<words_;++i) {\n            const Word p=pv_[i],m=mv_[i],e=masks_[mask+i];\n\
    \            const Word xv=e|m;\n            const Word a=e&p,b=a+p,s=b+carry;\n\
    \            carry=Word(b<a || s<b);\n            const Word xh=(s^p)|e;\n   \
    \         Word ph=m|~(xh|p),mh=p&xh;\n            if (i+1==words_) {\n       \
    \         if (ph&last_) ++distance_;\n                if (mh&last_) --distance_;\n\
    \            }\n            const Word next_pos=ph>>63,next_neg=mh>>63;\n    \
    \        ph=(ph<<1)|pos_carry;\n            mh=(mh<<1)|neg_carry;\n          \
    \  pos_carry=next_pos; neg_carry=next_neg;\n            pv_[i]=mh|~(xv|ph);\n\
    \            mv_[i]=ph&xv;\n        }\n        return distance_;\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/StreamingSubstringEditDistance.hpp
  requiredBy:
  - tests/daily_streaming_substring_edit_distance.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/StreamingSubstringEditDistance.hpp
layout: document
title: "\u30B9\u30C8\u30EA\u30FC\u30E0\u672B\u5C3E\u306B\u4E00\u81F4\u3059\u308B\u90E8\
  \u5206\u6587\u5B57\u5217\u306E\u7DE8\u96C6\u8DDD\u96E2"
---

## 問題

固定パターンと逐次入力されるバイト列に対して、入力の現在位置で終わる連続部分列との最小編集距離を求める。空の部分列も候補とし、挿入・削除・置換は各1回と数える。

## API

- `StreamingSubstringEditDistance(pattern, mode)`：既定の `StreamingEditMode::any_suffix` では入力の連続した接尾辞（空も含む）を自由に選ぶ。`entire_prefix` は入力済みの全体と比較する。
- `push(byte)`：1バイト追加後の距離を返す。`distance()`：現在の距離を `std::size_t` で返す。入力前はパターン長。空パターンなら `any_suffix` は常に $0$、`entire_prefix` は入力済みバイト数。
- `reset()`：本文の状態を空に戻す。パターンは変わらない。
- バイト単位で比較する。照合の開始位置や編集手順は返さない。`entire_prefix` では処理数が `SIZE_MAX` に達した後の追加が `std::length_error`。

~~~cpp
#include "daily/string/StreamingSubstringEditDistance.hpp"
#include <cassert>
int main() {
    eez::daily::StreamingSubstringEditDistance d("abc");
    for (unsigned char c : std::string_view("xxxab")) d.push(c);
    assert(d.distance()==1);
    assert(d.push('c')==0);
}
~~~

## 計算量

パターン長を $M$、異なるバイトの種類数を $A$、$W=\lceil M/64\rceil$ とする。
構築時間 $O(1+M+(A+1)W)$、領域 $O(1+(A+1)W)$ ワード（バイト表は固定長）。1バイト追加とリセットは $O(1+W)$。距離の参照と空パターンの操作は $O(1)$。

Myers のビットベクトル法で DP の隣接差分を保持する。入力のどこからでも照合を始める場合は、空パターンと入力済み全体を比較する境界値を常に0とする。
