---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/OfflineIntervalScheduling.hpp
    title: "\u52D5\u7684\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\
      \u3092\u30AA\u30D5\u30E9\u30A4\u30F3\u3067\u89E3\u304F (OfflineIntervalScheduling)"
  - icon: ':warning:'
    path: fast/data-structure/OnlineIntervalScheduling.hpp
    title: "\u52D5\u7684\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\
      \u306E\u6700\u5927\u4EF6\u6570\u3092\u30AA\u30F3\u30E9\u30A4\u30F3\u3067\u7DAD\
      \u6301\u3059\u308B (OnlineIntervalScheduling)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ namespace eez::fast\n#line 2 \"fast/data-structure/OfflineIntervalScheduling.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineIntervalScheduling.hpp.html\n\
    #line 5 \"fast/data-structure/OfflineIntervalScheduling.hpp\"\n#include <numeric>\n\
    #line 9 \"fast/data-structure/OfflineIntervalScheduling.hpp\"\n\nnamespace eez::fast\
    \ {\n\n// Record edits in chronological order, then solve all snapshots together.\n\
    // O(Q log^2 Q) total time, O(Q) space. No endpoint compression by the caller.\n\
    class OfflineIntervalScheduling {\n    struct Job { long long l, r; int first,\
    \ past; };\n    std::vector<Job> jobs;\n    int edits = 0;\n    static constexpr\
    \ int live = std::numeric_limits<int>::max();\n\n    // Implicit splay storing\
    \ the projection of the parent's candidate list.\n    // A zero sum is also a\
    \ lazy clear. All nodes die with this one projection.\n    struct Bits {\n   \
    \     struct Node {\n            int child[2]{}, parent = 0, size = 0, sum = 0,\
    \ bit = 0;\n        };\n        std::vector<Node> t;\n        int root = 0;\n\
    \        explicit Bits(std::size_t n) {\n            t.reserve(n + 2);\n     \
    \       t.emplace_back();\n            append(1);\n        }\n        int size()\
    \ const { return t[root].size; }\n        int ones() const { return t[root].sum;\
    \ }\n        void pull(int x) {\n            auto& a = t[x];\n            a.size\
    \ = 1 + t[a.child[0]].size + t[a.child[1]].size;\n            a.sum = a.bit +\
    \ t[a.child[0]].sum + t[a.child[1]].sum;\n        }\n        void clear(int x)\
    \ { t[x].bit = t[x].sum = 0; }\n        void push(int x) {\n            if (!t[x].sum)\
    \ {\n                clear(t[x].child[0]);\n                clear(t[x].child[1]);\n\
    \            }\n        }\n        void attach(int x, int d, int y) {\n      \
    \      t[x].child[d] = y;\n            if (y) t[y].parent = x;\n        }\n  \
    \      void rotate(int x) {\n            int p = t[x].parent, g = t[p].parent;\n\
    \            int d = t[p].child[1] == x;\n            if (g) attach(g, t[g].child[1]\
    \ == p, x);\n            else t[x].parent = 0;\n            attach(p, d, t[x].child[!d]);\n\
    \            attach(x, !d, p);\n            pull(p);\n            pull(x);\n \
    \       }\n        // Splay the k-th element (one-based). All spine tags are pushed\n\
    \        // on descent, before any rotation can change a subtree.\n        void\
    \ select(int k) {\n            int x = root;\n            for (;;) {\n       \
    \         push(x);\n                int r = t[t[x].child[0]].size + 1;\n     \
    \           if (k == r) break;\n                x = t[x].child[k > r];\n     \
    \           if (k > r) k -= r;\n            }\n            while (int p = t[x].parent)\
    \ {\n                int g = t[p].parent;\n                if (g) rotate((t[p].child[1]\
    \ == x) == (t[g].child[1] == p) ? p : x);\n                rotate(x);\n      \
    \      }\n            root = x;\n        }\n        void append(int bit) {\n \
    \           int x = int(t.size());\n            t.emplace_back();\n          \
    \  t[x].bit = bit;\n            attach(x, 0, root);\n            pull(x);\n  \
    \          root = x;\n        }\n        // Project a prefix. If the parent keeps\
    \ its slots we may only\n        // clear them; a parent merge actually removes\
    \ them from the list.\n        int prefix(int p, bool drop, bool zero) {\n   \
    \         if (!p) return 0;\n            select(p);\n            auto& a = t[root];\n\
    \            int v = a.bit + t[a.child[0]].sum;\n            if (drop) {\n   \
    \             root = a.child[1];\n                t[root].parent = 0;\n      \
    \      } else if (zero) {\n                clear(a.child[0]);\n              \
    \  a.bit = 0;\n                pull(root);\n            }\n            return\
    \ v;\n        }\n        int shift(int k) {\n            int b = k % size(), v\
    \ = k / size() * ones();\n            if (!b) return v;\n            select(b);\n\
    \            int x = root;\n            root = t[x].child[1];\n            t[root].parent\
    \ = 0;\n            t[x].child[1] = 0;\n            pull(x);\n            v +=\
    \ t[x].sum;\n            select(size());\n            attach(root, 1, x);\n  \
    \          pull(root);\n            return v;\n        }\n    };\n    static constexpr\
    \ int merge = -1, rotate = -2;\n    struct Op { int id, p; }; // job id if undecided,\
    \ otherwise merge/rotate\n    using Program = std::vector<Op>;\n\n    Program\
    \ project(const Program& parent, int l, int r) const {\n        Bits bits(parent.size());\n\
    \        Program out;\n        auto spin = [&](int k) {\n            if (!k) return;\n\
    \            if (!out.empty() && out.back().id == rotate) out.back().p += k;\n\
    \            else out.push_back({rotate, k});\n        };\n        for (auto [id,\
    \ p] : parent) {\n            if (id == rotate) {\n                spin(bits.shift(p));\n\
    \                continue;\n            }\n            if (id >= 0) {\n      \
    \          const auto& j = jobs[id];\n                if (j.past <= l || r <=\
    \ j.first) {\n                    bits.append(0);\n                    continue;\n\
    \                }\n                if (l < j.first || j.past < r) {\n       \
    \             out.push_back({id, bits.prefix(p, false, false)});\n           \
    \         bits.append(1);\n                    continue;\n                }\n\
    \            }\n            int v = bits.prefix(p, id == merge, true);\n     \
    \       bits.append(v > 0);\n            if (v == 1) spin(1);\n            if\
    \ (v > 1) out.push_back({merge, v});\n        }\n        return out;\n    }\n\
    \    void divide(int l, int r, const Program& parent, std::vector<int>& ans) const\
    \ {\n        auto ops = project(parent, l, r);\n        if (l + 1 == r) {\n  \
    \          ans[l] = ops.empty() ? 0 : ops.front().p;\n            return;\n  \
    \      }\n        int m = l + (r - l) / 2;\n        divide(l, m, ops, ans);\n\
    \        divide(m, r, ops, ans);\n    }\n\npublic:\n    int insert(long long l,\
    \ long long r) {\n        if (l >= r) throw std::invalid_argument(\"expected l\
    \ < r\");\n        jobs.push_back({l, r, edits, live});\n        ++edits;\n  \
    \      return int(jobs.size()) - 1;\n    }\n    bool erase(int id) {\n       \
    \ if (id < 0 || id >= int(jobs.size()) || jobs[id].past != live) return false;\n\
    \        jobs[id].past = edits++;\n        return true;\n    }\n    std::vector<int>\
    \ solve() const {\n        if (!edits) return {};\n        std::vector<int> order(jobs.size());\n\
    \        std::iota(order.begin(), order.end(), 0);\n        std::sort(order.begin(),\
    \ order.end(), [&](int a, int b) {\n            return jobs[a].r == jobs[b].r\
    \ ? a < b : jobs[a].r < jobs[b].r;\n        });\n        std::vector<long long>\
    \ ends;\n        Program all;\n        for (int i : order) {\n            int\
    \ p = 1 + int(std::upper_bound(ends.begin(), ends.end(), jobs[i].l) - ends.begin());\n\
    \            all.push_back({i, p});\n            ends.push_back(jobs[i].r);\n\
    \        }\n        std::vector<int> ans(edits);\n        divide(0, edits, all,\
    \ ans);\n        return ans;\n    }\n};\n\n} // namespace eez::fast\n#line 4 \"\
    tests/interval_scheduling.cpp\"\n#include <climits>\n#include <iostream>\n#include\
    \ <random>\n#include <set>\n\nusing eez::fast::OfflineIntervalScheduling;\nusing\
    \ eez::fast::OnlineIntervalScheduling;\nusing ll = long long;\nstruct Test {\n\
    \    OnlineIntervalScheduling online;\n    OfflineIntervalScheduling offline;\n\
    \    std::set<std::pair<ll, int>> order;\n    std::vector<std::pair<ll, ll>> jobs;\n\
    \    std::vector<int> expected;\n    void check() {\n        ll x = LLONG_MIN;\n\
    \        int n = 0;\n        for (auto [r, i] : order) {\n            if (x <=\
    \ jobs[i].first) {\n                x = r;\n                ++n;\n           \
    \ }\n        }\n        assert(online.count() == n);\n        expected.push_back(n);\n\
    \    }\n    int add(ll l, ll r) {\n        int i = online.insert(l, r);\n    \
    \    assert(i == int(jobs.size()) && offline.insert(l, r) == i);\n        jobs.emplace_back(l,\
    \ r);\n        order.emplace(r, i);\n        check();\n        return i;\n   \
    \ }\n    void del(int id) {\n        assert(online.erase(id) && offline.erase(id));\n\
    \        order.erase({jobs[id].second, id});\n        check();\n    }\n    void\
    \ verify() const { assert(offline.solve() == expected); }\n};\nint main() {\n\
    \    Test sample;\n    sample.verify();\n    assert(!sample.online.count() &&\
    \ !sample.online.erase(-1) && !sample.offline.erase(0));\n    sample.add(2,4);\
    \ sample.add(3,5); sample.add(4,6); sample.add(5,7);\n    sample.add(0,2); sample.add(1,3);\n\
    \    sample.del(4); sample.del(5);\n    sample.verify();\n    assert((sample.expected\
    \ == std::vector<int>{1,1,2,2,3,3,3,2}));\n    assert(!sample.online.erase(5)\
    \ && !sample.offline.erase(5));\n    sample.add(LLONG_MIN, LLONG_MIN+1);\n   \
    \ sample.add(LLONG_MAX-1, LLONG_MAX);\n    sample.add(LLONG_MIN, LLONG_MAX);\n\
    \    sample.add(LLONG_MIN, LLONG_MAX);\n    sample.del(8);\n    sample.verify();\n\
    \    for (int i = 0; i < 2; ++i) {\n        try {\n            if (i) sample.offline.insert(1,0);\n\
    \            else sample.online.insert(2,2);\n            assert(false);\n   \
    \     } catch (const std::invalid_argument&) {}\n    }\n    // A single short\
    \ interval can repeatedly hide an entire skyline.\n    Test layers;\n    for (int\
    \ i = 0; i < 1024; ++i) layers.add(i, 2048+i);\n    for (int i = 0; i < 512; ++i)\
    \ layers.del(layers.add(1200,1201));\n    for (int i = 1023; i >= 0; --i) layers.del(i);\n\
    \    layers.verify();\n    // Many distinct possible terminals, and deletions\
    \ from old batches.\n    Test lanes;\n    for (int i = 2047; i >= 0; --i) lanes.add(i,\
    \ i+63);\n    for (int i = 0; i < 2048; ++i) lanes.del((i * 137) % 2048);\n  \
    \  lanes.verify();\n    std::mt19937 gen(712919);\n    for (int test = 0; test\
    \ < 360; ++test) {\n        Test t;\n        std::vector<int> ids;\n        for\
    \ (int step = 0; step < 280; ++step) {\n            if (ids.empty() || gen() %\
    \ 100 < 40u + test % 54) {\n                ll l = int(gen() % 160) - 80;\n  \
    \              ll r = l + 1 + gen() % (test%2 ? 67 : 5);\n                if (gen()%19\
    \ == 0) l = LLONG_MIN;\n                if (gen()%19 == 0) r = LLONG_MAX;\n  \
    \              ids.push_back(t.add(l, r));\n            } else {\n           \
    \     int pos = int(gen() % ids.size());\n                t.del(ids[pos]);\n \
    \               ids[pos] = ids.back();\n                ids.pop_back();\n    \
    \        }\n        }\n        t.verify();\n    }\n    std::cout << \"Interval\
    \ scheduling OK\\n\";\n}\n"
  code: "#include \"../fast/data-structure/OnlineIntervalScheduling.hpp\"\n#include\
    \ \"../fast/data-structure/OfflineIntervalScheduling.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <iostream>\n#include <random>\n#include <set>\n\n\
    using eez::fast::OfflineIntervalScheduling;\nusing eez::fast::OnlineIntervalScheduling;\n\
    using ll = long long;\nstruct Test {\n    OnlineIntervalScheduling online;\n \
    \   OfflineIntervalScheduling offline;\n    std::set<std::pair<ll, int>> order;\n\
    \    std::vector<std::pair<ll, ll>> jobs;\n    std::vector<int> expected;\n  \
    \  void check() {\n        ll x = LLONG_MIN;\n        int n = 0;\n        for\
    \ (auto [r, i] : order) {\n            if (x <= jobs[i].first) {\n           \
    \     x = r;\n                ++n;\n            }\n        }\n        assert(online.count()\
    \ == n);\n        expected.push_back(n);\n    }\n    int add(ll l, ll r) {\n \
    \       int i = online.insert(l, r);\n        assert(i == int(jobs.size()) &&\
    \ offline.insert(l, r) == i);\n        jobs.emplace_back(l, r);\n        order.emplace(r,\
    \ i);\n        check();\n        return i;\n    }\n    void del(int id) {\n  \
    \      assert(online.erase(id) && offline.erase(id));\n        order.erase({jobs[id].second,\
    \ id});\n        check();\n    }\n    void verify() const { assert(offline.solve()\
    \ == expected); }\n};\nint main() {\n    Test sample;\n    sample.verify();\n\
    \    assert(!sample.online.count() && !sample.online.erase(-1) && !sample.offline.erase(0));\n\
    \    sample.add(2,4); sample.add(3,5); sample.add(4,6); sample.add(5,7);\n   \
    \ sample.add(0,2); sample.add(1,3);\n    sample.del(4); sample.del(5);\n    sample.verify();\n\
    \    assert((sample.expected == std::vector<int>{1,1,2,2,3,3,3,2}));\n    assert(!sample.online.erase(5)\
    \ && !sample.offline.erase(5));\n    sample.add(LLONG_MIN, LLONG_MIN+1);\n   \
    \ sample.add(LLONG_MAX-1, LLONG_MAX);\n    sample.add(LLONG_MIN, LLONG_MAX);\n\
    \    sample.add(LLONG_MIN, LLONG_MAX);\n    sample.del(8);\n    sample.verify();\n\
    \    for (int i = 0; i < 2; ++i) {\n        try {\n            if (i) sample.offline.insert(1,0);\n\
    \            else sample.online.insert(2,2);\n            assert(false);\n   \
    \     } catch (const std::invalid_argument&) {}\n    }\n    // A single short\
    \ interval can repeatedly hide an entire skyline.\n    Test layers;\n    for (int\
    \ i = 0; i < 1024; ++i) layers.add(i, 2048+i);\n    for (int i = 0; i < 512; ++i)\
    \ layers.del(layers.add(1200,1201));\n    for (int i = 1023; i >= 0; --i) layers.del(i);\n\
    \    layers.verify();\n    // Many distinct possible terminals, and deletions\
    \ from old batches.\n    Test lanes;\n    for (int i = 2047; i >= 0; --i) lanes.add(i,\
    \ i+63);\n    for (int i = 0; i < 2048; ++i) lanes.del((i * 137) % 2048);\n  \
    \  lanes.verify();\n    std::mt19937 gen(712919);\n    for (int test = 0; test\
    \ < 360; ++test) {\n        Test t;\n        std::vector<int> ids;\n        for\
    \ (int step = 0; step < 280; ++step) {\n            if (ids.empty() || gen() %\
    \ 100 < 40u + test % 54) {\n                ll l = int(gen() % 160) - 80;\n  \
    \              ll r = l + 1 + gen() % (test%2 ? 67 : 5);\n                if (gen()%19\
    \ == 0) l = LLONG_MIN;\n                if (gen()%19 == 0) r = LLONG_MAX;\n  \
    \              ids.push_back(t.add(l, r));\n            } else {\n           \
    \     int pos = int(gen() % ids.size());\n                t.del(ids[pos]);\n \
    \               ids[pos] = ids.back();\n                ids.pop_back();\n    \
    \        }\n        }\n        t.verify();\n    }\n    std::cout << \"Interval\
    \ scheduling OK\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/OnlineIntervalScheduling.hpp
  - fast/data-structure/OfflineIntervalScheduling.hpp
  isVerificationFile: false
  path: tests/interval_scheduling.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/interval_scheduling.cpp
layout: document
redirect_from:
- /library/tests/interval_scheduling.cpp
- /library/tests/interval_scheduling.cpp.html
title: tests/interval_scheduling.cpp
---
