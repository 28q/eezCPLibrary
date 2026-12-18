"""Check greedy prefixes with Python's arbitrary-precision rational arithmetic."""
from fractions import Fraction
from random import Random
from subprocess import run
import sys

UINT64_MAX = (1 << 64) - 1


def expected(p, q, budget):
    integer = p // q
    rest = Fraction(p, q) - integer
    denominators = []
    status = 0
    while rest:
        if len(denominators) == budget:
            status = 1
            break
        d = -(rest.denominator // -rest.numerator)
        # Verify the greedy condition by independent rational comparisons.
        assert Fraction(1, d) <= rest < Fraction(1, d - 1)
        reduced_next = rest - Fraction(1, d)
        if reduced_next.denominator > UINT64_MAX:
            status = 2
            break
        denominators.append(d)
        rest = reduced_next
    assert all(a < b for a, b in zip(denominators, denominators[1:]))
    assert (integer + sum(Fraction(1, d) for d in denominators) + rest
            == Fraction(p, q))
    return [integer, rest.numerator, rest.denominator, status, *denominators]


rng = Random(2450300)
cases = [(p, q, budget) for p in range(57) for q in range(1, 56) for budget in (0, 1, 4, 64)]
cases += [(rng.getrandbits(64), rng.getrandbits(64) or 1, rng.randrange(12))
          for _ in range(1000)]
cases += [(rng.randrange(1, 1 << 18), rng.randrange(1, 1 << 18), 64)
          for _ in range(1000)]
cases += [(1, UINT64_MAX, 64), (2, UINT64_MAX, 64), (6, 7, 2),
          (UINT64_MAX, 1, 0), (0, UINT64_MAX, 0), (5, 121, 64),
          (UINT64_MAX-1, UINT64_MAX, 64)]
# The product q*d can exceed uint64 even though the reduced remainder fits.
cases += [(3, 8_999_999_998, 64), (3, 8_999_999_998, 1)]
q = 37 * ((1 << 36) - 1)
cases += [(38, q-delta, 64) for delta in range(200)]
input_text = ''.join(f'{p} {q} {budget}\n' for p, q, budget in cases)
got = run([sys.argv[1]], input=input_text, capture_output=True, text=True, check=True).stdout.splitlines()
assert len(got) == len(cases)
status_counts = [0, 0, 0]
for line, (p, q, budget) in zip(got, cases):
    want = expected(p, q, budget)
    assert list(map(int, line.split())) == want, (p, q, budget, line, want)
    status_counts[want[3]] += 1
assert all(status_counts)
print(f"{len(cases)} cases: complete/limited/overflow = {status_counts}")
