#include "../daily/geometry/CollinearTripleCount.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Points = std::vector<IntPoint>;

static void verify(const Points& p) {
    const auto r = collinear_triple_counts(p);
    std::vector<std::uint64_t> flat(p.size()), proper(p.size());
    std::uint64_t c = 0, n = 0;
    for (std::size_t i = 0; i < p.size(); ++i)
        for (std::size_t j = i+1; j < p.size(); ++j)
            for (std::size_t k = j+1; k < p.size(); ++k) {
                const auto a = p[i], b = p[j], d = p[k];
                const auto x = a.x*b.y + b.x*d.y + d.x*a.y;
                const auto y = b.x*a.y + d.x*b.y + a.x*d.y;
                auto& rows = x == y ? flat : proper;
                ++rows[i];
                ++rows[j];
                ++rows[k];
                ++(x == y ? c : n);
            }
    assert(r.collinear == c && r.noncollinear == n && r.collinear_through == flat);
    for (std::size_t i = 0; i < p.size(); ++i) assert(r.noncollinear_through(i) == proper[i]);
}

int main() {
    verify({});
    verify({ {0,0} });
    verify({ {1,0}, {2,0} });
    verify({ {1000000000,1000000000}, {-1000000000,-1000000000}, {0,0},
             {-1000000000,1000000000}, {1000000000,-1000000000}, {0,0} });
    bool caught = false;
    try { (void) collinear_triple_counts(Points{ {1000000001,0} }); }
    catch (const std::invalid_argument&) { caught = true; }
    assert(caught);

    const Points sample1{ {0,1}, {1,3}, {1,1}, {-1,-1} };
    const Points sample2{ {224,433}, {987654321,987654321}, {2,0}, {6,4}, {314159265,358979323},
        {0,0}, {-123456789,123456789}, {-1000000000,1000000000}, {124,233}, {9,-6},
        {-4,0}, {9,5}, {-7,3}, {333333333,-333333333}, {-9,-1}, {7,-10}, {-1,5},
        {324,633}, {1000000000,-1000000000}, {20,0} };
    assert(collinear_triple_counts(sample1).noncollinear == 3);
    assert(collinear_triple_counts(sample2).noncollinear == 1124);
    for (unsigned mask = 0; mask < (1U << 9); ++mask) {
        Points p;
        for (int i = 0; i < 9; ++i)
            if (mask & (1U << i)) p.push_back({i % 3, i / 3});
        verify(p);
    }
    std::mt19937 rng(48224);
    for (int t = 0; t < 4800; ++t) {
        Points p(rng() % 36);
        for (auto& z : p) {
            const auto x = int(rng() % 9) - 4, y = int(rng() % 9) - 4;
            if (t % 3 == 0) z = {x, x * y};
            else if (t % 3 == 1) z = {x, y};
            else z = {x * 250000000LL, y * 250000000LL};
        }
        verify(p);
    }
    Points parabola;
    for (int i = 0; i < 1000; ++i) parabola.push_back({i, i*i});
    const auto many = collinear_triple_counts(parabola);
    assert(many.collinear == 0 && many.noncollinear == 1000ULL*999*998/6);
    const Points duplicate(4800000, {1,2});
    const auto full = collinear_triple_counts(duplicate);
    assert(full.collinear == 18431988480001600000ULL && full.noncollinear == 0);
    assert(full.collinear_through.front() == 11519992800001ULL);
    assert(full.collinear_through.back() == full.collinear_through.front());
}
