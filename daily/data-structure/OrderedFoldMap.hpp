#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OrderedFoldMap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OrderedFoldMap.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <utility>

namespace eez::daily {

template<class Key,class T,class Op,class Less=std::less<Key>>
class OrderedFoldMap {
    using S=std::size_t;
    struct Node;
    using Ptr=std::unique_ptr<Node>;
    struct Node{
        Key key;
        T value,fold;
        std::uint64_t priority;
        S size=1;
        Ptr left,right;
        Node(Key k,T v,std::uint64_t p):key(std::move(k)),value(std::move(v)),fold(value),priority(p){}
    };
    Ptr root_;
    T id_;
    [[no_unique_address]] Op op_;
    [[no_unique_address]] Less less_;
    std::uint64_t seed_;

    std::uint64_t priority(){
        auto x=(seed_+=0x9e3779b97f4a7c15ULL);
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    static S count(const Ptr& p){return p?p->size:0;}
    const T& fold(const Ptr& p) const{return p?p->fold:id_;}
    void pull(Node& p){
        p.size=1+count(p.left)+count(p.right);
        p.fold=op_(op_(fold(p.left),p.value),fold(p.right));
    }
    template<bool Left>
    void rotate(Ptr& p){
        auto& side=Left?p->left:p->right;
        auto q=std::move(side);
        auto& other=Left?q->right:q->left;
        side=std::move(other);
        pull(*p);
        other=std::move(p);pull(*q);p=std::move(q);
    }
    void edit(Ptr& p,Key& key,T& value){
        if(!p){p=std::make_unique<Node>(std::move(key),std::move(value),priority());return;}
        if(less_(key,p->key)){edit(p->left,key,value);if(p->left->priority<p->priority)rotate<true>(p);}
        else if(less_(p->key,key)){edit(p->right,key,value);if(p->right->priority<p->priority)rotate<false>(p);}
        else p->value=std::move(value);
        pull(*p);
    }
    Ptr join(Ptr a,Ptr b) {
        if(!a)return b;
        if(!b)return a;
        if(a->priority<b->priority){a->right=join(std::move(a->right),std::move(b));pull(*a);return a;}
        b->left=join(std::move(a),std::move(b->left));pull(*b);return b;
    }
    bool erase(Ptr& p,const Key& key){
        if(!p)return false;
        bool erased;
        if(less_(key,p->key))erased=erase(p->left,key);
        else if(less_(p->key,key))erased=erase(p->right,key);
        else{p=join(std::move(p->left),std::move(p->right));return true;}
        if(erased)pull(*p);
        return erased;
    }
    T before(const Ptr& p,const Key& key) const {
        if(!p)return id_;
        if(!less_(p->key,key))return before(p->left,key);
        return op_(op_(fold(p->left),p->value),before(p->right,key));
    }
    T from(const Ptr& p,const Key& key) const {
        if(!p)return id_;
        if(less_(p->key,key))return from(p->right,key);
        return op_(from(p->left,key),op_(p->value,fold(p->right)));
    }

public:
    explicit OrderedFoldMap(T id,Op op,Less less={},std::uint64_t seed=0x5576c9538f712eabULL)
        :id_(std::move(id)),op_(std::move(op)),less_(std::move(less)),seed_(seed){}
    void set(Key key,T value){edit(root_,key,value);}
    bool erase(const Key& key){return erase(root_,key);}
    const T* find(const Key& key) const {
        const Node* p=root_.get();
        while(p) {
            if(less_(key,p->key))p=p->left.get();
            else if(less_(p->key,key))p=p->right.get();
            else return &p->value;
        }
        return nullptr;
    }
    S size() const {return count(root_);}
    S order_of_key(const Key& key) const {
        S seen=0;const Node* p=root_.get();
        while(p) {
            if(less_(p->key,key)){seen+=1+count(p->left);p=p->right.get();}
            else p=p->left.get();
        }
        return seen;
    }
    std::optional<std::pair<Key,T>> kth(S i) const {
        auto p=root_.get();
        while(p){
            S left=count(p->left);
            if(i==left)return std::pair<Key,T>{p->key,p->value};
            if(i<left)p=p->left.get();
            else{i-=left+1;p=p->right.get();}
        }
        return std::nullopt;
    }
    T range_fold(const Key& lo,const Key& hi) const {
        if(!less_(lo,hi))return id_;
        auto p=root_.get();
        while(p){
            if(less_(p->key,lo))p=p->right.get();
            else if(!less_(p->key,hi))p=p->left.get();
            else return op_(from(p->left,lo),op_(p->value,before(p->right,hi)));
        }
        return id_;
    }
    T all_fold() const {return fold(root_);}
};

} // namespace eez::daily
