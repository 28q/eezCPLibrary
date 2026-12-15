"""Small exact towers use Python big integers; the final power stays modular."""
from itertools import product
import os
from pathlib import Path
import random
import shlex
import subprocess
import tempfile

DRIVER = r"""
#include "daily/math/PowerTower.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using U = std::uint64_t;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    constexpr U high = std::numeric_limits<U>::max();
    const PowerTowerModulus wide(high), pow2(U(1) << 63);
    assert(tetration_mod(0, high, wide) == 0 && tetration_mod(0, high - 1, wide) == 1);
    assert(tetration_mod(high - 1, high, wide) == 1);
    assert(tetration_mod(high, high, wide) == 0 && tetration_mod(2, high, pow2) == 0);
    assert(tetration_capped(0, high, 1) == 0 && tetration_capped(2, high, high) == high);
    assert(tetration_mod(high, 0, wide) == 1 && tetration_mod(high, high, PowerTowerModulus(1)) == 0);
    std::vector<U> long_zero(1000000);
    const PowerTowerIndex zeros(long_zero);
    assert(zeros.mod(0, long_zero.size(), wide) == 1 && zeros.mod(1, long_zero.size(), wide) == 0);
    assert(zeros.capped(1, long_zero.size(), 5) == 0 && zeros.capped(2, long_zero.size(), 1) == 1);
    assert(zeros.capped(0, 0, 0) == 0 && zeros.capped(0, 0, 1) == 1);
    long_zero.back() = 7;
    const PowerTowerIndex positive_suffix(long_zero);
    assert(positive_suffix.mod(0, long_zero.size(), wide) == 0);
    assert(positive_suffix.mod(1, long_zero.size(), wide) == 1);
    bool bad = false;
    try { (void)PowerTowerModulus(0); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)zeros.capped(7, 2, 0); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    std::map<U, PowerTowerModulus> plans;
    std::size_t n, q;
    while (std::cin >> n >> q) {
        std::vector<U> a(n);
        for (U& b : a) std::cin >> b;
        const PowerTowerIndex index(a);
        for (std::size_t i = 0; i < q; ++i) {
            std::size_t l, r;
            U m, cap;
            std::cin >> l >> r >> m >> cap;
            const auto& plan = plans.try_emplace(m, m).first->second;
            std::cout << index.mod(l, r, plan) << ' ' << index.capped(l, r, cap) << '\n';
        }
    }
}
"""


def expected(xs, mod, cap):
    if not xs:
        return 1 % mod, min(cap, 1)
    e = 1
    for b in xs[:0:-1]:
        if b >= 2 and b.bit_length() * e > 8192:
            return None
        e = b ** e
    b = xs[0]
    if b <= 1 or e < 64:
        exact = b ** e
    else:
        exact = cap  # b>=2 and e>=64 suffice for any uint64 cap.
    return pow(b, e, mod), min(cap, exact)


def main():
    rng = random.Random(298437)
    hi = (1 << 64) - 1
    wide = [hi, hi - 1, (1 << 63), (1 << 63) - 1, 18446744073709551557]
    mods = list(range(1, 150)) + [256, 243, 1728, 1_000_000_000, 998244353] + wide
    configs = [list(p) for k in range(5) for p in product(range(4), repeat=k)]
    configs += [rng.choices([0, 0, 1, 1, 2, 3, 4, 5, hi], k=rng.randrange(1, 12))
                for _ in range(300)]
    for m in (8, 32, 81, 256, 729, 1 << 63):
        phi = m // 2 if m % 2 == 0 else m // 3 * 2
        configs.extend([[a, phi + delta] for a in (0, 1, 2, 3, hi) for delta in (-1, 0, 1)])
    configs += [[3, 3, 3, 3], [2, 2, 2, 2, 2], [hi, hi], [hi, 0, 0, 0]]
    payload, answers = [], []
    for row in configs:
        queries = []
        for l in range(len(row) + 1):
            for r in range(l, len(row) + 1):
                for m in [rng.choice(mods), rng.choice(mods), rng.choice(wide), rng.choice(mods)]:
                    cap = rng.choice([0, 1, 2, 3, 32, 63, 64, 65, (1 << 63), hi, rng.getrandbits(64)])
                    ans = expected(row[l:r], m, cap)
                    if ans is not None:
                        queries.append(f"{l} {r} {m} {cap}\n")
                        answers.append(ans)
        payload.append(f"{len(row)} {len(queries)}\n")
        payload.append(" ".join(map(str, row)) + "\n")
        payload.extend(queries)
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / "driver.cpp"
        exe = Path(tmp) / "driver"
        src.write_text(DRIVER)
        repo = Path(__file__).resolve().parent.parent
        flags = shlex.split(os.environ.get("POWER_TOWER_TEST_FLAGS", "-O2 -Wall -Wextra -Werror -mno-avx -mno-avx2"))
        subprocess.run([os.environ.get("CXX", "g++"), "-std=c++20", *flags, "-I", str(repo), str(src),
                        "-o", str(exe)], check=True)
        got = subprocess.run([str(exe)], input="".join(payload), capture_output=True, text=True, check=True)
    assert [tuple(map(int, line.split())) for line in got.stdout.splitlines()] == answers
    print(f"{len(answers)} exact big-integer range checks")


if __name__ == "__main__":
    main()
