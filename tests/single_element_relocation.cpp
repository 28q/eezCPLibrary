#include "../daily/algorithm/SingleElementRelocation.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <random>
#include <string>
#include <vector>

using T = eez::daily::SingleElementRelocation;
using S = std::size_t;
using V = std::vector<int>;

int encode(const V& v) {
    int k=0;
    for (int z : v) k=k*3+z;
    return k;
}

// Replay only physical indices, comparing original occurrence IDs after every
// operation. No LCS, LIS or rank structure is used by this independent oracle.
void replay(const V& p,const V& q,const T::Plan& plan) {
    std::vector<S> a(p.size()); std::iota(a.begin(),a.end(),0);
    std::vector<char> moved(p.size());
    for (auto [id,from,to] : plan.moves) {
        assert(from<a.size() && to<a.size() && from!=to);
        assert(a[from]==id && !moved[id]); moved[id]=true;
        a.erase(a.begin()+from); a.insert(a.begin()+to,id);
    }
    for (S i=0;i<q.size();++i) assert(p[a[i]]==q[i]);
    assert(plan.kept.size()+plan.moves.size()==q.size());
    S lasti=0,lastj=0;
    for (auto [i,j] : plan.kept) {
        assert(i>=lasti && j>=lastj && a[j]==i && !moved[i]);
        lasti=i+1; lastj=j+1;
    }
}

int main() {
    long long pairs=0,plans=0;
    for (int n=0,m=1;n<=6;++n,m*=3) {
        std::vector<V> word(m,V(n));
        std::vector<std::vector<int>> edges(m);
        for (int i=0;i<m;++i) {
            int k=i;
            for (int j=n-1;j>=0;--j) {word[i][j]=k%3;k/=3;}
            for(int j=0;j<n;++j) for(int z=0;z<n;++z) {
                V a=word[i]; int u=a[j]; a.erase(a.begin()+j); a.insert(a.begin()+z,u);
                edges[i].push_back(encode(a));
            }
        }
        for (int i=0;i<m;++i) {
            V d(m,-1); std::queue<int> todo; d[i]=0; todo.push(i);
            while(!todo.empty()) {
                int u=todo.front();todo.pop();
                for(int w:edges[u]) if (d[w]<0) {d[w]=d[u]+1;todo.push(w);}
            }
            for (int j=0;j<m;++j) {
                T t(word[i],word[j]); ++pairs;
                auto count=t.min_moves(); auto p=t.plan();
                assert(t.reachable()==(d[j]>=0) && bool(count)==t.reachable() && bool(p)==bool(count));
                if (!count) continue;
                assert(*count==S(d[j]) && p->moves.size()==*count);
                replay(word[i],word[j],*p); ++plans;
            }
        }
    }
    {
        constexpr S n=200000;
        V p(n),q; std::iota(p.begin(),p.end(),0);
        q=p;std::reverse(q.begin(),q.end());
        T rev(p,q); assert(rev.min_moves()==n-1 && rev.plan()->moves.size()==n-1);
        q=p;std::rotate(q.begin(),q.begin()+1,q.end());
        T rot(p,q); assert(rot.min_moves()==1); replay(p,q,*rot.plan());
        for (S i=0;i<n;++i) p[i]=int(i/2);
        q=p;std::rotate(q.begin(),q.begin()+n/2,q.end()); T sparse(p,q);
        assert(sparse.min_moves()==n/2 && sparse.plan()->moves.size()==n/2);
        std::fill(p.begin(),p.end(),8); q=p; p[n/2]=3; q[n/2+1]=3;
        T trim(p,q); assert(trim.min_moves()==1); replay(p,q,*trim.plan());
        T eq(p,p); assert(eq.min_moves()==0); replay(p,p,*eq.plan());
    }
    {
        std::mt19937 rng(129796);
        for (int k=0;k<600;++k) {
            V p(21),q;
            for (auto& v:p) v=int(rng()%6);
            q=p;std::shuffle(q.begin(),q.end(),rng);
            T t(p,q); auto h=t.plan();assert(h && h->moves.size()==t.min_moves());replay(p,q,*h);
        }
        std::string p="Abc",q="Bca";
        T t(p,q,[](char x,char y){return (x|32)<(y|32);});
        assert(t.min_moves()==1);auto w=t.plan()->moves.front();assert(w.from==0 && w.to==2);
        std::array<long long,2> p2{0,std::numeric_limits<long long>::min()},q2{p2[1],0};
        assert(T(p2,q2).min_moves()==1);
        V a{1,2},b{1};assert(!T(a,b).reachable() && !T(a,b).plan());
    }
    std::cout<<pairs<<" directed BFS word pairs; "<<plans<<" minimal witnesses replayed; 600 random + N=200000 passed\n";
}
