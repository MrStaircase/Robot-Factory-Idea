#pragma once

#include <unordered_map>
#include <vector>
#include <functional>
#include <queue>
#include "grid.hpp"
#include "vector.hpp"


class Pathfinder{
private:

public:
    std::unordered_map<Vector2I, float> _weights;
    Grid2 _grid;
    struct vector_priority{
        Vector2I vector;
        float priority;

        bool operator<(const vector_priority&) const ;
        bool operator>(const vector_priority&) const ;
    };

    using WeightMap = std::unordered_map<Vector2I, float>;

    inline static float constexpr UNPASSABLE = -1;

    std::vector<Vector2I> reconstruct_path(
        const std::unordered_map<Vector2I, Vector2I>&,
        Vector2I
    ) const noexcept;

    std::vector<Vector2I> a_star(
        const Vector2I&,
        const Vector2I&,
        const std::function<std::vector<Vector2I>(const Vector2I&)>&,
        const std::function<float(const Vector2I&, const Vector2I&)>&
    ) const ;

    std::vector<Vector2I> a_star_cardinal(
        const Vector2I&,
        const Vector2I&
    ) const ;

    std::vector<Vector2I> a_star_diagonal(
        const Vector2I&,
        const Vector2I&
    ) const ;

    std::vector<Vector2I> dijkstra_cardinal(
        const Vector2I&,
        const Vector2I&
    ) const ;

    std::vector<Vector2I> dijkstra_diagonal(
        const Vector2I&,
        const Vector2I&
    ) const ;
};