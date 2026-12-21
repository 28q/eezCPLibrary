#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OnlineIntervalScheduling.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineIntervalScheduling.hpp.html
// Based on "Exact dynamic interval scheduling with polylogarithmic update time"
// (iwiwi/algorithm-proofs, problem 07). See docs/data-structure/OnlineIntervalScheduling.md.
#include <algorithm>
#include <cassert>
#include <iterator>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Unweighted half-open intervals. No lookahead or endpoint registration.
// Amortized O(log^3 N) per edit, O(1) count. N = number of inserts so far.
class OnlineIntervalScheduling {
    using Key = long long;
    static constexpr Key bottom = std::numeric_limits<Key>::lowest();
    static constexpr Key top = std::numeric_limits<Key>::max();

    struct Value {
        int count;
        Key finish; // zero-count runs stand for the identity
    };

    // Immutable AVL rope of runs, indexed by inclusive upper endpoint.
    // A stamp >= the batch start certifies a witness for this batch.
    struct Run;
    using Map = std::shared_ptr<const Run>;
    struct Run {
        Map l, r;
        Key hi;
        Value last;
        int stamp, height;
        Run(Key h, Value v, int s) : hi(h), last(v), stamp(s), height(1) {}
        Run(Map a, Map b) : l(std::move(a)), r(std::move(b)), hi(r->hi),
            last(r->last), stamp(std::max(l->stamp, r->stamp)),
            height(1 + std::max(l->height, r->height)) {}
    };
    static Map leaf(Key hi, Value v = {0, 0}, int stamp = -1) {
        return std::make_shared<Run>(hi, v, stamp);
    }
    static Map pair_map(const Map& a, const Map& b) {
        return std::make_shared<Run>(a, b);
    }
    static Map balance(const Map& a, const Map& b) {
        if (a->height > b->height + 1) {
            auto& m = a->r;
            if (a->l->height >= m->height)
                return pair_map(a->l, pair_map(m, b));
            return pair_map(pair_map(a->l, m->l), pair_map(m->r, b));
        }
        if (b->height > a->height + 1) {
            auto& m = b->l;
            if (b->r->height >= m->height)
                return pair_map(pair_map(a, m), b->r);
            return pair_map(pair_map(a, m->l), pair_map(m->r, b->r));
        }
        return pair_map(a, b);
    }
    static Map join(const Map& a, const Map& b) {
        if (!a) return b;
        if (!b) return a;
        if (a->height > b->height + 1) return balance(a->l, join(a->r, b));
        if (b->height > a->height + 1) return balance(join(a, b->l), b->r);
        return pair_map(a, b);
    }
    // Lower endpoints are implicit. Trim to [a,b] without visiting its interior.
    static Map slice(const Map& t, Key a, Key b, Key lo = bottom) {
        if (a == lo && b == t->hi) return t;
        if (!t->l) return b == t->hi ? t : leaf(b, t->last, t->stamp);
        Key m = t->l->hi;
        if (b <= m) return slice(t->l, a, b, lo);
        if (a > m) return slice(t->r, a, b, m + 1);
        return join(slice(t->l, a, m, lo), slice(t->r, m + 1, b, m + 1));
    }
    static Value at(const Map& t, Key x) {
        const Run* p = t.get();
        assert(x <= p->hi);
        while (p->l) p = (x <= p->l->hi ? p->l : p->r).get();
        return p->last.count ? p->last : Value{0, x};
    }
    static const Run* hit(const Run* t, Key a, Key b, int start) {
        if (t->hi < a || t->stamp < start) return nullptr;
        if (!t->l) return t;
        if (auto p = hit(t->l.get(), a, b, start)) return p;
        return b <= t->l->hi ? nullptr : hit(t->r.get(), a, b, start);
    }
    // Last x with (-count(x), finish(x)) <= (-k,z), assuming one exists.
    // Both the count jump and a jump in a fixed band use the same descent.
    static Key inverse(const Map& t, int k, Key z) {
        const Run* p = t.get();
        Key best = bottom;
        for (;;) {
            auto v = p->last;
            if (v.count > k || (v.count == k && (k ? v.finish : p->hi) <= z))
                return p->hi;
            if (!p->l) return !k && !v.count ? std::max(best, z) : best;
            auto q = p->l.get();
            if (q->last.count > k ||
                (q->last.count == k && (k ? q->last.finish : q->hi) <= z)) {
                best = q->hi;
                p = p->r.get();
            } else p = q;
        }
    }

    struct Composer {
        const Map &l, &r, &base;
        int start;
        // Within a band of constant left count, invert the right transition,
        // then the left. No binary search over machine coordinates.
        Key lift(int lc, int rc, Key z) const {
            return inverse(l, lc, inverse(r, rc, z));
        }
        Map fresh(Key lo, Key hi) const {
            // Use an explicit stack: witness splits need not be balanced.
            std::vector<Key> ends;
            Map out;
            for (;;) {
                Value a = at(l, lo), b = at(l, hi);
                Key cut = hi;
                Map piece;
                if (a.count != b.count) {
                    cut = inverse(l, a.count, top);
                } else {
                    Value x = at(r, a.finish), y = at(r, b.finish);
                    if (x.count != y.count) {
                        cut = lift(a.count, x.count, top);
                    } else {
                        Key z = 0;
                        bool paint = true;
                        if (auto p = hit(l.get(), lo, hi, start))
                            z = at(r, p->last.finish).finish;
                        else if (auto q = hit(r.get(), a.finish, b.finish, start))
                            z = q->last.finish;
                        else paint = false;
                        if (!paint) {
                            piece = slice(base, lo, hi);
                        } else if (x.finish == y.finish) {
                            piece = leaf(hi, {a.count + x.count, x.finish}, start);
                        } else {
                            assert(x.finish <= z && z <= y.finish);
                            cut = lift(a.count, x.count, x.finish < z ? z - 1 : z);
                        }
                    }
                }
                if (piece) {
                    out = join(out, piece);
                    if (ends.empty()) return out;
                    lo = hi + 1;
                    hi = ends.back();
                    ends.pop_back();
                } else {
                    assert(lo <= cut && cut < hi);
                    ends.push_back(hi);
                    hi = cut;
                }
            }
        }
        // All scans using the deleted interval had terminal y. Only their
        // (at most two) old fibers can need a repair. Keep all other stamps.
        Map repair(const Map& old, Key y) const {
            Map out;
            Key pos = bottom;
            int high = at(old, bottom).count;
            for (int k = high; k >= 1 && k >= high - 1; --k) {
                Value first = at(old, bottom);
                if (first.count == k && first.finish > y) continue;
                Key a = bottom;
                if (first.count > k || first.finish < y) {
                    Key before = inverse(old, k, y - 1);
                    if (before == old->hi) continue;
                    a = before + 1;
                }
                Value v = at(old, a);
                if (v.count != k || v.finish != y) continue;
                Key b = inverse(old, k, y);
                if (pos < a) out = join(out, slice(old, pos, a - 1));
                out = join(out, fresh(a, b));
                if (b == old->hi) return out;
                pos = b + 1;
            }
            return join(out, slice(old, pos, old->hi));
        }
    };

    struct Page {
        int start;
        Map map;
    };
    struct Job { Key l, r; bool live; };
    struct Node {
        // Leaf: id of the job. Branch: first key in the right subtree.
        int id, size = 1;
        std::unique_ptr<Node> l, r;
        std::vector<Page> pages; // only batches with a live member here
        explicit Node(int i) : id(i) {}
    };
    using Tree = std::unique_ptr<Node>;
    Tree root;
    std::vector<Job> jobs;
    std::vector<int> starts;
    int answer = 0;

    bool less_id(int i, int j) const {
        return jobs[i].r == jobs[j].r ? i < j : jobs[i].r < jobs[j].r;
    }
    static Map latest(const Node& t) {
        return t.pages.empty() ? nullptr : t.pages.back().map;
    }
    static void append(Node& t, Key limit, int start, const Map& l, const Map& r,
                       const Map& old = {}, Key dirty = 0) {
        if (!l && !r) return;
        Map m;
        if (!r) m = l;
        else if (!l) m = slice(r, bottom, limit);
        else {
            Map base = latest(t);
            if (!base) base = leaf(limit);
            Composer f{l, r, base, start};
            m = old ? f.repair(old, dirty) : f.fresh(bottom, limit);
        }
        t.pages.push_back({start, std::move(m)});
    }
    // Median rebuild. Recreate prefixes by merging the two local batch lists.
    Tree build(const std::vector<int>& ids, int a, int b, Key limit) const {
        int m = a + (b - a) / 2, id = ids[m];
        auto t = std::make_unique<Node>(id);
        t->size = b - a;
        auto job = jobs[id];
        if (b - a == 1) {
            if (job.live) {
                int s = *std::prev(std::upper_bound(starts.begin(), starts.end(), id));
                Map q = leaf(std::min(limit, job.l), {1, job.r}, s);
                if (job.l < limit) q = join(q, leaf(limit));
                t->pages.push_back({s, q});
            }
            return t;
        }
        t->l = build(ids, a, m, limit);
        t->r = build(ids, m, b, job.r);
        auto &u = t->l->pages, &v = t->r->pages;
        std::size_t i = 0, j = 0;
        Map x, y;
        while (i < u.size() || j < v.size()) {
            int s = j == v.size() || (i < u.size() && u[i].start < v[j].start)
                ? u[i].start : v[j].start;
            if (i < u.size() && u[i].start == s) x = u[i++].map;
            if (j < v.size() && v[j].start == s) y = v[j++].map;
            append(*t, limit, s, x, y);
        }
        return t;
    }
    static void flatten(const Node& t, std::vector<int>& ids) {
        if (!t.l) ids.push_back(t.id);
        else { flatten(*t.l, ids); flatten(*t.r, ids); }
    }
    // Binary carry on insertion IDs. Unaffected subtrees share all maps.
    void carry(Tree& ptr, Key limit, int s, int add) {
        Node& t = *ptr;
        if (add < 0 && (t.pages.empty() || t.pages.back().start < s)) return;
        bool left = add >= 0 && less_id(add, t.id);
        if (add >= 0 && (!t.l ||
                4LL * ((left ? t.l : t.r)->size + 1) > 3LL * (t.size + 1))) {
            std::vector<int> ids;
            ids.reserve(t.size + 1);
            flatten(t, ids);
            auto it = std::lower_bound(ids.begin(), ids.end(), add,
                [&](int i, int j) { return less_id(i, j); });
            ids.insert(it, add);
            ptr = build(ids, 0, int(ids.size()), limit);
            return;
        }
        if (!t.l) {
            t.pages.back().start = s; // old stamps in the merged batch are >= s
            return;
        }
        t.size += add >= 0;
        carry(t.l, limit, s, left ? add : -1);
        carry(t.r, jobs[t.id].r, s, left ? -1 : add);
        while (!t.pages.empty() && t.pages.back().start >= s) t.pages.pop_back();
        bool changed = (!t.l->pages.empty() && t.l->pages.back().start == s)
                    || (!t.r->pages.empty() && t.r->pages.back().start == s);
        if (changed) append(t, limit, s, latest(*t.l), latest(*t.r));
    }

    void remove(Node& t, Key limit, int id, int owner, std::vector<Key>& dirty) {
        if (!t.l) {
            t.pages.clear();
            return;
        }
        bool left = less_id(id, t.id);
        if (left) remove(*t.l, limit, id, owner, dirty);
        else remove(*t.r, jobs[t.id].r, id, owner, dirty);

        // Walk all prefixes once. A deletion from the left continues from
        // its dirty finish through the unchanged right sibling in each prefix.
        auto old = std::move(t.pages);
        t.pages.clear();
        auto &u = t.l->pages, &v = t.r->pages;
        std::size_t i = 0, j = 0, k = 0;
        Map x, y;
        for (std::size_t f = 0; f < starts.size(); ++f) {
            int s = starts[f];
            bool a = i < u.size() && u[i].start == s;
            bool b = j < v.size() && v[j].start == s;
            if (a) x = u[i++].map;
            if (b) y = v[j++].map;
            if (s >= owner && left && y) dirty[f] = at(y, dirty[f]).finish;
            if (k == old.size() || old[k].start != s) continue;
            auto& page = old[k++];
            if (s < owner) t.pages.push_back(page);
            else if (a || b) append(t, limit, s, x, y, page.map, dirty[f]);
        }
    }
    void update_answer() {
        Map m = latest(*root);
        answer = m ? at(m, bottom).count : 0;
    }

public:
    int insert(Key l, Key r) {
        if (l >= r) throw std::invalid_argument("expected l < r");
        int id = int(jobs.size());
        jobs.push_back({l, r, true});
        int n = id + 1, s = n & (n - 1);
        while (!starts.empty() && starts.back() >= s) starts.pop_back();
        starts.push_back(s);
        if (!root) root = build({id}, 0, 1, bottom);
        else carry(root, bottom, s, id);
        update_answer();
        return id;
    }
    bool erase(int id) {
        if (id < 0 || id >= int(jobs.size()) || !jobs[id].live) return false;
        jobs[id].live = false;
        int s = *std::prev(std::upper_bound(starts.begin(), starts.end(), id));
        std::vector<Key> dirty(starts.size(), jobs[id].r);
        remove(*root, bottom, id, s, dirty);
        update_answer();
        return true;
    }
    int count() const { return answer; }
};

} // namespace eez::fast
