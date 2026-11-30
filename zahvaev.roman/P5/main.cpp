#include "complexquad.hpp"
#include "rectangle.hpp"

#include <cerrno>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
  constexpr double half = 0.5;
  constexpr std::size_t shape_count = 4;

  void deleteShapes(zakhvaev::Shape** shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }

  void printFrameRect(const zakhvaev::rectangle_t& rect)
  {
    std::cout << "width: " << rect.width << ", height: " << rect.height << ", center: (" << rect.pos.x << ", "
              << rect.pos.y << ")\n";
  }

  void printShapesInfo(zakhvaev::Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << "Shape " << (i + 1) << ":\n";
      std::cout << "Area: " << shapes[i]->getArea() << '\n';
      std::cout << "Frame rectangle: ";
      printFrameRect(shapes[i]->getFrameRect());
      total_area += shapes[i]->getArea();
    }
    std::cout << "Total area: " << total_area << '\n';
  }

  zakhvaev::rectangle_t getCombinedFrameRect(zakhvaev::Shape* const* shapes, std::size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("No shapes");
    }

    const zakhvaev::rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - (first.width * half);
    double max_x = first.pos.x + (first.width * half);
    double min_y = first.pos.y - (first.height * half);
    double max_y = first.pos.y + (first.height * half);

    for (std::size_t i = 1; i < count; ++i)
    {
      const zakhvaev::rectangle_t frame = shapes[i]->getFrameRect();
      const double left = frame.pos.x - (frame.width * half);
      const double right = frame.pos.x + (frame.width * half);
      const double bottom = frame.pos.y - (frame.height * half);
      const double top = frame.pos.y + (frame.height * half);

      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
  }

  void scaleShapes(zakhvaev::Shape* const* shapes, std::size_t count, const zakhvaev::point_t& point, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const zakhvaev::rectangle_t frame_before = shapes[i]->getFrameRect();
      shapes[i]->move(zakhvaev::point_t{0.0, 0.0});
      const zakhvaev::rectangle_t frame_after = shapes[i]->getFrameRect();

      const double old_x = frame_before.pos.x - frame_after.pos.x;
      const double old_y = frame_before.pos.y - frame_after.pos.y;
      const double new_x = point.x + (factor * (old_x - point.x));
      const double new_y = point.y + (factor * (old_y - point.y));
      const zakhvaev::point_t new_center = {new_x, new_y};

      shapes[i]->scale(factor);
      shapes[i]->move(new_center);
    }
  }

  double parseArgument(const char* argument)
  {
    errno = 0;
    char* end = nullptr;
    const double value = std::strtod(argument, &end);
    if (errno == ERANGE || end == argument || *end != '\0' || !std::isfinite(value))
    {
      throw std::invalid_argument("Arguments must be finite numbers");
    }
    return value;
  }
}

int main(int argc, char* argv[])
{
  zakhvaev::Shape* shapes[shape_count] = {};
  try
  {
    const double rectangle_width = 2.0;
    const double rectangle_height = 3.0;
    const double second_rectangle_width = 4.0;
    const double rectangle_offset = 4.0;
    const double quad_x = 2.0;
    const double quad_y = 1.0;
    const double large_quad_x = 3.0;
    const double large_quad_y = 2.0;

    shapes[0] = new zakhvaev::Rectangle(rectangle_width, rectangle_height, {-rectangle_offset, 0.0});
    shapes[1] = new zakhvaev::Rectangle(second_rectangle_width, rectangle_width, {rectangle_offset, 0.0});
    shapes[2] = new zakhvaev::Complexquad({-quad_x, -quad_y}, {-quad_x, quad_y}, {quad_x, -quad_y}, {quad_x, quad_y});
    shapes[3] = new zakhvaev::Complexquad({-large_quad_x, -large_quad_y}, {-large_quad_x, large_quad_y},
        {large_quad_x, -large_quad_y}, {large_quad_x, large_quad_y});

    std::cout << "Shapes before scaling:\n";
    printShapesInfo(shapes, shape_count);
    std::cout << "Combined frame rectangle: ";
    printFrameRect(getCombinedFrameRect(shapes, shape_count));

    std::string point_x;
    std::string point_y;
    std::string scale_factor;
    if (argc == 1)
    {
      if (!(std::cin >> point_x >> point_y >> scale_factor))
      {
        throw std::invalid_argument("Expected point coordinates and scale factor");
      }
      std::string extra;
      if (std::cin >> extra)
      {
        throw std::invalid_argument("Expected exactly three arguments");
      }
    }
    else if (argc == 4)
    {
      point_x = argv[1];
      point_y = argv[2];
      scale_factor = argv[3];
    }
    else
    {
      throw std::invalid_argument("Expected point coordinates and scale factor");
    }

    const zakhvaev::point_t point = {parseArgument(point_x.c_str()), parseArgument(point_y.c_str())};
    const double factor = parseArgument(scale_factor.c_str());
    if (!(factor > 0.0))
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    scaleShapes(shapes, shape_count, point, factor);

    std::cout << "\nShapes after scaling:\n";
    printShapesInfo(shapes, shape_count);
    std::cout << "Combined frame rectangle: ";
    printFrameRect(getCombinedFrameRect(shapes, shape_count));
    deleteShapes(shapes, shape_count);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    deleteShapes(shapes, shape_count);
    return 1;
  }

  return 0;
}
