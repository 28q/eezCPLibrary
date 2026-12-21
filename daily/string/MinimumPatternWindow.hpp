#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumPatternWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/string/MinimumPatternWindow.hpp.html
#include "AhoCorasick.hpp"
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct PatternWindowRequirement { std::string_view pattern; std::size_t count; };

template<std::size_t Sigma=26,class Alphabet=LowercaseAlphabet>
class MinimumPatternWindow {
public:
    using Window=std::pair<std::size_t,std::size_t>;

    explicit MinimumPatternWindow(std::span<const PatternWindowRequirement> requirements,
                                  Alphabet alphabet={})
        : MinimumPatternWindow(prepare(requirements),std::move(alphabet)) {}

    std::size_t pattern_count() const { return quota_.size(); }

    std::optional<Window> shortest_window(std::string_view text) const {
        if (quota_.empty()) return Window{0,0};
        std::optional<Window> out;
        std::set<std::pair<Id,Id>> front;
        scan(text,[&](Id id,std::optional<Id> old,Id l,Id r) {
            if (old) front.erase({*old,id});
            front.emplace(l,id);
            if (front.size()==quota_.size()) improve(out,{front.begin()->first,r});
        });
        return out;
    }

    // One result per distinct positive-quota pattern, in first-appearance order.
    std::vector<std::optional<Window>> shortest_for_each(std::string_view text) const {
        std::vector<std::optional<Window>> out(quota_.size());
        scan(text,[&](Id id,std::optional<Id>,Id l,Id r) { improve(out[id],{l,r}); });
        return out;
    }

private:
    using Id=std::size_t;
    struct Prepared {
        std::vector<std::string_view> words;
        std::vector<Id> quota;
    };
    struct Bucket {
        std::vector<Id> recent;
        Id head=0;
    };

    AhoCorasick<Sigma,Alphabet> aho_;
    std::vector<Id> quota_;

    MinimumPatternWindow(Prepared ready,Alphabet alphabet)
        : aho_(ready.words,std::move(alphabet)),quota_(std::move(ready.quota)) {}

    static Prepared prepare(std::span<const PatternWindowRequirement> req) {
        Prepared ready;
        std::map<std::string_view,Id> ids;
        for (const auto& [word,count]:req) {
            if (!count) continue;
            if (word.empty()) throw std::invalid_argument("minimum pattern window has an empty pattern");
            const auto [it,fresh]=ids.try_emplace(word,ready.words.size());
            if (fresh) {
                ready.words.push_back(word);
                ready.quota.push_back(count);
            } else {
                auto& q=ready.quota[it->second];
                if (q>std::numeric_limits<Id>::max()-count)
                    throw std::length_error("minimum pattern window quota overflow");
                q+=count;
            }
        }
        return ready;
    }

    template<class Visit>
    void scan(std::string_view text,Visit visit) const {
        if (quota_.empty()) return;
        std::vector<Bucket> buckets(quota_.size());
        aho_.for_each_match(text,[&](Id id,Id left,Id right) {
            auto& b=buckets[id];
            const auto need=quota_[id];
            std::optional<Id> old;
            if (b.recent.size()<need) {
                b.recent.push_back(left);
                if (b.recent.size()<need) return;
            } else {
                old=b.recent[b.head];
                b.recent[b.head++]=left;
                if (b.head==need) b.head=0;
            }
            visit(id,old,b.recent[b.head],right);
        });
    }

    static void improve(std::optional<Window>& out,Window x) {
        const auto len=x.second-x.first;
        if (!out || std::pair{len,x.first}<std::pair{out->second-out->first,out->first}) out=x;
    }
};

struct MinimumPatternWindowByteAlphabet {
    int operator()(char c) const { return static_cast<unsigned char>(c); }
};
using ByteMinimumPatternWindow=MinimumPatternWindow<256,MinimumPatternWindowByteAlphabet>;

} // namespace eez::daily
