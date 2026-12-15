"""Quadratic Python-integer oracle, including torus lifts and 129-bit distances."""
from itertools import combinations
import os
from pathlib import Path
import random
import shlex
import subprocess
import tempfile

DRIVER = r"""
#include "daily/geometry/ClosestPair2D.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    std::uint64_t px, py;
    while (std::cin >> n >> px >> py) {
        std::vector<eez::daily::ClosestPoint2D> p(n);
        for (auto& a : p) std::cin >> a.x >> a.y;
        const auto r = eez::daily::closest_pair_2d(p, px, py);
        if (!r) std::cout << "none\n";
        else std::cout << r->first << ' ' << r->second << ' ' << r->squared_carry << ' '
                       << static_cast<std::uint64_t>(r->squared_low >> 64) << ' '
                       << static_cast<std::uint64_t>(r->squared_low) << '\n';
    }
}
"""


def oracle(points, px, py):
    def delta(a, b, p):
        d = abs(a - b)
        if p:
            d %= p
            d = min(d, p - d)
        return d
    return min(((delta(x, vx, px)**2 + delta(y, vy, py)**2, i, j)
                for (i, (x, y)), (j, (vx, vy)) in combinations(enumerate(points), 2)), default=None)


def main():
    rng = random.Random(892254)
    hi = (1 << 63) - 1
    lo = -(1 << 63)
    full = (1 << 64) - 1
    cases = [
        ([], 0, 0), ([(lo, hi)], 1, full),
        ([(lo, lo), (hi, hi)], 0, 0),
        ([(lo, lo), (0, hi)], full, 0),
        ([(lo, lo), (hi, hi), (lo+1, hi-1)], full, full),
        ([(0, 0), (1, 1), (2, 2), (0, 0)], 1, 1),
        ([(4, 4), (1, 0), (1, 0), (4, 4)], 0, 0),
        ([(0, 0), (0, 4), (0, 2)], 0, 4),
        ([(0, 0), (2, 0), (1, 0), (-1, 0)], 0, 0),
    ]
    periods = [0, 0, 0, 1, 2, 7, 13, 50, full, full - 1, 1 << 63, (1 << 63) - 1]
    for t in range(10000):
        n = rng.randrange(2, 28)
        if t % 4 == 0:
            points = [(rng.randint(-30, 30), rng.randint(-30, 30)) for _ in range(n)]
        elif t % 4 == 1:
            points = [(rng.randint(lo, hi), rng.randint(lo, hi)) for _ in range(n)]
        elif t % 4 == 2:
            pool = [lo, lo+1, lo+13, -1, 0, 1, hi-13, hi-1, hi]
            points = [(rng.choice(pool), rng.choice(pool)) for _ in range(n)]
        else:
            points = [(rng.randint(-100, 100), 0) for _ in range(n)]
        if t % 5 == 0:
            px, py = 0, 0
        elif t % 5 == 1:
            px, py = rng.choice(periods), 0
        else:
            px, py = rng.choice(periods), rng.choice(periods)
        cases.append((points, px, py))
    expected = [oracle(p, px, py) for p, px, py in cases]
    n, m = 500000, 140000
    cases.extend((([(2*i, 0) for i in range(n)], 0, 0),
                  ([(2*i, 0) for i in range(m)], 2*m-1, full)))
    expected += [(4, 0, 1), (1, 0, m-1)]
    lines = []
    for p, px, py in cases:
        lines.append(f"{len(p)} {px} {py}\n")
        lines.extend(f"{x} {y}\n" for x, y in p)
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / "driver.cpp"
        exe = Path(tmp) / "driver"
        src.write_text(DRIVER)
        repo = Path(__file__).resolve().parent.parent
        flags = shlex.split(os.environ.get("CLOSEST_TEST_FLAGS", "-O2 -Wall -Wextra -Werror -mno-avx -mno-avx2"))
        subprocess.run([os.environ.get("CXX", "g++"), "-std=c++20", *flags, "-I", str(repo), str(src),
                        "-o", str(exe)], check=True)
        got = subprocess.run([str(exe)], input="".join(lines), capture_output=True, text=True, check=True)
    actual = got.stdout.splitlines()
    assert len(actual) == len(expected)
    for i, (line, exp) in enumerate(zip(actual, expected)):
        if exp is None:
            assert line == "none"
        else:
            a, b, carry, upper, lower = map(int, line.split())
            assert ((carry << 128) | (upper << 64) | lower, a, b) == exp, (i, cases[i], exp, line)
    print(f"{len(expected)-2} quadratic oracle clouds, and {n}/{m} point planar/torus witnesses")


if __name__ == "__main__":
    main()
