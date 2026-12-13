#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace zakhvaev {
  class Shape {
  public:
    virtual Shape* clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& point) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double factor) = 0;
    virtual ~Shape() = default;
  };
}

#endif
