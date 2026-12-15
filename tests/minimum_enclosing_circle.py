"""Independent integer oracle by enumerating support sets and rational circles."""
import os
from pathlib import Path
import random
import shlex
import subprocess
import tempfile

DRIVER = r"""
#include "daily/geometry/MinimumEnclosingCircle.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
using namespace eez::daily;

static void print(__int128_t n) {
    if (n < 0) { std::cout << '-'; n = -n; }
    char digits[40]; int k = 0;
    do { digits[k++] = '0' + n % 10; n /= 10; } while (n);
    while (k) std::cout << digits[--k];
    std::cout << ' ';
}

int main() {
    using M = MinimumEnclosingCircle;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const std::vector<CirclePoint> empty;
    const M none(empty);
    assert(none.support().empty() && !none.center() && !none.approximate_radius());
    assert(none.locate({0, 0}) == M::Location::outside);
    auto line = empty;
    for (int i = 0; i < 100000; ++i) line.push_back({i, i});
    const M large(line);
    assert(large.support().size() == 2 && large.locate(line[1]) == M::Location::inside);
    assert(large.locate(line.front()) == M::Location::boundary);
    assert(large.locate(line.back()) == M::Location::boundary);
    const auto extremes = std::numeric_limits<std::int64_t>::min();
    bool bad = false;
    try { (void)none.locate({extremes, 0}); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    line[0] = {0, extremes};
    try { (void)M(line); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    int n, q;
    std::uint64_t seed;
    while (std::cin >> n >> q >> seed) {
        std::vector<CirclePoint> p(n);
        for (auto& point : p) std::cin >> point.x >> point.y;
        const M circle(p, seed);
        for (auto i : circle.support()) assert(i < p.size() && circle.locate(p[i]) == M::Location::boundary);
        const auto c = *circle.center();
        print(c.x_numerator); print(c.y_numerator); print(c.denominator);
        std::cout.precision(20);
        std::cout << *circle.approximate_radius() << ' ';
        for (int j = 0; j < q; ++j) {
            CirclePoint point;
            std::cin >> point.x >> point.y;
            const auto loc = circle.locate(point);
            std::cout << (loc == M::Location::boundary ? 'b' : loc == M::Location::inside ? 'i' : 'o');
        }
        std::cout << '\n';
    }
}
"""


def norm(p):
    return p[0] ** 2 + p[1] ** 2


def distance2(p, x, y, d):
    return (p[0] * d - x) ** 2 + (p[1] * d - y) ** 2


def naive(points):
    best = None

    def consider(x, y, d, p):
        nonlocal best
        if not d:
            return
        if d < 0:
            x, y, d = -x, -y, -d
        r2 = distance2(p, x, y, d)
        if best is not None and r2 * best[2] ** 2 >= best[3] * d ** 2:
            return
        if all(distance2(q, x, y, d) <= r2 for q in points):
            best = (x, y, d, r2)

    for i, a in enumerate(points):
        ax, ay = a
        consider(ax, ay, 1, a)
        for j, b in enumerate(points[:i]):
            bx, by = b
            consider(ax + bx, ay + by, 2, a)
            for c in points[:j]:
                cx, cy = c
                d = 2 * (ax * (by - cy) + bx * (cy - ay) + cx * (ay - by))
                x = norm(a) * (by - cy) + norm(b) * (cy - ay) + norm(c) * (ay - by)
                y = norm(a) * (cx - bx) + norm(b) * (ax - cx) + norm(c) * (bx - ax)
                consider(x, y, d, a)
    assert best is not None
    return best


def main():
    import math

    repo = Path(__file__).resolve().parent.parent
    rng = random.Random(750154)
    h = 1 << 30
    extreme = [(-h, -h), (-h, h), (h, -h), (h, h), (h-2, h), (-h, -h+1),
               (0, 0), (h, 0), (-h, 0), (-h+1, h-1), (h-1, -h)]
    cocircular = [(5, 0), (0, 5), (-5, 0), (0, -5), (3, 4), (-3, 4), (-4, 3),
                  (4, -3), (0, 0), (4, 0)]
    clouds = [[(h, -h)], extreme] + [cocircular] * 100
    for t in range(5000):
        p = []
        for _ in range(rng.randint(1, 11)):
            x, y = rng.randint(-15, 15), rng.randint(-15, 15)
            if t % 5 == 0:
                p.append((x, 3*x))
            elif t % 5 == 1:
                p.append(rng.choice(extreme))
            elif t % 5 == 2:
                p.append((x % 3, y % 3))
            else:
                p.append((x, y))
        clouds.append(p)

    inputs, expected = [], []
    for p in clouds:
        q = p + [(0, 0), (-12, 15), (25, 28), (-h, h)]
        inputs.append(f"{len(p)} {len(q)} {rng.getrandbits(64)}\n")
        inputs.extend(f"{x} {y}\n" for x, y in p + q)
        x, y, d, r2 = naive(p)
        values = [distance2(point, x, y, d) for point in q]
        labels = "".join("i" if e < r2 else "o" if e > r2 else "b" for e in values)
        expected.append((x, y, d, math.sqrt(r2) / d, labels))
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / "driver.cpp"
        exe = Path(tmp) / "driver"
        src.write_text(DRIVER)
        flags = shlex.split(os.environ.get("MEC_TEST_FLAGS", "-O2 -Wall -Wextra -Werror -mno-avx -mno-avx2"))
        subprocess.run([os.environ.get("CXX", "g++"), "-std=c++20", *flags, "-I", str(repo), str(src),
                        "-o", str(exe)], check=True)
        got = subprocess.run([str(exe)], input="".join(inputs), capture_output=True, text=True, check=True)
    lines = got.stdout.splitlines()
    assert len(lines) == len(expected)
    for line, (x, y, d, radius, labels) in zip(lines, expected):
        cx, cy, cd, cr, cl = line.split()
        assert int(cd) > 0 and int(cx) * d == x * int(cd) and int(cy) * d == y * int(cd)
        assert math.isclose(float(cr), radius, rel_tol=1e-12, abs_tol=1e-12)
        assert labels == cl, (labels, cl)


if __name__ == "__main__":
    main()
