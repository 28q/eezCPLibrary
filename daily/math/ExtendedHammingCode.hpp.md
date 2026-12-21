---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rk45_hamming.cpp
    title: tests/daily_rk45_hamming.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/ExtendedHammingCode.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/ExtendedHammingCode.hpp
  bundledCode: "#line 2 \"daily/math/ExtendedHammingCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedHammingCode.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nclass ExtendedHammingCode {\n    using U=std::uint64_t;\n\
    \    unsigned data_bits_,body_bits_;\n\n    static unsigned syndrome(U word) noexcept\
    \ {\n        unsigned s=0;\n        for (;word;word&=word-1) s^=static_cast<unsigned>(std::countr_zero(word))+1;\n\
    \        return s;\n    }\n\npublic:\n    enum class Status { clean, corrected,\
    \ uncorrectable };\n    struct Decoded {\n        Status status;\n        std::optional<U>\
    \ data,word;\n        std::optional<unsigned> corrected_bit;\n    };\n\n    explicit\
    \ ExtendedHammingCode(unsigned data_bits):data_bits_(data_bits),body_bits_(0)\
    \ {\n        if (data_bits==0||data_bits>57) throw std::invalid_argument(\"Hamming\
    \ data width\");\n        unsigned checks=0;\n        while ((1U<<checks)<data_bits+checks+1)\
    \ ++checks;\n        body_bits_=data_bits+checks;\n    }\n\n    unsigned data_bits()\
    \ const noexcept { return data_bits_; }\n    unsigned word_bits() const noexcept\
    \ { return body_bits_+1; }\n\n    U encode(U data) const {\n        if (data>>data_bits_)\
    \ throw std::invalid_argument(\"Hamming data does not fit\");\n        U word=0;\n\
    \        for (unsigned p=1;p<=body_bits_;++p)\n            if (!std::has_single_bit(p))\
    \ {\n                word|=(data&1)<<(p-1);\n                data>>=1;\n     \
    \       }\n        const auto s=syndrome(word);\n        for (unsigned check=1;check<=body_bits_;check<<=1)\n\
    \            if (s&check) word|=U{1}<<(check-1);\n        if (std::popcount(word)%2)\
    \ word|=U{1}<<body_bits_;\n        return word;\n    }\n\n    Decoded decode(U\
    \ word) const {\n        if (word_bits()<64&&(word>>word_bits()))\n          \
    \  throw std::invalid_argument(\"Hamming word does not fit\");\n        const\
    \ auto s=syndrome(word&((U{1}<<body_bits_)-1));\n        const bool odd=std::popcount(word)%2;\n\
    \        if ((s&&!odd)||s>body_bits_)\n            return {Status::uncorrectable,std::nullopt,std::nullopt,std::nullopt};\n\
    \        std::optional<unsigned> corrected;\n        if (odd) {\n            corrected=s?s-1:body_bits_;\n\
    \            word^=U{1}<<*corrected;\n        }\n        U data=0;\n        unsigned\
    \ bit=0;\n        for (unsigned p=1;p<=body_bits_;++p)\n            if (!std::has_single_bit(p))\
    \ {\n                data|=((word>>(p-1))&1)<<bit;\n                ++bit;\n \
    \           }\n        return {odd?Status::corrected:Status::clean,data,word,corrected};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ExtendedHammingCode.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/ExtendedHammingCode.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nclass ExtendedHammingCode {\n    using U=std::uint64_t;\n\
    \    unsigned data_bits_,body_bits_;\n\n    static unsigned syndrome(U word) noexcept\
    \ {\n        unsigned s=0;\n        for (;word;word&=word-1) s^=static_cast<unsigned>(std::countr_zero(word))+1;\n\
    \        return s;\n    }\n\npublic:\n    enum class Status { clean, corrected,\
    \ uncorrectable };\n    struct Decoded {\n        Status status;\n        std::optional<U>\
    \ data,word;\n        std::optional<unsigned> corrected_bit;\n    };\n\n    explicit\
    \ ExtendedHammingCode(unsigned data_bits):data_bits_(data_bits),body_bits_(0)\
    \ {\n        if (data_bits==0||data_bits>57) throw std::invalid_argument(\"Hamming\
    \ data width\");\n        unsigned checks=0;\n        while ((1U<<checks)<data_bits+checks+1)\
    \ ++checks;\n        body_bits_=data_bits+checks;\n    }\n\n    unsigned data_bits()\
    \ const noexcept { return data_bits_; }\n    unsigned word_bits() const noexcept\
    \ { return body_bits_+1; }\n\n    U encode(U data) const {\n        if (data>>data_bits_)\
    \ throw std::invalid_argument(\"Hamming data does not fit\");\n        U word=0;\n\
    \        for (unsigned p=1;p<=body_bits_;++p)\n            if (!std::has_single_bit(p))\
    \ {\n                word|=(data&1)<<(p-1);\n                data>>=1;\n     \
    \       }\n        const auto s=syndrome(word);\n        for (unsigned check=1;check<=body_bits_;check<<=1)\n\
    \            if (s&check) word|=U{1}<<(check-1);\n        if (std::popcount(word)%2)\
    \ word|=U{1}<<body_bits_;\n        return word;\n    }\n\n    Decoded decode(U\
    \ word) const {\n        if (word_bits()<64&&(word>>word_bits()))\n          \
    \  throw std::invalid_argument(\"Hamming word does not fit\");\n        const\
    \ auto s=syndrome(word&((U{1}<<body_bits_)-1));\n        const bool odd=std::popcount(word)%2;\n\
    \        if ((s&&!odd)||s>body_bits_)\n            return {Status::uncorrectable,std::nullopt,std::nullopt,std::nullopt};\n\
    \        std::optional<unsigned> corrected;\n        if (odd) {\n            corrected=s?s-1:body_bits_;\n\
    \            word^=U{1}<<*corrected;\n        }\n        U data=0;\n        unsigned\
    \ bit=0;\n        for (unsigned p=1;p<=body_bits_;++p)\n            if (!std::has_single_bit(p))\
    \ {\n                data|=((word>>(p-1))&1)<<bit;\n                ++bit;\n \
    \           }\n        return {odd?Status::corrected:Status::clean,data,word,corrected};\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/ExtendedHammingCode.hpp
  requiredBy:
  - tests/daily_rk45_hamming.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/ExtendedHammingCode.hpp
layout: document
title: "\u62E1\u5F35 Hamming \u7B26\u53F7"
---

## 問題

固定長のビット列を符号化し、受信した符号語から 1 ビット誤りを訂正し、2 ビット誤りを検出する。

## API

- `ExtendedHammingCode(data_bits)`: データ幅は1〜57ビット。`data_bits()` はデータ幅、`word_bits()` は全体パリティを含む符号語幅を返す。57ビットのデータでは符号語は64ビット。
- `encode(data)`: `std::uint64_t` に収めたデータを一つの符号語にする。上位の余分なビットを切り捨てず、不正として拒否する。
- `decode(word)`: `Decoded::status` は `ExtendedHammingCode::Status::{clean,corrected,uncorrectable}` のいずれか。
  前二者では `data` と修正後の `word` が有効。訂正時のみ `corrected_bit` に最下位から0始まりの番号が入り、全体パリティの訂正も含む。訂正不能では3つの optional は全て空。
- 範囲外の幅や、規定の幅を超える入力は `std::invalid_argument`（受信データの訂正不能とは別）。

誤りが高々 2 ビットの場合の設計。3 ビット以上では誤訂正や見逃しがありうる。
検査ビットは 1-indexed の 2 の冪の位置、全体パリティは最上位ビット。
余った上位位置は含めない短縮符号を作る。

## 計算量

符号語幅を $B$ とすると符号化・復号ともに時間 $O(B)$、追加空間 $O(1)$。
1 ビット誤りではその位置がシンドロームとして現れる。全体パリティで奇数・偶数を区別するため、
2 ビット誤りを 1 ビットと取り違えない。

## 使用例

~~~cpp
#include "daily/math/ExtendedHammingCode.hpp"
#include <cassert>
int main() {
    const eez::daily::ExtendedHammingCode code(4);
    const auto word=code.encode(11);
    auto corrected=code.decode(word^4);
    assert(corrected.data==11&&corrected.corrected_bit==2);
    assert(!code.decode(word^5).data);
}
~~~
