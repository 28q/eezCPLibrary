#include "../daily/string/AnagramMatching.hpp"
#include "../daily/string/ArithmeticExpressionParser.hpp"
#include "../daily/string/BalancedParenthesesRank.hpp"
#include "../daily/string/CyclicSubstringIndex.hpp"
#include "../daily/string/LzwCompression.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
using namespace eez::daily;

static std::string word(std::mt19937& g, unsigned n, unsigned d, unsigned offset = 0) {
    std::string s(n, char(offset));
    for (auto& c : s) c = char(offset + g() % d);
    return s;
}

struct RecursiveParser {
    using K = ArithmeticTokenKind;
    std::string_view t;
    std::size_t i = 0;
    std::vector<ArithmeticToken> answer;
    bool ok = true;
    char peek() { while (i < t.size() && t[i] == ' ') ++i; return i < t.size() ? t[i] : '\0'; }
    void product() {
        prefix();
        while (ok) {
            const char c = peek();
            if (c != '*' && c != '/' && c != '%') return;
            const auto j = i++;
            prefix();
            answer.push_back({c == '*' ? K::multiply : c == '/' ? K::divide : K::remainder, j, j + 1});
        }
    }
    void expr() {
        product();
        while (ok) {
            const char c = peek();
            if (c != '+' && c != '-') return;
            const auto j = i++;
            product();
            answer.push_back({c == '+' ? K::add : K::subtract, j, j + 1});
        }
    }
    void prefix() {
        const char c = peek();
        if (c == '+' || c == '-') {
            const auto j = i++;
            prefix();
            answer.push_back({c == '-' ? K::negative : K::positive, j, j + 1});
        } else power();
    }
    void power() {
        primary();
        if (!ok || peek() != '^') return;
        const auto j = i++;
        prefix();
        answer.push_back({K::power, j, j + 1});
    }
    void primary() {
        const char c = peek();
        if (c == '(') {
            ++i;
            expr();
            if (peek() == ')') ++i;
            else ok = false;
            return;
        }
        const auto digit = [](char x) { return x >= '0' && x <= '9'; };
        const auto letter = [](char x) { return x == '_' || (x >= 'a' && x <= 'z') || (x >= 'A' && x <= 'Z'); };
        if (!digit(c) && !letter(c)) { ok = false; return; }
        const auto j = i++;
        while (i < t.size() && (digit(t[i]) || (letter(c) && letter(t[i])))) ++i;
        answer.push_back({digit(c) ? K::integer : K::identifier, j, i});
    }
};
static std::string make_expression(std::mt19937& g, int dep) {
    if (!dep) return g() % 2 ? "a_31" : "123";
    const auto type = g() % 4;
    if (type == 0) return "(" + make_expression(g, dep - 1) + ")";
    if (type == 1) return "-" + make_expression(g, dep - 1);
    const std::string_view ops = "+-*/%^";
    return make_expression(g, dep - 1) + " " + ops[g() % ops.size()] + " " + make_expression(g, dep - 1);
}

static std::vector<std::uint32_t> simple_lzw(const std::string& s, std::uint32_t limit) {
    std::map<std::string, std::uint32_t> code;
    for (unsigned c = 0; c < 256; ++c) code[std::string(1, char(c))] = c;
    std::vector<std::uint32_t> out;
    for (std::size_t i = 0; i < s.size();) {
        auto j = i + 1;
        while (j < s.size() && code.contains(s.substr(i, j + 1 - i))) ++j;
        out.push_back(code.at(s.substr(i, j - i)));
        if (j < s.size() && code.size() < limit) code.emplace(s.substr(i, j + 1 - i), code.size());
        i = j;
    }
    return out;
}

int main() {
    std::mt19937 g(872223);
    for (int t = 0; t < 5500; ++t) {
        const auto s = word(g, g() % 48, 1 + g() % 8, t % 2 ? 230 : 0);
        const CyclicSubstringIndex index(s);
        std::vector<std::string> rot(s.size());
        for (std::size_t i = 0; i < s.size(); ++i) rot[i] = s.substr(i) + s.substr(0, i);
        std::vector<int> order(s.size());
        std::iota(order.begin(), order.end(), 0);
        std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return rot[a] < rot[b]; });
        assert(std::equal(order.begin(), order.end(), index.rotation_order().begin()));
        for (std::size_t i = 1; i < s.size(); ++i) {
            const int a = order[i - 1], b = order[i];
            assert(index.compare_rotations(a, b) == (rot[a] == rot[b] ? 0 : -1));
        }
        for (int rep = 0; rep < 20; ++rep) {
            auto p = word(g, g() % 145, 5, t % 2 ? 230 : 0);
            for (std::size_t start = s.empty() ? 0 : g() % s.size(), i = 0; !s.empty() && rep % 2 && i < p.size(); ++i)
                p[i] = s[(start + i) % s.size()];
            std::vector<int> hits;
            for (int i : order) {
                bool good = true;
                for (std::size_t j = 0; j < p.size(); ++j) if (p[j] != s[(i + j) % s.size()]) { good = false; break; }
                if (good) hits.push_back(i);
            }
            const auto got = index.occurrences(p);
            assert(std::equal(got.begin(), got.end(), hits.begin(), hits.end()));
        }
    }
    for (unsigned n = 0; n <= 9; ++n) {
        const BalancedParenthesesRank index(n);
        std::vector<std::string> valid;
        for (unsigned m = 0; m < (1u << (2 * n)); ++m) {
            std::string s(2 * n, '(');
            int bal = 0;
            bool nonnegative = true;
            for (unsigned j = 0; j < 2 * n; ++j) {
                if (m >> (2 * n - j - 1) & 1) s[j] = ')';
                bal += s[j] == '(' ? 1 : -1;
                if (bal < 0) nonnegative = false;
            }
            if (nonnegative && !bal) valid.push_back(s);
            else assert(!index.rank(s));
        }
        assert(index.count().value == valid.size() && !index.kth(valid.size()));
        for (std::size_t k = 0; k < valid.size(); ++k) {
            const auto r = index.rank(valid[k]);
            assert(r && r->value == k && !r->overflow && index.kth(k) == valid[k]);
            if (k % 17) continue;
            const auto p = valid[k].substr(0, g() % (valid[k].size() + 1));
            std::vector<std::string> filtered;
            for (const auto& s : valid) if (s.starts_with(p)) filtered.push_back(s);
            assert(index.count(p).value == filtered.size());
            if (!filtered.empty()) {
                const auto q = g() % filtered.size();
                assert(index.kth(q, p) == filtered[q]);
            }
        }
    }
    {
        // C_36 fits, C_37 exceeds 64 bits.
        const BalancedParenthesesRank a(36), b(38);
        assert(a.count().value == 11959798385860453492ULL);
        assert(!a.count().overflow && b.count().overflow);
        const auto max = std::numeric_limits<std::uint64_t>::max();
        const auto s = b.kth(max);
        assert(s && b.rank(*s) == (BalancedParenthesesRank::Count{max, false}));
        assert(!b.kth(0, ")") && !b.rank(std::string(76, ')')));
        std::string lex_last;
        for(int i=0;i<38;++i)lex_last += "()";
        const auto last = b.rank(lex_last);
        assert(last && last->overflow);
    }
    for (int t = 0; t < 13000; ++t) {
        std::string s;
        if (t % 2) s = make_expression(g, 1 + g() % 6);
        else {
            static const std::string alphabet = "()^+%*/- a0_!^";
            for (unsigned n = g() % 65, i = 0; i < n; ++i) s += alphabet[g() % alphabet.size()];
        }
        RecursiveParser ref{s, 0, {}, true};
        ref.expr();
        const bool ok = ref.ok && ref.peek() == '\0';
        const auto out = parse_arithmetic_expression(s);
        assert(ok == !out.error_at.has_value());
        if (ok) {
            assert(out.postfix.size() == ref.answer.size());
            for (std::size_t i = 0; i < out.postfix.size(); ++i) {
                const auto a = out.postfix[i], b = ref.answer[i];
                assert(a.kind == b.kind && a.begin == b.begin && a.end == b.end);
            }
        } else assert(out.postfix.empty() && *out.error_at <= s.size());
    }
    for (int t = 0; t < 3500; ++t) {
        const auto s = word(g, g() % 110, 1 + g() % 9, t % 2 ? 243 : 0);
        const auto limit = 256u + g() % 70;
        const auto codes = lzw_encode(s, limit);
        assert(codes == simple_lzw(s, limit));
        assert(lzw_decode(codes, limit) == s);
        if (!s.empty()) assert(!lzw_decode(codes, limit, s.size() - 1));
    }
    {
        assert(!lzw_decode(std::vector<std::uint32_t>{256}));
        assert(!lzw_decode(std::vector<std::uint32_t>{99, 257}));
        assert(!lzw_decode(std::vector<std::uint32_t>{99, 256}, 256));
        assert(lzw_decode(std::vector<std::uint32_t>{99, 256}) == "ccc");
        const std::string s(300000, char(255));
        assert(lzw_decode(lzw_encode(s)) == s);
        const std::string nested = std::string(170000, '(') + "1" + std::string(170000, ')');
        const auto parse = parse_arithmetic_expression(nested);
        assert(!parse.error_at && parse.postfix.size() == 1);
    }
    for (int t = 0; t < 14000; ++t) {
        const auto p = word(g, g() % 50, 7, t % 2 ? 248 : 0);
        const auto s = word(g, g() % 95, 7, t % 2 ? 248 : 0);
        std::vector<std::size_t> costs, hit;
        const auto bound = g() % 30;
        for (std::size_t i = 0; i + p.size() <= s.size(); ++i) {
            std::array<int, 256> diff{};
            for (std::size_t j = 0; j < p.size(); ++j) {
                ++diff[static_cast<unsigned char>(p[j])];
                --diff[static_cast<unsigned char>(s[i + j])];
            }
            std::size_t need = 0;
            for (const int a : diff) if (a > 0) need += a;
            costs.push_back(need);
            if (need <= bound) hit.push_back(i);
        }
        const AnagramMatching index(p);
        assert(index.replacement_costs(s) == costs && index.occurrences(s, bound) == hit);
    }
}
