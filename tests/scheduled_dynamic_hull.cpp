#include "../fast/geometry/ScheduledDynamicHull.hpp"
#include <cassert>
#include <climits>
#include <random>
#include <set>

using Hull = eez::fast::ScheduledDynamicHull;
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

int main() {
    Hull h;
    assert(h.empty() && h.time() == -1);
    queries(h,{},{2,3},1,1);
    try { h.insert({1,1},0); assert(false); }
    catch (const std::invalid_argument&) {}
    assert(h.time() == -1);
    // Build each grid subset, then compare all lattice queries nearby.
    for (int mask=0; mask<512; ++mask) {
        Hull g;
        std::multiset<P> points;
        for (int i=0; i<9; ++i) if ((mask>>i)&1) {
            P p{i/3-1,i%3-1};
            g.insert(p);
            points.insert(p);
        }
        V a = rebuild(points);
        for (int x=-3; x<=3; ++x)
            for (int y=-3; y<=3; ++y) queries(g,a,{x,y},x,y);
    }

    std::mt19937 rng(190211169);
    for (int mode=0; mode<6; ++mode) {
        auto coord = [&]() -> int {
            if (mode == 0) return int(rng()%11)-5;
            if (mode == 1) return int(rng());
            if (mode == 2) return rng()%2 ? INT_MIN+int(rng()%5) : INT_MAX-int(rng()%5);
            return int(rng()%2001)-1000;
        };
        Hull g;
        std::multiset<P> s;
        const int steps = 3000;
        std::vector<V> out(steps+1);
        for (int t=0; t<=steps; ++t) {
            for (auto p : out[t]) s.erase(s.find(p));
            if (t == steps || rng()%7 == 0) g.advance();
            else {
                P p{coord(),coord()};
                if (mode == 3) p.second = p.first*p.first;
                if (mode == 4) p.first = 5;
                if (mode == 5) p.second = 3*p.first;
                int end = std::min(steps,t+1+int(rng()%360));
                if (t%31 == 0) end = steps;
                g.insert(p,end);
                out[end].push_back(p);
                s.insert(p);
            }
            assert(g.time() == t && g.size() == int(s.size()) && g.empty() == s.empty());
            V a = rebuild(s);
            queries(g,a,{coord(),coord()},coord(),coord());
            queries(g,a,{0,0},LLONG_MIN,LLONG_MAX);
            if (!a.empty()) {
                int k = int(rng()%a.size());
                P p = a[k], q = a[(k+1)%a.size()];
                queries(g,a,p,1LL*p.second-q.second,1LL*q.first-p.first);
            }
        }
        assert(g.empty());
    }
    // Many expirations at once, repeated support ties, and answers
    // used to choose the subsequent input.
    for (int x=-10000; x<=10000; ++x) h.insert({x,x*x},20001);
    for (int x=-10000; x<=10000; ++x) {
        assert(h.minimum(-2*x,1) == P(x,x*x));
        auto t = h.tangents({x,x*x-1});
        assert(t);
        if (x > -10000 && x < 10000) {
            auto n = h.neighbors({x,x*x});
            assert(n && n->first.first == x-1 && n->second.first == x+1);
        }
    }
    h.advance();
    assert(h.empty());
    h.insert({3,7});
    h.insert({h.maximum(0,1)->second,8});
    assert(h.maximum(1,0) == P(7,8));
}
