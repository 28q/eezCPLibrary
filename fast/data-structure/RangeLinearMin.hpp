#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/RangeLinearMin.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/RangeLinearMin.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::fast {

// Add a*i+b to a half-open interval, or assign one position.
// Find the leftmost minimum of value[i]+slope*i in any interval.
class RangeLinearMin {
public:
    using Wide = __int128_t;
    struct Answer { Wide value; int index; };

private:
    // Every inner node stores only the endpoints of the lower bridge
    // between its two children. The left child follows it in preorder.
    struct Node {
        Wide yl = 0, yr = 0, lazy_a = 0, lazy_b = 0;
        int xl = 0, xr = 0, right = -1;
    };
    struct Cursor { int id; Wide a = 0, b = 0; };
    struct Sample { Wide rise, height; int run; };
    std::vector<Node> tree_;
    int n_;
    Wide budget_;

    static Wide magnitude(Wide x) { return x < 0 ? -x : x; }
    void check(int l,int r) const {
        if (l < 0 || l > r || r > n_) throw std::out_of_range("interval");
    }
    Cursor below(Cursor c,bool right) const {
        const auto& p = tree_[c.id];
        return {right ? p.right : c.id+1,c.a+p.lazy_a,c.b+p.lazy_b};
    }
    Wide left_y(Cursor c) const {
        const auto& p = tree_[c.id];
        return p.yl+c.a*p.xl+c.b;
    }
    Sample sample(Cursor c,int split) const {
        const auto& p = tree_[c.id];
        const int d = p.xr-p.xl;
        const Wide h = p.yr-p.yl+c.a*d;
        // At slope k=h/d its two endpoints both minimize y-k*x.
        // Height is d times the supporting line's value at split.
        return {h,left_y(c)*d+h*(split-p.xl),d};
    }
    Wide at_leaf(Cursor c,const Sample& s,int split) const {
        return left_y(c)*s.run+s.rise*(split-tree_[c.id].xl);
    }
    void bridge(int id,int split) {
        auto& p = tree_[id];
        Cursor l{id+1}, r{p.right};
        // At x=split, F(k)=min_j(y[j]+k*(split-j)) is strictly
        // increasing on the left and nonincreasing on the right.
        // Find their unique crossing, dropping one half at each step.
        for (;;) {
            const bool a = tree_[l.id].right < 0, b = tree_[r.id].right < 0;
            if (a && b) break;
            if (a) {
                auto y = sample(r,split);
                r = below(r,at_leaf(l,y,split) < y.height);
            } else if (b) {
                auto x = sample(l,split);
                l = below(l,x.height < at_leaf(r,x,split));
            } else {
                auto x = sample(l,split), y = sample(r,split);
                bool larger_slope = x.rise*y.run >= y.rise*x.run;
                bool lower_height = x.height*y.run < y.height*x.run;
                if (larger_slope != lower_height) l = below(l,lower_height);
                else r = below(r,lower_height);
            }
        }
        p.xl = tree_[l.id].xl;
        p.xr = tree_[r.id].xl;
        p.yl = left_y(l);
        p.yr = left_y(r);
    }
    void build(int id,int l,int r,const std::vector<long long>& a) {
        auto& p = tree_[id];
        if (r-l == 1) {
            p.xl = p.xr = l;
            p.yl = p.yr = a[l];
            return;
        }
        int m = l+(r-l)/2;
        p.right = id+2*(m-l);
        build(id+1,l,m,a);
        build(p.right,m,r,a);
        bridge(id,m);
    }
    void apply(int id,Wide a,Wide b) {
        Node& p = tree_[id];
        p.yl += a*p.xl+b;
        p.yr += a*p.xr+b;
        if (p.right >= 0) {
            p.lazy_a += a;
            p.lazy_b += b;
        }
    }
    void edit(int id,int l,int r,int lo,int hi,Wide a,Wide b,bool overwrite) {
        Node& p = tree_[id];
        if (lo <= l && r <= hi) {
            if (overwrite) p.yl = p.yr = b;
            else apply(id,a,b);
            return;
        }
        int m = l+(r-l)/2;
        if (p.lazy_a || p.lazy_b) {
            apply(id+1,p.lazy_a,p.lazy_b);
            apply(p.right,p.lazy_a,p.lazy_b);
            p.lazy_a = p.lazy_b = 0;
        }
        if (lo < m) edit(id+1,l,m,lo,hi,a,b,overwrite);
        if (hi > m) edit(p.right,m,r,lo,hi,a,b,overwrite);
        bridge(id,m);
    }
    Answer query(Cursor c,int l,int r,int lo,int hi,Wide slope) const {
        if (lo <= l && r <= hi) {
            while (tree_[c.id].right >= 0) {
                const auto& p = tree_[c.id];
                c = below(c,p.yr-p.yl+(slope+c.a)*(p.xr-p.xl) < 0);
            }
            int i = tree_[c.id].xl;
            return {left_y(c)+slope*i,i};
        }
        int m = l+(r-l)/2;
        if (hi <= m) return query(below(c,false),l,m,lo,hi,slope);
        if (lo >= m) return query(below(c,true),m,r,lo,hi,slope);
        auto x = query(below(c,false),l,m,lo,hi,slope);
        auto y = query(below(c,true),m,r,lo,hi,slope);
        return x.value <= y.value ? x : y;
    }

public:
    explicit RangeLinearMin(const std::vector<long long>& values) {
        if (values.size() > std::size_t(std::numeric_limits<int>::max()/4))
            throw std::length_error("too many positions");
        n_ = int(values.size());
        Wide d = std::max(1,n_);
        budget_ = (Wide(1)<<124)/(d*d)-(Wide(1)<<63);
        if (n_) {
            tree_.resize(2*n_-1);
            build(0,0,n_,values);
        }
    }
    int size() const { return n_; }
    Wide remaining_budget() const { return budget_; }

    void add(int l,int r,long long slope,long long intercept) {
        check(l,r);
        if (l == r) return;
        Wide fee = std::max(magnitude(intercept),magnitude(Wide(slope)*(n_-1)+intercept));
        if (fee > budget_) throw std::overflow_error("linear update budget exceeded");
        budget_ -= fee;
        edit(0,0,n_,l,r,slope,intercept,false);
    }
    void set(int i,long long value) {
        if (i < 0 || i >= n_) throw std::out_of_range("position");
        edit(0,0,n_,i,i+1,0,value,true);
    }
    std::optional<Answer> minimum(int l,int r,long long slope = 0) const {
        check(l,r);
        if (l == r) return std::nullopt;
        return query({0},0,n_,l,r,slope);
    }
};
} // namespace eez::fast
