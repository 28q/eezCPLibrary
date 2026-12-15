"""Exact independent vertex-enumeration checks for optimum and certificates."""
from fractions import Fraction
from itertools import combinations
import os
from pathlib import Path
import random
import shlex
import subprocess
import tempfile


def brute(box, constraints, objective):
    xl, xr, yl, yr = box
    cx, cy = objective
    h = [(1, 0, xr), (-1, 0, -xl), (0, 1, yr), (0, -1, -yl)] + constraints
    best = None
    for (a, b, c), (d, e, f) in combinations(h, 2):
        den = a*e - b*d
        if not den:
            continue
        x, y = c*e - b*f, a*f - c*d
        if den < 0:
            x, y, den = -x, -y, -den
        if any(p*x + q*y > z*den for p, q, z in h):
            continue
        u, v = Fraction(x, den), Fraction(y, den)
        cand = (cx*u + cy*v, -u, -v)
        if best is None or cand > best:
            best = cand
    return None if best is None else (-best[1], -best[2])


def parse(line, constraints):
    p = line.split()
    if p[0] == "yes":
        x, y, d, k, *ids = map(int, p[1:])
        assert d > 0 and k <= 2
        value = Fraction(x, d), Fraction(y, d)
    else:
        assert p[0] == "no"
        k, *ids = map(int, p[1:])
        assert k <= 3
        value = None
    assert k == len(set(ids)) and all(0 <= i < len(constraints) for i in ids)
    return value, [constraints[i] for i in ids]


def main():
    rng = random.Random(471372)
    h = 1 << 30
    test = [
        ((0, 2, 0, 2), [(1, 1, 1)], (1, 1)),
        ((0, 1, 0, 1), [(0, 0, -1)], (0, 1)),
        ((0, 1, 0, 1), [(1, 0, 0), (-1, 0, -1)], (1, 1)),
        ((0, 1, 0, 1), [(1, 0, 0), (0, 1, 0), (-1, -1, -1)], (0, 0)),
        ((-h, h, -h, h), [(h, h-1, h), (h-1, -h, 0), (-h, 1-h, 0)], (h, h-1)),
        ((-h, h, -h, h), [], (0, 0)),
    ]
    for i in range(10000):
        xl, xr = sorted(rng.choices(range(-15, 16), k=2))
        yl, yr = sorted(rng.choices(range(-15, 16), k=2))
        if i % 5 == 0:
            xr = xl
        if i % 9 == 0:
            yr = yl
        s = (h // 20) if i % 7 == 0 else 1
        p = (rng.randint(xl, xr), rng.randint(yl, yr))
        constraints = []
        for _ in range(rng.randrange(11)):
            a, b = rng.randint(-12, 12), rng.randint(-12, 12)
            if i % 3 == 0:
                rhs = a*p[0] + b*p[1] + rng.randrange(8)
                if s > 1:
                    rhs = max(-20, min(20, rhs))
            else:
                rhs = rng.randint(-20, 20)
            constraints.append((s*a, s*b, s*rhs))
        objective = (s*rng.randint(-8, 8), s*rng.randint(-8, 8))
        box = tuple(s*x for x in (xl, xr, yl, yr)) if i % 49 == 0 else (xl, xr, yl, yr)
        test.append((box, constraints, objective))

    big = [(-1, -1, 0), (1, 1, 0)] + [(1, 0, x) for x in range(1, 200001)]
    big_box, big_objective = (-h, h, -h, h), (1, 0)
    invalid = [((1, 0, 0, 1), [], (1, 0)), ((0, h+1, 0, 1), [], (1, 0)),
               ((0, 1, 0, 1), [(0, 0, -h-1)], (0, 0)), ((0, 1, 0, 1), [], (-h-1, 0))]
    inputs = [str(len(test) + len(invalid) + 1)]
    for box, cs, obj in test + [(big_box, big, big_objective)] + invalid:
        inputs.append(" ".join(map(str, [len(cs), *box, *obj, rng.getrandbits(64)])))
        inputs.extend(" ".join(map(str, c)) for c in cs)
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "driver"
        repo = Path(__file__).resolve().parent.parent
        flags = shlex.split(os.environ.get("LP2_TEST_FLAGS", "-O2 -Wall -Wextra -Werror -mno-avx -mno-avx2"))
        subprocess.run([os.environ.get("CXX", "g++"), "-std=c++20", *flags,
                        str(repo / "verify/custom/bounded_linear_program_2.cpp"), "-o", str(exe)], check=True)
        out = subprocess.run([str(exe)], input="\n".join(inputs) + "\n", check=True,
                             capture_output=True, text=True).stdout.splitlines()
    assert len(out) == len(test) + len(invalid) + 1
    infeasible = 0
    for line, (box, cs, obj) in zip(out, test):
        got, certificate = parse(line, cs)
        expected = brute(box, cs, obj)
        assert got == expected, (box, cs, obj, got, expected)
        assert brute(box, certificate, obj) == expected
        infeasible += got is None
    got, certificate = parse(out[len(test)], big)
    assert got == (1, -1) and brute(big_box, certificate, big_objective) == got
    assert out[-len(invalid):] == ["invalid"] * len(invalid)
    print(f"{len(test)} independent optima and certificates, including {infeasible} infeasible")


if __name__ == "__main__":
    main()
