---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_arithmetic_and_cyclic.cpp
    title: tests/daily_text_arithmetic_and_cyclic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "#line 2 \"daily/string/AnagramMatching.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::daily {\n\nclass AnagramMatching\
    \ {\n    std::array<std::size_t, 256> want_{};\n    std::size_t len_;\n    template<class\
    \ Visit>\n    void scan(std::string_view text, Visit visit) const {\n        if\
    \ (text.size() < len_) return;\n        if (!len_) {\n            if (text.size()\
    \ == std::numeric_limits<std::size_t>::max())\n                throw std::length_error(\"\
    too many empty windows\");\n            for (std::size_t l = 0; l <= text.size();\
    \ ++l) visit(l, std::size_t{0});\n            return;\n        }\n        std::array<std::size_t,\
    \ 256> have{};\n        std::size_t need = len_;\n        const auto add = [&](unsigned\
    \ char c) { if (have[c]++ < want_[c]) --need; };\n        const auto sub = [&](unsigned\
    \ char c) { if (--have[c] < want_[c]) ++need; };\n        for (std::size_t i =\
    \ 0; i < len_; ++i) add(static_cast<unsigned char>(text[i]));\n        visit(0,\
    \ need);\n        for (std::size_t i = len_; i < text.size(); ++i) {\n       \
    \     sub(static_cast<unsigned char>(text[i - len_]));\n            add(static_cast<unsigned\
    \ char>(text[i]));\n            visit(i - len_ + 1, need);\n        }\n    }\n\
    public:\n    explicit AnagramMatching(std::string_view pattern) : len_(pattern.size())\
    \ {\n        for (unsigned char c : pattern) ++want_[c];\n    }\n    std::vector<std::size_t>\
    \ replacement_costs(std::string_view text) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t, std::size_t d) { result.push_back(d);\
    \ });\n        return result;\n    }\n    std::vector<std::size_t> occurrences(std::string_view\
    \ text, std::size_t max_replacements = 0) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t i, std::size_t d) { if (d <= max_replacements)\
    \ result.push_back(i); });\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once\n// eez CP Library: https://github.com/28q/eezCPLibrary\n#include\
    \ <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <string_view>\n#include <vector>\n\nnamespace eez::daily {\n\nclass AnagramMatching\
    \ {\n    std::array<std::size_t, 256> want_{};\n    std::size_t len_;\n    template<class\
    \ Visit>\n    void scan(std::string_view text, Visit visit) const {\n        if\
    \ (text.size() < len_) return;\n        if (!len_) {\n            if (text.size()\
    \ == std::numeric_limits<std::size_t>::max())\n                throw std::length_error(\"\
    too many empty windows\");\n            for (std::size_t l = 0; l <= text.size();\
    \ ++l) visit(l, std::size_t{0});\n            return;\n        }\n        std::array<std::size_t,\
    \ 256> have{};\n        std::size_t need = len_;\n        const auto add = [&](unsigned\
    \ char c) { if (have[c]++ < want_[c]) --need; };\n        const auto sub = [&](unsigned\
    \ char c) { if (--have[c] < want_[c]) ++need; };\n        for (std::size_t i =\
    \ 0; i < len_; ++i) add(static_cast<unsigned char>(text[i]));\n        visit(0,\
    \ need);\n        for (std::size_t i = len_; i < text.size(); ++i) {\n       \
    \     sub(static_cast<unsigned char>(text[i - len_]));\n            add(static_cast<unsigned\
    \ char>(text[i]));\n            visit(i - len_ + 1, need);\n        }\n    }\n\
    public:\n    explicit AnagramMatching(std::string_view pattern) : len_(pattern.size())\
    \ {\n        for (unsigned char c : pattern) ++want_[c];\n    }\n    std::vector<std::size_t>\
    \ replacement_costs(std::string_view text) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t, std::size_t d) { result.push_back(d);\
    \ });\n        return result;\n    }\n    std::vector<std::size_t> occurrences(std::string_view\
    \ text, std::size_t max_replacements = 0) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t i, std::size_t d) { if (d <= max_replacements)\
    \ result.push_back(i); });\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/AnagramMatching.hpp
  requiredBy:
  - tests/daily_text_arithmetic_and_cyclic.cpp
  timestamp: '2026-12-19 02:13:58+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/AnagramMatching.hpp
layout: document
title: "\u30D0\u30A4\u30C8\u306E\u4E26\u3079\u66FF\u3048\u3092\u8A31\u3059\u30D1\u30BF\
  \u30FC\u30F3\u7167\u5408"
---

## 問題

パターン $P$ とテキスト $S$ に対して、長さ $|P|$ の各区間を並べ替えた後、$P$ と一致させるのに必要な最小置換数を求める。
置換上限以内で一致する開始位置も列挙できる。

## API

- `eez::daily::AnagramMatching(pattern)`：パターンのバイト頻度を前処理する。
- `replacement_costs(text)`：各開始位置の最小置換数を順に返す。
- `occurrences(text,max_replacements=0)`：上限以下の開始位置を0始まり昇順で返す。上限0なら完全なアナグラム照合。空パターンはすべての境界に一致する。

~~~cpp
#include "daily/string/AnagramMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::AnagramMatching index("abc");
    assert((index.occurrences("cbaebabacd") == std::vector<std::size_t>{0, 6}));
}
~~~

## 計算量

パターン長 $M$、テキスト長 $N$ に対して構築時間 $O(M+256)$、照会時間 $O(N+256)$。出力を除く空間 $O(256)$。
