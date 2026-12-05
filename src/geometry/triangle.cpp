#include "geometry/triangle.h"

Triangle::Triangle(
    const Vector& first,
    const Vector& second,
    const Vector& third,
    const Material& material)
    : _first(first),
      _second(second),
      _third(third),
      _material(material)
{
}

std::optional<Hit> Triangle::hit(const Ray& ray) const
{
    const Vector edge1 = _second - _first;
    const Vector edge2 = _third - _first;
    const Vector p = ray.direction().cross(edge2);
    const double determinant = edge1.dot(p);
    if (determinant == 0.0)
    {
        return std::nullopt;
    }

    const double inverseDeterminant = 1.0 / determinant;
    const Vector fromFirst = ray.origin() - _first;
    const double u = fromFirst.dot(p) * inverseDeterminant;
    if (u < 0.0 || u > 1.0)
    {
        return std::nullopt;
    }

    const Vector q = fromFirst.cross(edge1);
    const double v = ray.direction().dot(q) * inverseDeterminant;
    if (v < 0.0 || u + v > 1.0)
    {
        return std::nullopt;
    }

    const double t = edge2.dot(q) * inverseDeterminant;
    if (t <= 0.0)
    {
        return std::nullopt;
    }

    const Vector normal = edge1.cross(edge2).normalised();
    return Hit{t, ray.at(t), normal, _material};
}
