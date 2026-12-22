#include "../fast/geometry/OrthogonalWindingIndex.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

using Index = eez::fast::OrthogonalWindingIndex;
using Point = Index::Point;
using Rings = std::vector<std::vector<Point>>;
using Value = std::optional<std::int64_t>;
using Clock = std::chrono::steady_clock;

struct FlatScan {
    struct Edge { std::int64_t fixed, lo, hi; };
    struct V { Edge e; int direction; };
    std::vector<V> vertical;
    std::vector<Edge> horizontal;

    explicit FlatScan(const Rings& rings) {
        for (const auto& ring : rings) {
            for (std::size_t i = 0, j = ring.size()-1; i < ring.size(); j = i++) {
                const auto &a = ring[j], &b = ring[i];
                if (a.x == b.x) {
                    const auto [lo, hi] = std::minmax(a.y,b.y);
                    vertical.push_back({{a.x,lo,hi},b.y > a.y ? 1 : -1});
                } else {
                    const auto [lo, hi] = std::minmax(a.x,b.x);
                    horizontal.push_back({a.y,lo,hi});
                }
            }
        }
    }
    Value query(Point q) const {
        std::int64_t value = 0;
        for (const auto& z : vertical) {
            const auto [x,lo,hi] = z.e;
            if (q.x == x && lo <= q.y && q.y <= hi) return std::nullopt;
            if (x > q.x && lo <= q.y && q.y < hi) value += z.direction;
        }
        for (const auto& [y,lo,hi] : horizontal)
            if (y == q.y && lo <= q.x && q.x <= hi) return std::nullopt;
        return value;
    }
};

static auto rect(std::int64_t x, std::int64_t y, std::int64_t w, std::int64_t h, bool clockwise) {
    std::vector<Point> v{{x,y},{x+w,y},{x+w,y+h},{x,y+h}};
    if (clockwise) std::reverse(v.begin(), v.end());
    return v;
}

struct Data { Rings rings; std::vector<Point> q; };
static Data make(std::string_view kind, int n, int q) {
    Data d;
    std::mt19937_64 rng(0x01937713);
    using I = std::int64_t;
    I qx = 0, qy = 0, scale = 0;
    if (kind == "nested") {
        for (I i = 0; i < n; ++i) d.rings.push_back(rect(-i-1, -i-1, 2*(i+1), 2*(i+1), i%3 == 0));
        qx = qy = -n-32; scale = 2*(n+32);
    } else if (kind == "crossing") {
        for (I i = 0; i < n; ++i) {
            const I x = I(rng()%n), y = I(rng()%n), w = 1+I(rng()%n/2), h = 1+I(rng()%n/2);
            d.rings.push_back(rect(x,y,w,h,rng()&1));
        }
        qx = qy = -16; scale = n*2;
    } else {
        for (I i = 0; i < n; ++i) d.rings.push_back(rect(13*i,(i%11)*11,8,9,i%3 == 0));
        qx = -15; qy = -7; scale = 13*n+24;
    }
    for (int i = 0; i < q; ++i) {
        if (kind == "repeat") d.q.push_back({5,5});
        else d.q.push_back({qx + I(rng()%scale), qy + I(rng()%(kind=="disjoint"?128:scale))});
    }
    return d;
}

static std::uint64_t fold(std::uint64_t cur, Value v) {
    const auto x = v ? std::uint64_t(*v)+1 : 0x3f7afbadULL;
    return (cur*0x9e3779b97f4a7c15ULL)^x;
}
static auto micros(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double,std::micro>(b-a).count();
}
static auto median(std::vector<double> x) {
    std::sort(x.begin(),x.end()); return x[x.size()/2];
}

static void bench(std::string_view kind, int n, int q) {
    const auto data = make(kind,n,q);
    const auto& a = data.rings;
    const auto& z = data.q;
    // Compare every answer outside the timed runs.
    {
        const Index index{std::span<const std::vector<Point>>(a)};
        const FlatScan scan(a);
        for (auto p : z) if (scan.query(p) != index.query(p)) {
            std::cerr << "mismatch kind=" << kind << " x=" << p.x << " y=" << p.y << '\n'; std::exit(1);
        }
    }
    std::vector<double> scans, builds, queries, totals;
    constexpr int reps = 5;
    std::uint64_t checksum=0;
    for (int trial=0;trial<reps;++trial) {
        double tb=0, tq=0, ts=0;
        std::uint64_t p=0, d=0;
        auto indexed = [&] {
            const auto t0 = Clock::now();
            const Index index{std::span<const std::vector<Point>>(a)};
            const auto t1 = Clock::now();
            for (auto x:z) p=fold(p,index.query(x));
            const auto t2 = Clock::now();
            tb=micros(t0,t1); tq=micros(t1,t2);
        };
        auto scan = [&] {
            const auto t0=Clock::now();
            const FlatScan baseline(a);
            for (auto x:z) d=fold(d,baseline.query(x));
            ts=micros(t0,Clock::now());
        };
        if (trial&1) { indexed(); scan(); } else { scan(); indexed(); }
        if (p!=d) std::abort();
        checksum += p;
        scans.push_back(ts); builds.push_back(tb); queries.push_back(tq); totals.push_back(tb+tq);
    }
    std::cout << kind << " | edges=" << n*4 << " Q=" << q
              << " | direct " << median(scans) << " us | build " << median(builds)
              << " us | query " << median(queries) << " us | total " << median(totals)
              << " us | end-to-end " << median(scans)/median(totals) << "x"
              << " | checksum " << checksum << '\n';
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    bench("disjoint",16,4);
    bench("disjoint",256,4);
    bench("disjoint",256,2000);
    bench("disjoint",4096,10000);
    bench("nested",4096,10000);
    bench("crossing",4096,10000);
    bench("repeat",4096,10000);
}
