#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentFoldDeque.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentFoldDeque.hpp.html

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Fully persistent deque over a (possibly noncommutative) monoid.
// Version 0 is empty. Every update appends a new version.
template<class T,class Op>
class PersistentFoldDeque {
    struct Node {
        int parent,jump,depth;
        T value,up,down; // both jump aggregates exclude the jump endpoint
    };
    struct Version { int first,last,size; };
    T id;
    [[no_unique_address]] Op op;
    std::vector<Node> nodes;
    std::vector<Version> versions;
    static constexpr int max_size=std::numeric_limits<int>::max()/2;

    int new_node(int p,const T& x) {
        if (nodes.size()>=std::size_t(max_size)) throw std::length_error("deque nodes");
        const int v=int(nodes.size()),q=nodes[p].jump,r=nodes[q].jump;
        const int depth=nodes[p].depth+1;
        if (nodes[p].depth-nodes[q].depth==nodes[q].depth-nodes[r].depth) {
            T up=op(op(x,nodes[p].up),nodes[q].up);
            T down=op(op(nodes[q].down,nodes[p].down),x);
            nodes.push_back({p,r,depth,x,std::move(up),std::move(down)});
        } else {
            nodes.push_back({p,p,depth,x,x,x});
        }
        return v;
    }
    int save(Version v) {
        if (versions.size()>=std::size_t(max_size)) throw std::length_error("deque versions");
        const int i=int(versions.size());
        versions.push_back(v);
        return i;
    }
    int climb(int v,int target_depth) const {
        while (nodes[v].depth!=target_depth) {
            int j=nodes[v].jump;
            v=nodes[j].depth>=target_depth ? j : nodes[v].parent;
        }
        return v;
    }
    int lca(int a,int b) const {
        if (nodes[a].depth>nodes[b].depth) a=climb(a,nodes[b].depth);
        else if (nodes[b].depth>nodes[a].depth) b=climb(b,nodes[a].depth);
        while (a!=b) {
            int ja=nodes[a].jump,jb=nodes[b].jump;
            if (ja!=jb) { a=ja; b=jb; }
            else { a=nodes[a].parent; b=nodes[b].parent; }
        }
        return a;
    }
    int node_at(Version v,int i) const {
        if (i<0 || i>=v.size) throw std::out_of_range("deque index");
        int w=lca(v.first,v.last);
        const int left=nodes[v.first].depth-nodes[w].depth;
        if (i<=left) return climb(v.first,nodes[v.first].depth-i);
        return climb(v.last,nodes[v.last].depth-(v.size-1-i));
    }
    // Walk from v toward ancestor a. Exclude a from the aggregate.
    T fold_to(int v,int a,bool reverse) const {
        T acc=id;
        while (v!=a) {
            const auto& x=nodes[v];
            if (nodes[x.jump].depth>=nodes[a].depth) {
                acc=reverse ? op(x.down,acc) : op(acc,x.up);
                v=x.jump;
            } else {
                acc=reverse ? op(x.value,acc) : op(acc,x.value);
                v=x.parent;
            }
        }
        return acc;
    }

public:
    explicit PersistentFoldDeque(T identity,Op multiply,std::size_t reserve_updates=0)
        : id(std::move(identity)),op(std::move(multiply)) {
        if (reserve_updates>=std::size_t(max_size)) throw std::length_error("deque reserve");
        nodes.reserve(reserve_updates+1);
        versions.reserve(reserve_updates+1);
        nodes.push_back({0,0,0,id,id,id});
        versions.push_back({0,0,0});
    }
    int size(int version) const { return versions.at(version).size; }
    bool empty(int version) const { return size(version)==0; }

    int push_front(int version,const T& x) {
        auto v=versions.at(version);
        const int a=new_node(v.first,x);
        return save({a,v.size?v.last:a,v.size+1});
    }
    int push_back(int version,const T& x) {
        auto v=versions.at(version);
        const int b=new_node(v.last,x);
        return save({v.size?v.first:b,b,v.size+1});
    }
    int pop_front(int version) {
        auto v=versions.at(version);
        if (!v.size) throw std::out_of_range("pop empty deque");
        return v.size==1 ? save({0,0,0}) : save({node_at(v,1),v.last,v.size-1});
    }
    int pop_back(int version) {
        auto v=versions.at(version);
        if (!v.size) throw std::out_of_range("pop empty deque");
        return v.size==1 ? save({0,0,0}) : save({v.first,node_at(v,v.size-2),v.size-1});
    }
    int reverse(int version) {
        auto v=versions.at(version);
        return save({v.last,v.first,v.size});
    }

    T at(int version,int i) const { return nodes[node_at(versions.at(version),i)].value; }
    T front(int version) const {
        auto v=versions.at(version);
        if (!v.size) throw std::out_of_range("front empty deque");
        return nodes[v.first].value;
    }
    T back(int version) const {
        auto v=versions.at(version);
        if (!v.size) throw std::out_of_range("back empty deque");
        return nodes[v.last].value;
    }
    T fold(int version) const {
        auto v=versions.at(version);
        if (!v.size) return id;
        int w=lca(v.first,v.last);
        return op(op(fold_to(v.first,w,false),nodes[w].value),fold_to(v.last,w,true));
    }
};

} // namespace eez::daily
