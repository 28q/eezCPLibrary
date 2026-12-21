#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/RangeStableSort.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/RangeStableSort.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Sort any subrange stably by signed key and fold in current sequence order.
// No coordinate registration, commutativity or idempotence is needed.
template<class Monoid>
class RangeStableSort {
public:
    using Value = typename Monoid::value_type;
    using Key = std::int64_t;
    using Item = std::pair<Key,Value>;

private:
    struct Cell {
        Value value, sum;
        int left = -1, right = -1, height = 1, count = 1;
    };
    struct Node {
        Key key;             // representative key of this prefix
        int bit, child[2];   // at bit=-1, child[0] is an equal-key AVL
        int count;
        Value sum[2];        // both key directions; neither reverses ties
    };
    struct Block { int root; bool desc; };
    using Blocks = std::map<int,Block>;

    Monoid op_;
    std::vector<Cell> cells_;
    std::vector<Node> nodes_;
    std::vector<int> free_;
    Blocks blocks_;
    int base_ = 1;
    std::vector<Value> tree_;

    Value join(const Value& a,const Value& b) const { return op_.combine(a,b); }
    void check(int l,int r) const {
        if (l < 0 || l > r || r > size()) throw std::out_of_range("interval");
    }
    void index(int i) const {
        if (i < 0 || i >= size()) throw std::out_of_range("position");
    }

    // Equal keys keep a sequence, not a single accumulated value: a
    // subsequent operation can cut through the middle of a tie.
    int height(int x) const { return x < 0 ? 0 : cells_[x].height; }
    int count(int x) const { return x < 0 ? 0 : cells_[x].count; }
    void pull(int x) {
        auto& a = cells_[x];
        a.height = 1+std::max(height(a.left),height(a.right));
        a.count = 1+count(a.left)+count(a.right);
        a.sum = a.value;
        if (a.left >= 0) a.sum = join(cells_[a.left].sum,a.sum);
        if (a.right >= 0) a.sum = join(a.sum,cells_[a.right].sum);
    }
    int right_rot(int x) {
        int y = cells_[x].left;
        cells_[x].left = cells_[y].right;
        cells_[y].right = x;
        pull(x);
        pull(y);
        return y;
    }
    int left_rot(int x) {
        int y = cells_[x].right;
        cells_[x].right = cells_[y].left;
        cells_[y].left = x;
        pull(x);
        pull(y);
        return y;
    }
    int balance(int x) {
        auto& a = cells_[x];
        if (height(a.left) > height(a.right)+1) {
            auto& b = cells_[a.left];
            if (height(b.left) < height(b.right)) a.left = left_rot(a.left);
            return right_rot(x);
        }
        if (height(a.right) > height(a.left)+1) {
            auto& b = cells_[a.right];
            if (height(b.right) < height(b.left)) a.right = right_rot(a.right);
            return left_rot(x);
        }
        pull(x);
        return x;
    }
    int glue(int x,int p,int y) {
        if (height(x) > height(y)+1) {
            cells_[x].right = glue(cells_[x].right,p,y);
            return balance(x);
        }
        if (height(y) > height(x)+1) {
            cells_[y].left = glue(x,p,cells_[y].left);
            return balance(y);
        }
        cells_[p].left = x;
        cells_[p].right = y;
        pull(p);
        return p;
    }
    std::pair<int,int> divide(int x,int k) {
        if (!k) return {-1,x};
        if (k == count(x)) return {x,-1};
        int a = cells_[x].left, b = cells_[x].right;
        if (k <= count(a)) {
            auto [l,r] = divide(a,k);
            return {l,glue(r,x,b)};
        }
        auto [l,r] = divide(b,k-count(a)-1);
        return {glue(a,x,l),r};
    }
    int concat(int a,int b) {
        auto [rest,p] = divide(a,count(a)-1);
        return glue(rest,p,b);
    }
    Value tied(int x,int l,int r) const {
        const auto& a = cells_[x];
        if (l == 0 && r == a.count) return a.sum;
        int m = count(a.left);
        if (r <= m) return tied(a.left,l,r);
        if (l > m) return tied(a.right,l-m-1,r-m-1);
        Value z = a.value;
        if (l < m) z = join(tied(a.left,l,m),z);
        if (r > m+1) z = join(z,tied(a.right,0,r-m-1));
        return z;
    }

    static std::uint64_t tag(Key k) { return std::uint64_t(k)^(std::uint64_t(1)<<63); }
    static int side(Key k,int bit) { return int((tag(k)>>bit)&1); }
    int create(Node a) {
        if (free_.empty()) {
            int id = int(nodes_.size());
            nodes_.push_back(std::move(a));
            return id;
        }
        int id = free_.back();
        free_.pop_back();
        nodes_[id] = std::move(a);
        return id;
    }
    int leaf(Key k,int x) {
        const auto& a = cells_[x];
        return create({k,-1,{x,-1},a.count,{a.sum,a.sum}});
    }
    int update(int x) {
        auto& a = nodes_[x];
        if (a.bit < 0) {
            const auto& b = cells_[a.child[0]];
            a.count = b.count;
            a.sum[0] = a.sum[1] = b.sum;
        } else {
            const auto& l = nodes_[a.child[0]];
            const auto& r = nodes_[a.child[1]];
            a.key = l.key;
            a.count = l.count+r.count;
            a.sum[0] = join(l.sum[0],r.sum[0]);
            a.sum[1] = join(r.sum[1],l.sum[1]);
        }
        return x;
    }
    // Destructive Patricia union. All equal keys of a must precede b's.
    int meld(int a,int b) {
        int i = nodes_[a].bit, j = nodes_[b].bit;
        Key x = nodes_[a].key, y = nodes_[b].key;
        int bit = int(std::bit_width(tag(x)^tag(y)))-1;
        if (bit > std::max(i,j)) {
            if (side(x,bit)) std::swap(a,b);
            auto e = op_.identity();
            return update(create({nodes_[a].key,bit,{a,b},0,{e,e}}));
        }
        if (i > j) {
            int d = side(y,i);
            nodes_[a].child[d] = meld(nodes_[a].child[d],b);
            return update(a);
        }
        if (j > i) {
            int d = side(x,j);
            nodes_[b].child[d] = meld(a,nodes_[b].child[d]);
            return update(b);
        }
        if (i < 0) {
            nodes_[a].child[0] = concat(nodes_[a].child[0],nodes_[b].child[0]);
        } else {
            for (int d = 0; d < 2; ++d)
                nodes_[a].child[d] = meld(nodes_[a].child[d],nodes_[b].child[d]);
        }
        free_.push_back(b);
        return update(a);
    }
    // Cut off exactly k elements, with 0 < k < count.
    std::pair<int,int> split(int x,int k,bool desc) {
        if (nodes_[x].bit < 0) {
            auto [l,r] = divide(nodes_[x].child[0],k);
            nodes_[x].child[0] = l;
            return {update(x),leaf(nodes_[x].key,r)};
        }
        int a = nodes_[x].child[desc], b = nodes_[x].child[!desc];
        int m = nodes_[a].count;
        if (k == m) {
            free_.push_back(x);
            return {a,b};
        }
        if (k < m) {
            auto [l,r] = split(a,k,desc);
            nodes_[x].child[desc] = r;
            return {l,update(x)};
        }
        auto [l,r] = split(b,k-m,desc);
        nodes_[x].child[!desc] = l;
        return {update(x),r};
    }

    Value slice(int x,bool desc,int l,int r) const {
        const auto& a = nodes_[x];
        if (l == 0 && r == a.count) return a.sum[desc];
        if (a.bit < 0) return tied(a.child[0],l,r);
        int i = a.child[desc], j = a.child[!desc], m = nodes_[i].count;
        if (r <= m) return slice(i,desc,l,r);
        if (l >= m) return slice(j,desc,l-m,r-m);
        return join(slice(i,desc,l,m),slice(j,desc,0,r-m));
    }

    // Only the first position of each sorted block carries its aggregate.
    void assign(int pos,const Value& z) {
        int i = pos+base_;
        tree_[i] = z;
        while ((i >>= 1)) tree_[i] = join(tree_[2*i],tree_[2*i+1]);
    }
    Value between(int l,int r) const {
        Value a = op_.identity(), b = op_.identity();
        for (l += base_, r += base_; l < r; l /= 2, r /= 2) {
            if (l&1) a = join(a,tree_[l++]);
            if (r&1) b = join(tree_[--r],b);
        }
        return join(a,b);
    }
    typename Blocks::iterator cut(int pos) {
        if (pos == size()) return blocks_.end();
        auto it = std::prev(blocks_.upper_bound(pos));
        if (it->first == pos) return it;
        auto& block = it->second;
        auto [a,b] = split(block.root,pos-it->first,block.desc);
        block.root = a;
        assign(it->first,nodes_[a].sum[block.desc]);
        assign(pos,nodes_[b].sum[block.desc]);
        return blocks_.emplace_hint(std::next(it),pos,Block{b,block.desc});
    }

public:
    explicit RangeStableSort(const std::vector<Item>& values,Monoid op): op_(std::move(op)) {
        if (values.size() > std::size_t(std::numeric_limits<int>::max()/4))
            throw std::length_error("too many items");
        int n = int(values.size());
        while (base_ < n) base_ *= 2;
        tree_.assign(2*base_,op_.identity());
        cells_.reserve(n);
        nodes_.reserve(2*n);
        for (int i = 0; i < n; ++i) {
            const auto& [key,v] = values[i];
            cells_.push_back({v,v});
            int root = leaf(key,i);
            blocks_.emplace_hint(blocks_.end(),i,Block{root,false});
            tree_[i+base_] = v;
        }
        for (int i = base_-1; i > 0; --i) tree_[i] = join(tree_[2*i],tree_[2*i+1]);
    }
    int size() const { return int(cells_.size()); }
    void set(int i,Key key,Value value) {
        index(i);
        auto it = cut(i);
        cut(i+1);
        auto& root = nodes_[it->second.root];
        root.key = key;
        auto& cell = cells_[root.child[0]];
        cell.sum = cell.value = std::move(value);
        root.sum[0] = root.sum[1] = cell.sum;
        assign(i,cell.sum);
    }
    Item get(int i) const {
        index(i);
        auto it = std::prev(blocks_.upper_bound(i));
        int k = i-it->first, x = it->second.root;
        bool d = it->second.desc;
        while (nodes_[x].bit >= 0) {
            int y = nodes_[x].child[d];
            if (k < nodes_[y].count) x = y;
            else {
                k -= nodes_[y].count;
                x = nodes_[x].child[!d];
            }
        }
        return {nodes_[x].key,tied(nodes_[x].child[0],k,k+1)};
    }
    void sort(int l,int r,bool descending = false) {
        check(l,r);
        if (r-l < 2) return;
        auto it = cut(l);
        auto end = cut(r);
        auto& a = it->second;
        for (auto p = std::next(it); p != end;) {
            a.root = meld(a.root,p->second.root);
            assign(p->first,op_.identity());
            p = blocks_.erase(p);
        }
        a.desc = descending;
        assign(l,nodes_[a.root].sum[a.desc]);
    }
    Value fold(int l,int r) const {
        check(l,r);
        if (l == r) return op_.identity();
        auto a = std::prev(blocks_.upper_bound(l));
        auto b = std::prev(blocks_.upper_bound(r-1));
        int x = a->second.root, y = b->second.root;
        const int k = l-a->first, h = r-b->first;
        if (a == b) return slice(x,a->second.desc,k,h);
        auto first = slice(x,a->second.desc,k,nodes_[x].count);
        auto last = slice(y,b->second.desc,0,h);
        return join(join(first,between(a->first+1,b->first)),last);
    }
};
} // namespace eez::fast
