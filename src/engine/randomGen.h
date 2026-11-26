#ifndef GAME_RANDOMGEN_H
#define GAME_RANDOMGEN_H

#include <cstddef>

namespace RandomGen {
    void init();
    int random(int min, int max);
    double randomNormalized();
    float randomFloat(float min, float max);
    inline bool randomBool() {
        return random(0, 1) == 1;
    }

    std::size_t randomSizet(std::size_t min, std::size_t max);

    // Throws std::out_of_range if list is empty.
    template<typename Indexable>
    [[nodiscard]] typename Indexable::value_type pick(const Indexable& list) {
        return list.at(randomSizet(0, list.size() - 1)); // randomSizet is inclusive
    }
}


#endif //GAME_RANDOMGEN_H