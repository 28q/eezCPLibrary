#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/DynamicFunctionalGraphFold.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/DynamicFunctionalGraphFold.hpp.html
#include "../../daily/graph/DynamicFunctionalGraph.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

namespace detail {

template<class T,class Combine>
struct DynamicFunctionalLabels {
    T identity;
    [[no_unique_address]] Combine combine;
    std::vector<T> value,reverse;

    static std::size_t checked(std::size_t n,std::size_t labels) {
        if (n!=labels) throw std::invalid_argument("functional graph needs one label per vertex");
        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("functional graph too large");
        return n+1;
    }

    DynamicFunctionalLabels(std::size_t n,std::span<const T> labels,T id,Combine operation)
        : identity(std::move(id)),combine(std::move(operation)),
          value(checked(n,labels.size()),identity),reverse(value) {
        std::copy(labels.begin(),labels.end(),value.begin()+1);
        std::copy(labels.begin(),labels.end(),reverse.begin()+1);
    }

    static decltype(auto) read(std::vector<T>& data,int x) {
        // vector<bool> stores bits, but a generic Combine must see bool,
        // not its storage proxy. Keep direct references for ordinary T.
        if constexpr (std::is_same_v<T,bool>) return static_cast<bool>(data[x]);
        else return (data[x]);
    }

    decltype(auto) edge(int x) { return read(value,x); }
    decltype(auto) aggregate(int x) { return read(reverse,x); }

    void pull(int x,int l,int r) {
        // The auxiliary in-order path points from the root toward x.
        // A functional walk goes in the opposite order.
        reverse[x]=combine(combine(aggregate(r),edge(x)),aggregate(l));
    }
};

} // namespace detail

template<class T,class Combine>
class DynamicFunctionalGraphFold
    : private eez::daily::detail::DynamicFunctionalGraphCore<detail::DynamicFunctionalLabels<T,Combine>> {
    using Labels=detail::DynamicFunctionalLabels<T,Combine>;
    using Core=eez::daily::detail::DynamicFunctionalGraphCore<Labels>;
    using U=std::uint64_t;

    T repeat(T base,U count) {
        auto& f=this->augmentation_;
        T ans=f.identity;
        while (count) {
            if (count&1) ans=f.combine(ans,base);
            count>>=1;
            if (count) base=f.combine(base,base);
        }
        return ans;
    }

public:
    struct Walk { int endpoint; T aggregate; };

    DynamicFunctionalGraphFold(std::span<const int> successor,std::span<const T> labels,
                               T identity,Combine combine)
        : Core(successor,Labels(successor.size(),labels,std::move(identity),std::move(combine))) {}

    int size() const { return Core::size(); }
    int next(int u) const { return Core::next(u); }
    void set_next(int u,int v) { Core::set_next(u,v); }
    int jump(int v,U steps) { return Core::jump(v,steps); }
    eez::daily::DynamicFunctionalOrbit orbit(int v) { return Core::orbit(v); }

    T label(int v) const { return this->augmentation_.value[this->index(v)]; }

    void set_label(int v,T x) {
        const int i=this->index(v);
        this->access(i);
        this->augmentation_.value[i]=std::move(x);
        this->pull(i);
    }

    Walk fold_and_jump(int v,U steps) {
        const int x=this->index(v);
        auto& f=this->augmentation_;
        auto& node=this->node;
        if (!steps) return {v,f.identity};
        this->access(x);
        const int d=this->depth(x);
        if (steps<=static_cast<U>(d)) {
            const int y=this->select(x,d-static_cast<int>(steps));
            return {y-1,f.aggregate(node[y].child[1])};
        }

        const int r=this->select(x,0),h=this->extra[r];
        // The tail stops at r: its omitted outgoing edge is not in ans.
        T ans=f.aggregate(node[r].child[1]);
        steps-=static_cast<U>(d);
        this->access(h);
        const int cycle=this->depth(h)+1;
        const U laps=steps/static_cast<U>(cycle);
        const int rem=static_cast<int>(steps%static_cast<U>(cycle));
        int auxiliary_root=h;
        if (laps) {
            auxiliary_root=this->select(h,0);
            T one=f.combine(f.edge(r),f.aggregate(node[auxiliary_root].child[1]));
            ans=f.combine(ans,repeat(std::move(one),laps));
        }
        if (!rem) return {r-1,std::move(ans)};
        const int y=this->select(auxiliary_root,cycle-rem);
        return {y-1,f.combine(ans,f.combine(f.edge(r),f.aggregate(node[y].child[1])))};
    }

    T fold(int v,U steps) { return fold_and_jump(v,steps).aggregate; }
};

} // namespace eez::fast
