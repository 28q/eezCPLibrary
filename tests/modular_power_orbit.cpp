#include "../daily/math/ModularPowerOrbit.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

using eez::daily::ModularPowerOrbit;
using U = std::uint64_t;

static void expect(const ModularPowerOrbit& orbit, U y, U first, U period) {
    const auto r = orbit.occurrences(y);
    assert(r && r->first == first && r->period == period);
}

int main() {
    for (int m = 1; m <= 117; ++m)
        for (int a = 0; a < m; ++a) {
            std::vector<int> first(m, -1);
            int length = 0, r = 1 % m;
            while (first[r] < 0) {
                first[r] = length++;
                r = r * a % m;
            }
            const U t = first[r], period = length - first[r];
            // Include one-entry giant-step tables, plus balanced and in-between sizes.
            const ModularPowerOrbit orbit(a + 7 * m, m, 1 + (a + m) % 19);
            assert(orbit.preperiod() == t && orbit.period() == period);
            for (int y = 0; y < m; ++y) {
                if (first[y] < 0) assert(!orbit.occurrences(y + 5 * m));
                else expect(orbit, y + 5 * m, first[y], U(first[y]) < t ? 0 : period);
            }
        }
    constexpr U M = std::numeric_limits<U>::max(), p = 18446744073709551557ULL;
    {
        ModularPowerOrbit orbit(2, M, 3);
        assert(orbit.preperiod() == 0 && orbit.period() == 64);
        for (unsigned i = 0; i < 64; ++i) expect(orbit, U(1) << i, i, 64);
        assert(!orbit.occurrences(3) && !orbit.occurrences(7));
    }
    {
        const ModularPowerOrbit orbit(p - 1, p, 1);
        assert(orbit.preperiod() == 0 && orbit.period() == 2);
        expect(orbit, 1, 0, 2);
        expect(orbit, p - 1, 1, 2);
        assert(!orbit.occurrences(p - 2));
    }
    {
        constexpr U a = U(1) << 62;
        const ModularPowerOrbit orbit(2, 3 * a, 1);
        assert(orbit.preperiod() == 62 && orbit.period() == 2);
        for (unsigned i = 0; i < 62; ++i) expect(orbit, U(1) << i, i, 0);
        expect(orbit, a, 62, 2);
        expect(orbit, 2 * a, 63, 2);
        assert(!orbit.occurrences(0) && !orbit.occurrences(a + 1));
    }
    {
        const ModularPowerOrbit orbit(0, M);
        assert(orbit.preperiod() == 1 && orbit.period() == 1);
        expect(orbit, 1, 0, 0);
        expect(orbit, 0, 1, 1);
        assert(!orbit.occurrences(M - 1));
        const ModularPowerOrbit singleton(M, 1);
        expect(singleton, M, 0, 1);
    }
    {
        const ModularPowerOrbit orbit(3, 998244353);
        assert(orbit.period() == 998244352);
        expect(orbit, 332748118, 998244351, 998244352);
        expect(orbit, 998244352, 499122176, 998244352);
    }
    for (const auto& [m, b] : {std::pair<U,U>{0, 1}, std::pair<U,U>{1, 0}}) {
        bool bad = false;
        try { (void)ModularPowerOrbit(2, m, b); } catch (const std::invalid_argument&) { bad = true; }
        assert(bad);
    }
}
