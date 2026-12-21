#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/GlobalRelabelArray.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/GlobalRelabelArray.hpp.html
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

// Array with both point assignment and position-independent label changes.
template<class Label,class Less=std::less<Label>>
class GlobalRelabelArray {
    using I=std::size_t;
    struct Group {
        I parent,nodes=1,active=0;
        std::optional<Label> label;
    };
    using Labels=std::map<Label,I,Less>;
    Labels active_;
    std::vector<I> token_;
    mutable std::vector<Group> groups_; // find compresses historical group IDs

    I root(I p) const {
        auto q=p;
        while (groups_[q].parent!=q) q=groups_[q].parent;
        while (p!=q) {
            const auto next=groups_[p].parent;
            groups_[p].parent=q;
            p=next;
        }
        return q;
    }
    I ensure(const Label& label) {
        const auto p=groups_.size();
        const auto [it,is_new]=active_.try_emplace(label,p);
        if (is_new) groups_.push_back({p,1,0,it->first});
        return it->second;
    }
    void rename(typename Labels::iterator src,const Label& label) {
        const auto p=src->second;
        auto it=active_.emplace(label,p).first;
        groups_[p].label=it->first;
        active_.erase(src);
    }
public:
    explicit GlobalRelabelArray(std::span<const Label> values,Less less=Less{})
        :active_(std::move(less)) {
        token_.reserve(values.size());
        for (const auto& x:values) {
            auto p=ensure(x);
            token_.push_back(p);
            ++groups_[p].active;
        }
    }
    I size() const { return token_.size(); }
    I distinct() const { return active_.size(); }
    I allocated_groups() const { return groups_.size(); }
    Label get(I i) const { return *groups_[root(token_.at(i))].label; }
    I count(const Label& x) const {
        const auto it=active_.find(x);
        return it==active_.end()?0:groups_[it->second].active;
    }
    bool set(I i,const Label& x) {
        auto& where=token_.at(i);
        const auto from=root(where);
        auto to=active_.find(x);
        if (to!=active_.end() && to->second==from) return false;
        if (to==active_.end() && groups_[from].active==1) {
            rename(active_.find(*groups_[from].label),x);
            return true;
        }
        const auto p=to==active_.end()?ensure(x):to->second;
        where=p;
        ++groups_[p].active;
        if (--groups_[from].active==0) {
            active_.erase(*groups_[from].label);
            groups_[from].label.reset();
        }
        return true;
    }
    // Returns the number of positions whose label actually changes.
    I replace_all(const Label& x,const Label& y) {
        const auto src=active_.find(x),dst=active_.find(y);
        if (src==active_.end() || src==dst) return 0;
        auto a=src->second;
        const auto changed=groups_[a].active;
        if (dst==active_.end()) rename(src,y);
        else {
            auto b=dst->second;
            if (groups_[a].nodes<groups_[b].nodes) std::swap(a,b);
            groups_[b].parent=a;
            groups_[a].nodes+=groups_[b].nodes;
            groups_[a].active+=groups_[b].active;
            groups_[a].label=dst->first;
            groups_[b].active=0;
            groups_[b].label.reset();
            dst->second=a;
            active_.erase(src);
        }
        return changed;
    }
    void swap_labels(const Label& x,const Label& y) {
        const auto a=active_.find(x),b=active_.find(y);
        if (a==b) return;
        if (a==active_.end()) rename(b,x);
        else if (b==active_.end()) rename(a,y);
        else {
            std::swap(a->second,b->second);
            groups_[a->second].label=a->first;
            groups_[b->second].label=b->first;
        }
    }
    std::vector<Label> materialize() const {
        std::vector<Label> result;
        result.reserve(size());
        for (auto p:token_) result.push_back(*groups_[root(p)].label);
        return result;
    }
    template<class Emit>
    void for_each_label(Emit emit) const {
        for (const auto& [label,p]:active_) emit(label,groups_[p].active);
    }
};

} // namespace eez::daily
