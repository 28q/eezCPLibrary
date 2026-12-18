#include "../daily/string/MinimumCostBracketCompletion.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <string_view>

using namespace eez::daily;
using I = std::int64_t;
using C = BracketChoiceCost;
using Vec = std::vector<C>;
using Opt = std::optional<I>;

static Opt check_word(const Vec& c, std::string_view word) {
    if (word.size() != c.size()) return std::nullopt;
    int bal = 0;
    I cost = 0;
    for (std::size_t i = 0; i < word.size(); ++i) {
        if (word[i] != '(' && word[i] != ')') return std::nullopt;
        const bool open = word[i] == '(';
        const auto v = open ? c[i].open : c[i].close;
        if (!v) return std::nullopt;
        cost += *v;
        bal += open ? 1 : -1;
        if (bal < 0) return std::nullopt;
    }
    if (bal != 0) return std::nullopt;
    return cost;
}

static void verify(const Vec& c, Opt expected) {
    const auto got = minimum_cost_bracket_completion(c);
    assert(got.has_value() == expected.has_value());
    if (got) {
        assert(got->cost == expected);
        assert(check_word(c, got->word) == expected);
    }
}

static Opt brute(const Vec& c) {
    Opt answer;
    for (unsigned mask = 0; mask < (1U << c.size()); ++mask) {
        std::string s(c.size(), ')');
        for (std::size_t i = 0; i < c.size(); ++i) if ((mask >> i) & 1) s[i] = '(';
        const auto cost = check_word(c, s);
        if (cost && (!answer || *cost < *answer)) answer = cost;
    }
    return answer;
}

static Opt column_dp(const Vec& c) {
    std::vector<Opt> dp(c.size() + 1), next(dp.size());
    dp[0] = 0;
    const auto relax = [](Opt& x, I y) { if (!x || y < *x) x = y; };
    for (auto r : c) {
        std::fill(next.begin(), next.end(), std::nullopt);
        for (std::size_t b = 0; b < dp.size(); ++b) if (dp[b]) {
            if (r.open && b+1 < dp.size()) relax(next[b+1], *dp[b] + *r.open);
            if (r.close && b > 0) relax(next[b-1], *dp[b] + *r.close);
        }
        dp.swap(next);
    }
    return dp[0];
}

int main() {
    const Vec sample{ {0,std::nullopt}, {1,2}, {2,8}, {std::nullopt,0} };
    verify(sample,4);
    assert(minimum_cost_bracket_completion(sample)->word == "()()");
    verify({},0);
    const C opts[]{ {1,std::nullopt}, {std::nullopt,2}, {2,9}, {-3,-10} };
    for (unsigned mask = 0; mask < (1U << 16); ++mask) {
        Vec c(8);
        for (unsigned i=0; i<8; ++i) c[i] = opts[(mask >> (2*i)) & 3];
        verify(c,brute(c));
    }
    std::mt19937 rng(513003);
    for (int t = 0; t < 8300; ++t) {
        Vec c(rng() % (t % 2 ? 13 : 115));
        const auto val = [&]() -> I {
            if (t % 5 == 0) return (I(rng()%3)-1)*1000000000000LL;
            return I(rng()%2001)-1000;
        };
        for (auto& p : c) {
            const unsigned m = rng()%32;
            if (m > 4) p.open = val();
            if (m < 2 || m > 8) p.close = val();
        }
        verify(c, t % 2 ? brute(c) : column_dp(c));
    }
    bool caught = false;
    try { (void) minimum_cost_bracket_completion(Vec{ {1000000000001LL,0} }); }
    catch (const std::invalid_argument&) { caught = true; }
    assert(caught);
    const Vec large(240000, {1000000000000LL, -1000000000000LL});
    verify(large,0);
}
