#include "complexquad.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
  constexpr double epsilon = 1e-10;
  constexpr double half = 0.5;

  zakhvaev::point_t getIntersection(const zakhvaev::point_t& point1, const zakhvaev::point_t& point2,
      const zakhvaev::point_t& point3, const zakhvaev::point_t& point4)
  {
    const double first = (point1.x - point2.x) * (point3.y - point4.y);
    const double second = (point1.y - point2.y) * (point3.x - point4.x);
    const double denominator = first - second;
    if (std::abs(denominator) < epsilon) {
      throw std::invalid_argument("Complexquad has no unique intersection");
    }

    const double determinant1 = point1.x * point2.y - point1.y * point2.x;
    const double determinant2 = point3.x * point4.y - point3.y * point4.x;
    const double numerator_x = determinant1 * (point3.x - point4.x) - (point1.x - point2.x) * determinant2;
    const double numerator_y = determinant1 * (point3.y - point4.y) - (point1.y - point2.y) * determinant2;
    const double intersection_x = numerator_x / denominator;
    const double intersection_y = numerator_y / denominator;
    const zakhvaev::point_t intersection = {intersection_x, intersection_y};

    if (intersection.x < std::min(point1.x, point2.x) - epsilon
        || intersection.x > std::max(point1.x, point2.x) + epsilon
        || intersection.y < std::min(point1.y, point2.y) - epsilon
        || intersection.y > std::max(point1.y, point2.y) + epsilon
        || intersection.x < std::min(point3.x, point4.x) - epsilon
        || intersection.x > std::max(point3.x, point4.x) + epsilon
        || intersection.y < std::min(point3.y, point4.y) - epsilon
        || intersection.y > std::max(point3.y, point4.y) + epsilon) {
      throw std::invalid_argument("Complexquad sides do not intersect");
    }

    return intersection;
  }

  zakhvaev::point_t getCenter(const zakhvaev::point_t& point1, const zakhvaev::point_t& point2,
      const zakhvaev::point_t& point3, const zakhvaev::point_t& point4)
  {
    return getIntersection(point2, point3, point4, point1);
  }

  double getTriangleArea(const zakhvaev::point_t& a, const zakhvaev::point_t& b, const zakhvaev::point_t& c)
  {
    const double first = (a.x - c.x) * (b.y - c.y);
    const double second = (b.x - c.x) * (a.y - c.y);
    const double determinant = first - second;
    return std::abs(determinant) * half;
  }

  zakhvaev::point_t scalePoint(const zakhvaev::point_t& point, const zakhvaev::point_t& center, double factor)
  {
    const double x = center.x + (point.x - center.x) * factor;
    const double y = center.y + (point.y - center.y) * factor;
    const zakhvaev::point_t scaled_point = {x, y};
    if (!std::isfinite(scaled_point.x) || !std::isfinite(scaled_point.y)) {
      throw std::overflow_error("Scaled Complexquad coordinates are out of range");
    }
    return scaled_point;
  }
}

zakhvaev::Complexquad::Complexquad(const zakhvaev::point_t& point1, const zakhvaev::point_t& point2,
    const zakhvaev::point_t& point3, const zakhvaev::point_t& point4):
  point1_(point1),
  point2_(point2),
  point3_(point3),
  point4_(point4)
{
  const bool first_valid = std::isfinite(point1.x) && std::isfinite(point1.y);
  const bool second_valid = std::isfinite(point2.x) && std::isfinite(point2.y);
  const bool third_valid = std::isfinite(point3.x) && std::isfinite(point3.y);
  const bool fourth_valid = std::isfinite(point4.x) && std::isfinite(point4.y);
  if (!first_valid || !second_valid || !third_valid || !fourth_valid) {
    throw std::invalid_argument("Complexquad coordinates must be finite");
  }
  getCenter(point1_, point2_, point3_, point4_);
}

double zakhvaev::Complexquad::getArea() const
{
  const zakhvaev::point_t center = getCenter(point1_, point2_, point3_, point4_);
  const double first_area = getTriangleArea(point1_, point2_, center);
  const double second_area = getTriangleArea(point3_, point4_, center);
  return first_area + second_area;
}

zakhvaev::Complexquad* zakhvaev::Complexquad::clone() const
{
  return new Complexquad(*this);
}

zakhvaev::rectangle_t zakhvaev::Complexquad::getFrameRect() const
{
  const double min_x = std::min({point1_.x, point2_.x, point3_.x, point4_.x});
  const double max_x = std::max({point1_.x, point2_.x, point3_.x, point4_.x});
  const double min_y = std::min({point1_.y, point2_.y, point3_.y, point4_.y});
  const double max_y = std::max({point1_.y, point2_.y, point3_.y, point4_.y});
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
}

void zakhvaev::Complexquad::move(const zakhvaev::point_t& point)
{
  const zakhvaev::point_t center = getCenter(point1_, point2_, point3_, point4_);
  move(point.x - center.x, point.y - center.y);
}

void zakhvaev::Complexquad::move(double dx, double dy)
{
  point1_.x += dx;
  point1_.y += dy;
  point2_.x += dx;
  point2_.y += dy;
  point3_.x += dx;
  point3_.y += dy;
  point4_.x += dx;
  point4_.y += dy;
}

void zakhvaev::Complexquad::scale(double factor)
{
  if (!std::isfinite(factor) || !(factor > 0.0)) {
    throw std::invalid_argument("Scale factor must be positive and finite");
  }

  const zakhvaev::point_t center = getCenter(point1_, point2_, point3_, point4_);
  const zakhvaev::point_t scaled_point1 = scalePoint(point1_, center, factor);
  const zakhvaev::point_t scaled_point2 = scalePoint(point2_, center, factor);
  const zakhvaev::point_t scaled_point3 = scalePoint(point3_, center, factor);
  const zakhvaev::point_t scaled_point4 = scalePoint(point4_, center, factor);

  point1_ = scaled_point1;
  point2_ = scaled_point2;
  point3_ = scaled_point3;
  point4_ = scaled_point4;
}
