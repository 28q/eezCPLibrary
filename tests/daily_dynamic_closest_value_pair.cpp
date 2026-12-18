#include "../daily/data-structure/DynamicClosestValuePair.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using eez::daily::DynamicClosestValuePair;
using D = DynamicClosestValuePair;
using U = std::uint64_t;
using P = std::tuple<U,U,U>;
constexpr U top = std::numeric_limits<U>::max();

void check(const D::Result& got, const std::map<U,U>& counts, U l, U r) {
    std::vector<U> expanded;
    if (l <= r) for (auto [x, f] : counts)
        if (l <= x && x <= r) for (U i = 0; i < f; ++i) expanded.push_back(x);
    assert(got.count == expanded.size());
    std::optional<P> a, b;
    for (std::size_t i = 0; i < expanded.size(); ++i)
        for (std::size_t j = i + 1; j < expanded.size(); ++j) {
            U x = expanded[i], y = expanded[j];
            P p{x ^ y, x, y}, q{y - x, x, y};
            if (!a || p < *a) a = p;
            if (!b || q < *b) b = q;
        }
    assert(bool(a) == bool(got.xor_pair));
    assert(bool(b) == bool(got.difference_pair));
    if (a) assert(*a == P(got.xor_pair->cost, got.xor_pair->first, got.xor_pair->second));
    if (b) assert(*b == P(got.difference_pair->cost, got.difference_pair->first, got.difference_pair->second));
}

int main() {
    // Every multiset over [0,6] with multiplicities 0/1/2, every value interval.
    for (unsigned code = 0; code < 2187; ++code) {
        D ds;
        std::map<U,U> counts;
        auto num = code;
        for (U k = 0; k < 7; ++k, num /= 3) {
            if (num % 3 != 0) counts[k] = num % 3;
            ds.insert(k, num % 3);
        }
        check(ds.all(), counts, 0, top);
        for (U l = 0; l <= 7; ++l) for (U r = l; r <= 7; ++r)
            check(ds.query(l,r), counts, l,r);
    }

    std::mt19937_64 gen(5363571);
    for (unsigned run = 0; run < 240; ++run) {
        D ds;
        std::map<U,U> counts;
        for (unsigned i = 0; i < 110; ++i) {
            const U key = (i % 5 == 0) ? gen() : (i % 2 == 0 ? top - gen() % 24 : gen() % 24);
            const U f = gen() % 4;
            if (i % 2 == 0 || gen() % 5 == 0) {
                ds.insert(key, f);
                if (f) counts[key] += f;
            } else {
                const auto it = counts.find(key);
                const bool can = f == 0 || (it != counts.end() && it->second >= f);
                assert(ds.erase(key, f) == can);
                if (can && f && !(it->second -= f)) counts.erase(it);
            }
            assert(ds.count(key) == (counts.contains(key) ? counts.at(key) : 0));
            if (i % 3 == 0) check(ds.all(), counts, 0, top);
            U l = (i % 2) ? gen() : gen() % 25, r = (i % 3) ? gen() : top - gen() % 25;
            if (i % 6 && r < l) std::swap(l,r);
            check(ds.query(l,r), counts, l,r);
            assert(ds.size() == ds.all().count);
        }
    }
    D wide;
    wide.insert(0);
    wide.insert(top);
    assert(wide.all().xor_pair->cost == top && wide.all().difference_pair->cost == top);
    wide.insert(0, top - 2);
    assert(wide.size() == top);
    assert(wide.query(0,0).count == top - 1 && wide.all().xor_pair->cost == 0);
    try { wide.insert(27); assert(false); }
    catch (const std::overflow_error&) {}
    assert(wide.size() == top);
    assert(wide.erase(0, top - 1));
    assert(!wide.all().xor_pair);
    assert(wide.erase(top) && wide.size() == 0);
    assert(wide.erase(top, 0));

    D large;
    const U n = 120000;
    for (U i = 0; i < n; ++i) large.insert(i);
    for (U i = 0; i < n; i += 2) assert(large.erase(i));
    for (U i = 1; i + 2 < n; i += 2) {
        const auto result = large.query(i,i+2);
        assert(result.count == 2 && result.xor_pair->cost == (i ^ (i+2)));
        assert(result.difference_pair->cost == 2 && result.difference_pair->first == i);
    }
    for (U i = n-1; i > 1; i -= 2) assert(large.erase(i));
    assert(large.size() == 1 && large.count(1) == 1);
}
