"""Replay official CF733C input fixtures and large constructed controls; no network."""
import random
import subprocess
import sys


def check(binary, p, q, reachable):
    def line(a):
        return " ".join(map(str, a))

    data = f"{len(p)}\n{line(p)}\n{len(q)}\n{line(q)}\n"
    result = subprocess.run([binary], input=data, text=True, capture_output=True,
                            check=True, timeout=10).stdout.split()
    if not reachable:
        assert result == ["NO"], result
        return
    assert result and result[0] == "YES"
    assert len(result) == 1 + 2 * (len(p) - len(q))
    current = p.copy()
    for offset in range(1, len(result), 2):
        eater = int(result[offset]) - 1
        d = result[offset + 1]
        assert d in ("L", "R")
        victim = eater + (1 if d == "R" else -1)
        assert 0 <= eater < len(current) and 0 <= victim < len(current)
        assert current[eater] > current[victim]
        current[eater] += current[victim]
        del current[victim]
    assert current == q


def main(binary):
    # https://codeforces.com/problemset/problem/733/C
    check(binary, [1, 2, 2, 2, 1, 2], [5, 5], True)
    check(binary, [1, 2, 3, 4, 5], [15], True)
    check(binary, [1, 1, 1, 3, 3], [2, 1, 6], False)
    rng = random.Random(733)
    for _ in range(20):
        p = [rng.randint(1, 300) for _ in range(500)]
        q = p.copy()
        for _ in range(rng.randrange(0, 500)):
            candidates = [i for i in range(1, len(q)) if q[i-1] != q[i]]
            if not candidates:
                break
            j = rng.choice(candidates)
            q[j-1:j+1] = [q[j-1]+q[j]]
        check(binary, p, q, True)
        check(binary, p, [q[0]+1, *q[1:]], False)
    print("CF733C: 3 official input fixtures + 40 generated N=500 cases, stdout replay passed")


if __name__ == "__main__":
    main(sys.argv[1])
