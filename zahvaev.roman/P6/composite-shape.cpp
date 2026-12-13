#include "composite-shape.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
  constexpr double half = 0.5;
}

zakhvaev::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

zakhvaev::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0) {
    return;
  }

  shapes_ = new Shape* [other.size_]
  {
  };
  try {
    for (; size_ < other.size_; ++size_) {
      shapes_[size_] = other.shapes_[size_]->clone();
    }
  } catch (...) {
    clear();
    throw;
  }
}

zakhvaev::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

zakhvaev::CompositeShape::~CompositeShape()
{
  clear();
}

zakhvaev::CompositeShape& zakhvaev::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other) {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

zakhvaev::CompositeShape& zakhvaev::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other) {
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

zakhvaev::Shape& zakhvaev::CompositeShape::at(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("CompositeShape index is out of range");
  }
  return *shapes_[index];
}

const zakhvaev::Shape& zakhvaev::CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("CompositeShape index is out of range");
  }
  return *shapes_[index];
}

zakhvaev::Shape& zakhvaev::CompositeShape::get(std::size_t index)
{
  return at(index);
}

const zakhvaev::Shape& zakhvaev::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

zakhvaev::Shape& zakhvaev::CompositeShape::first()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[0];
}

const zakhvaev::Shape& zakhvaev::CompositeShape::first() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[0];
}

zakhvaev::Shape& zakhvaev::CompositeShape::last()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const zakhvaev::Shape& zakhvaev::CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

std::size_t zakhvaev::CompositeShape::size() const noexcept
{
  return size_;
}

bool zakhvaev::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void zakhvaev::CompositeShape::insertClone(const Shape& shape, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  if (size_ == std::numeric_limits< std::size_t >::max()) {
    throw std::length_error("CompositeShape is too large");
  }

  Shape* const new_shape = shape.clone();
  Shape** new_shapes = nullptr;

  try {
    new_shapes = new Shape*[size_ + 1];
  } catch (...) {
    delete new_shape;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }

  new_shapes[index] = new_shape;

  for (std::size_t i = index; i < size_; ++i) {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

void zakhvaev::CompositeShape::insertCopies(const CompositeShape& other, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  if (other.size_ == 0) {
    return;
  }

  if (other.size_ > std::numeric_limits< std::size_t >::max() - size_) {
    throw std::length_error("CompositeShape is too large");
  }

  const std::size_t new_size = size_ + other.size_;
  Shape** const new_shapes = new Shape* [new_size]
  {
  };

  for (std::size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }

  try {
    for (std::size_t i = 0; i < other.size_; ++i) {
      new_shapes[index + i] = other.shapes_[i]->clone();
    }
  } catch (...) {
    for (std::size_t i = 0; i < other.size_; ++i) {
      delete new_shapes[index + i];
    }
    delete[] new_shapes;
    throw;
  }

  for (std::size_t i = index; i < size_; ++i) {
    new_shapes[i + other.size_] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  size_ = new_size;
}

void zakhvaev::CompositeShape::insertMoves(CompositeShape&& other, std::size_t index)
{
  if (this == &other) {
    insertCopies(other, index);
    return;
  }

  if (index > size_) {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  if (other.size_ == 0) {
    return;
  }

  if (other.size_ > std::numeric_limits< std::size_t >::max() - size_) {
    throw std::length_error("CompositeShape is too large");
  }

  const std::size_t moved_size = other.size_;
  const std::size_t new_size = size_ + moved_size;
  Shape** const new_shapes = new Shape*[new_size];

  for (std::size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }

  for (std::size_t i = 0; i < moved_size; ++i) {
    new_shapes[index + i] = other.shapes_[i];
  }

  for (std::size_t i = index; i < size_; ++i) {
    new_shapes[i + moved_size] = shapes_[i];
  }

  delete[] shapes_;
  delete[] other.shapes_;
  shapes_ = new_shapes;
  size_ = new_size;

  other.shapes_ = nullptr;
  other.size_ = 0;
}

void zakhvaev::CompositeShape::add(const Shape& shape, std::size_t index)
{
  insertClone(shape, index);
}

void zakhvaev::CompositeShape::append(const Shape& shape)
{
  insertClone(shape, size_);
}

void zakhvaev::CompositeShape::preappend(const Shape& shape)
{
  insertClone(shape, 0);
}

void zakhvaev::CompositeShape::add(CompositeShape& other, std::size_t index)
{
  insertCopies(other, index);
}

void zakhvaev::CompositeShape::add(const CompositeShape& other, std::size_t index)
{
  insertCopies(other, index);
}

void zakhvaev::CompositeShape::add(CompositeShape&& other, std::size_t index)
{
  insertMoves(std::move(other), index);
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::add(CompositeShape& other, std::size_t index) const
{
  CompositeShape result(*this);
  result.add(other, index);
  return result;
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::add(const CompositeShape& other, std::size_t index) const
{
  CompositeShape result(*this);
  result.add(other, index);
  return result;
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::add(CompositeShape&& other, std::size_t index) const
{
  CompositeShape result(*this);

  if (&other == this) {
    result.add(static_cast< const CompositeShape& >(other), index);
  } else {
    result.add(std::move(other), index);
  }

  return result;
}

void zakhvaev::CompositeShape::append(CompositeShape& other)
{
  insertCopies(other, size_);
}

void zakhvaev::CompositeShape::append(const CompositeShape& other)
{
  insertCopies(other, size_);
}

void zakhvaev::CompositeShape::append(CompositeShape&& other)
{
  insertMoves(std::move(other), size_);
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::append(CompositeShape& other) const
{
  CompositeShape result(*this);
  result.append(other);
  return result;
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::append(const CompositeShape& other) const
{
  CompositeShape result(*this);
  result.append(other);
  return result;
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::append(CompositeShape&& other) const
{
  CompositeShape result(*this);

  if (&other == this) {
    result.append(static_cast< const CompositeShape& >(other));
  } else {
    result.append(std::move(other));
  }

  return result;
}

void zakhvaev::CompositeShape::preappend(CompositeShape& other)
{
  insertCopies(other, 0);
}

void zakhvaev::CompositeShape::preappend(const CompositeShape& other)
{
  insertCopies(other, 0);
}

void zakhvaev::CompositeShape::preappend(CompositeShape&& other)
{
  insertMoves(std::move(other), 0);
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::preappend(CompositeShape& other) const
{
  CompositeShape result(*this);
  result.preappend(other);
  return result;
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::preappend(const CompositeShape& other) const
{
  CompositeShape result(*this);
  result.preappend(other);
  return result;
}

zakhvaev::CompositeShape zakhvaev::CompositeShape::preappend(CompositeShape&& other) const
{
  CompositeShape result(*this);

  if (&other == this) {
    result.preappend(static_cast< const CompositeShape& >(other));
  } else {
    result.preappend(std::move(other));
  }

  return result;
}

std::size_t zakhvaev::CompositeShape::merge() const
{
  std::size_t duplicates = 0;

  for (std::size_t i = 0; i < size_; ++i) {
    for (std::size_t j = 0; j < i; ++j) {
      if (shapes_[i] == shapes_[j]) {
        ++duplicates;
        break;
      }
    }
  }

  return duplicates;
}

std::size_t zakhvaev::CompositeShape::merge()
{
  const std::size_t duplicates = static_cast< const CompositeShape& >(*this).merge();

  if (duplicates == 0) {
    return 0;
  }

  Shape** const new_shapes = new Shape*[size_ - duplicates];
  std::size_t new_index = 0;

  for (std::size_t i = 0; i < size_; ++i) {
    bool found = false;

    for (std::size_t j = 0; j < new_index; ++j) {
      if (new_shapes[j] == shapes_[i]) {
        found = true;
        break;
      }
    }

    if (!found) {
      new_shapes[new_index++] = shapes_[i];
    }
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  size_ = new_index;

  return duplicates;
}

std::size_t zakhvaev::CompositeShape::mergeCopies(const CompositeShape& other, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  if (other.size_ > std::numeric_limits< std::size_t >::max() - size_) {
    throw std::length_error("CompositeShape is too large");
  }

  const std::size_t max_size = size_ + other.size_;
  Shape** const new_shapes = max_size == 0 ? nullptr : new Shape*[max_size];
  std::size_t new_index = 0;
  std::size_t duplicates = 0;

  for (std::size_t i = 0; i < index; ++i) {
    bool found = false;

    for (std::size_t j = 0; j < i; ++j) {
      if (shapes_[i] == shapes_[j]) {
        found = true;
        break;
      }
    }

    if (found) {
      ++duplicates;
    } else {
      new_shapes[new_index++] = shapes_[i];
    }
  }

  const std::size_t cloned_start = new_index;

  try {
    for (std::size_t i = 0; i < other.size_; ++i) {
      bool found = false;

      for (std::size_t j = 0; j < size_; ++j) {
        if (other.shapes_[i] == shapes_[j]) {
          found = true;
          break;
        }
      }

      for (std::size_t j = 0; j < i && !found; ++j) {
        if (other.shapes_[i] == other.shapes_[j]) {
          found = true;
        }
      }

      if (found) {
        ++duplicates;
      } else {
        new_shapes[new_index++] = other.shapes_[i]->clone();
      }
    }
  } catch (...) {
    for (std::size_t i = cloned_start; i < new_index; ++i) {
      delete new_shapes[i];
    }

    delete[] new_shapes;
    throw;
  }

  for (std::size_t i = index; i < size_; ++i) {
    bool found = false;

    for (std::size_t j = 0; j < i; ++j) {
      if (shapes_[i] == shapes_[j]) {
        found = true;
        break;
      }
    }

    if (found) {
      ++duplicates;
    } else {
      new_shapes[new_index++] = shapes_[i];
    }
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  size_ = new_index;

  return duplicates;
}

std::size_t zakhvaev::CompositeShape::mergeMoves(CompositeShape&& other, std::size_t index)
{
  if (index > size_) {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  if (this == &other) {
    return mergeCopies(static_cast< const CompositeShape& >(other), index);
  }

  if (other.size_ > std::numeric_limits< std::size_t >::max() - size_) {
    throw std::length_error("CompositeShape is too large");
  }

  const std::size_t max_size = size_ + other.size_;
  Shape** const new_shapes = max_size == 0 ? nullptr : new Shape*[max_size];

  std::size_t new_index = 0;
  std::size_t duplicates = 0;

  for (std::size_t i = 0; i < index; ++i) {
    bool found = false;

    for (std::size_t j = 0; j < i; ++j) {
      if (shapes_[i] == shapes_[j]) {
        found = true;
        break;
      }
    }

    if (found) {
      ++duplicates;
    } else {
      new_shapes[new_index++] = shapes_[i];
    }
  }

  for (std::size_t i = 0; i < other.size_; ++i) {
    bool found = false;

    for (std::size_t j = 0; j < size_; ++j) {
      if (other.shapes_[i] == shapes_[j]) {
        found = true;
        break;
      }
    }

    for (std::size_t j = 0; j < i && !found; ++j) {
      if (other.shapes_[i] == other.shapes_[j]) {
        found = true;
      }
    }

    if (found) {
      ++duplicates;
    } else {
      new_shapes[new_index++] = other.shapes_[i];
    }
  }

  for (std::size_t i = index; i < size_; ++i) {
    bool found = false;

    for (std::size_t j = 0; j < i; ++j) {
      if (shapes_[i] == shapes_[j]) {
        found = true;
        break;
      }
    }

    if (found) {
      ++duplicates;
    } else {
      new_shapes[new_index++] = shapes_[i];
    }
  }

  delete[] shapes_;
  delete[] other.shapes_;

  shapes_ = new_shapes;
  size_ = new_index;

  other.shapes_ = nullptr;
  other.size_ = 0;

  return duplicates;
}

std::size_t zakhvaev::CompositeShape::merge(CompositeShape& other)
{
  return mergeCopies(other, size_);
}

std::size_t zakhvaev::CompositeShape::merge(const CompositeShape& other)
{
  return mergeCopies(other, size_);
}

std::size_t zakhvaev::CompositeShape::merge(CompositeShape&& other)
{
  return mergeMoves(std::move(other), size_);
}

std::size_t zakhvaev::CompositeShape::premerge(CompositeShape& other)
{
  return mergeCopies(other, 0);
}

std::size_t zakhvaev::CompositeShape::premerge(const CompositeShape& other)
{
  return mergeCopies(other, 0);
}

std::size_t zakhvaev::CompositeShape::premerge(CompositeShape&& other)
{
  return mergeMoves(std::move(other), 0);
}

std::size_t zakhvaev::CompositeShape::mergeAt(CompositeShape& other, std::size_t index)
{
  return mergeCopies(other, index);
}

std::size_t zakhvaev::CompositeShape::mergeAt(const CompositeShape& other, std::size_t index)
{
  return mergeCopies(other, index);
}

std::size_t zakhvaev::CompositeShape::mergeAt(CompositeShape&& other, std::size_t index)
{
  return mergeMoves(std::move(other), index);
}

void zakhvaev::CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  delete shapes_[index];

  for (std::size_t i = index; i + 1 < size_; ++i) {
    shapes_[i] = shapes_[i + 1];
  }

  --size_;

  if (size_ == 0) {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void zakhvaev::CompositeShape::dropFirst()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(0);
}

void zakhvaev::CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void zakhvaev::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
  }

  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

void zakhvaev::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}

zakhvaev::PolymorphicCompositeShape* zakhvaev::PolymorphicCompositeShape::clone() const
{
  return new PolymorphicCompositeShape(*this);
}

double zakhvaev::PolymorphicCompositeShape::getArea() const
{
  double area = 0.0;

  for (std::size_t i = 0; i < size(); ++i) {
    area += at(i).getArea();
  }

  return area;
}

zakhvaev::rectangle_t zakhvaev::PolymorphicCompositeShape::getFrameRect() const
{
  if (empty()) {
    throw std::logic_error("An empty composite shape has no frame rectangle");
  }

  const rectangle_t first_frame = at(0).getFrameRect();

  double min_x = first_frame.pos.x - first_frame.width * half;
  double max_x = first_frame.pos.x + first_frame.width * half;
  double min_y = first_frame.pos.y - first_frame.height * half;
  double max_y = first_frame.pos.y + first_frame.height * half;

  if (!std::isfinite(min_x) || !std::isfinite(max_x) || !std::isfinite(min_y) || !std::isfinite(max_y)) {
    throw std::overflow_error("CompositeShape frame rectangle is out of range");
  }

  for (std::size_t i = 1; i < size(); ++i) {
    const rectangle_t frame = at(i).getFrameRect();

    const double left = frame.pos.x - frame.width * half;
    const double right = frame.pos.x + frame.width * half;
    const double bottom = frame.pos.y - frame.height * half;
    const double top = frame.pos.y + frame.height * half;

    if (!std::isfinite(left) || !std::isfinite(right) || !std::isfinite(bottom) || !std::isfinite(top)) {
      throw std::overflow_error("CompositeShape frame rectangle is out of range");
    }

    min_x = std::min(min_x, left);
    max_x = std::max(max_x, right);
    min_y = std::min(min_y, bottom);
    max_y = std::max(max_y, top);
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t center{min_x + width * half, min_y + height * half};

  if (!std::isfinite(width) || !std::isfinite(height) || !std::isfinite(center.x) || !std::isfinite(center.y)) {
    throw std::overflow_error("CompositeShape frame rectangle is out of range");
  }

  return {width, height, center};
}

void zakhvaev::PolymorphicCompositeShape::move(const point_t& point)
{
  if (!std::isfinite(point.x) || !std::isfinite(point.y)) {
    throw std::invalid_argument("Target point must be finite");
  }

  if (empty()) {
    return;
  }

  const rectangle_t frame = getFrameRect();
  move(point.x - frame.pos.x, point.y - frame.pos.y);
}

void zakhvaev::PolymorphicCompositeShape::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy)) {
    throw std::invalid_argument("Movement values must be finite");
  }

  if (empty()) {
    return;
  }

  CompositeShape updated(static_cast< const CompositeShape& >(*this));

  for (std::size_t i = 0; i < updated.size(); ++i) {
    updated.at(i).move(dx, dy);
  }

  static_cast< CompositeShape& >(*this) = std::move(updated);
}

void zakhvaev::PolymorphicCompositeShape::scale(double factor)
{
  if (!std::isfinite(factor) || !(factor > 0.0)) {
    throw std::invalid_argument("Scale factor must be positive and finite");
  }

  if (empty()) {
    return;
  }

  const point_t center = getFrameRect().pos;
  CompositeShape updated(static_cast< const CompositeShape& >(*this));

  for (std::size_t i = 0; i < updated.size(); ++i) {
    Shape& shape = updated.at(i);
    const rectangle_t old_frame = shape.getFrameRect();

    shape.scale(factor);

    const rectangle_t scaled_frame = shape.getFrameRect();

    const double target_x = center.x + (old_frame.pos.x - center.x) * factor;
    const double target_y = center.y + (old_frame.pos.y - center.y) * factor;

    const double dx = target_x - scaled_frame.pos.x;
    const double dy = target_y - scaled_frame.pos.y;

    if (!std::isfinite(dx) || !std::isfinite(dy)) {
      throw std::overflow_error("Scaled composite shape is out of range");
    }

    shape.move(dx, dy);
  }

  static_cast< CompositeShape& >(*this) = std::move(updated);
}
