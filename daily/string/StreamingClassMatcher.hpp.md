---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_streaming_class_matcher.cpp
    title: tests/daily_streaming_class_matcher.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/StreamingClassMatcher.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingClassMatcher.hpp
  bundledCode: "#line 2 \"daily/string/StreamingClassMatcher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/StreamingClassMatcher.hpp.html\n\
    #include <algorithm>\n#include <bitset>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass StreamingClassMatcher {\n\
    \    using Word=std::uint64_t;\n    std::size_t size_,limit_,words_;\n    Word\
    \ last_=0;\n    std::vector<Word> masks_,states_;\n\npublic:\n    using Class=std::bitset<256>;\n\
    \n    explicit StreamingClassMatcher(std::span<const Class> pattern,std::size_t\
    \ limit=0)\n        : size_(pattern.size()),limit_(std::min(limit,size_)),words_(size_/64+(size_%64!=0))\
    \ {\n        if (!size_) return;\n        if (words_>masks_.max_size()/256 ||\
    \ limit_>=states_.max_size()/words_)\n            throw std::length_error(\"streaming\
    \ class matcher too large\");\n        last_=Word{1}<<((size_-1)%64);\n      \
    \  masks_.resize(256*words_);\n        states_.resize((limit_+1)*words_);\n  \
    \      for (std::size_t i=0;i<size_;++i) {\n            const auto bit=Word{1}<<(i%64);\n\
    \            for (std::size_t c=0;c<256;++c)\n                if (pattern[i][c])\
    \ masks_[c*words_+i/64]|=bit;\n        }\n    }\n    std::size_t length() const\
    \ { return size_; }\n    std::size_t limit() const { return limit_; }\n    void\
    \ reset() { std::fill(states_.begin(),states_.end(),0); }\n\n    // True iff a\
    \ match with at most limit() substitutions ends here.\n    bool push(unsigned\
    \ char c) {\n        if (!size_) return true;\n        const auto mask=std::size_t(c)*words_;\n\
    \        for (std::size_t e=limit_+1;e;) {\n            --e;\n            const\
    \ auto base=e*words_;\n            Word carry=1,lower_carry=1;\n            for\
    \ (std::size_t i=0;i<words_;++i) {\n                const Word old=states_[base+i],allowed=masks_[mask+i];\n\
    \                Word v=((old<<1)|carry)&allowed;\n                carry=old>>63;\n\
    \                if (e) {\n                    const Word lower=states_[base-words_+i];\n\
    \                    v|=((lower<<1)|lower_carry)&~allowed;\n                 \
    \   lower_carry=lower>>63;\n                }\n                states_[base+i]=v;\n\
    \            }\n        }\n        return (states_.back()&last_)!=0;\n    }\n\
    \    // Exact when within the configured limit, nullopt otherwise.\n    std::optional<std::size_t>\
    \ mismatches() const {\n        if (!size_) return 0;\n        for (std::size_t\
    \ e=0;e<=limit_;++e)\n            if (states_[(e+1)*words_-1]&last_) return e;\n\
    \        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingClassMatcher.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/StreamingClassMatcher.hpp.html\n\
    #include <algorithm>\n#include <bitset>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass StreamingClassMatcher {\n\
    \    using Word=std::uint64_t;\n    std::size_t size_,limit_,words_;\n    Word\
    \ last_=0;\n    std::vector<Word> masks_,states_;\n\npublic:\n    using Class=std::bitset<256>;\n\
    \n    explicit StreamingClassMatcher(std::span<const Class> pattern,std::size_t\
    \ limit=0)\n        : size_(pattern.size()),limit_(std::min(limit,size_)),words_(size_/64+(size_%64!=0))\
    \ {\n        if (!size_) return;\n        if (words_>masks_.max_size()/256 ||\
    \ limit_>=states_.max_size()/words_)\n            throw std::length_error(\"streaming\
    \ class matcher too large\");\n        last_=Word{1}<<((size_-1)%64);\n      \
    \  masks_.resize(256*words_);\n        states_.resize((limit_+1)*words_);\n  \
    \      for (std::size_t i=0;i<size_;++i) {\n            const auto bit=Word{1}<<(i%64);\n\
    \            for (std::size_t c=0;c<256;++c)\n                if (pattern[i][c])\
    \ masks_[c*words_+i/64]|=bit;\n        }\n    }\n    std::size_t length() const\
    \ { return size_; }\n    std::size_t limit() const { return limit_; }\n    void\
    \ reset() { std::fill(states_.begin(),states_.end(),0); }\n\n    // True iff a\
    \ match with at most limit() substitutions ends here.\n    bool push(unsigned\
    \ char c) {\n        if (!size_) return true;\n        const auto mask=std::size_t(c)*words_;\n\
    \        for (std::size_t e=limit_+1;e;) {\n            --e;\n            const\
    \ auto base=e*words_;\n            Word carry=1,lower_carry=1;\n            for\
    \ (std::size_t i=0;i<words_;++i) {\n                const Word old=states_[base+i],allowed=masks_[mask+i];\n\
    \                Word v=((old<<1)|carry)&allowed;\n                carry=old>>63;\n\
    \                if (e) {\n                    const Word lower=states_[base-words_+i];\n\
    \                    v|=((lower<<1)|lower_carry)&~allowed;\n                 \
    \   lower_carry=lower>>63;\n                }\n                states_[base+i]=v;\n\
    \            }\n        }\n        return (states_.back()&last_)!=0;\n    }\n\
    \    // Exact when within the configured limit, nullopt otherwise.\n    std::optional<std::size_t>\
    \ mismatches() const {\n        if (!size_) return 0;\n        for (std::size_t\
    \ e=0;e<=limit_;++e)\n            if (states_[(e+1)*words_-1]&last_) return e;\n\
    \        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/StreamingClassMatcher.hpp
  requiredBy:
  - tests/daily_streaming_class_matcher.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/StreamingClassMatcher.hpp
layout: document
title: "\u30D0\u30A4\u30C8\u96C6\u5408\u30D1\u30BF\u30FC\u30F3\u306E\u9010\u6B21\u7167\
  \u5408"
---

## 問題

パターンの各位置について許されるバイト集合と、不一致数の上限 $K$ が与えられる。本文を1バイトずつ受け取り、現在位置で終わる連続部分列がパターンに一致するかを求める。集合に含まれないバイトを1不一致と数え、挿入・削除は行わない。

## API

- `StreamingClassMatcher(pattern, k=0)`：各位置の集合を `span<const Class>`（`Class = std::bitset<256>`）で指定する。
  集合に含むバイトがなければ必ずその位置で1不一致。`length()` はパターン長、`limit()` はパターン長で上限を切った許容数を返す。
- `push(byte)`：1バイトを追加し、末尾で終わる長さ $M$ の照合結果を返す。同じインスタンスに続けて追加すれば、入力の分割位置をまたぐ一致も検出する。
- `mismatches()`：現在の末尾での実際の不一致数（上限以内の場合だけ取得可能）。本文が短いか上限を超える場合は `nullopt`。空パターンはすべての境界で0。
- `reset()`：本文の状態を空に戻す。パターンは変わらない。

~~~cpp
#include "daily/string/StreamingClassMatcher.hpp"
#include <cassert>
int main() {
    using M = eez::daily::StreamingClassMatcher;
    M::Class p[2];
    p[0].set('a').set('b');
    p[1].set('0').set('1');
    M matcher(p);
    assert(!matcher.push('b'));
    assert(matcher.push('1') && matcher.mismatches()==0);
}
~~~

## 計算量

パターン長を $M$、$W=\lceil M/64\rceil$、$E=\min(K,M)$ とする（空パターンは定数時間）。
構築時間 $O(256M+(E+1)W)$、領域 $O((256+E)W)$ ワード。
各バイトの追加とリセットは $O((E+1)W)$、不一致数の照会は $O(E+1)$。

許容集合をバイト別のマスクに変換し、許す不一致数ごとに Shift-And の状態を多倍長ビット列で更新する。
