#include "../daily/data-structure/DualSegmentTree.hpp"
#include "../daily/data-structure/FenwickTree.hpp"
#include "../daily/data-structure/LazySegmentTree.hpp"
#include "../daily/data-structure/PotentialUnionFind.hpp"
#include "../daily/data-structure/RollbackUnionFind.hpp"
#include "../daily/data-structure/SegmentTree.hpp"
#include "../daily/data-structure/SlidingFoldQueue.hpp"
#include "../daily/data-structure/UnionFind.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <deque>
#include <limits>
#include <numeric>
#include <random>
#include <string>

using namespace eez::daily;
std::mt19937 rng(998244353);
int pick(int n) { assert(n > 0); return static_cast<int>(rng() % static_cast<unsigned>(n)); }

template<class F> bool out_of_range(F f) {
    try { f(); return false; } catch (const std::out_of_range&) { return true; }
}
std::string join(const std::vector<std::string>& a, int l, int r) {
    return std::accumulate(a.begin() + l, a.begin() + r, std::string{});
}
void test_fenwick() {
    RangeFenwickTree<long long> singleton(1);
    singleton.add(0, 1, std::numeric_limits<long long>::min());
    assert(singleton.get(0) == std::numeric_limits<long long>::min());
    for (int n : {0, 1, 2, 7, 16, 27, 64, 79}) {
        std::vector<long long> a(n);
        for (auto& x : a) x = pick(5);
        auto b = a;
        FenwickTree bit(a);
        RangeFenwickTree range(b);
        for (int q = 0; q < 1200; ++q) {
            int l = pick(n + 1), r = pick(n + 1);
            if (l > r) std::swap(l, r);
            const int y = pick(23) - 11;
            if (n && q % 3 == 0) {
                const int i = pick(n);
                if (q & 1) { const int delta = pick(8); bit.add(i, delta); a[i] += delta; }
                else { bit.set(i, y + 11); a[i] = y + 11; }
            }
            range.add(l, r, y);
            for (int i = l; i < r; ++i) b[i] += y;
            assert(bit.sum(l, r) == std::accumulate(a.begin()+l, a.begin()+r, 0LL));
            assert(range.sum(l, r) == std::accumulate(b.begin()+l, b.begin()+r, 0LL));
            assert(range.prefix_sum(r) == std::accumulate(b.begin(), b.begin()+r, 0LL));
            const long long total = std::accumulate(a.begin(), a.end(), 0LL);
            const long long target = pick(static_cast<int>(total) + 3) - 1;
            int want = 0;
            for (long long prefix=0; want<n && prefix+a[want]<target; ++want) prefix+=a[want];
            assert(bit.lower_bound(target) == std::size_t(want));
        }
        assert(out_of_range([&] { bit.get(n); }));
        assert(out_of_range([&] { range.add(0, n + 1, 0); }));
    }
}
void test_segment() {
    auto cat = [](const std::string& l, const std::string& r) { return l + r; };
    auto put = [](char c, const std::string& s) { return std::string(s.size(), c); };
    auto newer = [](char f, char) { return f; };
    for (int n : {0, 1, 2, 5, 8, 19, 33}) {
        std::vector<std::string> a(n, "a"), b=a;
        SegmentTree seg(a, std::string{}, cat);
        auto lazy = make_lazy_segment_tree<char>(b, std::string{}, cat, put, newer);
        for (int q = 0; q < 1100; ++q) {
            const int p = pick(n + 1), r = pick(n + 1);
            const auto l = std::min(p,r), u=std::max(p,r);
            const char c = "abcdef"[pick(6)];
            lazy.apply(l,u,c);
            std::fill(b.begin()+l,b.begin()+u,std::string(1,c));
            if (n) {
                int i=pick(n);
                a[i]=std::string(1,c);
                seg.set(i,a[i]);
                if (q % 2) { lazy.set(i, "z"); b[i]="z"; }
                else { lazy.apply(i, c); b[i]=std::string(1,c); }
                assert(seg.get(i)==a[i] && lazy.get(i)==b[i]);
            }
            assert(seg.fold(l,u)==join(a,l,u));
            assert(lazy.fold(l,u)==join(b,l,u));
            assert(seg.all_fold()==join(a,0,n) && lazy.all_fold()==join(b,0,n));
            for (bool left : {false,true}) {
                for (int which=0; which<2; ++which) {
                    const auto& v = which ? b : a;
                    const auto goal = join(v,l,u);
                    const auto ok = [&](const std::string& x) {
                        return left ? goal.ends_with(x) : goal.starts_with(x);
                    };
                    const auto got = which
                        ? (left ? lazy.min_left(u,ok) : lazy.max_right(l,ok))
                        : (left ? seg.min_left(u,ok) : seg.max_right(l,ok));
                    assert(got == std::size_t(left ? l : u));
                }
            }
        }
        assert(out_of_range([&] { seg.get(n); }));
        assert(out_of_range([&] { lazy.apply(n,'x'); }));
    }
}
void test_dual_and_lazy_affine() {
    constexpr long long P = 998244353;
    struct F { long long a,b; };
    struct S { long long sum, len; };
    auto map = [](F f,long long x){ return (f.a*x+f.b)%P; };
    auto map_sum=[](F f,S s){ return S{(f.a*s.sum+f.b*s.len)%P,s.len}; };
    auto composition=[](F f,F g){ return F{f.a*g.a%P, (f.a*g.b+f.b)%P}; };
    auto sum=[](S x,S y){ return S{(x.sum+y.sum)%P,x.len+y.len}; };
    for (int n : {0, 1, 2, 5, 16, 61}) {
        std::vector<long long> a(n);
        for (auto& x:a) x=pick(P);
        std::vector<S> orig;
        for (auto x:a) orig.push_back({x,1});
        auto dual=make_dual_segment_tree<F>(a,map,composition);
        auto lazy=make_lazy_segment_tree<F>(orig,S{},sum,map_sum,composition);
        for (int q=0;q<2000;++q) {
            auto l=pick(n+1), r=pick(n+1);
            if (l>r) std::swap(l,r);
            if (q%7 != 0) {
                F f{pick(11),pick(P)};
                dual.apply(l,r,f); lazy.apply(l,r,f);
                for (int i=l;i<r;++i) a[i]=map(f,a[i]);
            } else if (n) {
                const int i=pick(n);
                a[i]=pick(P);
                dual.set(i,a[i]); lazy.set(i,{a[i],1});
            }
            if (n) assert(dual.get(q%n)==a[q%n] && lazy.get(q%n).sum==a[q%n]);
            assert(lazy.fold(l,r).sum==std::accumulate(a.begin()+l,a.begin()+r,0LL)%P);
        }
    }
}
void test_dsu() {
    constexpr int n=22;
    for(int trial=0;trial<130;++trial) {
        UnionFind dsu(n);
        RollbackUnionFind rollback(n);
        std::vector<int> labels(n);
        std::iota(labels.begin(),labels.end(),0);
        std::vector<std::vector<int>> before;
        for(int q=0;q<300;++q) {
            if (q % 5 == 0 && !before.empty()) {
                const auto s=pick(static_cast<int>(before.size()));
                labels=before[s]; before.resize(s); rollback.rollback(s);
                dsu=UnionFind(n);
                for(int i=0;i<n;++i) for(int j=0;j<i;++j)
                    if(labels[i]==labels[j]) dsu.merge(i,j);
            } else if (q % 7==0 && !before.empty()) {
                assert(rollback.undo()); labels=before.back(); before.pop_back();
                dsu=UnionFind(n);
                for(int i=0;i<n;++i) for(int j=0;j<i;++j)
                    if(labels[i]==labels[j]) dsu.merge(i,j);
            } else {
                const int u=pick(n),v=pick(n);
                const bool merge=labels[u]!=labels[v];
                assert(dsu.merge(u,v)==merge && rollback.merge(u,v)==merge);
                if (merge) {
                    before.push_back(labels);
                    const int old=labels[u], replacement=labels[v];
                    std::replace(labels.begin(),labels.end(),old,replacement);
                }
            }
            const auto groups=dsu.groups();
            assert(rollback.snapshot()==before.size());
            assert(groups.size()==dsu.component_count() && groups.size()==std::size_t(rollback.component_count()));
            for(const auto& g:groups) for(int u:g) {
                assert(dsu.size(u)==int(g.size()) && rollback.size(u)==int(g.size()));
                for (int v=0;v<n;++v) {
                    assert(dsu.same(u,v)==(labels[u]==labels[v]));
                    assert(rollback.same(u,v)==(labels[u]==labels[v]));
                }
            }
        }
    }
    RollbackUnionFind empty(0);
    assert(!empty.undo() && out_of_range([&] { empty.rollback(1); }));
}
void test_noncomm_potential() {
    using Perm=std::array<int,3>;
    const Perm identity{0,1,2};
    auto op=[](Perm a,Perm b){ return Perm{a[b[0]],a[b[1]],a[b[2]]}; };
    auto inverse=[](Perm a) { Perm inv{}; for(int i=0;i<3;++i) inv[a[i]]=i; return inv; };
    std::vector<Perm> perms{identity};
    for(Perm a=identity; std::next_permutation(a.begin(),a.end()); ) perms.push_back(a);
    constexpr int n=18;
    for (int trial=0; trial<130; ++trial) {
        PotentialUnionFind tree(n,identity,op,inverse);
        std::vector<std::vector<std::pair<int,Perm>>> graph(n);
        auto ref=[&](int u,int v)->std::optional<Perm>{
            std::vector<std::optional<Perm>> seen(n);
            std::deque<int> q{v}; seen[v]=identity;
            while(!q.empty()) {
                int from=q.front(); q.pop_front();
                for(auto [to,w]:graph[from]) if(!seen[to]) {
                    seen[to]=op(*seen[from],w); q.push_back(to);
                }
            }
            return seen[u];
        };
        for(int q=0;q<350;++q) {
            int u=pick(n),v=pick(n);
            const Perm x=perms[pick(6)];
            auto rel=ref(u,v);
            assert(tree.relation(u,v)==rel);
            assert(tree.impose(u,v,x)==(!rel||*rel==x));
            if(!rel){graph[v].push_back({u,x});graph[u].push_back({v,inverse(x)});}
            u=pick(n); v=pick(n);
            assert(tree.relation(u,v)==ref(u,v));
        }
    }
}
void test_queue() {
    auto cat=[](const std::string& a,const std::string& b){return a+b;};
    SlidingFoldQueue q(std::string{},cat);
    std::deque<std::string> ref;
    for (int step=0;step<9000;++step) {
        if(ref.empty() || (ref.size()<53 && pick(2))) {
            auto x=std::to_string(pick(10))+"!";
            ref.push_back(x); q.push(x);
        } else {
            assert(q.front()==ref.front());
            q.pop(); ref.pop_front();
        }
        assert(q.size()==ref.size() && q.empty()==ref.empty());
        assert(q.fold()==std::accumulate(ref.begin(),ref.end(),std::string{}));
    }
    while(!q.empty()) q.pop();
    assert(out_of_range([&]{ q.pop(); }) && q.fold().empty());
}
int main() {
    test_fenwick(); test_segment(); test_dual_and_lazy_affine();
    test_dsu(); test_noncomm_potential(); test_queue();
}
