import math
import random
import subprocess
import sys

rng = random.Random(139049)
lo64 = -(1 << 63)
hi64 = (1 << 63) - 1
u64 = (1 << 64) - 1

def constrain(state, a, b, mod):
    lo, hi, r, p = state
    if p == 0:
        return state
    g = math.gcd(a, mod)
    if b % g:
        return lo, hi, 0, 0
    q = mod // g
    target = (b // g) * pow(a // g, -1, q) % q if q > 1 else 0
    d = math.gcd(p, q)
    if (target-r) % d:
        return lo, hi, 0, 0
    reduced = q // d
    k = ((target-r)//d) * pow(p//d, -1, reduced) % reduced if reduced > 1 else 0
    new_p = p*reduced
    return lo, hi, (r+p*k)%new_p, new_p

def report(state, query, k):
    lo, hi, r, p = state
    f = lo+(r-lo)%p if p else hi+1
    if f > hi:
        return "0 0 0 NONE 0"
    count = 1+(hi-f)//p
    value = str(f+k*p) if k < count else "NONE"
    hit = int(lo <= query <= hi and (query-r)%p == 0)
    return f"{f} {p if count > 1 else 0} {count} {value} {hit}"

def check(exe):
    rows=[]; expected=[]; updates=rollbacks=wide=0
    for case in range(1800):
        if case%4 == 0: lo,hi=lo64,hi64
        elif case%4 == 1: lo,hi=hi64-100,hi64
        elif case%4 == 2: lo,hi=lo64,lo64+100
        else:lo,hi=-200,200
        hist=[]; state=(lo,hi,0,1)
        ops=[]
        for j in range(66):
            op=rng.randrange(10)
            probe=rng.choice([lo64,hi64,0,lo,hi,rng.randrange(-220,221)])
            k=rng.choice([0,1,10,u64,rng.randrange(301)])
            if j==0 and case%4==0:
                a,b,m=0,0,1
                seq=f"s {a} {b} {m}";updates+=1
                hist.append(state);state=constrain(state,a,b,m)
            elif case==0 and j in (1,2):
                m=(1<<63) if j==1 else u64
                seq=f"u 1 0 {m}";updates+=1
                hist.append(state);state=constrain(state,1,0,m)
            elif op<=2:
                token=rng.randrange(len(hist)+1)
                seq=f"r {token}";rollbacks+=1
                if token<len(hist):
                    state=hist[token];hist=hist[:token]
            elif op==3:
                a=rng.choice([lo64,hi64,rng.randrange(-250,250)])
                b=rng.choice([lo64,hi64,rng.randrange(-250,250)])
                seq=f"c {a} {b}";updates+=1
                hist.append(state);state=(max(state[0],a),min(state[1],b),*state[2:])
            else:
                m=rng.choice([1,2,4,17,2**63,u64,u64-58,1+rng.randrange(u64)])
                if m>100:wide+=1
                if op%2:
                    x=rng.choice([lo64,hi64,0,lo,hi,rng.randrange(-250,250)])
                    a=rng.choice([0,1,2,u64,rng.getrandbits(64)])
                    b=(a*x)%m
                    seq=f"u {a} {b} {m}"
                else:
                    a=rng.choice([0,1,-2,lo64,hi64,rng.randrange(-100,101)])
                    b=rng.choice([0,1,-3,lo64,hi64,rng.randrange(-100,101)])
                    seq=f"s {a} {b} {m}"
                updates+=1;hist.append(state);state=constrain(state,a,b,m)
            ops.append(f"{seq} {probe} {k}")
            expected.append(report(state,probe,k))
        rows.append(f"{lo} {hi} {len(ops)}\n"+"\n".join(ops)+"\n")
    raw="".join(rows).encode()
    got=subprocess.check_output([exe],input=raw).decode().splitlines()
    assert len(got)==len(expected)
    for i,(a,b) in enumerate(zip(got,expected)):
        assert a==b,(i,a,b)
    print(f"{len(got)} states, {updates} updates, {rollbacks} rollbacks, {wide} wide moduli")
if __name__ == "__main__":
    check(sys.argv[1])
