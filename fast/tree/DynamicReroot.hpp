#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/DynamicReroot.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/DynamicReroot.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Fixed forest and adjacency order. An incoming message goes through
// lift(edge, message); finish(vertex, ordered product) is the raw DP value.
template<class Policy>
class DynamicReroot {
    using V = typename Policy::vertex_type;
    using E = typename Policy::edge_type;
    using M = typename Policy::value_type;
    using T = typename Policy::map_type;
public:
    struct Edge { int u,v; E uv,vu; };

private:
    struct Both { T up,down; };
    struct Block {
        int offset, span;
        int leaf(int i) const { return offset+span+i; }
    };
    template<class X>
    static Block allocate(std::vector<X>& store,int count,const X& fill) {
        int s=1;
        while (s<count) s*=2;
        Block b{int(store.size()),s};
        store.insert(store.end(),2*s,fill);
        return b;
    }
    Policy op_;
    std::vector<V> data_;
    std::vector<Edge> edge_;
    std::vector<int> parent_, heavy_, head_, at_, slot_, degree_;
    std::vector<Block> rake_, path_;
    std::vector<M> light_;
    std::vector<Both> chain_;

    void vertex(int v) const {
        if (v<0 || v>=int(data_.size())) throw std::out_of_range("DynamicReroot vertex");
    }
    void check(int id) const {
        if (id<0 || id>=int(edge_.size())) throw std::out_of_range("DynamicReroot edge");
    }
    // Darts 2*i, 2*i+1 go from u to v, and from v to u respectively.
    int to(int a) const { return a&1 ? edge_[a/2].u : edge_[a/2].v; }
    const E& incoming(int a) const { return a&1 ? edge_[a/2].uv : edge_[a/2].vu; }

    M range(int v,int l,int r) const {
        auto [o,s]=rake_[v];
        M a=op_.identity(), b=op_.identity();
        for (l+=s,r+=s; l<r; l/=2,r/=2) {
            if (l&1) a=op_.combine(a,light_[o+l++]);
            if (r&1) b=op_.combine(light_[o+--r],b);
        }
        return op_.combine(a,b);
    }
    void pull_light(int o,int i) {
        light_[o+i]=op_.combine(light_[o+2*i],light_[o+2*i+1]);
    }
    T through(int v,int a) const {
        if (a<0) return op_.constant(op_.finish(data_[v],light_[rake_[v].offset+1]));
        int k=slot_[a];
        return op_.pass(data_[v],incoming(a),range(v,0,k),range(v,k+1,degree_[v]));
    }
    Both leaf(int v) const { return {through(v,heavy_[v]),through(v,parent_[v])}; }
    void pull_chain(int o,int i) {
        const auto& a=chain_[o+2*i];
        const auto& b=chain_[o+2*i+1];
        chain_[o+i]={op_.compose(a.up,b.up),op_.compose(b.down,a.down)};
    }
    void refresh(int v) {
        auto [o,s]=path_[head_[v]];
        int i=s+at_[v];
        chain_[o+i]=leaf(v);
        while ((i/=2)) pull_chain(o,i);
    }
    void bubble(int v) {
        for (;;) {
            refresh(v);
            int h=head_[v], a=parent_[h];
            if (a<0) return;
            v=to(a);
            auto [o,s]=rake_[v];
            int i=s+slot_[a^1];
            const T& t=chain_[path_[h].offset+1].up;
            light_[o+i]=op_.lift(incoming(a^1),op_.apply(t,op_.identity()));
            while ((i/=2)) pull_light(o,i);
        }
    }

    // Upward suffix; padding is the identity, the last real map is constant.
    M upward(int v) const {
        auto [o,s]=path_[head_[v]];
        if (!at_[v]) return op_.apply(chain_[o+1].up,op_.identity());
        T acc=op_.identity_map();
        for (int i=s+at_[v]; i>1; i=(i+1)/2)
            if (i&1) acc=op_.compose(acc,chain_[o+i].up);
        return op_.apply(acc,op_.identity());
    }
    // The only recursive call in a chain goes through its light parent edge.
    M above(int v) const {
        int h=head_[v], a=parent_[h];
        M x=a<0 ? op_.identity() : evaluate(to(a),a^1);
        auto [o,s]=path_[h];
        T acc=op_.identity_map();
        for (int i=s+at_[v]; i>1; i/=2)
            if (i&1) acc=op_.compose(acc,chain_[o+i-1].down);
        return op_.apply(acc,x);
    }

    // The static rake array contains light children in input order, with
    // identity at both chain ports. Insert those two values at their exact
    // positions, optionally omitting a light child on the new rootward path.
    M evaluate(int v,int omit) const {
        int a=parent_[v], b=heavy_[v];
        int ports[3], count=0;
        if (a>=0) ports[count++]=a;
        if (b>=0) ports[count++]=b;
        if (omit>=0 && omit!=a && omit!=b) ports[count++]=omit;
        for (int i=1; i<count; ++i) for (int j=i; j && slot_[ports[j]]<slot_[ports[j-1]]; --j)
            std::swap(ports[j],ports[j-1]);
        int l=0;
        M x=op_.identity();
        for (int i=0; i<count; ++i) {
            int e=ports[i], r=slot_[e];
            if (l<r) x=op_.combine(x,range(v,l,r));
            if (e!=omit) {
                M y=e==a ? above(v) : upward(to(e));
                x=op_.combine(x,op_.lift(incoming(e),y));
            }
            l=r+1;
        }
        if (l<degree_[v]) x=op_.combine(x,range(v,l,degree_[v]));
        return op_.finish(data_[v],x);
    }

public:
    DynamicReroot(std::vector<V> vertex_data,std::vector<Edge> edges,Policy op)
        : op_(std::move(op)), data_(std::move(vertex_data)), edge_(std::move(edges)) {
        if (data_.size()>INT_MAX/16) throw std::length_error("DynamicReroot size");
        const int n=int(data_.size());
        for (const auto& e : edge_) { vertex(e.u); vertex(e.v); }
        if (edge_.size()>=std::size_t(std::max(1,n)))
            throw std::invalid_argument("DynamicReroot forest");
        std::vector<std::vector<int>> adj(n);
        for (int a=0; a<2*int(edge_.size()); ++a) {
            int v=to(a^1);
            slot_.push_back(int(adj[v].size()));
            adj[v].push_back(a);
        }
        using I=std::vector<int>;
        I order, size(n,1), length(n);
        parent_.assign(n,-2);
        heavy_.assign(n,-1);
        head_.resize(n);
        at_.resize(n);
        for (int root=0; root<n; ++root) if (parent_[root]==-2) {
            parent_[root]=-1;
            int start=int(order.size());
            order.push_back(root);
            for (int i=start; i<int(order.size()); ++i) {
                int v=order[i];
                for (int a : adj[v]) if (a!=parent_[v]) {
                    int w=to(a);
                    if (parent_[w]!=-2) throw std::invalid_argument("DynamicReroot cycle");
                    parent_[w]=a^1;
                    order.push_back(w);
                }
            }
        }
        for (auto it=order.rbegin(); it!=order.rend(); ++it) {
            int v=*it, a=parent_[v];
            if (a<0) continue;
            int p=to(a);
            size[p]+=size[v];
            if (heavy_[p]<0 || size[to(heavy_[p])]<size[v]) heavy_[p]=a^1;
        }
        for (int v : order) {
            int a=parent_[v];
            head_[v]=(a>=0 && heavy_[to(a)]==(a^1)) ? head_[to(a)] : v;
            at_[v]=length[head_[v]]++;
        }
        path_.resize(n);
        Both id{op_.identity_map(),op_.identity_map()};
        for (int v=0; v<n; ++v) {
            degree_.push_back(int(adj[v].size()));
            rake_.push_back(allocate(light_,degree_[v],op_.identity()));
            if (length[v]) path_[v]=allocate(chain_,length[v],id);
        }
        std::vector<M> raw(n,op_.identity());
        for (auto it=order.rbegin(); it!=order.rend(); ++it) {
            int v=*it;
            M total=op_.identity();
            for (int a : adj[v]) if (a!=parent_[v]) {
                M x=op_.lift(incoming(a),raw[to(a)]);
                total=op_.combine(total,x);
                if (a!=heavy_[v]) light_[rake_[v].leaf(slot_[a])]=x;
            }
            raw[v]=op_.finish(data_[v],total);
            auto [o,s]=rake_[v];
            for (int i=s-1; i>0; --i) pull_light(o,i);
            chain_[path_[head_[v]].leaf(at_[v])]=leaf(v);
        }
        for (int v=0; v<n; ++v) if (length[v]) {
            auto [o,s]=path_[v];
            for (int i=s-1; i>0; --i) pull_chain(o,i);
        }
    }

    M root(int v) const { vertex(v); return evaluate(v,-1); }
    M message(int id,int from) const {
        check(id);
        int a=2*id;
        if (from!=edge_[id].u) {
            if (from!=edge_[id].v) throw std::invalid_argument("DynamicReroot incidence");
            ++a;
        }
        return a==parent_[from] ? upward(from) : evaluate(from,a);
    }
    void set_vertex(int v,V value) {
        vertex(v);
        data_[v]=std::move(value);
        bubble(v);
    }
    void set_edge(int id,E uv,E vu) {
        check(id);
        auto& e=edge_[id];
        e.uv=std::move(uv); e.vu=std::move(vu);
        int c=parent_[e.u]==2*id ? e.u : e.v;
        if (head_[c]==c) bubble(c);
        else {
            refresh(c);
            bubble(to(parent_[c]));
        }
    }
};

} // namespace eez::fast
