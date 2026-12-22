#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/WeightedIntervalOverlap.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/WeightedIntervalOverlap.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

namespace weighted_overlap {
using Coord = std::int64_t;
using Wide = __int128_t;
using Id = std::size_t;
inline constexpr Id no_record = std::numeric_limits<Id>::max();
struct Interval { Coord l, r; };  // half-open
struct WeightedInterval { Coord l, r, weight; };
struct Result {
    Wide score;
    Id record;
    Interval overlap;  // [0,0) when score is zero
};

namespace detail {
inline void consider(Result& best, std::span<const WeightedInterval> a, Interval q, Id id) {
    if (id == no_record) return;
    const auto& v = a[id];
    const Interval overlap{std::max(v.l,q.l),std::min(v.r,q.r)};
    if (overlap.l >= overlap.r || !v.weight) return;
    const Wide score = (Wide(overlap.r)-overlap.l)*v.weight;
    if (score > best.score || (score == best.score && id < best.record))
        best={score,id,overlap};
}

struct Line {
    Id id=no_record;
    int slope=0;  // -1, 0, +1, times the record's weight
};

// No intercepts, no coordinate negation. Even outside applicable intervals,
// each anchored product fits Wide over the entire signed 64-bit domain.
class LineMax {
    std::vector<Coord> x_;
    std::vector<Line> tree_;
    std::span<const WeightedInterval> a_;
    Wide value(Line f,Coord x) const {
        const auto& r=a_[f.id];
        return Wide(r.weight)*(f.slope<0 ? Wide(r.r)-x :
               f.slope>0 ? Wide(x)-r.l : Wide(r.r)-r.l);
    }
    bool better(Line a,Line b,Coord x) const {
        if(a.id==no_record) return false;
        if(b.id==no_record) return true;
        const Wide u=value(a,x), v=value(b,x);
        return u!=v ? u>v : a.id<b.id;
    }
    void full(Id p,Id l,Id r,Line x) {
        if(tree_[p].id==no_record) { tree_[p]=x; return; }
        const Id mid=l+(r-l)/2;
        const bool left=better(x,tree_[p],x_[l]), middle=better(x,tree_[p],x_[mid]);
        if(middle) std::swap(x,tree_[p]);
        if(r-l==1) return;
        if(left!=middle) full(2*p,l,mid,x);
        else if(better(x,tree_[p],x_[r-1])) full(2*p+1,mid,r,x);
    }
    void add(Id p,Id l,Id r,Id lo,Id hi,Line x) {
        if(lo<=l && r<=hi) { full(p,l,r,x); return; }
        const Id mid=l+(r-l)/2;
        if(lo<mid) add(2*p,l,mid,lo,hi,x);
        if(hi>mid) add(2*p+1,mid,r,lo,hi,x);
    }
public:
    LineMax(std::span<const WeightedInterval> a,std::vector<Coord> x):x_(std::move(x)),a_(a) {
        std::sort(x_.begin(),x_.end());
        x_.erase(std::unique(x_.begin(),x_.end()),x_.end());
        if(x_.size()>tree_.max_size()/4) throw std::length_error("weighted overlap index size");
        tree_.resize(4*x_.size());
    }
    Id rank(Coord x) const {
        return std::lower_bound(x_.begin(),x_.end(),x)-x_.begin();
    }
    Id size() const { return x_.size(); }
    void add(Id l,Id r,Line x) { if(l<r) add(1,0,x_.size(),l,r,x); }
    Id query(Coord at) const {
        const Id idx=rank(at);
        Line best;
        for(Id p=1,l=0,r=x_.size();;) {
            if(better(tree_[p],best,at)) best=tree_[p];
            if(r-l==1) return best.id;
            const Id mid=l+(r-l)/2;
            if(idx<mid) { p*=2; r=mid; }
            else { p=2*p+1; l=mid; }
        }
    }
};

inline void sweep(std::span<const WeightedInterval> a,std::span<const Interval> q,
                  std::vector<Id>& records,std::vector<Id>& questions,std::vector<Result>& out,
                  bool by_right) {
    std::vector<Coord> coords;
    coords.reserve(questions.size());
    for(Id i:questions) coords.push_back(by_right?q[i].l:q[i].r);
    LineMax tree(a,std::move(coords));
    std::sort(records.begin(),records.end(),[&](Id i,Id j) { return by_right?a[i].r<a[j].r:a[i].l>a[j].l; });
    std::sort(questions.begin(),questions.end(),[&](Id i,Id j) { return by_right?q[i].r<q[j].r:q[i].l>q[j].l; });
    Id t=0;
    for(Id i:questions) {
        while(t<records.size() && (by_right?a[records[t]].r<=q[i].r:a[records[t]].l>=q[i].l)) {
            const Id j=records[t++];
            const Id l=tree.rank(a[j].l), r=tree.rank(a[j].r);
            if(by_right) {
                tree.add(0,l,{j,0});
                tree.add(l,r,{j,-1});
            } else {
                tree.add(l,r,{j,1});
                tree.add(r,tree.size(),{j,0});
            }
        }
        consider(out[i],a,q[i],tree.query(by_right?q[i].l:q[i].r));
    }
}

inline long double sweep_work(Id a,Id q) {
    const long double lg=std::bit_width(q);
    return 4*lg*(a*lg+q) + 4.L*q*std::bit_width(a);
}

inline void cover(std::span<const WeightedInterval> a,std::span<const Interval> q,
                  std::vector<Id>& records,std::vector<Id>& questions,std::vector<Result>& out) {
    std::vector<Coord> ends;
    ends.reserve(records.size());
    for(Id i:records) ends.push_back(a[i].r);
    std::sort(ends.begin(),ends.end());
    ends.erase(std::unique(ends.begin(),ends.end()),ends.end());
    auto rank=[&](Coord x) -> Id { return ends.end()-std::lower_bound(ends.begin(),ends.end(),x); };
    auto best=[&](Id x,Id y) {
        if(x==no_record) return y;
        if(y==no_record) return x;
        if(a[x].weight!=a[y].weight) return a[x].weight>a[y].weight?x:y;
        return std::min(x,y);
    };
    std::vector<Id> tree(ends.size()+1,no_record);
    std::sort(records.begin(),records.end(),[&](Id x,Id y) { return a[x].l<a[y].l; });
    std::sort(questions.begin(),questions.end(),[&](Id x,Id y) { return q[x].l<q[y].l; });
    Id at=0;
    for(Id i:questions) {
        while(at<records.size() && a[records[at]].l<=q[i].l) {
            const Id j=records[at++];
            for(Id p=rank(a[j].r);p<tree.size();p+=p&(~p+1)) tree[p]=best(tree[p],j);
        }
        Id candidate=no_record;
        for(Id p=rank(q[i].r);p;p&=p-1) candidate=best(candidate,tree[p]);
        consider(out[i],a,q[i],candidate);
    }
}
}  // namespace detail

// For each query, maximize weight * length(record intersect query).
// Ties for positive maxima go to the earliest record. Empty results have no witness.
inline std::vector<Result> maximum(std::span<const WeightedInterval> records,
                                   std::span<const Interval> queries) {
    std::vector<Result> ans(queries.size(),Result{0,no_record,{0,0}});
    std::vector<Id> a,q;
    for(Id i=0;i<records.size();++i) {
        const auto& r=records[i];
        if(r.l>r.r || r.weight<0) throw std::invalid_argument("invalid weighted interval");
        if(r.l!=r.r && r.weight) a.push_back(i);
    }
    for(Id i=0;i<queries.size();++i) {
        if(queries[i].l>queries[i].r) throw std::invalid_argument("invalid overlap query");
        if(queries[i].l!=queries[i].r) q.push_back(i);
    }
    if(a.empty() || q.empty()) return ans;
    const long double dense=static_cast<long double>(a.size())*q.size();
    if(dense<=detail::sweep_work(a.size(),q.size())) {
        for(Id i:q) for(Id j:a) detail::consider(ans[i],records,queries[i],j);
    } else {
        detail::sweep(records,queries,a,q,ans,true);
        detail::sweep(records,queries,a,q,ans,false);
        detail::cover(records,queries,a,q,ans);
    }
    return ans;
}

// Each query must be a subrange of [0,heights.size()). The witness record is
// an index attaining the minimum height of the selected rectangle.
inline std::vector<Result> histogram(std::span<const Coord> heights,
                                     std::span<const Interval> queries) {
    const Id n=heights.size();
    if(n>Id(std::numeric_limits<Coord>::max())) throw std::length_error("histogram size");
    long double cells=0;
    Id active=0;
    for(const auto& q:queries) {
        if(q.l<0 || q.l>q.r || static_cast<std::uint64_t>(q.r)>n)
            throw std::out_of_range("histogram query");
        if(q.l!=q.r) { cells+=q.r-q.l; ++active; }
    }
    for(Coord h:heights) if(h<0) throw std::invalid_argument("negative histogram height");
    if(cells<=std::min(static_cast<long double>(n)*active,detail::sweep_work(n,active))) {
        // For short ranges (or very few queries), don't build the global solver.
        std::vector<Result> out;
        out.reserve(queries.size());
        std::vector<Id> stack;
        for(const auto& q:queries) {
            const Id end=Id(q.r), start=Id(q.l);
            Result best{0,no_record,{0,0}};
            stack.clear();
            for(Id i=start;;++i) {
                while(!stack.empty() && (i==end || heights[stack.back()]>heights[i])) {
                    const Id j=stack.back(); stack.pop_back();
                    const Id low=stack.empty()?start:stack.back()+1;
                    const Wide score=Wide(i-low)*heights[j];
                    if(score>best.score || (score && score==best.score && j<best.record))
                        best={score,j,{Coord(low),Coord(i)}};
                }
                if(i==end) break;
                stack.push_back(i);
            }
            out.push_back(best);
        }
        return out;
    }
    std::vector<WeightedInterval> a(n);
    std::vector<Id> stack;
    for(Id i=0;i<n;++i) {
        while(!stack.empty() && heights[stack.back()]>=heights[i]) stack.pop_back();
        a[i]={stack.empty()?0:Coord(stack.back())+1,Coord(n),heights[i]};
        stack.push_back(i);
    }
    stack.clear();
    for(Id i=n;i--;) {
        while(!stack.empty() && heights[stack.back()]>=heights[i]) stack.pop_back();
        if(!stack.empty()) a[i].r=Coord(stack.back());
        stack.push_back(i);
    }
    auto answer=maximum(a,queries);
    // A clipped span can omit its original bar, even though some bar inside
    // still attains its minimum (or else the rectangle is not optimal).
    std::vector<Id> min_at;
    if(n>min_at.max_size()/2) throw std::length_error("histogram witness size");
    min_at.resize(2*n);
    auto best=[&](Id x,Id y) {
        if(x==no_record) return y;
        if(y==no_record) return x;
        if(heights[x]!=heights[y]) return heights[x]<heights[y]?x:y;
        return std::min(x,y);
    };
    for(Id i=0;i<n;++i) min_at[n+i]=i;
    for(Id i=n;i-- > 1;) min_at[i]=best(min_at[2*i],min_at[2*i+1]);
    for(auto& v:answer) if(v.score) {
        Id l=Id(v.overlap.l)+n,r=Id(v.overlap.r)+n;
        Id i=no_record;
        for(;l<r;l/=2,r/=2) {
            if(l&1) i=best(i,min_at[l++]);
            if(r&1) i=best(i,min_at[--r]);
        }
        v.record=i;
    }
    return answer;
}
}  // namespace weighted_overlap
}  // namespace eez::fast
