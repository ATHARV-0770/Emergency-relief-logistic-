#ifndef ERLHUB_PRIORITY_DISPATCH_QUEUE_H
#define ERLHUB_PRIORITY_DISPATCH_QUEUE_H

#include <algorithm>
#include <cstddef>
#include <vector>

#include "Exceptions.h"

namespace ReliefOps {
namespace Logistics {

/*
 * [UNIT IV: Class Template]
 *
 * A generic priority queue.
 *   T       = the type of item stored
 *   Compare = a functor; compare(a, b) returns true when "a" must be
 *             served before "b".
 *
 * Template code must be in the header, because the compiler creates the real
 * class only when it sees which types are used.
 */
template <typename T, typename Compare>
class PriorityDispatchQueue {
public:
    explicit PriorityDispatchQueue(Compare compare = Compare()) : items_(), compare_(compare) {}

    void push(const T& item) {
        items_.push_back(item);                              // [UNIT IV: std::vector]
        std::sort(items_.begin(), items_.end(), compare_);   // [UNIT IV: std::sort + Functor]
    }

    // Removes and returns the most urgent item.
    T pop() {
        if (items_.empty()) {
            throw ReliefException("pop() called on an empty dispatch queue");
        }
        T front = items_.front();
        items_.erase(items_.begin());
        return front;
    }

    // Looks at the most urgent item without removing it.
    const T& peek() const {
        if (items_.empty()) {
            throw ReliefException("peek() called on an empty dispatch queue");
        }
        return items_.front();
    }

    bool empty() const {
        return items_.empty();
    }

    std::size_t size() const {
        return items_.size();
    }

    // All waiting items, most urgent first.
    const std::vector<T>& items() const {
        return items_;
    }

private:
    std::vector<T> items_;
    Compare compare_;
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_PRIORITY_DISPATCH_QUEUE_H
