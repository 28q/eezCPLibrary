#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/DynamicRegularSubstringIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/string/DynamicRegularSubstringIndex.hpp.html
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

struct DynamicRegularSubstringOptions {
    std::size_t block_size=24;
    std::size_t max_tree_state_cells=5000000;
};

struct DynamicRegularSubstringAnswer {
    using Interval=std::pair<std::size_t,std::size_t>;
    std::uint64_t count=0;
    std::optional<Interval> shortest,longest;
    friend bool operator==(const DynamicRegularSubstringAnswer&,const DynamicRegularSubstringAnswer&)=default;
};

class DynamicRegularSubstringIndex {
    using I=std::uint32_t;
    using U=std::uint64_t;
    struct Group {
        I count=0,minimum=0,maximum=0;
        void add(Group x,I shift=0) {
            if (!x.count) return;
            const I l=x.minimum+shift,r=x.maximum+shift;
            if (!count) { minimum=l;maximum=r; }
            else { minimum=std::min(minimum,l);maximum=std::max(maximum,r); }
            count+=x.count;
        }
    };
    struct Interval {
        I l=0,r=0;
        bool empty() const { return l==r; }
    };
    struct State { int whole; Group prefixes,suffixes; };
    struct Summary {
        I length=0;
        U count=0;
        Interval shortest,longest;
        std::vector<State> state;
        explicit Summary(std::size_t states=0):state(states) {}
    };

    std::vector<int> text_,delta_;
    std::vector<unsigned char> accepting_;
    std::size_t states_,alphabet_,block_,base_=1;
    int init_;
    std::vector<Summary> tree_;
    Summary scratch_;

    void validate_symbol(int c) const {
        if (c<0||static_cast<std::size_t>(c)>=alphabet_)
            throw std::out_of_range("regular substring symbol");
    }
    void reset(Summary& a) const {
        a.length=0;
        a.count=0;
        a.shortest=a.longest={};
        for (std::size_t q=0;q<states_;++q) a.state[q]={static_cast<int>(q),{},{}};
    }
    static Interval shifted(Interval x,I offset) { return {x.l+offset,x.r+offset}; }
    static void choose(Interval& best,Interval x,bool longest) {
        if (x.empty()) return;
        const auto a=x.r-x.l,b=best.r-best.l;
        if (best.empty()||(a==b?x.l<best.l:(longest?a>b:a<b))) best=x;
    }
    static void copy(const Summary& from,Summary& out) {
        out.length=from.length;
        out.count=from.count;
        out.shortest=from.shortest;
        out.longest=from.longest;
        std::copy(from.state.begin(),from.state.end(),out.state.begin());
    }
    void append(const Summary& left,int symbol,Summary& out) const {
        assert(&left!=&out);
        const int* row=delta_.data()+static_cast<std::size_t>(symbol)*states_;
        out.length=left.length+1;
        out.count=left.count;
        out.shortest=left.shortest;
        out.longest=left.longest;
        for (std::size_t q=0;q<states_;++q) {
            const auto& a=left.state[q];
            const int target=a.whole<0?-1:row[a.whole];
            out.state[q]={target,a.prefixes,{}};
            if (target>=0&&accepting_[target])
                out.state[q].prefixes.add({1,out.length,out.length});
        }
        for (std::size_t q=0;q<states_;++q)
            if (const int v=row[q];v>=0) out.state[v].suffixes.add(left.state[q].suffixes,1);
        if (const int v=row[init_];v>=0) out.state[v].suffixes.add({1,1,1});
        for (std::size_t q=0;q<states_;++q) if (accepting_[q]) {
            const auto x=out.state[q].suffixes;
            if (!x.count) continue;
            out.count+=x.count;
            choose(out.shortest,{out.length-x.minimum,out.length},false);
            choose(out.longest,{out.length-x.maximum,out.length},true);
        }
    }
    void join(const Summary& a,const Summary& b,Summary& out) const {
        assert(&a!=&out && &b!=&out);
        if (!a.length) {copy(b,out);return;}
        if (!b.length) {copy(a,out);return;}
        out.length=a.length+b.length;
        out.count=a.count+b.count;
        out.shortest=a.shortest;
        out.longest=a.longest;
        choose(out.shortest,shifted(b.shortest,a.length),false);
        choose(out.longest,shifted(b.longest,a.length),true);
        for (std::size_t q=0;q<states_;++q) {
            const auto& x=a.state[q];
            const auto& y=b.state[q];
            auto& z=out.state[q];
            z={-1,x.prefixes,y.suffixes};
            if (x.whole>=0) {
                const auto& extension=b.state[x.whole];
                z.whole=extension.whole;
                z.prefixes.add(extension.prefixes,a.length);
            }
        }
        for (std::size_t q=0;q<states_;++q) {
            // A crossing substring is a nonempty suffix, then a nonempty prefix.
            const auto suf=a.state[q].suffixes;
            const auto& right=b.state[q];
            if (!suf.count) continue;
            if (right.whole>=0) out.state[right.whole].suffixes.add(suf,b.length);
            const auto pre=right.prefixes;
            if (!pre.count) continue;
            out.count+=U(suf.count)*pre.count;
            choose(out.shortest,{a.length-suf.minimum,a.length+pre.minimum},false);
            choose(out.longest,{a.length-suf.maximum,a.length+pre.maximum},true);
        }
    }
    void scan(std::size_t l,std::size_t r,Summary& out,Summary& temp) const {
        reset(out);
        for (;l<r;++l) {
            append(out,text_[l],temp);
            std::swap(out,temp);
        }
    }
    void rebuild(std::size_t block_id) {
        const auto l=block_id*block_;
        const auto r=l+std::min(block_,size()-l);
        scan(l,r,tree_[base_+block_id],scratch_);
    }
    static DynamicRegularSubstringAnswer answer(const Summary& s,std::size_t offset) {
        DynamicRegularSubstringAnswer out;
        out.count=s.count;
        if (!s.shortest.empty()) out.shortest.emplace(offset+s.shortest.l,offset+s.shortest.r);
        if (!s.longest.empty()) out.longest.emplace(offset+s.longest.l,offset+s.longest.r);
        return out;
    }

public:
    // transitions[symbol * states + state], with -1 for a missing transition.
    DynamicRegularSubstringIndex(std::span<const int> text,int states,int alphabet,int initial,
                                 std::span<const int> transitions,std::span<const int> accepting,
                                 DynamicRegularSubstringOptions options={})
        : states_(0),alphabet_(0),block_(1),init_(initial) {
        if (states<=0||alphabet<=0||initial<0||initial>=states||!options.block_size)
            throw std::invalid_argument("regular substring automaton size");
        states_=static_cast<std::size_t>(states);
        alphabet_=static_cast<std::size_t>(alphabet);
        if (alphabet_>transitions.size()/states_||alphabet_*states_!=transitions.size())
            throw std::invalid_argument("regular substring transition table size");
        if (text.size()>std::numeric_limits<I>::max())
            throw std::length_error("regular substring text size");
        for (int v:transitions) if (v < -1 || v>=states)
            throw std::out_of_range("regular substring transition state");
        for (int c:text) validate_symbol(c);
        accepting_.resize(states_);
        for (int q:accepting) {
            if (q<0||q>=states) throw std::out_of_range("regular substring accepting state");
            accepting_[q]=1;
        }
        if (text.empty()) return;
        block_=std::min(options.block_size,text.size());
        const auto blocks=text.size()/block_+(text.size()%block_!=0);
        const auto limit=tree_.max_size();
        while (base_<blocks) {
            if (base_>limit/4) throw std::length_error("regular substring block tree size");
            base_*=2;
        }
        if (base_>limit/2 || 2*base_-1>options.max_tree_state_cells/states_)
            throw std::length_error("regular substring tree state-cell budget");
        text_.assign(text.begin(),text.end());
        delta_.assign(transitions.begin(),transitions.end());
        scratch_=Summary(states_);
        tree_.reserve(2*base_);
        tree_.emplace_back();
        for (std::size_t i=1;i<2*base_;++i) tree_.emplace_back(states_);
        for (std::size_t i=0;i<blocks;++i) rebuild(i);
        for (std::size_t i=blocks;i<base_;++i) reset(tree_[base_+i]);
        for (auto i=base_;--i;) join(tree_[2*i],tree_[2*i+1],tree_[i]);
    }

    std::size_t size() const { return text_.size(); }
    int symbol(std::size_t i) const { return text_.at(i); }

    void set(std::size_t i,int c) {
        if (i>=size()) throw std::out_of_range("regular substring edit position");
        validate_symbol(c);
        if (text_[i]==c) return;
        text_[i]=c;
        rebuild(i/block_);
        for (auto p=(base_+i/block_)/2;p;p/=2) join(tree_[2*p],tree_[2*p+1],tree_[p]);
    }

    DynamicRegularSubstringAnswer all() const {
        if (text_.empty()) return {};
        return answer(tree_[1],0);
    }

    DynamicRegularSubstringAnswer query(std::size_t l,std::size_t r) const {
        if (l>r||r>size()) throw std::out_of_range("regular substring range");
        if (l==r) return {};
        if (l==0&&r==size()) return all();
        auto a=l/block_+(l%block_!=0);
        auto b=r/block_;
        Summary left(states_),temp(states_);
        if (a>=b) {scan(l,r,left,temp);return answer(left,l);}
        Summary right(states_);
        scan(l,a*block_,left,temp);
        scan(b*block_,r,right,temp);
        for (a+=base_,b+=base_;a<b;a/=2,b/=2) {
            if (a&1) {join(left,tree_[a++],temp);std::swap(left,temp);}
            if (b&1) {join(tree_[--b],right,temp);std::swap(right,temp);}
        }
        join(left,right,temp);
        return answer(temp,l);
    }
};

} // namespace eez::fast
