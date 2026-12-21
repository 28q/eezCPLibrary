#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/WordSubsequences.hpp
// https://28q.github.io/eezCPLibrary/fast/string/WordSubsequences.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

// Distinct nonempty subsequence words accepted by a weighted deterministic
// automaton. The representative of each word is its greedy embedding.
template<class S>
class WordSubsequences {
public:
    using T = std::remove_cvref_t<decltype(std::declval<const S&>().zero())>;
    using Count = __uint128_t;
    struct Profile { Count count; T total; };
    struct Step { int to; T weight; }; // -1 means no transition
private:
    static constexpr Count cap = Count(1)<<64;
    struct Node {
        std::uint64_t count;
        int left, right; // negative left encodes saturation; leaf right is pos+1
    };
    S op_;
    int n_, q_, sigma_;
    std::vector<int> letters_, root_;
    std::vector<Step> step_;
    std::vector<std::optional<T>> final_;
    std::vector<Node> tree_;
    std::vector<T> sum_;

    void check(int pos,int q) const {
        if (pos < 0 || pos > n_ || q < 0 || q >= q_)
            throw std::out_of_range("WordSubsequences: position or state");
    }
    int root(int pos,int q) const { return root_[pos*q_+q]; }
    const Step& edge(int q,int a) const { return step_[q*sigma_+a]; }
    int left(int v) const { return tree_[v].left < 0 ? ~tree_[v].left : tree_[v].left; }
    Count count(int v) const { return tree_[v].left < 0 ? cap : tree_[v].count; }
    int save(int a,int b,Count c,T value) {
        int v = int(tree_.size());
        tree_.push_back({std::uint64_t(c),c >= cap ? ~a : a,b});
        sum_.push_back(std::move(value));
        return v;
    }
    int update(int v,int l,int r,int x,int end,Count c,const T& value) {
        if (r-l == 1) return save(0,end,c,value);
        int m = l+(r-l)/2, a = left(v), b = tree_[v].right;
        if (x < m) a = update(a,l,m,x,end,c,value);
        else b = update(b,m,r,x,end,c,value);
        return save(a,b,count(a)+count(b),op_.add(sum_[a],sum_[b]));
    }
    // Return leaf of coordinate x, adding the number of words beginning
    // with a smaller letter to rank.
    int locate(int v,int x,Count& rank) const {
        if (x == sigma_) {
            rank = std::min(cap,rank+count(v));
            return 0;
        }
        int l = 0, r = sigma_;
        while (r-l > 1) {
            int m = l+(r-l)/2;
            if (x < m) v = left(v), r = m;
            else {
                rank = std::min(cap,rank+count(left(v)));
                v = tree_[v].right;
                l = m;
            }
        }
        return v;
    }
    int code(int c) const {
        return int(std::lower_bound(letters_.begin(),letters_.end(),c)-letters_.begin());
    }

public:
    // limit separately bounds root slots and tree nodes (including node 0).
    // next(state,symbol) is evaluated once per state and distinct symbol.
    template<class Next>
    WordSubsequences(const std::vector<int>& text,const std::vector<std::optional<T>>& final,
                     Next next,std::size_t limit = 16'000'000,S op = {})
        : op_(std::move(op)) {
        if (final.empty()) throw std::invalid_argument("WordSubsequences: no states");
        limit = std::min(limit,std::size_t(INT_MAX));
        if (text.size() >= limit || final.size() > limit/(text.size()+1))
            throw std::length_error("WordSubsequences: root slots");
        q_ = int(final.size());
        n_ = int(text.size());
        final_ = final;
        letters_ = text;
        std::sort(letters_.begin(),letters_.end());
        letters_.erase(std::unique(letters_.begin(),letters_.end()),letters_.end());
        sigma_ = int(letters_.size());
        std::vector<int> encoded(n_), freq(sigma_);
        for (int i = 0; i < n_; ++i) ++freq[encoded[i] = code(text[i])];
        std::vector<int> depth(sigma_,1);
        for (int x = 0; x < sigma_; ++x) {
            int l = 0, r = sigma_;
            while (r-l > 1) {
                int m = l+(r-l)/2;
                if (x < m) r = m;
                else l = m;
                ++depth[x];
            }
        }
        std::size_t nodes = 1;
        step_.reserve(sigma_*q_);
        for (int q = 0; q < q_; ++q) for (int x = 0; x < sigma_; ++x) {
            Step e = next(q,letters_[x]);
            if (e.to < -1 || e.to >= q_) throw std::out_of_range("WordSubsequences: transition");
            if (e.to >= 0) {
                if (std::size_t(freq[x]) > (limit-nodes)/depth[x])
                    throw std::length_error("WordSubsequences: nodes");
                nodes += std::size_t(freq[x])*depth[x];
            }
            step_.push_back(std::move(e));
        }
        tree_.reserve(nodes);
        sum_.reserve(nodes);
        root_.resize((n_+1)*q_);
        save(0,0,0,op_.zero());
        for (int i = n_; i-- > 0;) for (int q = 0; q < q_; ++q) {
            int v = root(i+1,q), x = encoded[i];
            const Step& e = edge(q,x);
            if (e.to >= 0) {
                int u = root(i+1,e.to);
                const auto& f = final_[e.to];
                T tail = f ? op_.add(*f,sum_[u]) : T(sum_[u]);
                v = update(v,0,sigma_,x,i+1,count(u)+int(bool(f)),op_.mul(e.weight,tail));
            }
            root_[i*q_+q] = v;
        }
    }
    Profile all(int pos,int q) const {
        check(pos,q);
        int v = root(pos,q);
        return {count(v),sum_[v]};
    }
    Profile prefix(int pos,int q,const std::vector<int>& pattern) const {
        check(pos,q);
        if (pattern.empty()) return all(pos,q);
        T factor = op_.one();
        Count unused = 0;
        for (int c : pattern) {
            int x = code(c);
            if (x == sigma_ || letters_[x] != c) return {0,op_.zero()};
            int v = locate(root(pos,q),x,unused);
            if (!v) return {0,op_.zero()};
            const Step& e = edge(q,x);
            factor = op_.mul(factor,e.weight);
            q = e.to;
            pos = tree_[v].right;
        }
        auto p = all(pos,q);
        if (final_[q]) {
            p.count = std::min(cap,p.count+1);
            p.total = op_.add(*final_[q],p.total);
        }
        p.total = op_.mul(factor,p.total);
        return p;
    }
    Count less(int pos,int q,const std::vector<int>& pattern) const {
        check(pos,q);
        Count rank = 0;
        bool nonempty = false;
        for (int c : pattern) {
            if (nonempty && final_[q]) rank = std::min(cap,rank+1);
            int x = code(c), v = locate(root(pos,q),x,rank);
            if (!v || letters_[x] != c) break;
            q = edge(q,x).to;
            pos = tree_[v].right;
            nonempty = true;
        }
        return rank;
    }
    std::optional<std::vector<int>> kth(int pos,int q,std::uint64_t k) const {
        check(pos,q);
        Count rank = k;
        int v = root(pos,q);
        if (count(v) <= rank) return std::nullopt;
        std::vector<int> indices;
        for (;;) {
            int l = 0, r = sigma_;
            while (r-l > 1) {
                int m = l+(r-l)/2;
                Count a = count(left(v));
                if (rank < a) v = left(v), r = m;
                else rank -= a, v = tree_[v].right, l = m;
            }
            q = edge(q,l).to;
            pos = tree_[v].right;
            indices.push_back(pos-1);
            if (final_[q]) {
                if (!rank) return indices;
                --rank;
            }
            v = root(pos,q);
        }
    }
};
} // namespace eez::fast
