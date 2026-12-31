#pragma once

#include <algorithm>
#include <cstddef>
#include <mutex>
#include <utility>
#include <vector>

namespace cdm::queue {
template <typename T>
using ContainerType = std::vector<T>;

template <typename T>
class Queue {
   public:
    void enqueue(T val) {
        std::scoped_lock lock(queueMutex_);
        queue_.push_back(std::move(val));
    }

    template <typename Predicate>
    bool enqueue_if_absent(T val, Predicate predicate) {
        std::scoped_lock lock(queueMutex_);
        if (std::ranges::none_of(queue_, predicate)) {
            queue_.push_back(std::move(val));
            return true;
        }
        return false;
    }

    template <typename Predicate>
    bool upsert(T val, Predicate predicate) {
        std::scoped_lock lock(queueMutex_);
        auto entry = std::ranges::find_if(queue_, predicate);
        if (entry != queue_.end()) {
            *entry = std::move(val);
            return false;
        }

        queue_.push_back(std::move(val));
        return true;
    }

    template <typename Predicate>
    bool update(T val, Predicate predicate) {
        std::scoped_lock lock(queueMutex_);
        auto entry = std::ranges::find_if(queue_, predicate);
        if (entry != queue_.end()) {
            *entry = std::move(val);
            return true;
        }

        return false;
    }

    template <typename Predicate>
    std::size_t erase_if(Predicate predicate) {
        std::scoped_lock lock(queueMutex_);
        return std::erase_if(queue_, predicate);
    }

    /// Empties the queue and returns its contents
    /// Empty queue return an empty `ContainerType<T>`.
    [[nodiscard]] ContainerType<T> drain() {
        std::scoped_lock lock(queueMutex_);
        ContainerType<T> v;
        queue_.swap(v);
        return v;
    }

    template <typename Predicate>
    bool contains(Predicate predicate) const {
        std::scoped_lock lock(queueMutex_);
        return std::ranges::any_of(queue_, predicate);

    }

    std::size_t size() const {
        std::scoped_lock lock(queueMutex_);
        return queue_.size();
    }

   private:
    ContainerType<T> queue_;
    mutable std::mutex queueMutex_;
};
}  // namespace cdm::queue
