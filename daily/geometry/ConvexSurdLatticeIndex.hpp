#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexSurdLatticeIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexSurdLatticeIndex.hpp.html

#include "../math/QuadraticSurdFloorMoments.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Exact integer backend (e.g. boost::multiprecision::cpp_int).
template<class Int>
class ConvexSurdLatticeIndex {
    using Moments = QuadraticSurdFloorMoments<Int>;
public:
    using Surd = typename Moments::Surd;
    struct Vertex { Surd x, y; };
    struct Point { std::int64_t x; Int y; };
    struct Totals { Int count = 0, xsum = 0, ysum = 0; };

    ConvexSurdLatticeIndex(Int radicand, std::span<const Vertex> polygon,
        std::int64_t xmin = std::numeric_limits<std::int64_t>::min(),
        std::int64_t xmax = std::numeric_limits<std::int64_t>::max())
        : moments_(radicand), d_(std::move(radicand)) {
        if (xmin > xmax) throw std::invalid_argument("reversed lattice x clip");
        const Int r = moments_.floor({0,1,1});
        const bool square = r*r == d_;
        std::vector<Vertex> v;
        v.reserve(polygon.size());
        for (auto p : polygon) {
            if (p.x.c <= 0 || p.y.c <= 0) throw std::invalid_argument("nonpositive surd denominator");
            if (square) {
                p.x.a += r*p.x.b; p.x.b = 0;
                p.y.a += r*p.y.b; p.y.b = 0;
            }
            p.x = reduce(std::move(p.x));
            p.y = reduce(std::move(p.y));
            if (v.empty() || compare(v.back(),p) != 0) v.push_back(std::move(p));
        }
        if (v.size() > 1 && compare(v.front(),v.back()) == 0) v.pop_back();
        if (v.size() < 3) invalid_polygon();
        const auto cmp = [&](const Vertex& a, const Vertex& b) { return compare(a,b) < 0; };
        const auto [a,b] = std::minmax_element(v.begin(),v.end(),cmp);
        if (compare(a->x,b->x) == 0) invalid_polygon();
        const auto lo = static_cast<std::size_t>(a-v.begin());
        const auto hi = static_cast<std::size_t>(b-v.begin());
        auto one = chain(v,lo,hi,true);
        auto two = chain(v,lo,hi,false);
        // At least one sample distinguishes the two piecewise-linear graphs.
        // Validate every union breakpoint before relying on their order.
        int order = 0;
        walk(one,two,[&](const Piece& p, const Piece& q, const Surd& l, const Surd& rr, bool) {
            for (const Surd* x : {&l,&rr}) {
                const int cmp_y = compare(at(p.line,*x),at(q.line,*x));
                if (!cmp_y) continue;
                if (order && cmp_y != order) invalid_polygon();
                order = cmp_y;
            }
        });
        if (!order) invalid_polygon();
        if (order > 0) one.swap(two);
        if (compare(at(one.front().line,a->x),a->y)!=0 ||
            compare(at(two.back().line,b->x),b->y)!=0) invalid_polygon();
        for (std::size_t i=1; i<one.size(); ++i)
            if (compare(one[i-1].line.slope,one[i].line.slope) > 0) invalid_polygon();
        for (std::size_t i=1; i<two.size(); ++i)
            if (compare(two[i-1].line.slope,two[i].line.slope) < 0) invalid_polygon();

        walk(one,two,[&](const Piece& low, const Piece& up, const Surd& l, const Surd& rr, bool final) {
            Int first = ceil(l), last = final ? moments_.floor(rr) : Int(ceil(rr)-1);
            if (first < xmin) first = xmin;
            if (last > xmax) last = xmax;
            if (first > last) return;
            Slice s{std::move(first),std::move(last),up.line,
                    {negate(low.line.slope),negate(low.line.intercept)},totals_.count,0};
            const auto t = rows(s,s.last);
            totals_.count += t.count;
            totals_.xsum += t.xsum;
            totals_.ysum += t.ysum;
            s.end_count = totals_.count;
            slices_.push_back(std::move(s));
        });
    }

    [[nodiscard]] const Totals& totals() const { return totals_; }

    [[nodiscard]] Int rank_less(std::int64_t x, const Int& y) const {
        const Int xx = x;
        auto it = std::lower_bound(slices_.begin(),slices_.end(),xx,
            [](const Slice& s, const Int& key) { return s.last < key; });
        if (it == slices_.end()) return totals_.count;
        if (xx < it->first) return it->prefix;
        Int ans = it->prefix;
        if (it->first < xx) ans += rows(*it,Int(xx-1)).count;
        const Surd sx{xx,0,1};
        const Int v = moments_.floor(at(it->negative_lower,sx));
        const Int count = moments_.floor(at(it->upper,sx))+v+1;
        const Int k = y+v;
        return ans+(k<0 ? Int(0) : std::min(k,count));
    }

    // Throws on a negative or unavailable zero-based index.
    [[nodiscard]] Point kth(const Int& k) const {
        if (k < 0 || k >= totals_.count) throw std::out_of_range("lattice point rank");
        const auto it = std::upper_bound(slices_.begin(),slices_.end(),k,
            [](const Int& key, const Slice& s) { return key < s.end_count; });
        const Int target = k-it->prefix;
        Int l = it->first, r = it->last;
        // below is the count through l-1.
        Int below = 0;
        while (l < r) {
            const Int mid = l+(r-l)/2;
            const Int pref = rows(*it,mid).count;
            if (pref > target) r = mid;
            else { l = mid+1; below = pref; }
        }
        return {static_cast<std::int64_t>(l),target-below-moments_.floor(at(it->negative_lower,{l,0,1}))};
    }

private:
    struct Line { Surd slope, intercept; };
    struct Piece { Surd left,right; Line line; };
    struct Slice { Int first,last; Line upper,negative_lower; Int prefix,end_count; };
    Moments moments_;
    Int d_;
    Totals totals_;
    std::vector<Slice> slices_;

    [[noreturn]] static void invalid_polygon() { throw std::invalid_argument("not a positive-area cyclic convex polygon"); }
    static Int gcd(Int a,Int b) {
        if (a<0) a=-a;
        if (b<0) b=-b;
        while (b!=0) { Int r=a%b; a=std::move(b); b=std::move(r); }
        return a;
    }
    static Surd reduce(Surd x) {
        if (x.c<0) { x.a=-x.a; x.b=-x.b; x.c=-x.c; }
        const Int g=gcd(gcd(x.a,x.b),x.c);
        return {x.a/g,x.b/g,x.c/g};
    }
    static Surd negate(const Surd& x) { return {-x.a,-x.b,x.c}; }
    static Surd add(const Surd& x,const Surd& y) {
        return reduce({x.a*y.c+y.a*x.c,x.b*y.c+y.b*x.c,x.c*y.c});
    }
    static Surd difference(const Surd& x,const Surd& y) { return add(x,negate(y)); }
    Surd product(const Surd& x,const Surd& y) const {
        return reduce({x.a*y.a+d_*x.b*y.b,x.a*y.b+x.b*y.a,x.c*y.c});
    }
    Surd inverse(const Surd& x) const {
        return reduce({x.a*x.c,-x.b*x.c,x.a*x.a-d_*x.b*x.b});
    }
    int compare(const Surd& x,const Surd& y) const {
        const Int a=x.a*y.c-y.a*x.c, b=x.b*y.c-y.b*x.c;
        const int sa=(a>0)-(a<0), sb=(b>0)-(b<0);
        if (!sa) return sb;
        if (!sb || sa==sb) return sa;
        const Int aa=a*a, bb=b*b*d_;
        return aa==bb ? 0 : aa>bb ? sa : sb;
    }
    int compare(const Vertex& x,const Vertex& y) const {
        const int c=compare(x.x,y.x);
        return c ? c : compare(x.y,y.y);
    }
    Surd at(const Line& line,const Surd& x) const {
        return add(product(line.slope,x),line.intercept);
    }
    Int ceil(const Surd& x) const { return -moments_.floor(negate(x)); }

    std::vector<Piece> chain(const std::vector<Vertex>& v,std::size_t i,std::size_t j,bool fwd) const {
        const Surd& left=v[i].x;
        const Surd& right=v[j].x;
        std::vector<Piece> out;
        int vertical_direction=0;
        while (i!=j) {
            const auto next=fwd ? (i+1==v.size()?0:i+1) : (i?i-1:v.size()-1);
            const auto& a=v[i];
            const auto& b=v[next];
            const int dx=compare(a.x,b.x);
            if (dx>0) invalid_polygon();
            if (!dx) {
                if (compare(a.x,left)!=0 && compare(a.x,right)!=0) invalid_polygon();
                const int dy=compare(a.y,b.y);
                if (vertical_direction && dy!=vertical_direction) invalid_polygon();
                vertical_direction=dy;
            } else {
                vertical_direction=0;
                auto slope=product(difference(b.y,a.y),inverse(difference(b.x,a.x)));
                auto intercept=difference(a.y,product(slope,a.x));
                out.push_back({a.x,b.x,{std::move(slope),std::move(intercept)}});
            }
            i=next;
        }
        return out;
    }
    template<class Emit>
    void walk(const std::vector<Piece>& a,const std::vector<Piece>& b,Emit emit) const {
        std::size_t i=0,j=0;
        while (i<a.size() && j<b.size()) {
            const auto& p=a[i];
            const auto& q=b[j];
            const Surd& l=compare(p.left,q.left)>0 ? p.left : q.left;
            const int c=compare(p.right,q.right);
            const Surd& r=c<0 ? p.right : q.right;
            emit(p,q,l,r,i+1==a.size() && j+1==b.size());
            if (c<=0) ++i;
            if (c>=0) ++j;
        }
    }
    Totals small_run(const Slice& s,const Int& first,std::uint64_t n) const {
        const Surd x{first,0,1};
        const auto u=moments_.moments(n,s.upper.slope,at(s.upper,x));
        const auto v=moments_.moments(n,s.negative_lower.slope,at(s.negative_lower,x));
        const Int nn=n, count=u.sum+v.sum+nn;
        return {count,first*count+u.index_weighted+v.index_weighted+nn*(nn-1)/2,
                u.binomial+u.sum-v.binomial-v.sum};
    }
    Totals rows(const Slice& s,const Int& last) const {
        const Int n=last-s.first+1;
        constexpr auto max=std::numeric_limits<std::uint64_t>::max();
        if (n<=max) return small_run(s,s.first,static_cast<std::uint64_t>(n));
        auto a=small_run(s,s.first,max);
        const auto b=small_run(s,last,1);
        return {a.count+b.count,a.xsum+b.xsum,a.ysum+b.ysum};
    }
};

} // namespace eez::daily
