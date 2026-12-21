#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineDominance3D.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineDominance3D.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace eez::daily {
struct Point3D { std::int64_t x, y, z; };
struct WeightedPoint3D { Point3D point; long long weight; };

// For each q return sum of all point weights with p.x <= q.x, p.y <= q.y, p.z <= q.z.
inline std::vector<long long> offline_dominance_3d(const std::vector<WeightedPoint3D>& points,
                                                  const std::vector<Point3D>& queries) {
    struct Event { std::int64_t x, y; std::size_t z, id; long long weight; };
    std::vector<std::int64_t> zs;
    zs.reserve(points.size());
    for (const auto& p : points) zs.push_back(p.point.z);
    std::sort(zs.begin(), zs.end());
    zs.erase(std::unique(zs.begin(), zs.end()), zs.end());
    std::vector<Event> a;
    a.reserve(points.size() + queries.size());
    const auto point_id = queries.size();
    for (const auto& p : points) {
        const auto [x,y,z] = p.point;
        auto rank = std::lower_bound(zs.begin(), zs.end(), z) - zs.begin();
        a.push_back({x,y,static_cast<std::size_t>(rank)+1,point_id,p.weight});
    }
    for (std::size_t id = 0; id < queries.size(); ++id) {
        const auto [x,y,z] = queries[id];
        auto rank = std::upper_bound(zs.begin(), zs.end(), z) - zs.begin();
        a.push_back({x,y,static_cast<std::size_t>(rank),id,0});
    }
    std::sort(a.begin(), a.end(), [&](const Event& a, const Event& b) {
        return a.x != b.x ? a.x < b.x : a.id == point_id && b.id != point_id;
    });
    std::vector<Event> temp(a.size());
    std::vector<long long> ans(queries.size()), bit(zs.size()+1);
    const auto update = [&](std::size_t z, long long weight, bool remove) {
        for (; z < bit.size(); z += z & -z) {
            if (remove) bit[z] -= weight;
            else bit[z] += weight;
        }
    };
    const auto visit = [&](auto&& self, std::size_t l, std::size_t r) -> void {
        if (r - l < 2) return;
        const auto m = l + (r-l) / 2;
        self(self,l,m);
        self(self,m,r);
        auto i=l;
        for (auto j=m;j<r;++j) if (a[j].id != point_id) {
            while (i<m && a[i].y<=a[j].y) {
                if (a[i].id==point_id) update(a[i].z,a[i].weight,false);
                ++i;
            }
            long long s=0;
            for (auto z=a[j].z;z;z-=z&-z) s+=bit[z];
            ans[a[j].id]+=s;
        }
        for (auto k=l;k<i;++k)
            if (a[k].id==point_id) update(a[k].z,a[k].weight,true);
        std::merge(a.begin()+l,a.begin()+m,a.begin()+m,a.begin()+r,temp.begin()+l,
                   [](const Event& a,const Event& b) { return a.y<b.y; });
        std::copy(temp.begin()+l,temp.begin()+r,a.begin()+l);
    };
    visit(visit,0,a.size());
    return ans;
}
} // namespace eez::daily
