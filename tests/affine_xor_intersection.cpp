#include "../daily/linear-algebra/AffineXorIntersection.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <map>
#include <random>
#include <span>
#include <variant>
#include <vector>

using eez::daily::AffineXorIntersection;

template<class W>
static std::vector<W> span_values(std::span<const W> basis) {
    std::vector<W> values{0};
    for (W x : basis) {
        const std::size_t n = values.size();
        for (std::size_t j = 0; j < n; ++j) values.push_back(W(values[j] ^ x));
    }
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    return values;
}

static std::size_t count, hits, disjoint;
template<class W>
static void query(const AffineXorIntersection<W>& index, const std::vector<W>& us, const std::vector<W>& vs,
                  const std::vector<W>& direction, W a, W b) {
    using Type = AffineXorIntersection<W>;
    std::vector<W> expected;
    for (W x : us) {
        const W y = x ^ a;
        if (std::binary_search(vs.begin(), vs.end(), W(y ^ b))) expected.push_back(y);
    }
    std::sort(expected.begin(), expected.end());
    const auto got = index.query(a,b);
    ++count;
    if (expected.empty()) {
        ++disjoint;
        const auto* p = std::get_if<typename Type::Disjoint>(&got);
        assert(p && p->parity_mask && std::popcount(W(p->parity_mask & (a ^ b))) % 2);
        for (W x : us) assert(std::popcount(W(p->parity_mask & x)) % 2 == 0);
        for (W x : vs) assert(std::popcount(W(p->parity_mask & x)) % 2 == 0);
    } else {
        ++hits;
        const auto* p = std::get_if<typename Type::Hit>(&got);
        assert(p && std::binary_search(expected.begin(), expected.end(), p->origin));
        std::vector<W> expanded;
        for (W x : direction) expanded.push_back(W(x ^ p->origin));
        std::sort(expanded.begin(), expanded.end());
        assert(expanded == expected);
    }
}

template<class W>
static std::vector<W> verify_directions(
    const AffineXorIntersection<W>& index, const std::vector<W>& us, const std::vector<W>& vs) {
    std::vector<W> expected;
    std::set_intersection(us.begin(), us.end(), vs.begin(), vs.end(), std::back_inserter(expected));
    assert(span_values<W>(index.directions()) == expected);
    assert(expected.size() == (std::size_t(1) << index.directions().size()));
    return expected;
}

static void all_small() {
    using W = std::uint8_t;
    std::map<std::vector<W>, std::vector<W>> spaces;
    for (unsigned s = 0; s < 256; ++s) {
        std::vector<W> basis;
        for (unsigned i=0;i<8;++i) if ((s >> i) & 1) basis.push_back(static_cast<W>(i));
        spaces.emplace(span_values<W>(basis), basis);
    }
    assert(spaces.size() == 16);
    for (const auto& [us, u] : spaces)
        for (const auto& [vs, v] : spaces) {
            const AffineXorIntersection<W> index(u,v);
            const auto d = verify_directions(index,us,vs);
            for (W a = 0; a < 8; ++a)
                for (W b = 0; b < 8; ++b) query(index,us,vs,d,a,b);
        }
}

template<class W>
static void random_cases(std::mt19937_64& rng) {
    for (int i = 0; i < 400; ++i) {
        std::vector<W> u, v;
        const auto n = rng() % 8, m = rng() % 8;
        for (unsigned j = 0; j < n; ++j) u.push_back(W(rng()));
        for (unsigned j = 0; j < m; ++j)
            v.push_back(j < n && rng() % 2 ? u[j] : W(rng()));
        if (i % 7 == 0) { u.push_back(0); v.push_back(0); }
        if (u.size() && i % 11 == 0) u.push_back(u.front());
        const auto us = span_values<W>(u), vs = span_values<W>(v);
        const AffineXorIntersection<W> orig(u,v);
        const auto index = orig; // The built index owns no input storage.
        const auto d = verify_directions(index,us,vs);
        for (int j=0;j<45;++j) {
            const W a = W(rng());
            const W b = j % 2 ? W(a ^ us[rng() % us.size()] ^ vs[rng() % vs.size()]) : W(rng());
            query(index,us,vs,d,a,b);
        }
    }
}

int main() {
    all_small();
    std::mt19937_64 rng(983103);
    random_cases<std::uint8_t>(rng); random_cases<std::uint16_t>(rng);
    random_cases<std::uint32_t>(rng); random_cases<std::uint64_t>(rng);
    using W = std::uint64_t;
    using Index = AffineXorIntersection<W>;
    std::vector<W> all;
    for (unsigned i=0;i<64;++i) all.push_back(W(1)<<i);
    const Index full(all,all);
    assert(full.directions().size() == 64 && std::holds_alternative<Index::Hit>(full.query(0,~W(0))));
    const Index none({}, {});
    const auto no = std::get<Index::Disjoint>(none.query(0, W(1)<<63));
    assert(no.parity_mask == (W(1)<<63) && std::get<Index::Hit>(none.query(7,7)).origin == 7);
    std::cout << count << " exhaustive-span queries, " << hits << " intersections, "
              << disjoint << " parity certificates\n";
}
