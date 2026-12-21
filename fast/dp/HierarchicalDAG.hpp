#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/HierarchicalDAG.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/HierarchicalDAG.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

// Ordered vertices form the leaves of a fixed full binary tree.
// Every i<j has one arc of weight X_i C_split(i,j) Y_j, with row X,
// column Y and the gate matrix C at their lowest common ancestor.
// Semiring multiplication is ordered; updates assume nonthrowing operations.
template<class S>
class HierarchicalDAG {
public:
    using T=std::decay_t<decltype(std::declval<const S&>().zero())>;
    using V=std::vector<T>;
    struct Vertex { V incoming, outgoing; T weight, seed; };

private:
    struct Node {
        int parent=-1, left=-1, right=-1, depth=0;
        V all, seeded;
    };
    S op_;
    int k_, n_, height_=0;
    std::vector<Vertex> data_;
    std::vector<V> gate_;
    std::vector<Node> tree_;

    void vertex(int i) const {
        if (i<0 || i>=n_) throw std::out_of_range("HierarchicalDAG vertex");
    }
    static void shape(const V& v,int s) {
        if (v.size()!=std::size_t(s)) throw std::invalid_argument("HierarchicalDAG shape");
    }
    T dot(const V& a,const V& b) const {
        T z=op_.zero();
        for (int j=0;j<k_;++j) z=op_.add(z,op_.mul(a[j],b[j]));
        return z;
    }
    void accumulate(V& a,const V& b) const {
        for (std::size_t j=0;j<a.size();++j) a[j]=op_.add(a[j],b[j]);
    }
    V product(const V& a,const V& b,int rows,int cols) const {
        V p(rows*cols,op_.zero());
        for (int i=0;i<rows;++i) for (int t=0;t<k_;++t)
            for (int j=0;j<cols;++j) {
                int e=i*cols+j;
                p[e]=op_.add(p[e],op_.mul(a[i*k_+t],b[t*cols+j]));
            }
        return p;
    }

    // all=sum Y_i path(i,j) X_j over this node.
    // seeded uses seed_i in place of Y_i. A path crosses a split at most once.
    void pull(int u) {
        Node& z=tree_[u];
        if (u<n_) {
            const auto& v=data_[u];
            z.all.resize(k_*k_,op_.zero());
            z.seeded.resize(k_,op_.zero());
            for (int j=0;j<k_;++j) {
                T end=op_.mul(v.weight,v.outgoing[j]);
                z.seeded[j]=op_.mul(v.seed,end);
                for (int i=0;i<k_;++i) z.all[i*k_+j]=op_.mul(v.incoming[i],end);
            }
            return;
        }
        const Node &l=tree_[z.left], &r=tree_[z.right];
        V bridge=product(gate_[u-n_],r.all,k_,k_);
        z.all=product(l.all,bridge,k_,k_);
        accumulate(z.all,l.all);
        accumulate(z.all,r.all);
        z.seeded=product(l.seeded,bridge,1,k_);
        accumulate(z.seeded,l.seeded);
        accumulate(z.seeded,r.seeded);
    }
    void refresh(int u) {
        for (;u!=-1;u=tree_[u].parent) pull(u);
    }

    // Internal node n+p represents the split between vertices p and p+1.
    // A Cartesian tree of the priorities gives leftmost tie-breaking.
    int topology(const std::vector<int>& priorities) {
        if (n_==1) return 0;
        if (!priorities.empty()) {
            std::vector<int> stack;
            for (int p=0;p<n_-1;++p) {
                int v=n_+p, child=p;
                while (!stack.empty() && priorities[stack.back()-n_]>priorities[p]) {
                    child=stack.back();
                    stack.pop_back();
                }
                tree_[v].left=child;
                tree_[v].right=p+1;
                if (!stack.empty()) tree_[stack.back()].right=v;
                stack.push_back(v);
            }
            return stack.front();
        }
        auto id=[&](int l,int r){return l==r ? l : n_+(l+r)/2;};
        std::vector<std::pair<int,int>> stack{{0,n_-1}};
        while (!stack.empty()) {
            auto [l,r]=stack.back();
            stack.pop_back();
            if (l==r) continue;
            int p=(l+r)/2;
            tree_[n_+p].left=id(l,p);
            tree_[n_+p].right=id(p+1,r);
            stack.emplace_back(l,p);
            stack.emplace_back(p+1,r);
        }
        return id(0,n_-1);
    }
    // Include paths starting in the left sibling on the way up from t.
    // Optional seeded scalar tracks all paths ending at the fixed target.
    void lift_end(int& b,V& col,T* seeded) const {
        int p=tree_[b].parent;
        if (b==tree_[p].right) {
            const auto& l=tree_[tree_[p].left];
            V y=product(gate_[p-n_],col,k_,1);
            if (seeded) *seeded=op_.add(*seeded,dot(l.seeded,y));
            accumulate(col,product(l.all,y,k_,1));
        }
        b=p;
    }
    V terminal(int t) const {
        V col=data_[t].incoming;
        for (int i=0;i<k_;++i) col[i]=op_.mul(col[i],data_[t].weight);
        return col;
    }

public:
    // Empty priorities: recursively split inclusive [l,r] at floor((l+r)/2).
    // Otherwise choose the leftmost minimum on the boundary range [l,r).
    HierarchicalDAG(int k,std::vector<Vertex> vertices,std::vector<V> gates,
                    const std::vector<int>& priorities={},S op={})
        : op_(std::move(op)), k_(k), n_(0), data_(std::move(vertices)), gate_(std::move(gates)) {
        if (k<=0 || k>1024) throw std::invalid_argument("HierarchicalDAG channels");
        if (data_.size()>INT_MAX/2) throw std::length_error("HierarchicalDAG vertices");
        n_=int(data_.size());
        if (gate_.size()!=std::size_t(std::max(n_-1,0)) ||
            (!priorities.empty() && priorities.size()!=gate_.size()))
            throw std::invalid_argument("HierarchicalDAG boundaries");
        for (const auto& v : data_) { shape(v.incoming,k); shape(v.outgoing,k); }
        for (const auto& a : gate_) shape(a,k*k);
        if (!n_) return;
        tree_.resize(2*n_-1);
        std::vector<int> order{topology(priorities)};
        for (int i=0;i<int(order.size());++i) {
            int p=order[i];
            if (p<n_) continue;
            for (int w : {tree_[p].left,tree_[p].right}) {
                tree_[w].parent=p;
                tree_[w].depth=tree_[p].depth+1;
                height_=std::max(height_,tree_[w].depth);
                order.push_back(w);
            }
        }
        for (auto it=order.rbegin();it!=order.rend();++it) pull(*it);
    }

    int height() const { return height_; }
    void set_gate(int p,V a) {
        if (p<0 || p>=n_-1) throw std::out_of_range("HierarchicalDAG split");
        shape(a,k_*k_);
        gate_[p]=std::move(a);
        refresh(n_+p);
    }
    void set_seed(int v,T x) { vertex(v); data_[v].seed=std::move(x); refresh(v); }
    void set_weight(int v,T x) { vertex(v); data_[v].weight=std::move(x); refresh(v); }
    void set_in(int v,V a) {
        vertex(v); shape(a,k_); data_[v].incoming=std::move(a); refresh(v);
    }
    void set_out(int v,V a) {
        vertex(v); shape(a,k_); data_[v].outgoing=std::move(a); refresh(v);
    }
    // Clearing destroys the indicated factor(s), not the vertex seed or
    // weight. A gate edit cannot reactivate them; set the factors explicitly.
    void clear_in(int v) { set_in(v,V(k_,op_.zero())); }
    void clear_out(int v) { set_out(v,V(k_,op_.zero())); }
    void clear_incident(int v) {
        vertex(v);
        data_[v].incoming.assign(k_,op_.zero());
        data_[v].outgoing.assign(k_,op_.zero());
        refresh(v);
    }

    T paths(int s,int t) const {
        vertex(s); vertex(t);
        if (s>t) return op_.zero();
        if (s==t) return data_[s].weight;
        V row=data_[s].outgoing, col=terminal(t);
        for (int j=0;j<k_;++j) row[j]=op_.mul(data_[s].weight,row[j]);
        int a=s,b=t;
        while (tree_[a].parent!=tree_[b].parent) {
            if (tree_[a].depth>=tree_[b].depth) {
                int p=tree_[a].parent;
                if (a==tree_[p].left) {
                    V w=product(row,gate_[p-n_],1,k_);
                    accumulate(row,product(w,tree_[tree_[p].right].all,1,k_));
                }
                a=p;
            } else lift_end(b,col,nullptr);
        }
        return dot(product(row,gate_[tree_[a].parent-n_],1,k_),col);
    }

    T dp(int t) const {
        vertex(t);
        T result=op_.mul(data_[t].seed,data_[t].weight);
        V col=terminal(t);
        while (tree_[t].parent!=-1) lift_end(t,col,&result);
        return result;
    }
};

} // namespace eez::fast
