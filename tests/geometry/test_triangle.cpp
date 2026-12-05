#include "geometry/triangle.h"
#include "test_helpers.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

TEST_CASE("Triangle hit returns the intersection and material")
{
    const Triangle triangle(
        Vector(0, 0, 5), Vector(4, 0, 5), Vector(0, 4, 5),
        Material(Colour(0, 0, 1)));
    const Ray ray(Vector(1, 1, 0), Vector(0, 0, 1));

    const std::optional<Hit> hit = triangle.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, Catch::Matchers::WithinAbs(5, tolerance));
    requireVectorsEqual(hit->point, Vector(1, 1, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, 1));
    requireColoursEqual(hit->material.colour(), Colour(0, 0, 1));
}

TEST_CASE("Triangle includes an intersection on an edge")
{
    const Triangle triangle(
        Vector(0, 0, 5), Vector(4, 0, 5), Vector(0, 4, 5),
        Material(Colour(0, 0, 1)));
    const Ray ray(Vector(2, 0, 0), Vector(0, 0, 1));

    REQUIRE(triangle.hit(ray).has_value());
}

TEST_CASE("Triangle misses an intersection outside its corners")
{
    const Triangle triangle(
        Vector(0, 0, 5), Vector(4, 0, 5), Vector(0, 4, 5),
        Material(Colour(0, 0, 1)));
    const Ray ray(Vector(3, 3, 0), Vector(0, 0, 1));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("Triangle misses a parallel ray")
{
    const Triangle triangle(
        Vector(0, 0, 5), Vector(4, 0, 5), Vector(0, 4, 5),
        Material(Colour(0, 0, 1)));
    const Ray ray(Vector(1, 1, 0), Vector(1, 0, 0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("Triangle misses an intersection behind the ray origin")
{
    const Triangle triangle(
        Vector(0, 0, 5), Vector(4, 0, 5), Vector(0, 4, 5),
        Material(Colour(0, 0, 1)));
    const Ray ray(Vector(1, 1, 6), Vector(0, 0, 1));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}
