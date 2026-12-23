"""Run a compiled adapter locally. Source: https://atcoder.jp/contests/abc233/tasks/abc233_f
The first three fixtures are official sample inputs. Remaining instances are independently generated.
"""
import random
import subprocess
import sys

def check(exe, p, edges, expected=None):
    n = len(p)
    # Evaluate reachability separately, using the invariant on each component.
    adj = [[] for _ in p]
    for a, b in edges:
        adj[a].append(b)
        adj[b].append(a)
    seen = [False] * n
    feasible = True
    bound = 0
    for r in range(n):
        if seen[r]:
            continue
        comp = [r]
        seen[r] = True
        for u in comp:
            for v in adj[u]:
                if not seen[v]:
                    comp.append(v)
                    seen[v] = True
        feasible &= sorted(p[i] for i in comp) == sorted(i + 1 for i in comp)
        bound += len(comp) * (len(comp) - 1) // 2
    rows = [str(n), " ".join(map(str, p)), str(len(edges))]
    rows.extend(f"{a+1} {b+1}" for a, b in edges)
    raw = subprocess.check_output([exe], input=("\n".join(rows) + "\n").encode())
    vals = list(map(int, raw.split()))
    if not feasible:
        assert vals == [-1]
        return -1
    k, *ids = vals
    assert 0 <= k <= bound <= 500_000 and k == len(ids)
    if expected is not None:
        assert k == expected
    a = p[:]
    for day in ids:
        assert 1 <= day <= len(edges)
        u, v = edges[day-1]
        a[u], a[v] = a[v], a[u]
    assert a == list(range(1, n+1))
    return k

def main(exe):
    samples = [
        ([5,3,2,4,6,1], [(0,4),(4,5),(0,1),(1,2)]),
        ([3,4,1,2,5], [(0,2),(1,4)]),
        ([1,2,3,4], [(0,1),(0,2),(0,3),(1,2),(1,3),(2,3)]),
    ]
    print("official sample counts:", [check(exe, p, e) for p,e in samples])
    n = 1000
    line = [(i-1,i) for i in range(1,n)]
    order = [v for i in range(n//2) for v in (i,n-1-i)]
    p = [0] * n
    for i,u in enumerate(order):
        p[u] = order[(i+1) % n] + 1
    stress = check(exe, p, line, 499001)
    reverse = check(exe, list(range(n,0,-1)), line, 499500)
    rng = random.Random(3314501)
    total = 2
    for j in range(30):
        edges = [(rng.randrange(i), i) for i in range(1,n)]
        rng.shuffle(edges)
        p = list(range(1,n+1))
        rng.shuffle(p)
        check(exe, p, edges)
        total += 1
    for j in range(5):
        stride = 1+j
        edges = [(i-stride,i) for i in range(stride,n)]
        p = list(range(1,n+1))
        for r in range(stride):
            part = p[r::stride]
            rng.shuffle(part)
            p[r::stride] = part
        check(exe, p, edges)
        total += 1
        if stride > 1:
            p[0],p[1] = p[1],p[0]
            assert check(exe,p,edges) == -1
            total += 1
    dense = [(i,j) for i in range(n) for j in range(i+1,n)][:200000]
    p = list(range(n,0,-1))
    check(exe,p,dense)
    print(f"N=1000 local-checker cases: {total+1}; old-cap counterexample {stress}; sharp reversal bound {reverse}")

if __name__ == "__main__":
    main(sys.argv[1])
