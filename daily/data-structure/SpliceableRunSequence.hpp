#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SpliceableRunSequence.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SpliceableRunSequence.hpp.html
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// Mutable run-length sequence. One treap node per maximal run.
template<class T,class Equal=std::equal_to<T>>
class SpliceableRunSequence {
public:
    using Index=std::uint64_t;
    struct Run { Index l,r; T value; };
private:
    struct Best { Index pos=0,len=0; };
    struct Node;
    using Ptr=std::unique_ptr<Node>;
    struct Node {
        T value;
        Index len,total,priority,runs=1;
        Best best;
        Ptr left,right;
        Node(const T& x,Index n,Index p):value(x),len(n),total(n),priority(p),best{0,n} {}
    };
    [[no_unique_address]] Equal eq_;
    Index state_;
    Ptr root_;
    inline static std::atomic<Index> next_{0xbea4eae3ad13f321ULL};
    static constexpr Index step=0x9e3779b97f4a7c15ULL;
    static Index hash(Index x) {
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    Index random() { return hash(state_+=step); }
    static Index length(const Ptr& p) { return p?p->total:0; }
    static Index run_count(const Ptr& p) { return p?p->runs:0; }
    static Best choose(Best a,Best b) {
        return a.len>b.len || (a.len==b.len && a.pos<b.pos)?a:b;
    }
    static void pull(Node& p) {
        const auto l=length(p.left),right=l+p.len;
        p.total=right+length(p.right);
        p.runs=1+run_count(p.left)+run_count(p.right);
        p.best={l,p.len};
        if (p.left) p.best=choose(p.best,p.left->best);
        if (p.right) p.best=choose(p.best,{right+p.right->best.pos,p.right->best.len});
    }
    Ptr node(const T& value,Index len) { return std::make_unique<Node>(value,len,random()); }
    static Ptr join(Ptr a,Ptr b) {
        if (!a || !b) return a?std::move(a):std::move(b);
        if (a->priority>b->priority) {
            a->right=join(std::move(a->right),std::move(b));
            pull(*a); return a;
        }
        b->left=join(std::move(a),std::move(b->left));
        pull(*b); return b;
    }
    static Ptr extract_first(Ptr& p) {
        if (p->left) { auto t=extract_first(p->left); pull(*p); return t; }
        auto t=std::move(p);
        p=std::move(t->right);
        pull(*t);
        return t;
    }
    static Ptr extract_last(Ptr& p) {
        if (p->right) { auto t=extract_last(p->right); pull(*p); return t; }
        auto t=std::move(p);
        p=std::move(t->left);
        pull(*t);
        return t;
    }
    static const Node& edge(const Ptr& p,bool last) {
        const auto* q=p.get();
        while (const auto* child=last?q->right.get():q->left.get()) q=child;
        return *q;
    }
    Ptr concat(Ptr a,Ptr b) {
        if (!a || !b) return a?std::move(a):std::move(b);
        if (!eq_(edge(a,true).value,edge(b,false).value)) return join(std::move(a),std::move(b));
        auto x=extract_last(a),y=extract_first(b);
        auto middle=node(x->value,x->len+y->len);
        return join(join(std::move(a),std::move(middle)),std::move(b));
    }
    static std::pair<const Node*,Index> locate(const Ptr& p,Index i) {
        auto* x=p.get();
        Index base=0;
        while (x) {
            const auto l=base+length(x->left);
            if (i<l) x=x->left.get();
            else if (i-l<x->len) return {x,l};
            else { base=l+x->len; x=x->right.get(); }
        }
        return {};
    }
    // Split only on a run boundary, so priorities are preserved.
    static std::pair<Ptr,Ptr> split_boundary(Ptr p,Index k) {
        if (!p) return {};
        const auto l=length(p->left);
        if (k<=l) {
            auto [a,b]=split_boundary(std::move(p->left),k);
            p->left=std::move(b); pull(*p);
            return {std::move(a),std::move(p)};
        }
        auto [a,b]=split_boundary(std::move(p->right),k-l-p->len);
        p->right=std::move(a); pull(*p);
        return {std::move(p),std::move(b)};
    }
    std::pair<Ptr,Ptr> split(Ptr p,Index k) {
        if (!k) return {nullptr,std::move(p)};
        if (k==length(p)) return {std::move(p),nullptr};
        const auto start=locate(p,k).second;
        auto [a,b]=split_boundary(std::move(p),start);
        if (start==k) return {std::move(a),std::move(b)};
        auto q=extract_first(b);
        auto left=node(q->value,k-start),right=node(q->value,q->len-(k-start));
        return {join(std::move(a),std::move(left)),join(std::move(right),std::move(b))};
    }
    static Best longest(const Ptr& p,Index start,Index l,Index r) {
        if (!p || start>=r || start+p->total<=l) return {};
        if (l<=start && start+p->total<=r) return {start+p->best.pos,p->best.len};
        const auto a=start+length(p->left),b=a+p->len;
        auto best=choose(longest(p->left,start,l,r),longest(p->right,b,l,r));
        const auto s=std::max(a,l),t=std::min(b,r);
        if (s<t) best=choose(best,{s,t-s});
        return best;
    }
    template<class Emit>
    static void visit(const Ptr& p,Index start,Index l,Index r,Emit& emit) {
        if (!p || start>=r || start+p->total<=l) return;
        const auto a=start+length(p->left),b=a+p->len;
        visit(p->left,start,l,r,emit);
        const auto s=std::max(a,l),t=std::min(b,r);
        if (s<t) emit(s,t,p->value);
        visit(p->right,b,l,r,emit);
    }
    void check(Index l,Index r) const {
        if (l>r || r>size()) throw std::out_of_range("run sequence interval");
    }
    void check_growth(Index count) const {
        if (count>std::numeric_limits<Index>::max()-size()) throw std::length_error("run sequence length");
    }
public:
    explicit SpliceableRunSequence(Equal eq=Equal{})
        :eq_(std::move(eq)),state_(hash(next_.fetch_add(step,std::memory_order_relaxed))) {}
    SpliceableRunSequence(Index count,const T& value,Equal eq=Equal{}):SpliceableRunSequence(std::move(eq)) {
        if (count) root_=node(value,count);
    }
    Index size() const { return length(root_); }
    Index runs() const { return run_count(root_); }
    Run run_at(Index i) const {
        if (i>=size()) throw std::out_of_range("run sequence position");
        const auto [p,l]=locate(root_,i);
        return {l,l+p->len,p->value};
    }
    T at(Index i) const { return run_at(i).value; }
    void insert(Index i,Index count,const T& value) {
        check(i,i); check_growth(count);
        if (!count) return;
        auto m=node(value,count);
        auto [a,b]=split(std::move(root_),i);
        root_=concat(concat(std::move(a),std::move(m)),std::move(b));
    }
    SpliceableRunSequence cut(Index l,Index r) {
        check(l,r);
        SpliceableRunSequence result(eq_);
        if (l==r) return result;
        auto [ab,c]=split(std::move(root_),r);
        auto [a,b]=split(std::move(ab),l);
        result.root_=std::move(b);
        root_=concat(std::move(a),std::move(c));
        return result;
    }
    void erase(Index l,Index r) { (void)cut(l,r); }
    void fill(Index l,Index r,const T& x) {
        check(l,r);
        if (l==r) return;
        auto m=node(x,r-l);
        auto [ab,c]=split(std::move(root_),r);
        auto [a,b]=split(std::move(ab),l);
        root_=concat(concat(std::move(a),std::move(m)),std::move(c));
    }
    // Both sequences must use the same equivalence relation.
    void splice(Index i,SpliceableRunSequence& other) {
        if (this==&other) throw std::invalid_argument("cannot splice into itself");
        check(i,i); check_growth(other.size());
        if (!other.size()) return;
        auto [a,b]=split(std::move(root_),i);
        root_=concat(concat(std::move(a),std::move(other.root_)),std::move(b));
    }
    std::optional<Run> longest_run(Index l,Index r) const {
        check(l,r);
        if (l==r) return std::nullopt;
        const auto q=longest(root_,0,l,r);
        return Run{q.pos,q.pos+q.len,at(q.pos)};
    }
    template<class Emit>
    void visit_runs(Index l,Index r,Emit emit) const {
        check(l,r);
        if (l<r) visit(root_,0,l,r,emit);
    }
};

} // namespace eez::daily
