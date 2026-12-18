#include "../daily/string/AdjacentSwapStringDistance.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstddef>
#include <optional>
#include <random>
#include <span>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

static std::optional<int> oracle(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return std::nullopt;
    std::vector<std::string> q{a};
    std::unordered_map<std::string, int> d{{a, 0}};
    for (std::size_t i = 0; i < q.size(); ++i) {
        auto s = q[i];
        const auto len = d.at(s);
        if (s == b) return len;
        for (std::size_t j = 1; j < s.size(); ++j) {
            std::swap(s[j - 1], s[j]);
            if (d.emplace(s, len + 1).second) q.push_back(s);
            std::swap(s[j - 1], s[j]);
        }
    }
    return std::nullopt;
}
int main() {
    std::mt19937 g(22167);
    for (int t = 0; t < 8500; ++t) {
        const unsigned base = t % 2 ? 240 : 0;
        std::string a(g() % 9, '\0');
        for (auto& x : a) x = char(base + g() % 5);
        auto b = a;
        if (g() % 2) std::shuffle(b.begin(), b.end(), g);
        else for (auto& x : b) x = char(base + g() % 5);
        const auto expected = oracle(a, b);
        const auto got = eez::daily::adjacent_swap_distance(a, b);
        assert(got.has_value() == expected.has_value());
        if (got) {
            assert(got->swaps == unsigned(*expected) && got->source_indices.size() == a.size());
            auto order = got->source_indices;
            for (std::size_t i = 0; i < b.size(); ++i) assert(order[i] < a.size() && a[order[i]] == b[i]);
            std::sort(order.begin(), order.end());
            for (std::size_t i = 0; i < b.size(); ++i) assert(order[i] == i);
        }
    }
    {
        long long a[]{LLONG_MIN, LLONG_MAX, LLONG_MIN, -1, -1}, b[]{-1, LLONG_MIN, -1, LLONG_MIN, LLONG_MAX};
        const auto g = eez::daily::adjacent_swap_distance(std::span(a), std::span(b));
        assert(g && g->swaps == 6);
    }
    {
        constexpr std::size_t n = 200000;
        const auto a = std::string(n, 'a') + std::string(n, 'b');
        const auto b = std::string(n, 'b') + std::string(n, 'a');
        assert(eez::daily::adjacent_swap_distance(a, b)->swaps == 40000000000ULL);
    }
}
