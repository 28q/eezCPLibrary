#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/RadicalClassifier.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/RadicalClassifier.hpp.html
#include "RadicalGrid.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Exact histograms of arbitrary Boolean combinations of radical half-planes.
// The classifier must be a pure total function on ALL bit words, including
// intermediate words from simultaneous toggles. Their signed contributions
// cancel even when the intermediate word describes no actual lattice point.
class RadicalClassifier {
public:
    using Box=RadicalGrid::Box;
    using Row=RadicalGrid::Row;
    using Term=RadicalGrid::Term;
    using Op=RadicalGrid::Op;
    using Z=RadicalGrid::Z;
    using Stats=RadicalGrid::Stats;
    using Bits=std::vector<unsigned char>;

private:
    struct Switch { int bit; Z m,c,d; };
    using Event=std::pair<Z,int>;

    static Z tri(const Z& x) { return x*(x-1)/2; }
    static void add(Stats& a,const Stats& b) {
        a.count+=b.count;
        a.sum_x+=b.sum_x;
        a.sum_y+=b.sum_y;
    }
    static void subtract(Stats& a,const Stats& b) {
        a.count-=b.count;
        a.sum_x-=b.sum_x;
        a.sum_y-=b.sum_y;
    }

    // 0<=i<n, 0<=j<floor((a*i+b)/d). The reduced staircase is the
    // complement of a transposed staircase in a rectangle of height h.
    static Stats stairs(const Z& n,Z a,Z b,const Z& d) {
        Z q=ilp2::detail::floor_div(a,d), w=ilp2::detail::floor_div(b,d);
        a-=q*d; b-=w*d;
        Z h=(a*(n-1)+b)/d, t=tri(n);
        Stats r;
        if (h>0) {
            auto v=stairs(h,d,d+a-b-1,a);
            r={n*h-v.count,t*h-v.sum_y,n*tri(h)-v.sum_x};
        }
        Z area=q*t+w*n, x=q*(t*(2*n-1)/3)+w*t;
        r.sum_y+=q*r.sum_x+w*r.count+(q*x+(w-1)*area)/2;
        r.count+=area;
        r.sum_x+=x;
        return r;
    }
    static Stats full(Box box,const Z& l,const Z& r) {
        Z n=r-l+1, h=Z(box.yr)-box.yl+1, size=n*h;
        return {size,size*(l+r)/2,size*(Z(box.yl)+box.yr)/2};
    }
    // Columns in [l,r] clipped to the box and below the switch, inclusive.
    static Stats below(Box box,const Switch& u,const Z& l,const Z& r) {
        Z p=l,q=r;
        Stats ans;
        Z upper=u.d*box.yr-u.c;
        if (ilp2::detail::clip(-u.m,-upper,p,q)) ans=full(box,p,q);
        p=l; q=r;
        if (ilp2::detail::clip(-u.m,u.c-u.d*box.yl,p,q) &&
            ilp2::detail::clip(u.m,upper-1,p,q)) {
            auto v=stairs(q-p+1,u.m,u.m*p+u.c-u.d*(Z(box.yl)-1),u.d);
            v.sum_x+=p*v.count;
            v.sum_y+=Z(box.yl)*v.count;
            add(ans,v);
        }
        return ans;
    }
    // Toggle bit i exactly on integer abscissae a*x<=b.
    static void toggle(Box box,Bits& state,std::vector<Event>& changes,
                       int i,const Z& a,const Z& b) {
        Z l=box.xl,r=box.xr;
        if (!ilp2::detail::clip(a,b,l,r)) return;
        if (l==box.xl) state[i]^=1;
        else changes.emplace_back(l,i);
        if (r<box.xr) changes.emplace_back(r+1,i);
    }

public:
    template<class Classify>
    static std::vector<Stats> aggregate(Box box,const std::vector<Row>& rows,
                                        int labels,Classify classify,
                                        std::size_t precision_budget=1'000'000) {
        if (labels<1 || labels>65536) throw std::invalid_argument("RadicalClassifier labels");
        std::vector<Stats> out(labels);
        if (box.xl>box.xr || box.yl>box.yr) return out;
        if (rows.size()>1024) throw std::length_error("RadicalClassifier rows");
        Bits low(rows.size());
        std::vector<Event> vertical;
        std::vector<Switch> lines;
        for (int i=0;i<int(rows.size());++i) {
            auto f=RadicalGrid::compile(box,rows[i].terms);
            if (std::size_t(f.bits)>precision_budget)
                throw std::length_error("RadicalClassifier precision");
            precision_budget-=f.bits;
            // XOR the predicate a*x+b*y+c<=t into bit i. Switch at y>floor(L(x)).
            auto le=[&](const Z& t) {
                if (f.b==0) toggle(box,low,vertical,i,f.a,t-f.c);
                else if (f.b>0) {
                    low[i]^=1;
                    lines.push_back({i,-f.a,t-f.c,f.b});
                } else lines.push_back({i,f.a,f.c-t-1,-f.b});
            };
            switch (rows[i].op) {
                case Op::LE: le(f.error); break;
                case Op::LT: le(-f.error-1); break;
                case Op::EQ: le(f.error); le(-f.error-1); break;
                case Op::GE: low[i]^=1; le(-f.error-1); break;
                case Op::GT: low[i]^=1; le(f.error); break;
                default: throw std::invalid_argument("RadicalClassifier operator");
            }
        }
        auto label=[&](const Bits& b) {
            int i=classify(b);
            if (i<0 || i>=labels) throw std::out_of_range("RadicalClassifier label");
            return i;
        };
        // For each x start with the label above all lines. Then add
        // (label before - label after) times the prefix below each line.
        for (int i=-1;i<int(lines.size());++i) {
            Bits state=low;
            std::vector<Event> events=vertical;
            for (int j=0;j<int(lines.size());++j) {
                const auto& v=lines[j];
                if (i<0) state[v.bit]^=1;
                else if (j!=i) {
                    const auto& u=lines[i];
                    // Strictly earlier in the order (rational height, ID).
                    toggle(box,state,events,v.bit,v.m*u.d-u.m*v.d,
                           u.c*v.d-v.c*u.d-int(j>i));
                }
            }
            std::sort(events.begin(),events.end());
            Z l=box.xl;
            auto slab=[&](const Z& r) {
                if (l>r) return;
                int a=label(state);
                if (i<0) add(out[a],full(box,l,r));
                else {
                    state[lines[i].bit]^=1;
                    int b=label(state);
                    state[lines[i].bit]^=1;
                    if (a!=b) {
                        auto z=below(box,lines[i],l,r);
                        add(out[a],z);
                        subtract(out[b],z);
                    }
                }
            };
            for (const auto& [x,bit] : events) {
                if (l<x) slab(x-1);
                state[bit]^=1;
                l=x;
            }
            slab(box.xr);
        }
        return out;
    }
};

} // namespace eez::fast
