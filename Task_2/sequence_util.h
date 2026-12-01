#ifndef SEQUENCE_UTIL_H
#define SEQUENCE_UTIL_H
#include <algorithm>
#include <array>
#include <random>
#include <vector>

template <typename T>
void shuffle_vector(std::vector<T>& vec) {
    static std::mt19937 g(std::random_device{}());
    std::shuffle(vec.begin(), vec.end(), g);
}

template <typename T>
[[nodiscard]] std::array<std::vector<T>, 2> halve_vector(std::vector<T>&& vec) {
    using difference_type = typename std::vector<T>::difference_type;
    const auto mid = vec.begin() + static_cast<difference_type>(vec.size() / 2);
    return {
        std::vector<T>(std::make_move_iterator(vec.begin()),
                       std::make_move_iterator(mid)),
        std::vector<T>(std::make_move_iterator(mid),
                       std::make_move_iterator(vec.end()))
    };
}
#endif //SEQUENCE_UTIL_H
