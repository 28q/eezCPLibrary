#include "../daily/algorithm/OneIntervalRearrangement.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

using namespace eez::daily;
using Indices = std::pair<std::size_t, std::size_t>;
using Opt = std::optional<Indices>;

static std::vector<int> word(int x, int n, int base) {
    std::vector<int> a(n);
    for (int& v : a) { v = x % base; x /= base; }
    return a;
}

static std::size_t pairs = 0, intervals = 0;
static void check(const std::vector<int>& p, const std::vector<int>& q) {
    const auto n = p.size();
    Opt shortest;
    std::vector<Opt> fixed(n + 1);
    for (std::size_t l = 0; l <= n; ++l) for (std::size_t r = l; r <= n; ++r) {
        const auto m = r - l;
        auto c = p;
        std::reverse(c.begin() + l, c.begin() + r);
        if (c == q) {
            if (!fixed[m]) fixed[m] = Indices{l, r};
            if (!shortest || m < shortest->second - shortest->first) shortest = Indices{l, r};
        }
        std::vector<std::size_t> shifts;
        for (std::size_t s = 0; s < std::max<std::size_t>(1, m); ++s) {
            c = p;
            std::rotate(c.begin() + l, c.begin() + l + s, c.begin() + r);
            if (c == q) shifts.push_back(s);
        }
        assert(interval_rotation_shifts(p, q, l, r) == shifts);
        ++intervals;
    }
    assert(one_reversal(p, q) == shortest);
    for (std::size_t k = 0; k <= n; ++k) assert(one_reversal_of_length(p, q, k) == fixed[k]);
    ++pairs;
}

struct Counted {
    int v;
    static inline std::size_t comparisons = 0;
    bool operator==(const Counted& other) const { ++comparisons; return v == other.v; }
};

int main() {
    for (int n = 0, num = 1; n <= 5; ++n, num *= 3)
        for (int a = 0; a < num; ++a) for (int b = 0; b < num; ++b)
            check(word(a, n, 3), word(b, n, 3));

    const std::vector<int> p{1, 2, 2, 3}, short_q{1, 2};
    assert(!one_reversal(p,short_q));
    assert(!one_reversal_of_length(p,short_q,0));
    assert(!one_reversal_of_length(short_q,short_q,3));
    assert(interval_rotation_shifts(p,short_q,1,3).empty());
    for (const auto& [l,r] : {Indices{1,0},Indices{2,5},Indices{8,8}}) {
        bool threw = false;
        try { (void)interval_rotation_shifts(p,short_q,l,r); }
        catch (const std::out_of_range&) { threw = true; }
        assert(threw);
    }
    const std::array<char,5> a{'z','a','b','a','z'};
    const std::string q = "zbaaz";
    assert(interval_rotation_shifts(a,q,1,4) == std::vector<std::size_t>{1});
    assert((one_reversal_of_length(a,a,3) == Opt{Indices{1,4}}));
    const std::vector<bool> bits{false,true,false,true}, swapped{true,false,true,false};
    assert((interval_rotation_shifts(bits,swapped,0,4) == std::vector<std::size_t>{1,3}));

    const std::size_t n = 200000;
    std::vector<Counted> x(n, Counted{1}); x.back().v = 0;
    auto y = x;
    std::rotate(y.begin(), y.begin() + 54321, y.end());
    assert(interval_rotation_shifts(x,y,0,n) == std::vector<std::size_t>{54321});
    assert(Counted::comparisons < 20 * n);
    Counted::comparisons = 0;
    assert(!one_reversal_of_length(x,x,n));
    assert(Counted::comparisons < 20 * n);
    std::cout << pairs << " exhaustive pairs; " << intervals << " rotation intervals\n";
}
