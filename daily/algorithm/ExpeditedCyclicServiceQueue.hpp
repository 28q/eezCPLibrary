#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpeditedCyclicServiceQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpeditedCyclicServiceQueue.hpp.html
#include <algorithm>
#include <cstdint>
#include <list>
#include <map>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t> expedited_cyclic_service_queue(std::uint64_t population,
                                                                 std::span<const std::uint64_t> commands) {
    using U = std::uint64_t;
    std::list<U> q;
    std::map<U, std::list<U>::iterator> pos;
    for (U i = 0; i < std::min<U>(population, commands.size()); ++i)
        pos.emplace(i + 1, q.insert(q.end(), i + 1));
    std::vector<U> z;
    for (auto id : commands) {
        if (id > population || !population)
            throw std::invalid_argument("customer");
        if (!id) {
            z.push_back(q.front());
            q.splice(q.end(), q, q.begin());
        } else {
            auto it = pos.find(id);
            if (it == pos.end())
                pos.emplace(id, q.insert(q.begin(), id));
            else
                q.splice(q.begin(), q, it->second);
        }
    }
    return z;
}
} // namespace eez::daily
