#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/CommonIntervalIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/CommonIntervalIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Half-open position intervals whose values are consecutive in every row.
// The rows need not include the identity permutation.
class CommonIntervalIndex {
public:
    struct Node {
        int l,r,parent;
        bool linear;
        std::vector<int> children;
    };
private:
    int n_ = 0;
    std::vector<Node> nodes_;
    std::vector<long long> starts_, ends_, above_;
    std::vector<int> boundary_;

    // At a fixed right endpoint, store sum(max - min - length + 1)
    // over rows for each possible left endpoint. Zero means common.
    struct Gaps {
        int n;
        std::vector<long long> mn, tag;
        explicit Gaps(int n_): n(n_),mn(4*n),tag(4*n) {}
        void add(int a,int b,long long x,int p,int l,int r) {
            if (a <= l && r <= b) {
                mn[p] += x;
                tag[p] += x;
                return;
            }
            int mid = (l+r)/2;
            if (a < mid) add(a,b,x,2*p,l,mid);
            if (b > mid) add(a,b,x,2*p+1,mid,r);
            mn[p] = tag[p]+std::min(mn[2*p],mn[2*p+1]);
        }
        void add(int a,int b,long long x) {
            if (a < b) add(a,b,x,1,0,n);
        }
        int last(int stop,int p,int l,int r,long long shift) const {
            if (l >= stop || mn[p]+shift > 0) return -1;
            if (r-l == 1) return l;
            int mid = (l+r)/2;
            shift += tag[p];
            int z = last(stop,2*p+1,mid,r,shift);
            return z == -1 ? last(stop,2*p,l,mid,shift) : z;
        }
        int last(int stop) const { return last(stop,1,0,n,0); }
    };

    void decompose(const std::vector<std::vector<int>>& rows) {
        Gaps gaps(n_);
        const int k = int(rows.size());
        std::vector<std::vector<int>> low(k),high(k);
        std::vector<int> roots;
        // roots are the maximal common intervals of the processed prefix.
        for (int i = 0; i < n_; ++i) {
            gaps.add(0,i,-k);
            for (int j = 0; j < k; ++j) {
                auto extend = [&](std::vector<int>& s,bool max) {
                    const auto& a = rows[j];
                    while (!s.empty() && (max ? a[s.back()] < a[i] : a[s.back()] > a[i])) {
                        int q = s.back();
                        s.pop_back();
                        gaps.add(s.empty() ? 0 : s.back()+1,q+1,max ? a[i]-a[q] : a[q]-a[i]);
                    }
                    s.push_back(i);
                };
                extend(low[j],false);
                extend(high[j],true);
            }
            int v = int(nodes_.size());
            nodes_.push_back({i,i+1,-1,true,{}});
            while (!roots.empty()) {
                int l = gaps.last(nodes_[v].l);
                if (l < 0) break;
                int u = roots.back();
                if (l > nodes_[u].l) {
                    // The new suffix overlaps the previous root: its last
                    // child and v continue the same linear run in each row.
                    roots.pop_back();
                    nodes_[u].r = i+1;
                    nodes_[u].children.push_back(v);
                    v = u;
                } else {
                    // Exactly two blocks always make a linear node. A
                    // larger minimal suffix has no proper nonsingleton run.
                    int first = int(roots.size())-1;
                    while (nodes_[roots[first]].l > l) --first;
                    std::vector<int> children(roots.begin()+first,roots.end());
                    children.push_back(v);
                    roots.resize(first);
                    v = int(nodes_.size());
                    nodes_.push_back({l,i+1,-1,children.size()==2,std::move(children)});
                }
            }
            roots.push_back(v);
        }
        // Renumber in breadth-first order, even for trees of linear depth.
        std::vector<int> order{roots[0]};
        for (std::size_t i = 0; i < order.size(); ++i) {
            auto& x = nodes_[order[i]];
            for (int& c : x.children) {
                nodes_[c].parent = int(i);
                order.push_back(c);
                c = int(order.size())-1;
            }
        }
        std::vector<Node> out;
        out.reserve(order.size());
        for (int id : order) out.push_back(std::move(nodes_[id]));
        nodes_.swap(out);
    }

    void index() {
        starts_.assign(n_+1,0);
        ends_.assign(n_+1,0);
        above_.assign(nodes_.size(),0);
        boundary_.assign(2*n_,int(nodes_.size()));
        for (int v = 0; v < int(nodes_.size()); ++v) {
            const auto& x = nodes_[v];
            int k = int(x.children.size());
            // A leaf or prime contributes only itself; each internal linear
            // node contributes every consecutive run of >= 2 children.
            if (!x.linear || !k) {
                ++starts_[x.l+1];
                ++ends_[x.r];
            }
            for (int i = 0; i < k; ++i) {
                int c = x.children[i];
                const auto& y = nodes_[c];
                if (i) boundary_[n_+y.l] = v;
                above_[c] = above_[v]+(x.linear ? 1LL*(i+1)*(k-i)-1 : 1);
                if (x.linear) {
                    starts_[y.l+1] += k-1-i;
                    ends_[y.r] += i;
                }
            }
        }
        for (int i = 1; i <= n_; ++i) {
            starts_[i] += starts_[i-1];
            ends_[i] += ends_[i-1];
        }
        for (int i = n_-1; i > 0; --i)
            boundary_[i] = std::min(boundary_[2*i],boundary_[2*i+1]);
    }

    struct Span { int node, left, right; };
    Span span(int l,int r) const {
        // [l,r) has >=2 positions. The smallest parent-before-child ID
        // of an internal boundary is the LCA of l and r-1.
        int v = int(nodes_.size());
        for (int a = n_+l+1,b = n_+r; a < b; a /= 2,b /= 2) {
            if (a&1) v = std::min(v,boundary_[a++]);
            if (b&1) v = std::min(v,boundary_[--b]);
        }
        const auto& ch = nodes_[v].children;
        auto child = [&](int pos) {
            return int(std::lower_bound(ch.begin(),ch.end(),pos,
                [&](int c,int p) { return nodes_[c].r <= p; })-ch.begin());
        };
        return {v,child(l),child(r-1)};
    }
    void check(int l,int r) const {
        if (l < 0 || l > r || r > n_) throw std::out_of_range("position interval");
    }

public:
    explicit CommonIntervalIndex(const std::vector<std::vector<int>>& rows) {
        if (rows.empty()) throw std::invalid_argument("no permutations");
        constexpr auto lim = std::size_t(std::numeric_limits<int>::max());
        if (rows.size() > lim || rows[0].size() > lim/4)
            throw std::length_error("permutations too large");
        n_ = int(rows[0].size());
        std::vector<int> seen(n_,-1);
        for (int i = 0; i < int(rows.size()); ++i) {
            if (rows[i].size() != std::size_t(n_)) throw std::invalid_argument("row length");
            for (int x : rows[i]) {
                if (x < 0 || x >= n_ || seen[x] == i)
                    throw std::invalid_argument("not a permutation");
                seen[x] = i;
            }
        }
        if (n_) decompose(rows);
        index();
    }
    const std::vector<Node>& nodes() const { return nodes_; }
    long long total() const { return ends_[n_]; }
    std::pair<int,int> closure(int l,int r) const {
        check(l,r);
        if (l == r) throw std::invalid_argument("empty interval");
        if (l+1 == r) return {l,r};
        auto [v,i,j] = span(l,r);
        const auto& x = nodes_[v];
        if (!x.linear) return {x.l,x.r};
        return {nodes_[x.children[i]].l,nodes_[x.children[j]].r};
    }
    bool is_common(int l,int r) const {
        check(l,r);
        return l < r && closure(l,r) == std::pair{l,r};
    }
    long long count_inside(int l,int r) const {
        check(l,r);
        if (l == r) return 0;
        long long ans = ends_[r]-starts_[l];
        if (l && r < n_) {
            // Restore intervals with start < l AND end > r, i.e. those
            // containing [l-1,r+1). At the LCA choose both outer endpoints.
            auto [v,i,j] = span(l-1,r+1);
            const auto& x = nodes_[v];
            ans += above_[v]+(x.linear ? 1LL*(i+1)*(int(x.children.size())-j) : 1);
        }
        return ans;
    }
};
} // namespace eez::fast
