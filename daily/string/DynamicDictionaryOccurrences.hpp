#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DynamicDictionaryOccurrences.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DynamicDictionaryOccurrences.hpp.html
#include "AhoCorasick.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>
class DynamicDictionaryOccurrences {
    static_assert(std::numeric_limits<std::size_t>::digits <= 64);
    using U = std::uint64_t;
    using I = std::size_t;
    struct Wide {
        U low = 0, high = 0;
        void add(U x) { low += x; high += low < x; }
    };
    struct Bucket {
        std::vector<std::string> words;
        AhoCorasick<Sigma, Alphabet> index;
        std::vector<U> suffix_count;
        Bucket(std::vector<std::string> w, const Alphabet& alphabet)
            : words(std::move(w)), index(words, alphabet), suffix_count(index.states()) {
            for (I i = 0; i < words.size(); ++i) ++suffix_count[index.terminal_state(i)];
            for (int v : index.bfs_order()) if (v) suffix_count[v] += suffix_count[index.failure(v)];
        }
    };
    struct Forest {
        std::vector<std::unique_ptr<Bucket>> slots;
        I events = 0;
        void push(std::string_view word, const Alphabet& alphabet) {
            if (events == std::numeric_limits<I>::max()) throw std::length_error("dictionary history too large");
            I k = 0, len = 1;
            while (k < slots.size() && slots[k]) len += slots[k++]->words.size();
            std::vector<std::string> merged;
            merged.reserve(len);
            merged.emplace_back(word);
            for (I j = 0; j < k; ++j)
                merged.insert(merged.end(), slots[j]->words.begin(), slots[j]->words.end());
            auto next = std::make_unique<Bucket>(std::move(merged), alphabet);
            if (k == slots.size()) slots.emplace_back();
            for (I i = 0; i < k; ++i) slots[i].reset();
            slots[k] = std::move(next);
            ++events;
        }
        Wide query(std::string_view text) const {
            Wide total;
            for (const auto& bucket : slots) if (bucket) {
                int state = 0;
                for (char ch : text) {
                    state = bucket->index.advance(state, ch);
                    total.add(bucket->suffix_count[state]);
                }
            }
            return total;
        }
    };
    Alphabet alphabet_;
    Forest added_, removed_;
    std::unordered_map<std::string, I> live_;
    void validate(std::string_view text) const {
        for (char c : text)
            if (static_cast<std::size_t>(alphabet_(c)) >= Sigma)
                throw std::invalid_argument("character outside alphabet");
    }
public:
    explicit DynamicDictionaryOccurrences(Alphabet alphabet = {}) : alphabet_(std::move(alphabet)) {}
    void insert(std::string_view word) {
        if (word.empty()) throw std::invalid_argument("empty dictionary word");
        validate(word);
        const auto [it, fresh] = live_.try_emplace(std::string(word), 0);
        try {
            added_.push(it->first, alphabet_);
        } catch (...) {
            if (fresh) live_.erase(it);
            throw;
        }
        ++it->second;
    }
    bool erase(std::string_view word) {
        const auto it = live_.find(std::string(word));
        if (it == live_.end()) return false;
        removed_.push(it->first, alphabet_);
        if (!--it->second) live_.erase(it);
        return true;
    }
    U count(std::string_view text) const {
        validate(text);
        const auto a = added_.query(text), b = removed_.query(text);
        const U high = a.high - b.high - (a.low < b.low);
        if (high) throw std::overflow_error("active occurrence count exceeds uint64_t");
        return a.low - b.low;
    }
    // Discard historical insertions/deletions; no change to the active multiset.
    void compact() {
        Forest next;
        for (const auto& [word, copies] : live_)
            for (I i = 0; i < copies; ++i) next.push(word, alphabet_);
        added_ = std::move(next);
        removed_ = Forest{};
    }
};

struct DynamicDictionaryByteAlphabet {
    unsigned char operator()(char ch) const { return static_cast<unsigned char>(ch); }
};
using ByteDynamicDictionaryOccurrences = DynamicDictionaryOccurrences<256, DynamicDictionaryByteAlphabet>;

} // namespace eez::daily
