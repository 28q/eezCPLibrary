#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ThompsonRegex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ThompsonRegex.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class ThompsonRegex {
    using Z=std::size_t;
    static constexpr Z none=std::numeric_limits<Z>::max();
    enum class Kind { epsilon,byte,any,accept };
    struct State { Kind kind; Z x,y; unsigned char byte; };
    struct Frag { Z first,last; };
    std::vector<State> states_;
    Z start_=0,accept_=0;

    Z state(Kind kind=Kind::epsilon,Z x=none,Z y=none,unsigned char c=0) {
        states_.push_back({kind,x,y,c});
        return states_.size()-1;
    }
    template<class Visit>
    bool scan(std::string_view text,bool restart,Visit visit) const {
        std::vector<unsigned char> seen(states_.size());
        std::vector<Z> active,next,work;
        auto add=[&](std::vector<Z>& dst,Z v) {
            if (seen[v]) return;
            seen[v]=1;
            work.push_back(v);
            while (!work.empty()) {
                const auto i=work.back();
                work.pop_back();
                const auto s=states_[i];
                if (s.kind!=Kind::epsilon) {
                    dst.push_back(i);
                    continue;
                }
                for (auto j:{s.x,s.y}) if (j!=none && !seen[j]) {
                    seen[j]=1;
                    work.push_back(j);
                }
            }
        };
        add(active,start_);
        if (seen[accept_] && visit(Z{0})) return true;
        for (Z i=0;i<text.size();++i) {
            const auto byte=static_cast<unsigned char>(text[i]);
            next.clear();
            std::fill(seen.begin(),seen.end(),0);
            for (auto q:active) {
                const auto s=states_[q];
                if (s.kind==Kind::any || (s.kind==Kind::byte && s.byte==byte)) add(next,s.x);
            }
            if (restart) add(next,start_);
            active.swap(next);
            if (seen[accept_] && visit(i+1)) return true;
            if (active.empty()) break;
        }
        return false;
    }

public:
    explicit ThompsonRegex(std::string_view pattern) {
        std::vector<Frag> vals;
        std::vector<char> ops;
        bool have=false,quantified=false;
        auto empty=[&]() { const auto q=state(); vals.push_back({q,q}); };
        auto invalid=[](){throw std::invalid_argument("invalid Thompson regex");};
        auto reduce=[&]() {
            if (vals.size()<2) invalid();
            const auto b=vals.back(); vals.pop_back();
            const auto a=vals.back(); vals.pop_back();
            const auto op=ops.back(); ops.pop_back();
            if (op=='&') { states_[a.last].x=b.first; vals.push_back({a.first,b.last}); }
            else {
                const auto s=state(Kind::epsilon,a.first,b.first),t=state();
                states_[a.last].x=states_[b.last].x=t;
                vals.push_back({s,t});
            }
        };
        auto binary=[&](char op) {
            while (!ops.empty() && ops.back()!='(' && (op=='|' || ops.back()=='&')) reduce();
            ops.push_back(op);
        };
        auto atom=[&](Kind kind,unsigned char c) {
            if (have) binary('&');
            const auto end=state(),s=state(kind,end,none,c);
            vals.push_back({s,end});
            have=true; quantified=false;
        };
        for (Z i=0;i<pattern.size();++i) {
            const auto c=static_cast<unsigned char>(pattern[i]);
            if (c=='\\') {
                if (++i==pattern.size()) invalid();
                atom(Kind::byte,static_cast<unsigned char>(pattern[i]));
            } else if (c=='(') {
                if (have) binary('&');
                ops.push_back('(');
                have=false; quantified=false;
            } else if (c==')') {
                if (!have) empty();
                while (!ops.empty() && ops.back()!='(') reduce();
                if (ops.empty()) invalid();
                ops.pop_back();
                have=true; quantified=false;
            } else if (c=='|') {
                if (!have) empty();
                binary('|'); have=false; quantified=false;
            } else if (c=='*' || c=='+' || c=='?') {
                if (!have || quantified) invalid();
                const auto old=vals.back();
                const auto t=state();
                states_[old.last].x=t;
                if (c!='?') states_[old.last].y=old.first;
                const auto s=c=='+'?old.first:state(Kind::epsilon,old.first,t);
                vals.back()={s,t};
                quantified=true;
            } else atom(c=='.'?Kind::any:Kind::byte,c);
        }
        if (!have) empty();
        while (!ops.empty()) {
            if (ops.back()=='(') invalid();
            reduce();
        }
        if (vals.size()!=1) invalid();
        start_=vals.back().first; accept_=vals.back().last;
        states_[accept_].kind=Kind::accept;
    }

    bool full_match(std::string_view text) const {
        return scan(text,false,[&](Z end){return end==text.size();});
    }
    bool contains_match(std::string_view text) const {
        return scan(text,true,[](Z){return true;});
    }
    std::vector<Z> prefix_lengths(std::string_view text) const {
        std::vector<Z> out;
        scan(text,false,[&](Z end){out.push_back(end);return false;});
        return out;
    }
};

} // namespace eez::daily
