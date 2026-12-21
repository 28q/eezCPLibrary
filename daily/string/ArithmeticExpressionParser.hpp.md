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
    - https://28q.github.io/eezCPLibrary/daily/string/ArithmeticExpressionParser.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ArithmeticExpressionParser.hpp
  bundledCode: "#line 2 \"daily/string/ArithmeticExpressionParser.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ArithmeticExpressionParser.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class ArithmeticTokenKind\
    \ {\n    integer, identifier, add, subtract, multiply, divide, remainder, power,\
    \ positive, negative\n};\nstruct ArithmeticToken { ArithmeticTokenKind kind; std::size_t\
    \ begin, end; };\nstruct ArithmeticParse {\n    std::vector<ArithmeticToken> postfix;\n\
    \    std::optional<std::size_t> error_at;\n};\n\ninline ArithmeticParse parse_arithmetic_expression(std::string_view\
    \ input) {\n    using K = ArithmeticTokenKind;\n    struct Op { bool parenthesis;\
    \ ArithmeticToken token; };\n    std::vector<Op> stack;\n    ArithmeticParse out;\n\
    \    const auto prec = [](K k) {\n        if (k == K::add || k == K::subtract)\
    \ return 1;\n        if (k == K::multiply || k == K::divide || k == K::remainder)\
    \ return 2;\n        if (k == K::positive || k == K::negative) return 3;\n   \
    \     return 4;\n    };\n    const auto digit = [](char c) { return '0' <= c &&\
    \ c <= '9'; };\n    const auto alphabet = [](char c) {\n        return ('a' <=\
    \ c && c <= 'z') || ('A' <= c && c <= 'Z') || c == '_';\n    };\n    const auto\
    \ error = [](std::size_t i) { return ArithmeticParse{{}, i}; };\n    const auto\
    \ pop = [&] { out.postfix.push_back(stack.back().token); stack.pop_back(); };\n\
    \    bool operand = true;\n    for (std::size_t i = 0; i < input.size();) {\n\
    \        const char c = input[i];\n        if (c == ' ' || c == '\\t' || c ==\
    \ '\\n' || c == '\\r' || c == '\\f' || c == '\\v') { ++i; continue; }\n      \
    \  if (operand) {\n            if (c == '(' || c == '-' || c == '+') {\n     \
    \           stack.push_back({c == '(', {c == '-' ? K::negative : K::positive,\
    \ i, i + 1}});\n                ++i;\n                continue;\n            }\n\
    \            if (!digit(c) && !alphabet(c)) return error(i);\n            const\
    \ auto l = i++;\n            if (digit(c)) {\n                while (i < input.size()\
    \ && digit(input[i])) ++i;\n                out.postfix.push_back({K::integer,\
    \ l, i});\n            } else {\n                while (i < input.size() && (digit(input[i])\
    \ || alphabet(input[i]))) ++i;\n                out.postfix.push_back({K::identifier,\
    \ l, i});\n            }\n            operand = false;\n        } else {\n   \
    \         if (c == ')') {\n                while (!stack.empty() && !stack.back().parenthesis)\
    \ pop();\n                if (stack.empty()) return error(i);\n              \
    \  stack.pop_back();\n                ++i;\n                continue;\n      \
    \      }\n            K token;\n            switch (c) {\n                case\
    \ '+': token = K::add; break;\n                case '-': token = K::subtract;\
    \ break;\n                case '*': token = K::multiply; break;\n            \
    \    case '/': token = K::divide; break;\n                case '%': token = K::remainder;\
    \ break;\n                case '^': token = K::power; break;\n               \
    \ default: return error(i);\n            }\n            while (!stack.empty()\
    \ && !stack.back().parenthesis) {\n                const int a = prec(stack.back().token.kind),\
    \ b = prec(token);\n                if (a < b || (a == b && token == K::power))\
    \ break;\n                pop();\n            }\n            stack.push_back({false,\
    \ {token, i, i + 1}});\n            ++i;\n            operand = true;\n      \
    \  }\n    }\n    if (operand) return error(input.size());\n    while (!stack.empty())\
    \ {\n        if (stack.back().parenthesis) return error(stack.back().token.begin);\n\
    \        pop();\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ArithmeticExpressionParser.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ArithmeticExpressionParser.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class ArithmeticTokenKind\
    \ {\n    integer, identifier, add, subtract, multiply, divide, remainder, power,\
    \ positive, negative\n};\nstruct ArithmeticToken { ArithmeticTokenKind kind; std::size_t\
    \ begin, end; };\nstruct ArithmeticParse {\n    std::vector<ArithmeticToken> postfix;\n\
    \    std::optional<std::size_t> error_at;\n};\n\ninline ArithmeticParse parse_arithmetic_expression(std::string_view\
    \ input) {\n    using K = ArithmeticTokenKind;\n    struct Op { bool parenthesis;\
    \ ArithmeticToken token; };\n    std::vector<Op> stack;\n    ArithmeticParse out;\n\
    \    const auto prec = [](K k) {\n        if (k == K::add || k == K::subtract)\
    \ return 1;\n        if (k == K::multiply || k == K::divide || k == K::remainder)\
    \ return 2;\n        if (k == K::positive || k == K::negative) return 3;\n   \
    \     return 4;\n    };\n    const auto digit = [](char c) { return '0' <= c &&\
    \ c <= '9'; };\n    const auto alphabet = [](char c) {\n        return ('a' <=\
    \ c && c <= 'z') || ('A' <= c && c <= 'Z') || c == '_';\n    };\n    const auto\
    \ error = [](std::size_t i) { return ArithmeticParse{{}, i}; };\n    const auto\
    \ pop = [&] { out.postfix.push_back(stack.back().token); stack.pop_back(); };\n\
    \    bool operand = true;\n    for (std::size_t i = 0; i < input.size();) {\n\
    \        const char c = input[i];\n        if (c == ' ' || c == '\\t' || c ==\
    \ '\\n' || c == '\\r' || c == '\\f' || c == '\\v') { ++i; continue; }\n      \
    \  if (operand) {\n            if (c == '(' || c == '-' || c == '+') {\n     \
    \           stack.push_back({c == '(', {c == '-' ? K::negative : K::positive,\
    \ i, i + 1}});\n                ++i;\n                continue;\n            }\n\
    \            if (!digit(c) && !alphabet(c)) return error(i);\n            const\
    \ auto l = i++;\n            if (digit(c)) {\n                while (i < input.size()\
    \ && digit(input[i])) ++i;\n                out.postfix.push_back({K::integer,\
    \ l, i});\n            } else {\n                while (i < input.size() && (digit(input[i])\
    \ || alphabet(input[i]))) ++i;\n                out.postfix.push_back({K::identifier,\
    \ l, i});\n            }\n            operand = false;\n        } else {\n   \
    \         if (c == ')') {\n                while (!stack.empty() && !stack.back().parenthesis)\
    \ pop();\n                if (stack.empty()) return error(i);\n              \
    \  stack.pop_back();\n                ++i;\n                continue;\n      \
    \      }\n            K token;\n            switch (c) {\n                case\
    \ '+': token = K::add; break;\n                case '-': token = K::subtract;\
    \ break;\n                case '*': token = K::multiply; break;\n            \
    \    case '/': token = K::divide; break;\n                case '%': token = K::remainder;\
    \ break;\n                case '^': token = K::power; break;\n               \
    \ default: return error(i);\n            }\n            while (!stack.empty()\
    \ && !stack.back().parenthesis) {\n                const int a = prec(stack.back().token.kind),\
    \ b = prec(token);\n                if (a < b || (a == b && token == K::power))\
    \ break;\n                pop();\n            }\n            stack.push_back({false,\
    \ {token, i, i + 1}});\n            ++i;\n            operand = true;\n      \
    \  }\n    }\n    if (operand) return error(input.size());\n    while (!stack.empty())\
    \ {\n        if (stack.back().parenthesis) return error(stack.back().token.begin);\n\
    \        pop();\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ArithmeticExpressionParser.hpp
  requiredBy:
  - tests/daily_text_arithmetic_and_cyclic.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ArithmeticExpressionParser.hpp
layout: document
title: "\u7B97\u8853\u5F0F\u306E\u512A\u5148\u9806\u4F4D\u3092\u53CD\u6620\u3057\u305F\
  \u5F8C\u7F6E\u8A18\u6CD5\u3078\u306E\u5909\u63DB"
---

## 問題

整数リテラルと識別子を含む中置算術式に対して、構文が正しければ元の位置を残した後置記法に変換し、誤りがあればその位置を求める。

## API

- `eez::daily::parse_arithmetic_expression(s)`：結果の `postfix` は `{kind,begin,end}` の列。位置は元の式の0始まりのバイト添字による半開区間。構文エラー時は `error_at` に検出位置を返し、後置列は空。入力末尾でオペランドが必要なら `error_at == s.size()`。
- 演算子は二項 `+ - * / % ^`、単項 `+ -` と括弧。冪は右結合、ほかの二項演算子は左結合。 `-2^2` は `-(2^2)`、`2^-3` は `2^(-3)`。
- リテラルは十進数字列。識別子は ASCII の英字またはアンダースコアで始まり、以降に十進数字も使える。ASCII の空白は読み飛ばす。評価・数値範囲の判定・暗黙の乗算は行わない。

~~~cpp
#include "daily/string/ArithmeticExpressionParser.hpp"
#include <cassert>
int main() {
    using K = eez::daily::ArithmeticTokenKind;
    const auto x = eez::daily::parse_arithmetic_expression("-2^x");
    assert(!x.error_at && x.postfix.size() == 4);
    assert(x.postfix[2].kind == K::power && x.postfix[3].kind == K::negative);
}
~~~

## 計算量

入力のバイト長 $N$ に対して時間・追加空間ともに $O(N)$。空入力も構文エラーで、検出位置は0。
