#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicClosestValuePair.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicClosestValuePair.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

class DynamicClosestValuePair {
    using U = std::uint64_t;
public:
    struct Pair {
        U cost, first, second;
    };
    struct Result {
        U count = 0;
        std::optional<Pair> xor_pair, difference_pair;
    };

    DynamicClosestValuePair() = default;
    DynamicClosestValuePair(DynamicClosestValuePair&&) = default;
    DynamicClosestValuePair& operator=(DynamicClosestValuePair&&) = default;

    U size() const { return root_ ? root_->sum.result.count : 0; }
    U count(U key) const {
        const auto* p = root_.get();
        while (p && p->key != key) p = (key < p->key ? p->left : p->right).get();
        return p ? p->frequency : 0;
    }

    void insert(U key, U frequency = 1) {
        if (!frequency) return;
        if (frequency > std::numeric_limits<U>::max() - size())
            throw std::overflow_error("DynamicClosestValuePair count");
        insert_impl(root_, key, frequency);
    }

    bool erase(U key, U frequency = 1) {
        if (!frequency) return true;
        return erase_impl(root_, key, frequency);
    }

    Result all() const { return root_ ? root_->sum.result : Result{}; }
    Result query(U low, U high) const {
        if (low > high) return {};
        return fold(root_.get(), low, high).result;
    }

private:
    struct Summary {
        Result result;
        U low = 0, high = 0;
    };

    static Summary one(U key, U frequency) {
        Summary out;
        out.low = out.high = key;
        out.result.count = frequency;
        if (frequency >= 2) out.result.xor_pair = out.result.difference_pair = Pair{0, key, key};
        return out;
    }

    static void relax(std::optional<Pair>& out, const Pair& p) {
        if (!out || p.cost < out->cost || (p.cost == out->cost &&
            (p.first < out->first || (p.first == out->first && p.second < out->second)))) out = p;
    }

    static Summary join(Summary left, const Summary& right) {
        if (!left.result.count) return right;
        if (!right.result.count) return left;
        // The optimal pair uses two adjacent values in sorted multiset order.
        relax(left.result.xor_pair, {left.high ^ right.low, left.high, right.low});
        relax(left.result.difference_pair, {right.low - left.high, left.high, right.low});
        if (right.result.xor_pair) relax(left.result.xor_pair, *right.result.xor_pair);
        if (right.result.difference_pair) relax(left.result.difference_pair, *right.result.difference_pair);
        left.high = right.high;
        left.result.count += right.result.count;
        return left;
    }

    struct Node {
        Node(U k, U f) : key(k), frequency(f), sum(one(k, f)) {}
        U key, frequency;
        int height = 1;
        Summary sum;
        std::unique_ptr<Node> left, right;
    };
    using Ptr = std::unique_ptr<Node>;
    Ptr root_;

    static int height(const Ptr& p) { return p ? p->height : 0; }
    static void pull(Node& p) {
        p.height = 1 + std::max(height(p.left), height(p.right));
        auto current = one(p.key, p.frequency);
        if (p.left) current = join(p.left->sum, current);
        if (p.right) current = join(current, p.right->sum);
        p.sum = current;
    }
    static void rotate_left(Ptr& p) {
        auto q = std::move(p->right);
        p->right = std::move(q->left);
        pull(*p);
        q->left = std::move(p);
        pull(*q);
        p = std::move(q);
    }
    static void rotate_right(Ptr& p) {
        auto q = std::move(p->left);
        p->left = std::move(q->right);
        pull(*p);
        q->right = std::move(p);
        pull(*q);
        p = std::move(q);
    }
    static void balance(Ptr& p) {
        pull(*p);
        const int delta = height(p->left) - height(p->right);
        if (delta > 1) {
            if (height(p->left->right) > height(p->left->left)) rotate_left(p->left);
            rotate_right(p);
        } else if (delta < -1) {
            if (height(p->right->left) > height(p->right->right)) rotate_right(p->right);
            rotate_left(p);
        }
    }

    static void insert_impl(Ptr& p, U key, U frequency) {
        if (!p) {
            p = std::make_unique<Node>(key, frequency);
            return;
        }
        if (key == p->key) p->frequency += frequency;
        else insert_impl(key < p->key ? p->left : p->right, key, frequency);
        balance(p);
    }

    static std::pair<U,U> take_min(Ptr& p) {
        if (!p->left) {
            const auto answer = std::pair{p->key, p->frequency};
            auto rest = std::move(p->right);
            p = std::move(rest);
            return answer;
        }
        const auto answer = take_min(p->left);
        balance(p);
        return answer;
    }
    static bool erase_impl(Ptr& p, U key, U frequency) {
        if (!p) return false;
        if (key != p->key) {
            if (!erase_impl(key < p->key ? p->left : p->right, key, frequency)) return false;
        } else {
            if (frequency > p->frequency) return false;
            if (frequency < p->frequency) p->frequency -= frequency;
            else if (p->left && p->right) {
                const auto next = take_min(p->right);
                p->key = next.first;
                p->frequency = next.second;
            } else {
                auto only = std::move(p->left ? p->left : p->right);
                p = std::move(only);
                return true;
            }
        }
        balance(p);
        return true;
    }

    static Summary fold(const Node* p, U low, U high) {
        if (!p || high < p->sum.low || p->sum.high < low) return {};
        if (low <= p->sum.low && p->sum.high <= high) return p->sum;
        auto result = fold(p->left.get(), low, high);
        if (low <= p->key && p->key <= high) result = join(result, one(p->key, p->frequency));
        return join(result, fold(p->right.get(), low, high));
    }
};

} // namespace eez::daily
