#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/LaminarDAG.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/LaminarDAG.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {
template<bool Longest = false>
class LaminarDAG {
public:
    using Weight = std::int64_t;

private:
    using I = Weight;
    using Span = std::pair<int, int>;
    static constexpr I INF = std::numeric_limits<I>::max();
    static I plus(I a, I b) { return a == INF || b == INF ? INF : a + b; }
    struct Tree {
        int l,r,lc=-1,rc=-1,parent=-1,heavy=-1,sz=1,head=-1,pos=-1,end=-1,dep=0;
        I unit=INF,head_value=INF;
    };
    // f(x)=min(x+c,d), composed top to bottom.
    // pl/pr sum left/right sibling values along heavy edges.
    struct Agg {int chain=-1; I c=0,d=INF,pl=0,pr=0;};
    static Agg mul(Agg a,Agg b) {
        if(a.chain==-1) return b;
        if(b.chain==-1) return a;
        if(a.chain!=b.chain || a.chain==-2) return {-2};
        return {a.chain,plus(a.c,b.c),std::min(a.d,plus(a.c,b.d)),plus(a.pl,b.pl),plus(a.pr,b.pr)};
    }
    int n_;
    std::vector<Tree> t_;
    std::vector<int> order_,unit_,id_;
    std::vector<I> weight_;
    // A multiset is allocated only for spans with multiple registered IDs.
    std::vector<I> direct_;
    std::vector<int> bucket_;
    std::vector<std::multiset<I>> parallel_;
    std::vector<Agg> s_;
    std::size_t base_ = 1;
    bool fits(int v, int l, int r) const { return l <= t_[v].l && t_[v].r <= r; }

    I direct(int v)const {
        return v < static_cast<int>(direct_.size()) ? direct_[v] : INF;
    }
    I convert(std::optional<I> w) const {
        if (!w) return INF;
        const I bound = weight_limit();
        if (*w < -bound || *w > bound) throw std::out_of_range("weight outside exact arithmetic limit");
        return Longest ? -*w : *w;
    }
    void connect(int v,int a,int b) {
        t_[v].lc=a;t_[v].rc=b;t_[a].parent=t_[b].parent=v;
    }
    int group(const std::vector<int>& ch,int l,int r) {
        if(l+1==r) return ch[l];
        const int mid=l+(r-l)/2, a=group(ch,l,mid), b=group(ch,mid,r);
        int v=t_.size();
        t_.push_back({t_[a].l,t_[b].r});
        connect(v,a,b);
        return v;
    }

    Agg get(int l,int r)const {
        Agg a,b;
        for (auto x = base_ + l, y = base_ + r; x < y; x /= 2, y /= 2) {
            if (x & 1) a = mul(a, s_[x++]);
            if (y & 1) b = mul(s_[--y], b);
        }
        return mul(a,b);
    }
    I full(int v)const {
        return get(t_[v].pos,t_[t_[v].head].end).d;
    }
    Agg own(int v)const {
        auto& z=t_[v];
        if(z.heavy<0) return {z.head,INF,std::min(z.unit,direct(v)),0,0};
        int light=z.heavy==z.lc?z.rc:z.lc;
        I bonus=t_[light].head_value;
        return {z.head,bonus,direct(v),light==z.lc?bonus:0,light==z.rc?bonus:0};
    }
    void changed(int v) {
        while(v>=0) {
            auto p=base_+t_[v].pos;
            s_[p]=own(v);
            for(p/=2;p;p/=2) s_[p]=mul(s_[2*p],s_[2*p+1]);
            int h=t_[v].head;
            I value=full(h);
            if(value==t_[h].head_value) break;
            t_[h].head_value=value;
            v=t_[h].parent;
        }
    }
    int highest(int v,int l,int r)const {
        for(;;) {
            int h=t_[v].head;
            if(!fits(h,l,r)) {
                int a=t_[h].pos+1,b=t_[v].pos;
                while(a<b) {int m=a+(b-a)/2;if(fits(order_[m],l,r)) b=m;else a=m+1;}
                return order_[a];
            }
            int p=t_[h].parent;
            if(p<0 || !fits(p,l,r)) return h;
            v=p;
        }
    }
    int lca(int a,int b)const {
        while(t_[a].head!=t_[b].head) {
            int x=t_[a].head,y=t_[b].head;
            if(t_[x].dep<t_[y].dep) b=t_[y].parent;
            else a=t_[x].parent;
        }
        return t_[a].dep<t_[b].dep?a:b;
    }
    // Fold side siblings up to, but excluding, the ancestor.
    I crossing(int u, int ancestor, bool right) const {
        auto pick=[&](Agg s){return right?s.pr:s.pl;};
        I result=0;
        for(;;) {
            int h=t_[u].head;
            if(h==t_[ancestor].head) return plus(result,pick(get(t_[ancestor].pos+1,t_[u].pos)));
            result=plus(result,pick(get(t_[h].pos,t_[u].pos)));
            int p=t_[h].parent;
            if(p==ancestor) return result;
            if((right && h==t_[p].lc) || (!right && h==t_[p].rc))
                result=plus(result,full(t_[p].heavy));
            u=p;
        }
    }

public:
    // Unit edges start at weight zero. All registered shortcuts start disabled.
    LaminarDAG(int n, const std::vector<std::pair<int, int>>& jumps) : n_(n) {
        if (n < 1) throw std::invalid_argument("expected at least one vertex");
        constexpr int max_int = std::numeric_limits<int>::max();
        // Every valid binary expansion has exactly 2(n-1)-1 nodes for n>1.
        if (n > max_int / 2 + 2 || jumps.size() > std::size_t(max_int))
            throw std::length_error("too many vertices or shortcuts");
        std::vector<Span> a;
        if (jumps.size() > a.max_size() || std::size_t(n) > a.max_size() - jumps.size())
            throw std::length_error("too many spans");
        a.reserve(jumps.size() + n);
        for(auto [l,r]:jumps) {
            if(l<0 || r>=n || l>=r) throw std::out_of_range("jump span");
            a.emplace_back(l,-r);
        }
        if(n==1) return;
        for(int i=0;i+1<n;++i) a.emplace_back(i,-(i+1));
        a.emplace_back(0,-(n-1));
        std::sort(a.begin(),a.end());
        a.erase(std::unique(a.begin(),a.end()),a.end());
        const std::size_t nodes = 2 * std::size_t(n - 1) - 1;
        if (a.size() > nodes) throw std::invalid_argument("crossing jumps");
        base_ = std::bit_ceil(nodes);
        if (base_ > s_.max_size() / 2) throw std::length_error("transfer tree too large");
        t_.reserve(nodes);
        for (auto [l,r] : a) t_.push_back({l,-r});
        direct_.assign(a.size(), INF);
        bucket_.assign(a.size(), -1);
        weight_.assign(jumps.size(), INF);
        std::vector<int> multiplicity(a.size());
        id_.reserve(jumps.size());
        for (auto [l,r] : jumps) {
            int v = static_cast<int>(std::lower_bound(a.begin(), a.end(), Span(l,-r)) - a.begin());
            id_.push_back(v);
            if (++multiplicity[v] == 2) {
                bucket_[v] = static_cast<int>(parallel_.size());
                parallel_.emplace_back();
            }
        }
        unit_.resize(n-1);
        const int original=a.size();
        std::vector<std::vector<int>> children(original);
        std::vector<int> stack;
        // Immediate children are ordered and tile their parent thanks to unit leaves.
        for(int u=0;u<original;++u) {
            auto x=t_[u];
            while(!stack.empty() && t_[stack.back()].r<=x.l)stack.pop_back();
            if(!stack.empty()) {
                int p=stack.back();
                if(x.r>t_[p].r) throw std::invalid_argument("crossing jumps");
                children[p].push_back(u);
            }
            stack.push_back(u);
            if(x.l+1==x.r) {
                unit_[x.l]=u;
                t_[u].unit=0;
            }
        }
        for(int u=0;u<original;++u) {
            auto& ch=children[u];
            if(ch.empty()) continue;
            if (ch.size() < 2) throw std::invalid_argument("invalid laminar spans");
            const int m=ch.size()/2;
            int a=group(ch,0,m),b=group(ch,m,ch.size());
            connect(u,a,b);
        }

        std::vector<int> pre{0};
        pre.reserve(t_.size());
        order_.reserve(t_.size());
        for(std::size_t i=0;i<pre.size();++i) {
            int u=pre[i];
            for(int v:{t_[u].lc,t_[u].rc}) if(v>=0) {
                t_[v].dep=t_[u].dep+1;
                pre.push_back(v);
            }
        }
        for(auto it=pre.rbegin();it!=pre.rend();++it) {
            auto& z=t_[*it];
            if(z.lc<0) z.head_value=z.unit;
            else {
                auto &x=t_[z.lc], &y=t_[z.rc];
                z.sz+=x.sz+y.sz;
                z.heavy=x.sz>=y.sz?z.lc:z.rc;
                z.head_value=plus(x.head_value,y.head_value);
            }
        }
        stack={0};
        while(!stack.empty()) {
            int h=stack.back();stack.pop_back();
            for(int v=h;v>=0;v=t_[v].heavy) {
                auto& z=t_[v];
                z.head=h;z.pos=order_.size();order_.push_back(v);
                for(int u:{z.lc,z.rc}) if(u>=0 && u!=z.heavy) stack.push_back(u);
            }
            t_[h].end=order_.size();
        }
        s_.resize(2*base_);
        for(int v:order_) s_[base_+t_[v].pos]=own(v);
        for(auto p=base_; --p>0;) s_[p]=mul(s_[2*p],s_[2*p+1]);
    }
    // Each finite edge must satisfy |weight| <= weight_limit().
    Weight weight_limit() const { return (INF - 1) / std::max(1, n_ - 1); }

    void set_unit(int u, std::optional<Weight> weight) {
        if (u < 0 || u >= n_ - 1) throw std::out_of_range("unit ID");
        const int v = unit_[u];
        const I updated = convert(weight);
        if (t_[v].unit == updated) return;
        t_[v].unit = updated;
        changed(v);
    }
    void set_shortcut(int id, std::optional<Weight> weight) {
        if (id < 0 || id >= static_cast<int>(id_.size())) throw std::out_of_range("shortcut ID");
        const int v = id_[id];
        const I updated = convert(weight);
        if (weight_[id] == updated) return;
        I w = updated;
        if (bucket_[v] >= 0) {
            auto& values = parallel_[bucket_[v]];
            if (w != INF) values.insert(w);
            if (weight_[id] != INF) values.erase(values.find(weight_[id]));
            w = values.empty() ? INF : *values.begin();
        }
        weight_[id] = updated;
        if (direct_[v] != w) {
            direct_[v] = w;
            changed(v);
        }
    }
    std::optional<Weight> path(int p, int q) const {
        if (p < 0 || q < 0 || p >= n_ || q >= n_) throw std::out_of_range("vertex");
        if (p > q) return {};
        if (p == q) return 0;
        const int l = highest(unit_[p], p, q), r = highest(unit_[q-1], p, q);
        // The boundary maxima are either equal, or lie on opposite sides of
        // an LCA whose whole span is not covered by the query.
        I ans;
        if (l == r) ans = full(l);
        else {
            const int a = lca(l, r);
            ans = plus(plus(full(l), full(r)), plus(crossing(l, a, true), crossing(r, a, false)));
        }
        if (ans == INF) return {};
        return Longest ? -ans : ans;
    }
};

} // namespace eez::fast
