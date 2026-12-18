#include "../daily/geometry/ExactPlanarAffineMap.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using namespace eez::daily;
using Pairs = std::vector<PlanarAffineCorrespondence>;
using Row = std::array<std::int64_t,3>;

static int rank(const std::vector<Row>& rows, int columns) {
    int best = 0;
    for (const auto& a : rows) {
        for (int i = 0; i < columns; ++i) if (a[i]) best = std::max(best, 1);
        for (const auto& b : rows) {
            for (int i = 0; i < columns; ++i)
                for (int j = i + 1; j < columns; ++j)
                    if (a[i] * b[j] != a[j] * b[i]) best = std::max(best, 2);
            if (columns == 3) for (const auto& c : rows) {
                const auto d = a[0]*b[1]*c[2] + b[0]*c[1]*a[2] + c[0]*a[1]*b[2]
                    - a[0]*c[1]*b[2] - b[0]*a[1]*c[2] - c[0]*b[1]*a[2];
                if (d != 0) return 3;
            }
        }
    }
    return best;
}

static void check(const Pairs& p) {
    std::vector<Row> x, y;
    for (const auto r : p) {
        const auto s = p[0];
        const auto a = r.source.x - s.source.x, b = r.source.y - s.source.y;
        x.push_back({a, b, r.target.x - s.target.x});
        y.push_back({a, b, r.target.y - s.target.y});
    }
    const auto r = rank(x,2);
    const auto fit = ExactPlanarAffineMap::fit(p);
    assert(fit.has_value() == (r == rank(x,3) && r == rank(y,3)));
    if (fit) {
        assert(fit->source_rank() == unsigned(r));
        for (const auto a : p) {
            const auto v = fit->apply(a.source);
            assert(v.denominator > 0);
            const IntPoint want{a.target.x * v.denominator, a.target.y * v.denominator};
            assert(v.numerator == want);
        }
    }
}

int main() {
    const auto unrestricted = ExactPlanarAffineMap::fit({});
    assert(unrestricted && unrestricted->source_rank() == 0);
    assert(unrestricted->apply({-8,9}).denominator == 1);
    assert((unrestricted->apply({-8,9}).numerator == IntPoint{-8,9}));
    check({ { {2,-2}, {8,5} }, { {2,-2}, {8,5} } });
    check({ { {2,-2}, {8,5} }, { {2,-2}, {8,6} } });
    const auto vertical = ExactPlanarAffineMap::fit(Pairs{ { {2,2}, {0,0} }, { {2,-4}, {-2,3} } });
    assert(vertical && vertical->source_rank() == 1);
    assert(vertical->apply({500000,1}).denominator == 6);
    assert((vertical->apply({500000,1}).numerator == IntPoint{-2,3}));

    const Pairs boundary{ { {-500000,-500000}, {-500000,500000} },
                          { {500000,499999}, {500000,-500000} },
                          { {499999,499998}, {-500000,500000} } };
    for (unsigned t = 0; t < 2; ++t) {
        Pairs q(boundary);
        if (t) std::swap(q[1], q[2]);
        const auto fit = ExactPlanarAffineMap::fit(q);
        assert(fit && fit->source_rank() == 2);
        const auto ans = fit->apply({500000,-500000});
        assert(ans.denominator == 1);
        assert((ans.numerator == IntPoint{-999998000000500000LL, 999998000000500000LL}));
        for (const auto a : q)
            assert(fit->apply(a.source).numerator == a.target);
    }

    bool caught = false;
    try { (void) unrestricted->apply({0,500001}); } catch (const std::invalid_argument&) { caught = true; }
    assert(caught);
    caught = false;
    try { (void) ExactPlanarAffineMap::fit(Pairs{ { {0,0}, {-500001,0} } }); }
    catch (const std::invalid_argument&) { caught = true; }
    assert(caught);

    std::mt19937 rng(460992);
    const auto v = [&]() { return int(rng() % 15) - 7; };
    for (int t = 0; t < 12000; ++t) {
        Pairs p(rng() % 10);
        const int a = v(), b = v(), c = v(), d = v(), e = v(), f = v();
        for (auto& r : p) {
            const auto x = v(), y = t % 5 ? v() : 2*x;
            r.source = {x, y};
            if (t % 3) r.target = {a*x+b*y+c, d*x+e*y+f};
            else r.target = {v(), v()};
        }
        if (t % 7 == 0 && !p.empty()) ++p[rng() % p.size()].target.x;
        check(p);
        if (t % 3 && t % 7 && p.size() > 2) {
            const auto fit = ExactPlanarAffineMap::fit(p);
            assert(fit);
            if (fit->source_rank() == 2) {
                const auto x = v() * 1000, y = v() * 1000;
                const auto out = fit->apply({x,y});
                const IntPoint expected{a*x+b*y+c, d*x+e*y+f};
                assert(out.denominator == 1 && out.numerator == expected);
            }
        }
    }
    Pairs stress;
    for (int i = 0; i < 180000; ++i)
        stress.push_back({ {i / 2,i % 2}, {i / 2, i / 2 + i % 2} });
    const auto fit = ExactPlanarAffineMap::fit(stress);
    assert(fit && fit->source_rank() == 2);
    assert((fit->apply({-500000,500000}).numerator == IntPoint{-500000,0}));
}
