#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ArithmeticExpressionParser.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ArithmeticExpressionParser.hpp.html
#include <cstddef>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

enum class ArithmeticTokenKind {
    integer, identifier, add, subtract, multiply, divide, remainder, power, positive, negative
};
struct ArithmeticToken { ArithmeticTokenKind kind; std::size_t begin, end; };
struct ArithmeticParse {
    std::vector<ArithmeticToken> postfix;
    std::optional<std::size_t> error_at;
};

inline ArithmeticParse parse_arithmetic_expression(std::string_view input) {
    using K = ArithmeticTokenKind;
    struct Op { bool parenthesis; ArithmeticToken token; };
    std::vector<Op> stack;
    ArithmeticParse out;
    const auto prec = [](K k) {
        if (k == K::add || k == K::subtract) return 1;
        if (k == K::multiply || k == K::divide || k == K::remainder) return 2;
        if (k == K::positive || k == K::negative) return 3;
        return 4;
    };
    const auto digit = [](char c) { return '0' <= c && c <= '9'; };
    const auto alphabet = [](char c) {
        return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z') || c == '_';
    };
    const auto error = [](std::size_t i) { return ArithmeticParse{{}, i}; };
    const auto pop = [&] { out.postfix.push_back(stack.back().token); stack.pop_back(); };
    bool operand = true;
    for (std::size_t i = 0; i < input.size();) {
        const char c = input[i];
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v') { ++i; continue; }
        if (operand) {
            if (c == '(' || c == '-' || c == '+') {
                stack.push_back({c == '(', {c == '-' ? K::negative : K::positive, i, i + 1}});
                ++i;
                continue;
            }
            if (!digit(c) && !alphabet(c)) return error(i);
            const auto l = i++;
            if (digit(c)) {
                while (i < input.size() && digit(input[i])) ++i;
                out.postfix.push_back({K::integer, l, i});
            } else {
                while (i < input.size() && (digit(input[i]) || alphabet(input[i]))) ++i;
                out.postfix.push_back({K::identifier, l, i});
            }
            operand = false;
        } else {
            if (c == ')') {
                while (!stack.empty() && !stack.back().parenthesis) pop();
                if (stack.empty()) return error(i);
                stack.pop_back();
                ++i;
                continue;
            }
            K token;
            switch (c) {
                case '+': token = K::add; break;
                case '-': token = K::subtract; break;
                case '*': token = K::multiply; break;
                case '/': token = K::divide; break;
                case '%': token = K::remainder; break;
                case '^': token = K::power; break;
                default: return error(i);
            }
            while (!stack.empty() && !stack.back().parenthesis) {
                const int a = prec(stack.back().token.kind), b = prec(token);
                if (a < b || (a == b && token == K::power)) break;
                pop();
            }
            stack.push_back({false, {token, i, i + 1}});
            ++i;
            operand = true;
        }
    }
    if (operand) return error(input.size());
    while (!stack.empty()) {
        if (stack.back().parenthesis) return error(stack.back().token.begin);
        pop();
    }
    return out;
}

} // namespace eez::daily
