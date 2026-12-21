#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSequenceFold.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSequenceFold.hpp.html

#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Implicit treap with ordered aggregates. Map(action,aggregate,length)
// distributes over concatenation; Compose(newer,older) is newer after older.
template<class T,class Action,class Combine,class Map,class Compose>
class DynamicSequenceFold {
    struct Node {
        T value,forward,backward;
        std::optional<Action> lazy;
        std::uint64_t priority;
        int left=0,right=0,size=1;
        bool flip=false;
    };
    T id;
    [[no_unique_address]] Combine combine;
    [[no_unique_address]] Map map;
    [[no_unique_address]] Compose compose;
    std::uint64_t state;
    std::vector<Node> arena;
    std::vector<int> free;
    int root=0;

    std::uint64_t priority() {
        std::uint64_t x=(state+=0x9e3779b97f4a7c15ULL);
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    int make_node(const T& value) {
        Node x{value,value,value,std::nullopt,priority()};
        if(!free.empty()) {
            const int i=free.back();
            free.pop_back();
            arena[i]=std::move(x);
            return i;
        }
        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("sequence treap indices exhausted");
        int i=int(arena.size());
        arena.push_back(std::move(x));
        return i;
    }
    void pull(int i) {
        auto& x=arena[i];
        const auto& a=arena[x.left];
        const auto& b=arena[x.right];
        x.size=1+a.size+b.size;
        x.forward=combine(combine(a.forward,x.value),b.forward);
        x.backward=combine(combine(b.backward,x.value),a.backward);
    }
    void flip(int i) {
        if(!i) return;
        auto& x=arena[i];
        std::swap(x.left,x.right);
        std::swap(x.forward,x.backward);
        x.flip=!x.flip;
    }
    void mark(int i,const Action& a) {
        if(!i) return;
        auto& x=arena[i];
        x.value=map(a,x.value,1);
        x.forward=map(a,x.forward,x.size);
        x.backward=map(a,x.backward,x.size);
        if(x.left || x.right) {
            if(x.lazy) x.lazy=compose(a,*x.lazy);
            else x.lazy=a;
        }
    }
    void push(int i) {
        auto& x=arena[i];
        if(x.flip) {
            flip(x.left); flip(x.right);
            x.flip=false;
        }
        if(x.lazy) {
            mark(x.left,*x.lazy); mark(x.right,*x.lazy);
            x.lazy.reset();
        }
    }
    std::pair<int,int> split(int i,int k) {
        if(k==0) return {0,i};
        if(k==arena[i].size) return {i,0};
        push(i);
        auto& x=arena[i];
        const int l=arena[x.left].size;
        if(k<=l) {
            auto [a,b]=split(x.left,k);
            x.left=b; pull(i);
            return {a,i};
        }
        auto [a,b]=split(x.right,k-l-1);
        x.right=a; pull(i);
        return {i,b};
    }
    int merge(int a,int b) {
        if(!a || !b) return a?a:b;
        if(arena[a].priority>arena[b].priority) {
            push(a); arena[a].right=merge(arena[a].right,b); pull(a);
            return a;
        }
        push(b); arena[b].left=merge(a,arena[b].left); pull(b);
        return b;
    }
    void check(int l,int r) const {
        if(l<0 || l>r || r>size()) throw std::out_of_range("invalid sequence range");
    }

public:
    DynamicSequenceFold(std::span<const T> initial,T identity,Combine combine_op,
                        Map mapping,Compose composition,std::uint64_t seed=0xc3495ef6748fea33ULL)
        : id(std::move(identity)),combine(std::move(combine_op)),map(std::move(mapping)),
          compose(std::move(composition)),state(seed) {
        if(initial.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("initial sequence too large");
        arena.reserve(initial.size()+1);
        arena.push_back({id,id,id,std::nullopt,0,0,0,0,false});
        std::vector<int> stack;
        for(const T& v:initial) {
            int i=make_node(v),last=0;
            while(!stack.empty() && arena[stack.back()].priority<arena[i].priority) {
                last=stack.back(); stack.pop_back();
            }
            arena[i].left=last;
            if(!stack.empty()) arena[stack.back()].right=i;
            stack.push_back(i);
        }
        if(stack.empty()) return;
        root=stack.front();
        stack.assign(1,root);
        for(std::size_t i=0;i<stack.size();++i) {
            const auto& x=arena[stack[i]];
            if(x.left) stack.push_back(x.left);
            if(x.right) stack.push_back(x.right);
        }
        for(auto tail=stack.rbegin();tail!=stack.rend();++tail) pull(*tail);
    }

    int size() const { return arena[root].size; }
    std::size_t storage_nodes() const { return arena.size()-1; }

    void insert(int k,const T& value) {
        check(k,k);
        int node=make_node(value);
        auto [a,b]=split(root,k);
        root=merge(merge(a,node),b);
    }
    T erase(int k) {
        if(k<0 || k>=size()) throw std::out_of_range("sequence index");
        auto [a,rest]=split(root,k);
        auto [mid,b]=split(rest,1);
        T value=arena[mid].value;
        free.push_back(mid);
        root=merge(a,b);
        return value;
    }

    void reverse(int l,int r) {
        check(l,r);
        if(l==r) return;
        auto [a,rest]=split(root,l);
        auto [mid,b]=split(rest,r-l);
        flip(mid);
        root=merge(merge(a,mid),b);
    }
    void apply(int l,int r,const Action& action) {
        check(l,r);
        if(l==r) return;
        auto [a,rest]=split(root,l);
        auto [mid,b]=split(rest,r-l);
        mark(mid,action);
        root=merge(merge(a,mid),b);
    }
    T fold(int l,int r,bool reversed=false) {
        check(l,r);
        if(l==r) return id;
        auto [a,rest]=split(root,l);
        auto [mid,b]=split(rest,r-l);
        T answer=reversed?arena[mid].backward:arena[mid].forward;
        root=merge(merge(a,mid),b);
        return answer;
    }
    // k is indexed in the sequence after removing [l,r).
    void move(int l,int r,int k) {
        check(l,r);
        if(k<0 || k>size()-(r-l)) throw std::out_of_range("sequence move destination");
        if(l==r || k==l) return;
        auto [a,rest]=split(root,l);
        auto [mid,b]=split(rest,r-l);
        auto [head,tail]=split(merge(a,b),k);
        root=merge(merge(head,mid),tail);
    }
};

} // namespace eez::daily
