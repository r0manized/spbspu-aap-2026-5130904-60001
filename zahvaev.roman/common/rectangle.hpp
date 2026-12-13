#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace zakhvaev {
  class Rectangle: public Shape {
  public:
    Rectangle(double width, double height, point_t pos);
    Rectangle* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    rectangle_t rect_;
  };
}

#endif
