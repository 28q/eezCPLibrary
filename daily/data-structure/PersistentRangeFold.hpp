#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRangeFold.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeFold.hpp.html

#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Fixed-size persistent lazy segment tree. Apply(action,value,length) acts
// on an aggregate; Compose(newer,older) represents newer after older.
template<class T,class Action,class Combine,class Map,class Compose>
class PersistentRangeFold {
public:
    using Version=std::size_t;

private:
    using Tag=std::optional<Action>;
    struct Node { T value; Tag tag; int left,right; };
    int n;
    T id;
    [[no_unique_address]] Combine combine;
    [[no_unique_address]] Map map;
    [[no_unique_address]] Compose compose;
    std::vector<Node> arena;
    std::vector<int> roots;

    static int checked_size(std::size_t size) {
        if(size>std::size_t(std::numeric_limits<int>::max()/2))
            throw std::length_error("persistent range too large");
        return int(size);
    }
    int save(Node node) {
        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("persistent node index overflow");
        int i=int(arena.size());
        arena.push_back(std::move(node));
        return i;
    }
    Version version(int root) {
        roots.push_back(root);
        return roots.size()-1;
    }
    void check_range(int l,int r) const {
        if(l<0 || l>r || r>n) throw std::out_of_range("invalid persistent range");
    }
    Tag joined(const Tag& newer,const Tag& older) const {
        if(newer && older) return compose(*newer,*older);
        return newer?newer:older;
    }
    int pull(int a,int b) {
        return save({combine(arena[a].value,arena[b].value),std::nullopt,a,b});
    }
    int build(std::span<const T> initial,int l,int r) {
        if(r-l==1) return save({initial[l],std::nullopt,-1,-1});
        int m=l+(r-l)/2;
        int a=build(initial,l,m),b=build(initial,m,r);
        return pull(a,b);
    }
    // A stored aggregate includes its own tag, but not the external carry.
    int materialize(int i,int len,const Tag& carry) {
        if(!carry) return i;
        Node x=arena[i];
        x.value=map(*carry,x.value,len);
        if(len>1) x.tag=joined(carry,x.tag);
        return save(std::move(x));
    }
    int update(int i,int l,int r,int ql,int qr,const Tag& action,const Tag& carry) {
        if(qr<=l || r<=ql) return materialize(i,r-l,carry);
        if(ql<=l && r<=qr) return materialize(i,r-l,joined(action,carry));
        const auto c=joined(carry,arena[i].tag);
        const int a=arena[i].left,b=arena[i].right,m=l+(r-l)/2;
        int x=update(a,l,m,ql,qr,action,c),y=update(b,m,r,ql,qr,action,c);
        return pull(x,y);
    }
    int copy_range(int dst,int src,int l,int r,int ql,int qr,const Tag& to,const Tag& from) {
        if(qr<=l || r<=ql) return materialize(dst,r-l,to);
        if(ql<=l && r<=qr) return materialize(src,r-l,from);
        const auto dc=joined(to,arena[dst].tag),sc=joined(from,arena[src].tag);
        const int dl=arena[dst].left,dr=arena[dst].right;
        const int sl=arena[src].left,sr=arena[src].right,m=l+(r-l)/2;
        int x=copy_range(dl,sl,l,m,ql,qr,dc,sc);
        int y=copy_range(dr,sr,m,r,ql,qr,dc,sc);
        return pull(x,y);
    }
    T read(int i,int l,int r,int ql,int qr,const Tag& carry) const {
        if(qr<=l || r<=ql) return id;
        const Node& x=arena[i]; // read never grows the arena
        if(ql<=l && r<=qr) return carry?map(*carry,x.value,r-l):x.value;
        const auto c=joined(carry,x.tag);
        int m=l+(r-l)/2;
        return combine(read(x.left,l,m,ql,qr,c),read(x.right,m,r,ql,qr,c));
    }

public:
    PersistentRangeFold(std::span<const T> initial,T identity,
                        Combine combine_op,Map mapping,Compose composition)
        : n(checked_size(initial.size())),id(std::move(identity)),
          combine(std::move(combine_op)),map(std::move(mapping)),compose(std::move(composition)) {
        if(n) arena.reserve(2*std::size_t(n)-1);
        roots.push_back(n?build(initial,0,n):-1);
    }
    static constexpr Version initial_version() { return 0; }
    int size() const { return n; }
    std::size_t storage_nodes() const { return arena.size(); }

    Version apply(Version base,int l,int r,const Action& action) {
        check_range(l,r);
        const int v=roots.at(base);
        return version(l==r?v:update(v,0,n,l,r,Tag(action),std::nullopt));
    }
    Version splice(Version dst,Version src,int l,int r) {
        check_range(l,r);
        const int d=roots.at(dst),s=roots.at(src);
        return version(l==r || d==s?d:copy_range(d,s,0,n,l,r,std::nullopt,std::nullopt));
    }
    T fold(Version v,int l,int r) const {
        check_range(l,r);
        const int root=roots.at(v);
        return l==r?id:read(root,0,n,l,r,std::nullopt);
    }
};

} // namespace eez::daily
