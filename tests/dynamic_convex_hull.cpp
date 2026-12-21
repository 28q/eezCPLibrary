#include "../fast/geometry/DynamicConvexHull.hpp"
#include <cassert>
#include <climits>
#include <random>
#include <set>

using Hull = eez::fast::DynamicConvexHull;
using P = Hull::Point;
using W = Hull::Wide;
using V = std::vector<P>;
using L = Hull::Location;

W cross(P a, P b, P c) {
    return (W(b.first)-a.first)*(W(c.second)-a.second)
         - (W(b.second)-a.second)*(W(c.first)-a.first);
}
W dot(P a, long long x, long long y) { return W(x)*a.first + W(y)*a.second; }
W dist(P a, P b) {
    W x = W(a.first)-b.first, y = W(a.second)-b.second;
    return x*x+y*y;
}

// Rebuild a strict hull independently with Andrew's scan.
V rebuild(const std::multiset<P>& s) {
    V a(s.begin(),s.end()), h;
    a.erase(std::unique(a.begin(),a.end()),a.end());
    if (a.size() <= 1) return a;
    for (int i = 0; i < 2; ++i) {
        auto begin = h.size();
        for (P p : a) {
            while (h.size() >= begin+2 && cross(h[h.size()-2],h.back(),p) <= 0) h.pop_back();
            h.push_back(p);
        }
        h.pop_back();
        std::reverse(a.begin(),a.end());
    }
    return h;
}

void queries(const Hull& h, const V& a, P q, long long x, long long y) {
    int n = int(a.size());
    L loc = n >= 3 ? L::inside : L::outside;
    std::optional<Hull::Pair> nei;
    for (int i=0; i<n; ++i) {
        P p = a[i], r = a[(i+1)%n];
        W z = cross(p,r,q);
        if (z < 0) loc = L::outside;
        if (z == 0 && std::min(p,r) <= q && q <= std::max(p,r)) loc = L::boundary;
        if (q == p && n >= 2) nei = {a[(i+n-1)%n],r};
    }
    assert(h.locate(q) == loc);
    assert(h.neighbors(q) == nei);
    auto t = h.tangents(q);
    assert(bool(t) == (n && loc == L::outside));
    if (t) {
        auto [l,r] = *t;
        assert(std::find(a.begin(),a.end(),l) != a.end());
        assert(std::find(a.begin(),a.end(),r) != a.end());
        for (auto p : a) {
            assert(cross(q,l,p) >= 0 && cross(q,r,p) <= 0);
            if (!cross(q,l,p)) assert(dist(q,l) <= dist(q,p));
            if (!cross(q,r,p)) assert(dist(q,r) <= dist(q,p));
        }
    }
    std::optional<P> lo,hi;
    for (P p : a) {
        W z = dot(p,x,y);
        if (!lo || z < dot(*lo,x,y) || (z == dot(*lo,x,y) && p < *lo)) lo = p;
        if (!hi || z > dot(*hi,x,y) || (z == dot(*hi,x,y) && p < *hi)) hi = p;
    }
    assert(h.minimum(x,y) == lo && h.maximum(x,y) == hi);
    if (x || y) {
        W c = dot(q,x,y);
        assert(h.intersects(x,y,c) == (n && dot(*lo,x,y) <= c && c <= dot(*hi,x,y)));
    }
}

void verify(const Hull& h, const std::multiset<P>& s, P q) {
    V a = rebuild(s);
    int n = int(a.size());
    assert(int(s.size()) == h.size() && h.empty() == s.empty());
    assert(h.count(q) == int(s.count(q)));
    assert(h.vertices() == a && h.hull_size() == n);
    assert(!h.kth(-1) && !h.kth(n));
    W area = 0;
    for (int i=0; i<n; ++i) {
        assert(h.kth(i) == a[i]);
        P p = a[i], r = a[(i+1)%n];
        area += cross({0,0},p,r);
        auto nei = h.neighbors(p);
        if (n == 1) assert(!nei);
        else assert(nei && nei->first == a[(i+n-1)%n] && nei->second == r);
        assert(h.locate(p) == L::boundary && !h.tangents(p));
    }
    assert(h.area2() == area);
    queries(h,a,q,q.first,q.second);
    queries(h,a,{0,0},LLONG_MIN,LLONG_MAX);
}

int main() {
    Hull h;
    std::multiset<P> s;
    auto change = [&](P p, bool add) {
        if (add) { h.insert(p); s.insert(p); }
        else {
            auto it = s.find(p);
            assert(h.erase(p) == (it != s.end()));
            if (it != s.end()) s.erase(it);
        }
        assert(h.count(p) == int(s.count(p)));
    };
    verify(h,s,{0,0});
    // Visit every subset of a grid, including all vertical and flat cases.
    int previous = 0;
    for (int mask=1; mask<=4096; ++mask) {
        int g = mask == 4096 ? 0 : mask ^ (mask>>1);
        int k = __builtin_ctz(unsigned(g ^ previous));
        change({k/3-2,k%3-1},(g>>k)&1);
        previous = g;
        verify(h,s,{1,0});
        V a = rebuild(s);
        for (int x=-4; x<=3; ++x)
            for (int y=-3; y<=3; ++y) queries(h,a,{x,y},x,y);
    }
    std::mt19937 rng(190211169);
    for (int mode=0; mode<5; ++mode) {
        auto coord = [&]() -> int {
            if (mode == 0) return int(rng()%15)-7;
            if (mode == 1) return int(rng());
            if (mode == 2) return rng()%2 ? INT_MIN+int(rng()%3) : INT_MAX-int(rng()%3);
            return int(rng()%301)-150;
        };
        V bag;
        for (int i=0; i<8000; ++i) {
            P p{coord(),coord()};
            if (mode == 3) p.second = p.first*p.first;
            if (mode == 4) p.first = 0;
            bool add = bag.empty() || (bag.size()<120 && rng()%2);
            if (!add && rng()%10) {
                auto& item = bag[rng()%bag.size()];
                p = item;
                item = bag.back();
                bag.pop_back();
            } else add = true;
            if (add) bag.push_back(p);
            change(p,add);
            verify(h,s,{coord(),coord()});
        }
        for (P p : bag) change(p,false);
        verify(h,s,{0,0});
        change({3,4},false);
    }
    // Repeatedly expose and hide an entire chain after ordered insertions.
    for (int i=-10000; i<=10000; ++i) h.insert({i,i*i});
    for (int i=0; i<2000; ++i) {
        h.insert({0,-200000000});
        assert(h.hull_size() == 3);
        assert(h.erase({0,-200000000}));
        assert(h.hull_size() == 20001);
    }
    for (int i=-10000; i<=10000; ++i) assert(h.erase({i,i*i}));
    assert(h.empty());
}
