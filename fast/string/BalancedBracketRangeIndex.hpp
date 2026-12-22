#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/BalancedBracketRangeIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/string/BalancedBracketRangeIndex.hpp.html
#include "../../daily/data-structure/RangeExtremumIndex.hpp"
#include "../../daily/tree/HeavyLightDecomposition.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::fast {

struct BalancedBracketRangeAnswer {
    std::uint64_t count=0;
    std::optional<std::pair<std::size_t,std::size_t>> longest;
    friend bool operator==(const BalancedBracketRangeAnswer&,const BalancedBracketRangeAnswer&)=default;
};

class BalancedBracketRangeIndex {
    using U=std::uint64_t;
    struct Interval {
        int l=0,r=0;
        bool empty() const { return l==r; }
    };
    struct Better {
        bool operator()(Interval a,Interval b) const {
            const auto len_a=a.r-a.l,len_b=b.r-b.l;
            return len_a!=len_b ? len_a>len_b : a.l<b.l;
        }
    };
    struct Profile {
        U count=0;
        Interval longest;
        void add(Profile b) {
            count+=b.count;
            if (Better{}(b.longest,longest)) longest=b.longest;
        }
    };
    struct Node {
        int l=0,r=0,parent=0,order=0;
        U inside=0;  // excludes this node's own primitive pair
    };

    using RMQ=eez::daily::RangeExtremumIndex<Interval,Better>;
    std::vector<Node> nodes_{1}; // 0 joins unrelated runs, but is never a sibling group.
    std::vector<int> owner_,offset_,children_,runs_;
    std::vector<U> child_prefix_,run_prefix_,left_path_,right_path_;
    std::optional<eez::daily::HeavyLightDecomposition> tree_;
    RMQ left_best_,right_best_,run_best_;

    static void check_size(std::size_t n) {
        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("balanced bracket range size");
    }
    static U triangle(int n) { return U(n)*(U(n)+1)/2; }
    int degree(int p) const { return offset_[p+1]-offset_[p]; }
    Profile siblings(int p,int l,int r) const {
        if (l==r) return {};
        assert(p>0&&0<=l&&l<r&&r<=degree(p));
        const auto base=offset_[p];
        const auto children=child_prefix_[base+r-1]-(l?child_prefix_[base+l-1]:0);
        return {children+triangle(r-l),{nodes_[children_[base+l]].l,nodes_[children_[base+r-1]].r}};
    }
    Profile inside(int p) const { return siblings(p,0,degree(p)); }

    Profile clipped_side(int p,int u,int bound,bool prefix) const {
        // Count strict full siblings along the owner path. Maxima are edge labels.
        const auto& sums=prefix?left_path_:right_path_;
        const auto& maxima=prefix?left_best_:right_best_;
        Profile out{sums[u]-sums[p],{}};
        tree_->for_each_path(p,u,[&](auto piece) {
            const auto hit=*maxima.extremum(piece.l,piece.r);
            if (Better{}(hit,out.longest)) out.longest=hit;
        },true);
        const auto& x=nodes_[u];
        if (bound==(prefix?x.r:x.l)) {
            out.add(inside(u));
            // The owner's pair is now complete: add exactly the sibling
            // concatenations that include it. No other path edge aligns.
            if (u!=p) {
                const auto extra=prefix
                    ? siblings(x.parent,0,x.order+1) : siblings(x.parent,x.order,degree(x.parent));
                out.add({static_cast<U>(prefix?x.order+1:degree(x.parent)-x.order),extra.longest});
            }
        }
        return out;
    }

    Profile within_run(int l,int r) const {
        const int u=owner_[l],v=owner_[r-1];
        assert(u>0&&v>0);
        if (u==v) {
            const auto& x=nodes_[u];
            return l==x.l&&r==x.r?Profile{x.inside+1,{l,r}}:Profile{};
        }
        const int p=tree_->lca(u,v);
        const int d=tree_->depth(p);
        const int a=u==p?-1:tree_->ancestor(u,tree_->depth(u)-d-1);
        const int b=v==p?-1:tree_->ancestor(v,tree_->depth(v)-d-1);
        const bool left_partial=a>=0&&l!=nodes_[a].l;
        const bool right_partial=b>=0&&r!=nodes_[b].r;
        const int first=a<0?0:nodes_[a].order+int(left_partial);
        const int last=b<0?degree(p):nodes_[b].order+int(!right_partial);
        auto result=siblings(p,first,last);
        if (left_partial) result.add(clipped_side(a,u,l,false));
        if (right_partial) result.add(clipped_side(b,v,r,true));
        return result;
    }
    Profile range(int l,int r) const {
        if (l==r) return {};
        const auto a=std::upper_bound(runs_.begin(),runs_.end(),l,
            [&](int value,int u){return value<nodes_[u].r;});
        const auto b=std::lower_bound(runs_.begin(),runs_.end(),r,
            [&](int u,int value){return nodes_[u].l<value;});
        if (a>=b) return {};
        int i=static_cast<int>(a-runs_.begin()),j=static_cast<int>(b-runs_.begin());
        const int first=runs_[i],last=runs_[j-1];
        if (first==last) {
            const auto& run=nodes_[first];
            if (l<=run.l&&r>=run.r) return {run.inside,{run.l,run.r}};
            return within_run(std::max(l,run.l),std::min(r,run.r));
        }
        Profile result;
        if (l>nodes_[first].l) {result.add(clipped_side(first,owner_[l],l,false));++i;}
        if (r<nodes_[last].r) {result.add(clipped_side(last,owner_[r-1],r,true));--j;}
        if (i<j) result.add({run_prefix_[j]-run_prefix_[i],*run_best_.extremum(i,j)});
        return result;
    }

    void build(std::span<const int> symbols) {
        check_size(symbols.size());
        const int n=static_cast<int>(symbols.size());
        owner_.assign(n,-1);
        std::vector<int> ends(n,-1),open;
        for (int i=0;i<n;++i) {
            const int c=symbols[i];
            if (c>0) open.push_back(i);
            else if (c<0&&!open.empty()&&std::int64_t(symbols[open.back()])+c==0) {
                ends[open.back()]=i+1;
                open.pop_back();
            } else open.clear(); // Separator or incompatible closing bracket.
        }
        // Only already matched pairs can be ancestors. A discarded opening
        // may have had matched descendants, which must survive as new roots.
        open.clear();
        for (int i=0;i<n;++i) if (ends[i]>=0) {
            while (!open.empty()&&nodes_[open.back()].r<=i) open.pop_back();
            if (open.empty()) {
                if (!runs_.empty()&&nodes_[runs_.back()].r==i) nodes_[runs_.back()].r=ends[i];
                else {
                    runs_.push_back(static_cast<int>(nodes_.size()));
                    nodes_.push_back({i,ends[i]});
                }
            }
            const int p=open.empty()?runs_.back():open.back();
            const int u=static_cast<int>(nodes_.size());
            nodes_.push_back({i,ends[i],p});
            owner_[i]=owner_[ends[i]-1]=u;
            open.push_back(u);
        }
        const int m=static_cast<int>(nodes_.size());
        offset_.assign(static_cast<std::size_t>(m)+1,0);
        for (int i=1;i<m;++i) ++offset_[nodes_[i].parent+1];
        for (int i=0;i<m;++i) offset_[i+1]+=offset_[i];
        auto cursor=offset_;
        children_.resize(m-1);
        std::vector<std::pair<int,int>> edges;
        edges.reserve(m-1);
        for (int u=1;u<m;++u) {
            const int p=nodes_[u].parent;
            nodes_[u].order=cursor[p]-offset_[p];
            children_[cursor[p]++]=u;
            edges.emplace_back(p,u);
        }
        child_prefix_.resize(children_.size());
        for (int u=m;--u;) {
            U c=0;
            for (int i=offset_[u];i<offset_[u+1];++i) {
                c+=nodes_[children_[i]].inside;
                child_prefix_[i]=c;
            }
            nodes_[u].inside=c+triangle(degree(u));
        }
        tree_.emplace(m,edges);
        left_path_.resize(m);right_path_.resize(m);
        std::vector<Interval> left(m),right(m),top;
        top.reserve(runs_.size());
        for (int u=1;u<m;++u) {
            const auto& x=nodes_[u];
            if (!x.parent) continue;
            const auto a=siblings(x.parent,0,x.order);
            const auto b=siblings(x.parent,x.order+1,degree(x.parent));
            left_path_[u]=left_path_[x.parent]+a.count;
            right_path_[u]=right_path_[x.parent]+b.count;
            const int i=tree_->position(u);
            left[i]=a.longest;right[i]=b.longest;
        }
        left_best_=RMQ(std::move(left));
        right_best_=RMQ(std::move(right));
        run_prefix_.push_back(0);
        for (int run:runs_) {
            run_prefix_.push_back(run_prefix_.back()+nodes_[run].inside);
            top.push_back({nodes_[run].l,nodes_[run].r});
        }
        run_best_=RMQ(std::move(top));
    }

public:
    // Positive: opening bracket. Its negation is the closing bracket. Zero separates.
    explicit BalancedBracketRangeIndex(std::span<const int> symbols) { build(symbols); }

    // Common ASCII bracket types. Any other character is a separator.
    explicit BalancedBracketRangeIndex(std::string_view text) {
        check_size(text.size());
        std::vector<int> code;
        code.reserve(text.size());
        for (char c:text) {
            switch (c) {
            case '(': code.push_back(1);break;
            case ')': code.push_back(-1);break;
            case '[': code.push_back(2);break;
            case ']': code.push_back(-2);break;
            case '{': code.push_back(3);break;
            case '}': code.push_back(-3);break;
            case '<': code.push_back(4);break;
            case '>': code.push_back(-4);break;
            default:  code.push_back(0);break;
            }
        }
        build(code);
    }

    std::size_t size() const { return owner_.size(); }
    BalancedBracketRangeAnswer query(std::size_t l,std::size_t r) const {
        if (l>r||r>size()) throw std::out_of_range("balanced bracket range");
        const auto p=range(static_cast<int>(l),static_cast<int>(r));
        BalancedBracketRangeAnswer out{p.count,std::nullopt};
        if (!p.longest.empty()) out.longest.emplace(p.longest.l,p.longest.r);
        return out;
    }
};

} // namespace eez::fast
