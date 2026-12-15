"""Independent explicit Farey sequences, rational bisection, and coprime scans."""
from bisect import bisect_right
from fractions import Fraction
import math
import os
from pathlib import Path
import random
import shlex
import subprocess
import tempfile


def main():
    rng = random.Random(89241)
    limit = (1 << 64) - 1
    payload, expected = [], []
    ranks, selections, rectangles = 0, 0, 0
    for n in range(1, 111):
        truth = sorted(Fraction(p, q) for q in range(1, n + 1) for p in range(q + 1)
                       if math.gcd(p, q) == 1)
        queries, answers = ["S", "R 0 1", f"R {limit} 1"], [str(len(truth)), "1", str(len(truth))]
        orders = range(len(truth)) if n <= 37 else [0, 1, len(truth)-1, len(truth)//2] + [
            rng.randrange(len(truth)) for _ in range(50)
        ]
        for k in orders:
            a = truth[k]
            queries.extend([f"K {k}", f"R {a.numerator} {a.denominator}"])
            answers.extend([f"{a.numerator} {a.denominator}", str(k+1)])
            selections += 1
            ranks += 1
        for j in range(90):
            if j % 2:
                q = 1 + rng.randrange(limit)
                p = rng.randrange(min(limit, 2*q) + 1)
            else:
                q = 1 + rng.randrange(n*3)
                p = rng.randrange(2*q)
            queries.append(f"R {p} {q}")
            answers.append(str(bisect_right(truth, Fraction(p, q))))
            ranks += 1
        for j in range(24):
            w, h = rng.randrange(n+1), rng.randrange(n*2+1)
            if j % 2:
                w, h = h, w
            count = sum(math.gcd(x,y) == 1 for x in range(1,w+1) for y in range(1,h+1))
            queries.append(f"P {w} {h}")
            answers.append(str(count))
            rectangles += 1
        queries.extend(["R 0 0", f"K {len(truth)}", f"P {n+1} {n+1}"])
        answers.extend(["invalid"]*3)
        payload.append(f"{n} {len(queries)}")
        payload.extend(queries)
        expected.extend(answers)

    n = 1000000
    # Calculate the size independently with a conventional totient sieve.
    phi = list(range(n+1))
    for p in range(2,n+1):
        if phi[p] == p:
            for j in range(p,n+1,p):
                phi[j] -= phi[j] // p
    size = 1 + sum(phi)
    payload.extend([f"{n} 8", "S", "K 1", "K 2", f"K {size//2}", f"K {size-2}",
                    f"P {limit} 2", f"P {limit} 1", "P 0 999999999999"])
    expected.extend([str(size), "1 1000000", "1 999999", "1 2", "999999 1000000",
                     str(limit + (limit+1)//2), str(limit), "0"])

    edge_checks = r"""
#include "daily/math/FareyIndex.hpp"
#include <cassert>
#include <limits>
#include <stdexcept>
int main() {
    using eez::daily::FareyIndex;
    bool bad = false;
    try { (void)FareyIndex(0); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)FareyIndex(5,4); } catch (const std::length_error&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)FareyIndex(std::numeric_limits<FareyIndex::U>::max()); }
    catch (const std::length_error&) { bad = true; }
    assert(bad);
}
"""
    repo = Path(__file__).resolve().parent.parent
    with tempfile.TemporaryDirectory() as temp:
        exe = Path(temp) / "runner"
        flags = shlex.split(os.environ.get("FAREY_TEST_FLAGS", "-O2 -Wall -Wextra -Werror -mno-avx -mno-avx2"))
        cxx = [os.environ.get("CXX", "g++"), "-std=c++20", *flags]
        subprocess.run([*cxx, str(repo/"verify/custom/farey_index.cpp"), "-o", str(exe)], check=True)
        args = "\n".join(payload) + "\n"
        actual = subprocess.run([str(exe)], input=args, capture_output=True, text=True, check=True).stdout.splitlines()
        assert actual == expected
        edge = Path(temp) / "edge.cpp"
        edge.write_text(edge_checks)
        subprocess.run([*cxx, "-I", str(repo), str(edge), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)
    print(f"{ranks} rational ranks, {selections} selects, and {rectangles} primitive rectangle oracles")


if __name__ == "__main__":
    main()
