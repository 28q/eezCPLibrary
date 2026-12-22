---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/interval_scheduling.cpp
    title: tests/interval_scheduling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineIntervalScheduling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OnlineIntervalScheduling.hpp
  bundledCode: "#line 2 \"fast/data-structure/OnlineIntervalScheduling.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineIntervalScheduling.hpp.html\n\
    // Based on \"Exact dynamic interval scheduling with polylogarithmic update time\"\
    \n// (iwiwi/algorithm-proofs, problem 07). See docs/data-structure/OnlineIntervalScheduling.md.\n\
    #include <algorithm>\n#include <cassert>\n#include <iterator>\n#include <limits>\n\
    #include <memory>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Unweighted half-open intervals. No lookahead or\
    \ endpoint registration.\n// Amortized O(log^3 N) per edit, O(1) count. N = number\
    \ of inserts so far.\nclass OnlineIntervalScheduling {\n    using Key = long long;\n\
    \    static constexpr Key bottom = std::numeric_limits<Key>::lowest();\n    static\
    \ constexpr Key top = std::numeric_limits<Key>::max();\n\n    struct Value {\n\
    \        int count;\n        Key finish; // zero-count runs stand for the identity\n\
    \    };\n\n    // Immutable AVL rope of runs, indexed by inclusive upper endpoint.\n\
    \    // A stamp >= the batch start certifies a witness for this batch.\n    struct\
    \ Run;\n    using Map = std::shared_ptr<const Run>;\n    struct Run {\n      \
    \  Map l, r;\n        Key hi;\n        Value last;\n        int stamp, height;\n\
    \        Run(Key h, Value v, int s) : hi(h), last(v), stamp(s), height(1) {}\n\
    \        Run(Map a, Map b) : l(std::move(a)), r(std::move(b)), hi(r->hi),\n  \
    \          last(r->last), stamp(std::max(l->stamp, r->stamp)),\n            height(1\
    \ + std::max(l->height, r->height)) {}\n    };\n    static Map leaf(Key hi, Value\
    \ v = {0, 0}, int stamp = -1) {\n        return std::make_shared<Run>(hi, v, stamp);\n\
    \    }\n    static Map pair_map(const Map& a, const Map& b) {\n        return\
    \ std::make_shared<Run>(a, b);\n    }\n    static Map balance(const Map& a, const\
    \ Map& b) {\n        if (a->height > b->height + 1) {\n            auto& m = a->r;\n\
    \            if (a->l->height >= m->height)\n                return pair_map(a->l,\
    \ pair_map(m, b));\n            return pair_map(pair_map(a->l, m->l), pair_map(m->r,\
    \ b));\n        }\n        if (b->height > a->height + 1) {\n            auto&\
    \ m = b->l;\n            if (b->r->height >= m->height)\n                return\
    \ pair_map(pair_map(a, m), b->r);\n            return pair_map(pair_map(a, m->l),\
    \ pair_map(m->r, b->r));\n        }\n        return pair_map(a, b);\n    }\n \
    \   static Map join(const Map& a, const Map& b) {\n        if (!a) return b;\n\
    \        if (!b) return a;\n        if (a->height > b->height + 1) return balance(a->l,\
    \ join(a->r, b));\n        if (b->height > a->height + 1) return balance(join(a,\
    \ b->l), b->r);\n        return pair_map(a, b);\n    }\n    // Lower endpoints\
    \ are implicit. Trim to [a,b] without visiting its interior.\n    static Map slice(const\
    \ Map& t, Key a, Key b, Key lo = bottom) {\n        if (a == lo && b == t->hi)\
    \ return t;\n        if (!t->l) return b == t->hi ? t : leaf(b, t->last, t->stamp);\n\
    \        Key m = t->l->hi;\n        if (b <= m) return slice(t->l, a, b, lo);\n\
    \        if (a > m) return slice(t->r, a, b, m + 1);\n        return join(slice(t->l,\
    \ a, m, lo), slice(t->r, m + 1, b, m + 1));\n    }\n    static Value at(const\
    \ Map& t, Key x) {\n        const Run* p = t.get();\n        assert(x <= p->hi);\n\
    \        while (p->l) p = (x <= p->l->hi ? p->l : p->r).get();\n        return\
    \ p->last.count ? p->last : Value{0, x};\n    }\n    static const Run* hit(const\
    \ Run* t, Key a, Key b, int start) {\n        if (t->hi < a || t->stamp < start)\
    \ return nullptr;\n        if (!t->l) return t;\n        if (auto p = hit(t->l.get(),\
    \ a, b, start)) return p;\n        return b <= t->l->hi ? nullptr : hit(t->r.get(),\
    \ a, b, start);\n    }\n    // Last x with (-count(x), finish(x)) <= (-k,z), assuming\
    \ one exists.\n    // Both the count jump and a jump in a fixed band use the same\
    \ descent.\n    static Key inverse(const Map& t, int k, Key z) {\n        const\
    \ Run* p = t.get();\n        Key best = bottom;\n        for (;;) {\n        \
    \    auto v = p->last;\n            if (v.count > k || (v.count == k && (k ? v.finish\
    \ : p->hi) <= z))\n                return p->hi;\n            if (!p->l) return\
    \ !k && !v.count ? std::max(best, z) : best;\n            auto q = p->l.get();\n\
    \            if (q->last.count > k ||\n                (q->last.count == k &&\
    \ (k ? q->last.finish : q->hi) <= z)) {\n                best = q->hi;\n     \
    \           p = p->r.get();\n            } else p = q;\n        }\n    }\n\n \
    \   struct Composer {\n        const Map &l, &r, &base;\n        int start;\n\
    \        // Within a band of constant left count, invert the right transition,\n\
    \        // then the left. No binary search over machine coordinates.\n      \
    \  Key lift(int lc, int rc, Key z) const {\n            return inverse(l, lc,\
    \ inverse(r, rc, z));\n        }\n        Map fresh(Key lo, Key hi) const {\n\
    \            // Use an explicit stack: witness splits need not be balanced.\n\
    \            std::vector<Key> ends;\n            Map out;\n            for (;;)\
    \ {\n                Value a = at(l, lo), b = at(l, hi);\n                Key\
    \ cut = hi;\n                Map piece;\n                if (a.count != b.count)\
    \ {\n                    cut = inverse(l, a.count, top);\n                } else\
    \ {\n                    Value x = at(r, a.finish), y = at(r, b.finish);\n   \
    \                 if (x.count != y.count) {\n                        cut = lift(a.count,\
    \ x.count, top);\n                    } else {\n                        Key z\
    \ = 0;\n                        bool paint = true;\n                        if\
    \ (auto p = hit(l.get(), lo, hi, start))\n                            z = at(r,\
    \ p->last.finish).finish;\n                        else if (auto q = hit(r.get(),\
    \ a.finish, b.finish, start))\n                            z = q->last.finish;\n\
    \                        else paint = false;\n                        if (!paint)\
    \ {\n                            piece = slice(base, lo, hi);\n              \
    \          } else if (x.finish == y.finish) {\n                            piece\
    \ = leaf(hi, {a.count + x.count, x.finish}, start);\n                        }\
    \ else {\n                            assert(x.finish <= z && z <= y.finish);\n\
    \                            cut = lift(a.count, x.count, x.finish < z ? z - 1\
    \ : z);\n                        }\n                    }\n                }\n\
    \                if (piece) {\n                    out = join(out, piece);\n \
    \                   if (ends.empty()) return out;\n                    lo = hi\
    \ + 1;\n                    hi = ends.back();\n                    ends.pop_back();\n\
    \                } else {\n                    assert(lo <= cut && cut < hi);\n\
    \                    ends.push_back(hi);\n                    hi = cut;\n    \
    \            }\n            }\n        }\n        // All scans using the deleted\
    \ interval had terminal y. Only their\n        // (at most two) old fibers can\
    \ need a repair. Keep all other stamps.\n        Map repair(const Map& old, Key\
    \ y) const {\n            Map out;\n            Key pos = bottom;\n          \
    \  int high = at(old, bottom).count;\n            for (int k = high; k >= 1 &&\
    \ k >= high - 1; --k) {\n                Value first = at(old, bottom);\n    \
    \            if (first.count == k && first.finish > y) continue;\n           \
    \     Key a = bottom;\n                if (first.count > k || first.finish < y)\
    \ {\n                    Key before = inverse(old, k, y - 1);\n              \
    \      if (before == old->hi) continue;\n                    a = before + 1;\n\
    \                }\n                Value v = at(old, a);\n                if\
    \ (v.count != k || v.finish != y) continue;\n                Key b = inverse(old,\
    \ k, y);\n                if (pos < a) out = join(out, slice(old, pos, a - 1));\n\
    \                out = join(out, fresh(a, b));\n                if (b == old->hi)\
    \ return out;\n                pos = b + 1;\n            }\n            return\
    \ join(out, slice(old, pos, old->hi));\n        }\n    };\n\n    struct Page {\n\
    \        int start;\n        Map map;\n    };\n    struct Job { Key l, r; bool\
    \ live; };\n    struct Node {\n        // Leaf: id of the job. Branch: first key\
    \ in the right subtree.\n        int id, size = 1;\n        std::unique_ptr<Node>\
    \ l, r;\n        std::vector<Page> pages; // only batches with a live member here\n\
    \        explicit Node(int i) : id(i) {}\n    };\n    using Tree = std::unique_ptr<Node>;\n\
    \    Tree root;\n    std::vector<Job> jobs;\n    std::vector<int> starts;\n  \
    \  int answer = 0;\n\n    bool less_id(int i, int j) const {\n        return jobs[i].r\
    \ == jobs[j].r ? i < j : jobs[i].r < jobs[j].r;\n    }\n    static Map latest(const\
    \ Node& t) {\n        return t.pages.empty() ? nullptr : t.pages.back().map;\n\
    \    }\n    static void append(Node& t, Key limit, int start, const Map& l, const\
    \ Map& r,\n                       const Map& old = {}, Key dirty = 0) {\n    \
    \    if (!l && !r) return;\n        Map m;\n        if (!r) m = l;\n        else\
    \ if (!l) m = slice(r, bottom, limit);\n        else {\n            Map base =\
    \ latest(t);\n            if (!base) base = leaf(limit);\n            Composer\
    \ f{l, r, base, start};\n            m = old ? f.repair(old, dirty) : f.fresh(bottom,\
    \ limit);\n        }\n        t.pages.push_back({start, std::move(m)});\n    }\n\
    \    // Median rebuild. Recreate prefixes by merging the two local batch lists.\n\
    \    Tree build(const std::vector<int>& ids, int a, int b, Key limit) const {\n\
    \        int m = a + (b - a) / 2, id = ids[m];\n        auto t = std::make_unique<Node>(id);\n\
    \        t->size = b - a;\n        auto job = jobs[id];\n        if (b - a ==\
    \ 1) {\n            if (job.live) {\n                int s = *std::prev(std::upper_bound(starts.begin(),\
    \ starts.end(), id));\n                Map q = leaf(std::min(limit, job.l), {1,\
    \ job.r}, s);\n                if (job.l < limit) q = join(q, leaf(limit));\n\
    \                t->pages.push_back({s, q});\n            }\n            return\
    \ t;\n        }\n        t->l = build(ids, a, m, limit);\n        t->r = build(ids,\
    \ m, b, job.r);\n        auto &u = t->l->pages, &v = t->r->pages;\n        std::size_t\
    \ i = 0, j = 0;\n        Map x, y;\n        while (i < u.size() || j < v.size())\
    \ {\n            int s = j == v.size() || (i < u.size() && u[i].start < v[j].start)\n\
    \                ? u[i].start : v[j].start;\n            if (i < u.size() && u[i].start\
    \ == s) x = u[i++].map;\n            if (j < v.size() && v[j].start == s) y =\
    \ v[j++].map;\n            append(*t, limit, s, x, y);\n        }\n        return\
    \ t;\n    }\n    static void flatten(const Node& t, std::vector<int>& ids) {\n\
    \        if (!t.l) ids.push_back(t.id);\n        else { flatten(*t.l, ids); flatten(*t.r,\
    \ ids); }\n    }\n    // Binary carry on insertion IDs. Unaffected subtrees share\
    \ all maps.\n    void carry(Tree& ptr, Key limit, int s, int add) {\n        Node&\
    \ t = *ptr;\n        if (add < 0 && (t.pages.empty() || t.pages.back().start <\
    \ s)) return;\n        bool left = add >= 0 && less_id(add, t.id);\n        if\
    \ (add >= 0 && (!t.l ||\n                4LL * ((left ? t.l : t.r)->size + 1)\
    \ > 3LL * (t.size + 1))) {\n            std::vector<int> ids;\n            ids.reserve(t.size\
    \ + 1);\n            flatten(t, ids);\n            auto it = std::lower_bound(ids.begin(),\
    \ ids.end(), add,\n                [&](int i, int j) { return less_id(i, j); });\n\
    \            ids.insert(it, add);\n            ptr = build(ids, 0, int(ids.size()),\
    \ limit);\n            return;\n        }\n        if (!t.l) {\n            t.pages.back().start\
    \ = s; // old stamps in the merged batch are >= s\n            return;\n     \
    \   }\n        t.size += add >= 0;\n        carry(t.l, limit, s, left ? add :\
    \ -1);\n        carry(t.r, jobs[t.id].r, s, left ? -1 : add);\n        while (!t.pages.empty()\
    \ && t.pages.back().start >= s) t.pages.pop_back();\n        bool changed = (!t.l->pages.empty()\
    \ && t.l->pages.back().start == s)\n                    || (!t.r->pages.empty()\
    \ && t.r->pages.back().start == s);\n        if (changed) append(t, limit, s,\
    \ latest(*t.l), latest(*t.r));\n    }\n\n    void remove(Node& t, Key limit, int\
    \ id, int owner, std::vector<Key>& dirty) {\n        if (!t.l) {\n           \
    \ t.pages.clear();\n            return;\n        }\n        bool left = less_id(id,\
    \ t.id);\n        if (left) remove(*t.l, limit, id, owner, dirty);\n        else\
    \ remove(*t.r, jobs[t.id].r, id, owner, dirty);\n\n        // Walk all prefixes\
    \ once. A deletion from the left continues from\n        // its dirty finish through\
    \ the unchanged right sibling in each prefix.\n        auto old = std::move(t.pages);\n\
    \        t.pages.clear();\n        auto &u = t.l->pages, &v = t.r->pages;\n  \
    \      std::size_t i = 0, j = 0, k = 0;\n        Map x, y;\n        for (std::size_t\
    \ f = 0; f < starts.size(); ++f) {\n            int s = starts[f];\n         \
    \   bool a = i < u.size() && u[i].start == s;\n            bool b = j < v.size()\
    \ && v[j].start == s;\n            if (a) x = u[i++].map;\n            if (b)\
    \ y = v[j++].map;\n            if (s >= owner && left && y) dirty[f] = at(y, dirty[f]).finish;\n\
    \            if (k == old.size() || old[k].start != s) continue;\n           \
    \ auto& page = old[k++];\n            if (s < owner) t.pages.push_back(page);\n\
    \            else if (a || b) append(t, limit, s, x, y, page.map, dirty[f]);\n\
    \        }\n    }\n    void update_answer() {\n        Map m = latest(*root);\n\
    \        answer = m ? at(m, bottom).count : 0;\n    }\n\npublic:\n    int insert(Key\
    \ l, Key r) {\n        if (l >= r) throw std::invalid_argument(\"expected l <\
    \ r\");\n        int id = int(jobs.size());\n        jobs.push_back({l, r, true});\n\
    \        int n = id + 1, s = n & (n - 1);\n        while (!starts.empty() && starts.back()\
    \ >= s) starts.pop_back();\n        starts.push_back(s);\n        if (!root) root\
    \ = build({id}, 0, 1, bottom);\n        else carry(root, bottom, s, id);\n   \
    \     update_answer();\n        return id;\n    }\n    bool erase(int id) {\n\
    \        if (id < 0 || id >= int(jobs.size()) || !jobs[id].live) return false;\n\
    \        jobs[id].live = false;\n        int s = *std::prev(std::upper_bound(starts.begin(),\
    \ starts.end(), id));\n        std::vector<Key> dirty(starts.size(), jobs[id].r);\n\
    \        remove(*root, bottom, id, s, dirty);\n        update_answer();\n    \
    \    return true;\n    }\n    int count() const { return answer; }\n};\n\n} //\
    \ namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OnlineIntervalScheduling.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineIntervalScheduling.hpp.html\n\
    // Based on \"Exact dynamic interval scheduling with polylogarithmic update time\"\
    \n// (iwiwi/algorithm-proofs, problem 07). See docs/data-structure/OnlineIntervalScheduling.md.\n\
    #include <algorithm>\n#include <cassert>\n#include <iterator>\n#include <limits>\n\
    #include <memory>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Unweighted half-open intervals. No lookahead or\
    \ endpoint registration.\n// Amortized O(log^3 N) per edit, O(1) count. N = number\
    \ of inserts so far.\nclass OnlineIntervalScheduling {\n    using Key = long long;\n\
    \    static constexpr Key bottom = std::numeric_limits<Key>::lowest();\n    static\
    \ constexpr Key top = std::numeric_limits<Key>::max();\n\n    struct Value {\n\
    \        int count;\n        Key finish; // zero-count runs stand for the identity\n\
    \    };\n\n    // Immutable AVL rope of runs, indexed by inclusive upper endpoint.\n\
    \    // A stamp >= the batch start certifies a witness for this batch.\n    struct\
    \ Run;\n    using Map = std::shared_ptr<const Run>;\n    struct Run {\n      \
    \  Map l, r;\n        Key hi;\n        Value last;\n        int stamp, height;\n\
    \        Run(Key h, Value v, int s) : hi(h), last(v), stamp(s), height(1) {}\n\
    \        Run(Map a, Map b) : l(std::move(a)), r(std::move(b)), hi(r->hi),\n  \
    \          last(r->last), stamp(std::max(l->stamp, r->stamp)),\n            height(1\
    \ + std::max(l->height, r->height)) {}\n    };\n    static Map leaf(Key hi, Value\
    \ v = {0, 0}, int stamp = -1) {\n        return std::make_shared<Run>(hi, v, stamp);\n\
    \    }\n    static Map pair_map(const Map& a, const Map& b) {\n        return\
    \ std::make_shared<Run>(a, b);\n    }\n    static Map balance(const Map& a, const\
    \ Map& b) {\n        if (a->height > b->height + 1) {\n            auto& m = a->r;\n\
    \            if (a->l->height >= m->height)\n                return pair_map(a->l,\
    \ pair_map(m, b));\n            return pair_map(pair_map(a->l, m->l), pair_map(m->r,\
    \ b));\n        }\n        if (b->height > a->height + 1) {\n            auto&\
    \ m = b->l;\n            if (b->r->height >= m->height)\n                return\
    \ pair_map(pair_map(a, m), b->r);\n            return pair_map(pair_map(a, m->l),\
    \ pair_map(m->r, b->r));\n        }\n        return pair_map(a, b);\n    }\n \
    \   static Map join(const Map& a, const Map& b) {\n        if (!a) return b;\n\
    \        if (!b) return a;\n        if (a->height > b->height + 1) return balance(a->l,\
    \ join(a->r, b));\n        if (b->height > a->height + 1) return balance(join(a,\
    \ b->l), b->r);\n        return pair_map(a, b);\n    }\n    // Lower endpoints\
    \ are implicit. Trim to [a,b] without visiting its interior.\n    static Map slice(const\
    \ Map& t, Key a, Key b, Key lo = bottom) {\n        if (a == lo && b == t->hi)\
    \ return t;\n        if (!t->l) return b == t->hi ? t : leaf(b, t->last, t->stamp);\n\
    \        Key m = t->l->hi;\n        if (b <= m) return slice(t->l, a, b, lo);\n\
    \        if (a > m) return slice(t->r, a, b, m + 1);\n        return join(slice(t->l,\
    \ a, m, lo), slice(t->r, m + 1, b, m + 1));\n    }\n    static Value at(const\
    \ Map& t, Key x) {\n        const Run* p = t.get();\n        assert(x <= p->hi);\n\
    \        while (p->l) p = (x <= p->l->hi ? p->l : p->r).get();\n        return\
    \ p->last.count ? p->last : Value{0, x};\n    }\n    static const Run* hit(const\
    \ Run* t, Key a, Key b, int start) {\n        if (t->hi < a || t->stamp < start)\
    \ return nullptr;\n        if (!t->l) return t;\n        if (auto p = hit(t->l.get(),\
    \ a, b, start)) return p;\n        return b <= t->l->hi ? nullptr : hit(t->r.get(),\
    \ a, b, start);\n    }\n    // Last x with (-count(x), finish(x)) <= (-k,z), assuming\
    \ one exists.\n    // Both the count jump and a jump in a fixed band use the same\
    \ descent.\n    static Key inverse(const Map& t, int k, Key z) {\n        const\
    \ Run* p = t.get();\n        Key best = bottom;\n        for (;;) {\n        \
    \    auto v = p->last;\n            if (v.count > k || (v.count == k && (k ? v.finish\
    \ : p->hi) <= z))\n                return p->hi;\n            if (!p->l) return\
    \ !k && !v.count ? std::max(best, z) : best;\n            auto q = p->l.get();\n\
    \            if (q->last.count > k ||\n                (q->last.count == k &&\
    \ (k ? q->last.finish : q->hi) <= z)) {\n                best = q->hi;\n     \
    \           p = p->r.get();\n            } else p = q;\n        }\n    }\n\n \
    \   struct Composer {\n        const Map &l, &r, &base;\n        int start;\n\
    \        // Within a band of constant left count, invert the right transition,\n\
    \        // then the left. No binary search over machine coordinates.\n      \
    \  Key lift(int lc, int rc, Key z) const {\n            return inverse(l, lc,\
    \ inverse(r, rc, z));\n        }\n        Map fresh(Key lo, Key hi) const {\n\
    \            // Use an explicit stack: witness splits need not be balanced.\n\
    \            std::vector<Key> ends;\n            Map out;\n            for (;;)\
    \ {\n                Value a = at(l, lo), b = at(l, hi);\n                Key\
    \ cut = hi;\n                Map piece;\n                if (a.count != b.count)\
    \ {\n                    cut = inverse(l, a.count, top);\n                } else\
    \ {\n                    Value x = at(r, a.finish), y = at(r, b.finish);\n   \
    \                 if (x.count != y.count) {\n                        cut = lift(a.count,\
    \ x.count, top);\n                    } else {\n                        Key z\
    \ = 0;\n                        bool paint = true;\n                        if\
    \ (auto p = hit(l.get(), lo, hi, start))\n                            z = at(r,\
    \ p->last.finish).finish;\n                        else if (auto q = hit(r.get(),\
    \ a.finish, b.finish, start))\n                            z = q->last.finish;\n\
    \                        else paint = false;\n                        if (!paint)\
    \ {\n                            piece = slice(base, lo, hi);\n              \
    \          } else if (x.finish == y.finish) {\n                            piece\
    \ = leaf(hi, {a.count + x.count, x.finish}, start);\n                        }\
    \ else {\n                            assert(x.finish <= z && z <= y.finish);\n\
    \                            cut = lift(a.count, x.count, x.finish < z ? z - 1\
    \ : z);\n                        }\n                    }\n                }\n\
    \                if (piece) {\n                    out = join(out, piece);\n \
    \                   if (ends.empty()) return out;\n                    lo = hi\
    \ + 1;\n                    hi = ends.back();\n                    ends.pop_back();\n\
    \                } else {\n                    assert(lo <= cut && cut < hi);\n\
    \                    ends.push_back(hi);\n                    hi = cut;\n    \
    \            }\n            }\n        }\n        // All scans using the deleted\
    \ interval had terminal y. Only their\n        // (at most two) old fibers can\
    \ need a repair. Keep all other stamps.\n        Map repair(const Map& old, Key\
    \ y) const {\n            Map out;\n            Key pos = bottom;\n          \
    \  int high = at(old, bottom).count;\n            for (int k = high; k >= 1 &&\
    \ k >= high - 1; --k) {\n                Value first = at(old, bottom);\n    \
    \            if (first.count == k && first.finish > y) continue;\n           \
    \     Key a = bottom;\n                if (first.count > k || first.finish < y)\
    \ {\n                    Key before = inverse(old, k, y - 1);\n              \
    \      if (before == old->hi) continue;\n                    a = before + 1;\n\
    \                }\n                Value v = at(old, a);\n                if\
    \ (v.count != k || v.finish != y) continue;\n                Key b = inverse(old,\
    \ k, y);\n                if (pos < a) out = join(out, slice(old, pos, a - 1));\n\
    \                out = join(out, fresh(a, b));\n                if (b == old->hi)\
    \ return out;\n                pos = b + 1;\n            }\n            return\
    \ join(out, slice(old, pos, old->hi));\n        }\n    };\n\n    struct Page {\n\
    \        int start;\n        Map map;\n    };\n    struct Job { Key l, r; bool\
    \ live; };\n    struct Node {\n        // Leaf: id of the job. Branch: first key\
    \ in the right subtree.\n        int id, size = 1;\n        std::unique_ptr<Node>\
    \ l, r;\n        std::vector<Page> pages; // only batches with a live member here\n\
    \        explicit Node(int i) : id(i) {}\n    };\n    using Tree = std::unique_ptr<Node>;\n\
    \    Tree root;\n    std::vector<Job> jobs;\n    std::vector<int> starts;\n  \
    \  int answer = 0;\n\n    bool less_id(int i, int j) const {\n        return jobs[i].r\
    \ == jobs[j].r ? i < j : jobs[i].r < jobs[j].r;\n    }\n    static Map latest(const\
    \ Node& t) {\n        return t.pages.empty() ? nullptr : t.pages.back().map;\n\
    \    }\n    static void append(Node& t, Key limit, int start, const Map& l, const\
    \ Map& r,\n                       const Map& old = {}, Key dirty = 0) {\n    \
    \    if (!l && !r) return;\n        Map m;\n        if (!r) m = l;\n        else\
    \ if (!l) m = slice(r, bottom, limit);\n        else {\n            Map base =\
    \ latest(t);\n            if (!base) base = leaf(limit);\n            Composer\
    \ f{l, r, base, start};\n            m = old ? f.repair(old, dirty) : f.fresh(bottom,\
    \ limit);\n        }\n        t.pages.push_back({start, std::move(m)});\n    }\n\
    \    // Median rebuild. Recreate prefixes by merging the two local batch lists.\n\
    \    Tree build(const std::vector<int>& ids, int a, int b, Key limit) const {\n\
    \        int m = a + (b - a) / 2, id = ids[m];\n        auto t = std::make_unique<Node>(id);\n\
    \        t->size = b - a;\n        auto job = jobs[id];\n        if (b - a ==\
    \ 1) {\n            if (job.live) {\n                int s = *std::prev(std::upper_bound(starts.begin(),\
    \ starts.end(), id));\n                Map q = leaf(std::min(limit, job.l), {1,\
    \ job.r}, s);\n                if (job.l < limit) q = join(q, leaf(limit));\n\
    \                t->pages.push_back({s, q});\n            }\n            return\
    \ t;\n        }\n        t->l = build(ids, a, m, limit);\n        t->r = build(ids,\
    \ m, b, job.r);\n        auto &u = t->l->pages, &v = t->r->pages;\n        std::size_t\
    \ i = 0, j = 0;\n        Map x, y;\n        while (i < u.size() || j < v.size())\
    \ {\n            int s = j == v.size() || (i < u.size() && u[i].start < v[j].start)\n\
    \                ? u[i].start : v[j].start;\n            if (i < u.size() && u[i].start\
    \ == s) x = u[i++].map;\n            if (j < v.size() && v[j].start == s) y =\
    \ v[j++].map;\n            append(*t, limit, s, x, y);\n        }\n        return\
    \ t;\n    }\n    static void flatten(const Node& t, std::vector<int>& ids) {\n\
    \        if (!t.l) ids.push_back(t.id);\n        else { flatten(*t.l, ids); flatten(*t.r,\
    \ ids); }\n    }\n    // Binary carry on insertion IDs. Unaffected subtrees share\
    \ all maps.\n    void carry(Tree& ptr, Key limit, int s, int add) {\n        Node&\
    \ t = *ptr;\n        if (add < 0 && (t.pages.empty() || t.pages.back().start <\
    \ s)) return;\n        bool left = add >= 0 && less_id(add, t.id);\n        if\
    \ (add >= 0 && (!t.l ||\n                4LL * ((left ? t.l : t.r)->size + 1)\
    \ > 3LL * (t.size + 1))) {\n            std::vector<int> ids;\n            ids.reserve(t.size\
    \ + 1);\n            flatten(t, ids);\n            auto it = std::lower_bound(ids.begin(),\
    \ ids.end(), add,\n                [&](int i, int j) { return less_id(i, j); });\n\
    \            ids.insert(it, add);\n            ptr = build(ids, 0, int(ids.size()),\
    \ limit);\n            return;\n        }\n        if (!t.l) {\n            t.pages.back().start\
    \ = s; // old stamps in the merged batch are >= s\n            return;\n     \
    \   }\n        t.size += add >= 0;\n        carry(t.l, limit, s, left ? add :\
    \ -1);\n        carry(t.r, jobs[t.id].r, s, left ? -1 : add);\n        while (!t.pages.empty()\
    \ && t.pages.back().start >= s) t.pages.pop_back();\n        bool changed = (!t.l->pages.empty()\
    \ && t.l->pages.back().start == s)\n                    || (!t.r->pages.empty()\
    \ && t.r->pages.back().start == s);\n        if (changed) append(t, limit, s,\
    \ latest(*t.l), latest(*t.r));\n    }\n\n    void remove(Node& t, Key limit, int\
    \ id, int owner, std::vector<Key>& dirty) {\n        if (!t.l) {\n           \
    \ t.pages.clear();\n            return;\n        }\n        bool left = less_id(id,\
    \ t.id);\n        if (left) remove(*t.l, limit, id, owner, dirty);\n        else\
    \ remove(*t.r, jobs[t.id].r, id, owner, dirty);\n\n        // Walk all prefixes\
    \ once. A deletion from the left continues from\n        // its dirty finish through\
    \ the unchanged right sibling in each prefix.\n        auto old = std::move(t.pages);\n\
    \        t.pages.clear();\n        auto &u = t.l->pages, &v = t.r->pages;\n  \
    \      std::size_t i = 0, j = 0, k = 0;\n        Map x, y;\n        for (std::size_t\
    \ f = 0; f < starts.size(); ++f) {\n            int s = starts[f];\n         \
    \   bool a = i < u.size() && u[i].start == s;\n            bool b = j < v.size()\
    \ && v[j].start == s;\n            if (a) x = u[i++].map;\n            if (b)\
    \ y = v[j++].map;\n            if (s >= owner && left && y) dirty[f] = at(y, dirty[f]).finish;\n\
    \            if (k == old.size() || old[k].start != s) continue;\n           \
    \ auto& page = old[k++];\n            if (s < owner) t.pages.push_back(page);\n\
    \            else if (a || b) append(t, limit, s, x, y, page.map, dirty[f]);\n\
    \        }\n    }\n    void update_answer() {\n        Map m = latest(*root);\n\
    \        answer = m ? at(m, bottom).count : 0;\n    }\n\npublic:\n    int insert(Key\
    \ l, Key r) {\n        if (l >= r) throw std::invalid_argument(\"expected l <\
    \ r\");\n        int id = int(jobs.size());\n        jobs.push_back({l, r, true});\n\
    \        int n = id + 1, s = n & (n - 1);\n        while (!starts.empty() && starts.back()\
    \ >= s) starts.pop_back();\n        starts.push_back(s);\n        if (!root) root\
    \ = build({id}, 0, 1, bottom);\n        else carry(root, bottom, s, id);\n   \
    \     update_answer();\n        return id;\n    }\n    bool erase(int id) {\n\
    \        if (id < 0 || id >= int(jobs.size()) || !jobs[id].live) return false;\n\
    \        jobs[id].live = false;\n        int s = *std::prev(std::upper_bound(starts.begin(),\
    \ starts.end(), id));\n        std::vector<Key> dirty(starts.size(), jobs[id].r);\n\
    \        remove(*root, bottom, id, s, dirty);\n        update_answer();\n    \
    \    return true;\n    }\n    int count() const { return answer; }\n};\n\n} //\
    \ namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/OnlineIntervalScheduling.hpp
  requiredBy:
  - tests/interval_scheduling.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/OnlineIntervalScheduling.hpp
layout: document
title: "\u52D5\u7684\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\u306E\
  \u6700\u5927\u4EF6\u6570\u3092\u30AA\u30F3\u30E9\u30A4\u30F3\u3067\u7DAD\u6301\u3059\
  \u308B (OnlineIntervalScheduling)"
---

1 台で処理できる重ならない予約の最大件数を、追加・取消しの直後に取得します。
次の予約を直前の答えから作っても構いません。端点の事前登録は不要です。
全更新を先に読める場合は [オフライン版](https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineIntervalScheduling.hpp.html) が軽く、
時間帯の指定や選択した ID の復元には [daily 版](https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicIntervalScheduling.hpp.html) が使えます。

```cpp
#include "fast/data-structure/OnlineIntervalScheduling.hpp"
#include <cassert>

int main() {
    eez::fast::OnlineIntervalScheduling s;
    s.insert(0, 7);
    int x = s.insert(1, 3);
    s.insert(3, 6);
    assert(s.count() == 2);
    int r = 6 + s.count();
    s.insert(6, r);  // 直前の答えから決めた [6,8)
    assert(s.count() == 3);
    s.erase(x);
    assert(s.count() == 2);
}
```

## API

初期状態は空。区間は重みなしの半開区間です。端点の接触・包含・同一区間の重複を許します。
N はこれまでの累計挿入数で、int に収まるものとします。削除した ID は再利用しません。

| 操作 | 戻り値 | 時間 |
| --- | --- | --- |
| `insert(long long l, long long r)` | 挿入順に 0 から振った ID。l ≥ r なら invalid_argument | 償却 O(log³ N) |
| `erase(int id)` | 有効なら削除して true。不正・削除済みなら何もせず false | 償却 O(log³ N) |
| `count() const` | 現在の全区間から選べる最大個数（int） | O(1) |

空間は O(N log² N) を上限とします。永続木の確保と参照カウントがあり、定数倍は大きめです。
削除後も空の葉を残し、ある 1 回の更新で多数の再構築や解放が発生し得ます。

## 遷移と版の持ち方

[Exact dynamic interval scheduling with polylogarithmic update time](https://github.com/iwiwi/algorithm-proofs/tree/main/07-Exact-dynamic-interval-scheduling-with-polylogarithmic-update-time)
の時間方向のバッチと、削除で変化し得る終点を使う修復法を基にした C++ 実装です。
ここでは 1 件だけ選ぶ場合も遷移を明示し、挿入回数でバッチを作ります。原論文の線形空間のための
圧縮・定期回収は使っていません。原論文の形式検証の対象にこのコードは含まれません。

右端・ID 順の葉を持つ重み平衡木を作ります。各部分木は、その領域の全右端以下の入力 x に対して、
終了最早の貪欲法で選ぶ件数 c と最後の右端 F を返します。実際に保存する定義域は根で最小整数まで、
左の子は親と同じ、右の子は境界の右端までです。0 件のときは F(x) = x。
左の出力を右に渡し、件数を加えれば親の遷移になります。初手を終了最早の候補に交換しても
後続をすべて残せるため、根で得る件数は最適です。

入力を遅らせても元の先頭を捨てれば後続は残るので、件数は高々 2 種類で単調非増加です。
同じ件数の範囲で F は単調非減少です。このため (-c, F) で順序付けた永続 AVL 木で、
順方向の評価、逆引き、範囲の切り出し、連結をそれぞれ O(log N) で実行できます。

挿入順を二進カウンタと同じ規則で連続したバッチに分けます。各頂点の各版は、あるバッチまでの
全生存区間の遷移を持ちます。その頂点で当該バッチが空なら前の版をそのまま使います。
バッチを統合するときは、統合対象の葉につながる部分だけを新しい版に作り直します。

## 修復が正しい理由

直前の版から増えた区間を X とします。X を使わない範囲は前の版から借りられます。
X の区間を使う入力には必ず現バッチの印を付けます。印は余分に付いてもよく、
印付きの終点には下記の証拠があるようにします。実装ではバッチ開始 ID 以上の stamp が印です。

- この版を作ったときの X の右端と、その後この版で削除した右端を証拠の入力とします。
  それぞれから当該部分木を走査した終点を証拠の集合とします。これは解析用で、実際に列挙しません。
- 左の件数と合計件数が一定になるように入力範囲を分割します。左右の子で対応範囲に印がなければ
  X を使わないので前の版から借ります。左の印の終点は右へ渡し、右の印の終点はそのまま使います。
  右側の証拠の入力は左の全区間を飛ばすため、どちらも親の証拠 z になります。
- 単調性により z は親の両端の終点の間にあります。両端の終点が同じならその値で塗り、
  異なるなら z をまたぐ厳密な上昇で分割します。右から左の順に逆引きするので二重の二分探索は不要です。
- 削除した区間を選んだ走査は、その直後に必ず同じ時刻になります。古い最終到達時刻 y は
  右の兄弟の遷移を順に適用して求められます。古い終点が y の範囲だけ上の手順で再計算し、
  それ以外は走査が変わらず印も有効です。消えた証拠の経路も削除した右端から再開すると同じ終点を得ます。

## 償却解析

1 頂点の 1 版を固定します。正の件数が等しい隣接入力で F が厳密に増え、両終点の閉区間が
証拠を含む境界の数を Φ とします。1 証拠につき各件数で高々 2 境界なので、
初期の局所バッチサイズ k、版の生存中の局所削除数 d に対し Φ ≤ 4(k+d) です。

構築時の終点による分割はすべてこの境界を使います。削除時に失う境界は旧終点 y に接する
高々 4 個だけです。修復は旧ペアが一定の範囲内なので、終点による分割はすべて新たな境界です。
件数による分割と旧終点 y の範囲の特定は各回 O(1) 箇所。従って構築から廃棄までの分割総数は
O(k+d+1) です。各分割、範囲の借用、印の探索・付与は O(log N) 時間です。

各挿入は O(log N) 回の統合、各削除は O(log N) 版に関係し、それぞれ空間方向に O(log N) 頂点を通ります。
片方の子が全体の 3/4 を超える前に部分木を中央値で再構築します。サイズ s の再構築では
各葉を所有バッチで 1 回ずつ数え、全階層の k の和は O(s log N)。費用は O(s log² N) です。
同じ頂点の再構築までに Ω(s) 回の挿入が必要なので、各挿入に各祖先で O(log² N) を課せば足ります。
永続ノードの解放費も確保時に払えます。以上より 1 更新償却 O(log³ N) です。

各遷移の分割位置は、その領域の開始・終了時刻、それらの直前の整数、定義域の上端に限られます。
これは逆引きが既存の境界を返すか、恒等部分で終点またはその直前を返すためです。
従ってサイズ s の頂点で 1 版 O(s) 領域、全頂点・全版で O(N log² N) 領域です。
