#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace zakhvaev {
  class CompositeShape {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    virtual ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;

    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    Shape& first();
    const Shape& first() const;

    Shape& last();
    const Shape& last() const;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    void add(const Shape& shape, std::size_t index);
    void append(const Shape& shape);
    void preappend(const Shape& shape);

    void add(CompositeShape& other, std::size_t index);
    void add(const CompositeShape& other, std::size_t index);
    void add(CompositeShape&& other, std::size_t index);

    CompositeShape add(CompositeShape& other, std::size_t index) const;
    CompositeShape add(const CompositeShape& other, std::size_t index) const;
    CompositeShape add(CompositeShape&& other, std::size_t index) const;

    void append(CompositeShape& other);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);

    CompositeShape append(CompositeShape& other) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void preappend(CompositeShape& other);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);

    CompositeShape preappend(CompositeShape& other) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    std::size_t merge();
    std::size_t merge() const;

    std::size_t merge(CompositeShape& other);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);

    std::size_t premerge(CompositeShape& other);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);

    std::size_t mergeAt(CompositeShape& other, std::size_t index);
    std::size_t mergeAt(const CompositeShape& other, std::size_t index);
    std::size_t mergeAt(CompositeShape&& other, std::size_t index);

  private:
    Shape** shapes_;
    std::size_t size_;

    void swap(CompositeShape& other) noexcept;

    void insertClone(const Shape& shape, std::size_t index);
    void insertCopies(const CompositeShape& other, std::size_t index);
    void insertMoves(CompositeShape&& other, std::size_t index);

    std::size_t mergeCopies(const CompositeShape& other, std::size_t index);
    std::size_t mergeMoves(CompositeShape&& other, std::size_t index);
  };

  class PolymorphicCompositeShape: public CompositeShape, public Shape {
  public:
    PolymorphicCompositeShape() = default;
    PolymorphicCompositeShape(const PolymorphicCompositeShape& other) = default;
    PolymorphicCompositeShape(PolymorphicCompositeShape&& other) noexcept = default;

    PolymorphicCompositeShape& operator=(const PolymorphicCompositeShape& other) = default;

    PolymorphicCompositeShape& operator=(PolymorphicCompositeShape&& other) noexcept = default;

    ~PolymorphicCompositeShape() override = default;

    PolymorphicCompositeShape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  };
}

#endif
