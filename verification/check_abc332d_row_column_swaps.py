#!/usr/bin/env python3
"""Run the four official ABC332 D sample inputs locally; not an online submission."""
import subprocess
import sys

def cases():
    # https://atcoder.jp/contests/abc332/tasks/abc332_d?lang=en
    a = [[1+r*5+c for c in range(5)] for r in range(4)]
    yield a, [[a[i][j] for j in [0,2,1,4,3]] for i in [0,2,1,3]], 3
    yield [[1,1],[1,1]], [[1,1],[1,1000000000]], -1
    a = [[8,1,6],[3,5,7],[4,9,2]]
    yield a, a, 0
    a = [
        [710511029,136397527,763027379,644706927,447672230],
        [979861204,57882493,442931589,951053644,152300688],
        [43971370,126515475,962139996,541282303,834022578],
        [312523039,506696497,664922712,414720753,304621362],
        [325269832,191410838,286751784,732741849,806602693],
    ]
    yield a, [r[::-1] for r in reversed(a)], 20

def main(exe):
    for i,(a,b,want) in enumerate(cases(),1):
        rows=[[len(a),len(a[0])],*a,*b]
        text=''.join(' '.join(map(str,row))+'\n' for row in rows)
        got=subprocess.run([exe],input=text,text=True,capture_output=True,check=True).stdout.split()
        if got != [str(want)]:
            raise RuntimeError(f'ABC332 D sample {i}: expected {want}, got {got}')
    print('ABC332 D: 4/4 official samples (local driver)',flush=True)

if __name__=='__main__':
    main(sys.argv[1])
