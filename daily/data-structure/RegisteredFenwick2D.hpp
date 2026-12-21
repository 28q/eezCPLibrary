#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RegisteredFenwick2D.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html

#include <algorithm>
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

// T is an additive abelian group with identity T{}.
template<class T>
class RegisteredFenwick2D {
public:
    using Coord = long long;
    using Point = std::pair<Coord,Coord>;

private:
    struct Node {
        std::vector<Coord> ys;
        std::vector<T> tree;
    };
    std::vector<Point> points;
    std::vector<Coord> xs;
    std::vector<Node> nodes;

    static std::size_t lowbit(std::size_t i) { return i & (0-i); }

public:
    explicit RegisteredFenwick2D(std::span<const Point> registered) {
        points.assign(registered.begin(),registered.end());
        std::sort(points.begin(),points.end());
        points.erase(std::unique(points.begin(),points.end()),points.end());
        // Release input-duplicate capacity before keeping this table.
        std::vector<Point>(points).swap(points);
        for (auto [x,y] : points)
            if (xs.empty() || xs.back()!=x) xs.push_back(x);
        nodes.resize(xs.size()+1);
        auto by_y = points;
        std::sort(by_y.begin(),by_y.end(),[](Point a,Point b) {
            return a.second<b.second;
        });
        for (auto [x,y] : by_y) {
            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;
            for (; i<nodes.size(); i+=lowbit(i)) {
                auto& ys=nodes[i].ys;
                if (ys.empty() || ys.back()!=y) ys.push_back(y);
            }
        }
        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);
    }

    // Returns false without changing anything if this exact pair is absent.
    bool add(Coord x,Coord y,const T& delta) {
        if (!std::binary_search(points.begin(),points.end(),Point{x,y})) return false;
        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;
        for (; i<nodes.size(); i+=lowbit(i)) {
            auto& [ys,bit]=nodes[i];
            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;
            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;
        }
        return true;
    }

    // Coordinates strictly below x and strictly below y.
    T prefix(Coord x,Coord y) const {
        T sum{};
        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());
        for (; i; i-=lowbit(i)) {
            const auto& [ys,bit]=nodes[i];
            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());
            for (; j; j-=lowbit(j)) sum=sum+bit[j];
        }
        return sum;
    }

    T rectangle(Coord l,Coord r,Coord d,Coord u) const {
        if (l>=r || d>=u) return T{};
        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));
    }
};

} // namespace eez::daily
