#include "../daily/algorithm/MoveToEndTransform.hpp"
#include <array>
#include <cassert>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <vector>
using T = eez::daily::MoveToEndTransform;
using S = std::size_t;
using Pair = std::pair<S,S>;

int code(const std::vector<int>& a) {
    int out=0;
    for (int x : a) out=out*3+x;
    return out;
}

// Enumerate physical removals/reinsertions. The production algorithm does not
// search this graph, or use any of these BFS distances.
std::vector<int> bfs(const std::vector<std::array<std::vector<int>,2>>& moves, int start, int mask) {
    std::vector<int> d(moves.size(),-1);
    std::queue<int> q; q.push(start); d[start]=0;
    while (!q.empty()) {
        int x=q.front(); q.pop();
        for (int k=0;k<2;++k) if (mask & (1<<k))
            for (int y : moves[x][k]) if (d[y]<0) { d[y]=d[x]+1; q.push(y); }
    }
    return d;
}

// A path in layered (state,front-uses,back-uses) space records exact budgets.
std::vector<std::vector<char>> budget_oracle(const std::vector<std::array<std::vector<int>,2>>& m,
                                            int start,int n) {
    std::vector<std::vector<char>> out((n+1)*(n+1),std::vector<char>(m.size()));
    out[0][start]=true;
    for (int f=0;f<=n;++f) for (int b=0;b<=n;++b) {
        int here=f*(n+1)+b;
        for (int k=0;k<2;++k) {
            if ((k==0 ? f : b) == n) continue;
            auto& next=out[here+(k==0 ? n+1 : 1)];
            for (S v=0;v<m.size();++v) if (out[here][v]) {
                next[v]=true; // unused allowance
                for (int w : m[v][k]) next[w]=true;
            }
        }
    }
    return out;
}

Pair replay(const std::vector<int>& p, const std::vector<int>& q, const T::Plan& plan) {
    std::vector<S> live(p.size()); std::iota(live.begin(),live.end(),0);
    std::vector<bool> moved(p.size());
    Pair counts{};
    for (auto [id,i,end] : plan.moves) {
        assert(i<live.size() && live[i]==id && !moved[id]);
        moved[id]=true; live.erase(live.begin()+i);
        if (end==T::End::front) {assert(i!=0); ++counts.first; live.insert(live.begin(),id);}
        else {assert(i!=live.size()); ++counts.second; live.push_back(id);}
    }
    assert(plan.kept_first<=plan.kept_last && plan.kept_last<=q.size());
    for (S i=0;i<q.size();++i) {
        assert(p[live[i]]==q[i]);
        if (plan.kept_first<=i && i<plan.kept_last) assert(!moved[live[i]]);
    }
    return counts;
}

int main() {
    long long pairs=0, budgets=0, plans=0;
    for (int n=0,m=1;n<=6;++n,m*=3) {
        std::vector<std::vector<int>> words(m,std::vector<int>(n));
        std::vector<std::array<std::vector<int>,2>> moves(m);
        for (int v=0;v<m;++v) {
            int t=v;
            for (int j=n-1;j>=0;--j) {words[v][j]=t%3;t/=3;}
            for (int i=0;i<n;++i) for (int k=0;k<2;++k) {
                auto x=words[v]; int e=x[i]; x.erase(x.begin()+i);
                x.insert(k ? x.end() : x.begin(),e); moves[v][k].push_back(code(x));
            }
        }
        for (int v=0;v<m;++v) {
            auto f=bfs(moves,v,1), b=bfs(moves,v,2), e=bfs(moves,v,3);
            auto lim=n<=4?budget_oracle(moves,v,n):std::vector<std::vector<char>>{};
            for (int w=0;w<m;++w) {
                const T t(words[v],words[w]); ++pairs;
                assert(t.reachable()==(e[w]>=0));
                auto check=[&](auto c,auto h,int true_dist,int mask) {
                    assert(bool(c)==(true_dist>=0) && bool(h)==bool(c));
                    if (!c) return;
                    assert(*c==S(true_dist) && h->moves.size()==*c);
                    auto [nf,nb]=replay(words[v],words[w],*h); ++plans;
                    assert((mask&1 || !nf) && (mask&2 || !nb));
                };
                check(t.front_count(),t.front_plan(),f[w],1);
                check(t.back_count(),t.back_plan(),b[w],2);
                check(t.either_count(),t.either_plan(),e[w],3);
                if (!lim.empty()) {
                    std::vector<Pair> pf;
                    for (int a=0;a<=n;++a) for (int z=0;z<=n;++z) {
                        int idx=a*(n+1)+z; bool wanted=lim[idx][w];
                        auto h=t.with_limits(a,z); ++budgets;
                        assert(t.reachable_with_limits(a,z)==wanted && bool(h)==wanted);
                        if (h) {
                            auto [nf,nb]=replay(words[v],words[w],*h); ++plans;
                            assert(nf<=S(a) && nb<=S(z));
                        }
                        if (wanted && (!a || !lim[idx-(n+1)][w]) && (!z || !lim[idx-1][w]))
                            pf.emplace_back(a,z);
                    }
                    assert(t.pareto_counts()==pf);
                }
            }
        }
    }
    {
        std::vector<long long> p{std::numeric_limits<long long>::max()},q;
        T t(p,q); assert(!t.reachable() && !t.with_limits(7,9) && t.pareto_counts().empty());
        std::string s="aBC",u="bcA";
        const T v(s,u,[](char x,char y){return (x|32)<(y|32);});
        assert(v.back_count()==1 && v.reachable_with_limits(0,1));
        assert(v.either_count()==1 && v.with_limits(~S{},~S{}));
    }
    {
        constexpr S n=200000;
        std::vector<int> a(n),b(n); std::iota(a.begin(),a.end(),0);
        std::reverse_copy(a.begin(),a.end(),b.begin());
        const T t(a,b); assert(t.either_count()==n-1 && t.front_count()==n-1 && t.back_count()==n-1);
        auto h=t.either_plan(); assert(h && h->moves.size()==n-1);
        std::fill(a.begin(),a.end(),4); const T z(a,a);
        assert(z.either_count()==0 && z.either_plan()->moves.empty());
        assert((z.pareto_counts()==std::vector<Pair>{{0,0}}));
    }
    std::cout << pairs << " ordered word pairs, " << budgets << " two-budget decisions, "
              << plans << " witnesses replayed; N=200000 controls passed\n";
}
