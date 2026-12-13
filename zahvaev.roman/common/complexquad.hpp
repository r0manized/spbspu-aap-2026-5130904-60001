#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include "shape.hpp"

namespace zakhvaev {
  class Complexquad: public Shape {
  public:
    Complexquad(const point_t& point1, const point_t& point2, const point_t& point3, const point_t& point4);
    Complexquad* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t point1_;
    point_t point2_;
    point_t point3_;
    point_t point4_;
  };
}

#endif
