#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/IntervalBundleDAG.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/IntervalBundleDAG.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <map>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

// Vertices 0..n-1, fixed arc i->i+1 of weight skip, plus live handles for
// complete forward interval pairs. Handles are distinct even when overlapping.
// Each evaluation sweeps the current compressed endpoints from scratch.
template<class Semiring>
class IntervalBundleDAG {
public:
    using T = typename Semiring::value_type;
    using Interval = std::pair<long long,long long>;
    struct Seed { long long l,r; T value; };

private:
    static_assert(!std::is_same_v<T,bool>, "use an integer or wrapper for Boolean values");
    struct Bundle { long long l,r,s,t; T weight; };
    // For incoming dp x and a uniform additive input y over a segment,
    // last = x*p + y*s ; sum = x*t + y*d. Multiplication is ordered.
    struct Transfer { T p,t,s,d; };
    struct Event { int l,r,next_begin,next_end; T weight; };
    static constexpr int limit = INT_MAX/16;
    long long n_;
    Semiring op_;
    T skip_;
    std::map<int,Bundle> edges_;

    void interval(long long l, long long r) const {
        if (l < 0 || r < 0 || l > n_ || r > n_) throw std::out_of_range("bundle interval");
        if (l > r) throw std::invalid_argument("bundle order");
    }
    Transfer join(const Transfer& a, const Transfer& b) const {
        return {
            op_.mul(a.p,b.p),
            op_.add(a.t,op_.mul(a.p,b.t)),
            op_.add(op_.mul(a.s,b.p),b.s),
            op_.add(op_.add(a.d,op_.mul(a.s,b.t)),b.d)
        };
    }
    // Only addition is commutative; no subtraction is assumed.
    class SumTree {
        int n;
        const Semiring& op;
        std::vector<T> tree;
    public:
        SumTree(int m, const Semiring& rule)
            : n(std::max(m,1)), op(rule), tree(2*n,op.zero()) {}
        void set(int i, const T& value) {
            tree[i+=n] = value;
            for (i/=2; i; i/=2) tree[i] = op.add(tree[i*2],tree[i*2+1]);
        }
        const T& all() const { return tree[1]; }
        T sum(int l, int r) const {
            T z = op.zero();
            for (l+=n,r+=n; l<r; l/=2,r/=2) {
                if (l&1) z = op.add(z,tree[l++]);
                if (r&1) z = op.add(z,tree[--r]);
            }
            return z;
        }
    };

public:
    IntervalBundleDAG(long long n, T skip, Semiring op)
        : n_(n), op_(std::move(op)), skip_(std::move(skip)) {
        if (n < 0) throw std::invalid_argument("bundle vertex count");
    }
    int size() const { return int(edges_.size()); }
    void set(int id, long long l, long long r, long long s, long long t, const T& weight) {
        interval(l,r);
        interval(s,t);
        if (l == r || s == t || r > s) throw std::invalid_argument("bundle direction");
        if (size() == limit && !edges_.contains(id)) throw std::length_error("bundle count");
        edges_.insert_or_assign(id,Bundle{l,r,s,t,weight});
    }
    bool erase(int id) { return edges_.erase(id) != 0; }

    std::vector<T> evaluate(const std::vector<Seed>& seeds,
                            const std::vector<Interval>& targets) const {
        if (seeds.size() > limit || targets.size() > limit ||
            edges_.size()+seeds.size()+targets.size() > limit)
            throw std::length_error("bundle evaluation size");
        std::vector<long long> x{0,n_};
        for (const auto& [id,e] : edges_)
            x.insert(x.end(),{e.l,e.r,e.s,e.t});
        for (const auto& e : seeds) {
            interval(e.l,e.r);
            x.insert(x.end(),{e.l,e.r});
        }
        for (auto [l,r] : targets) {
            interval(l,r);
            x.insert(x.end(),{l,r});
        }
        if (targets.empty()) return {};
        std::sort(x.begin(),x.end());
        x.erase(std::unique(x.begin(),x.end()),x.end());
        int cells = int(x.size())-1;
        auto index = [&](long long p) {
            return int(std::lower_bound(x.begin(),x.end(),p)-x.begin());
        };
        std::vector<int> begin(cells+1,-1), end(cells+1,-1);
        std::vector<Event> event;
        event.reserve(edges_.size()+seeds.size());
        auto add = [&](int l, int r, int s, int t, const T& w) {
            if (s == t) return;
            int id = int(event.size());
            event.push_back({l,r,begin[s],end[t],w});
            begin[s] = end[t] = id;
        };
        for (const auto& [id,e] : edges_)
            add(index(e.l),index(e.r),index(e.s),index(e.t),e.weight);
        for (const auto& e : seeds) add(-1,-1,index(e.l),index(e.r),e.value);

        T zero = op_.zero(), one = op_.one();
        std::vector<Transfer> power;
        if (n_) power.push_back({skip_,skip_,one,one});
        for (long long len=n_; len>1; len/=2)
            power.push_back(join(power.back(),power.back()));
        SumTree active(int(event.size()),op_), done(cells,op_);
        T carry = zero;
        for (int i=0; i<cells; ++i) {
            for (int j=end[i]; j>=0; j=event[j].next_end) active.set(j,zero);
            for (int j=begin[i]; j>=0; j=event[j].next_begin) {
                const auto& e = event[j];
                // The source range is already final, even if it abuts this cell.
                if (e.l < 0) active.set(j,e.weight);
                else active.set(j,op_.mul(done.sum(e.l,e.r),e.weight));
            }
            long long length = x[i+1]-x[i];
            int bit = 0;
            while (!(length&1)) {
                length /= 2;
                ++bit;
            }
            Transfer a = power[bit];
            for (length/=2; length; length/=2) {
                ++bit;
                if (length&1) a = join(a,power[bit]);
            }
            done.set(i,op_.add(op_.mul(carry,a.t),op_.mul(active.all(),a.d)));
            carry = op_.add(op_.mul(carry,a.p),op_.mul(active.all(),a.s));
        }
        std::vector<T> answer;
        answer.reserve(targets.size());
        for (auto [l,r] : targets) answer.push_back(done.sum(index(l),index(r)));
        return answer;
    }

    // Sum over source and target vertices; include the length-zero path.
    T fold(long long l, long long r, long long s, long long t) const {
        return evaluate({{l,r,op_.one()}},{{s,t}}).front();
    }
    T path(long long u, long long v) const {
        if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range("bundle vertex");
        return fold(u,u+1,v,v+1);
    }
};

} // namespace eez::fast
