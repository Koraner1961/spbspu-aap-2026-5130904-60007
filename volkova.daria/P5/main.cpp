#include <iostream>
#include <stdexcept>
#include "rectangle.hpp"
#include "ring.hpp"
#include "ellipse.hpp"

namespace
{
  void printShapeInfo(const volkova::Shape* shape)
  {
    std::cout << "Area: " << shape->getArea() << "\n";
    volkova::rectangle_t frame = shape->getFrameRect();
    std::cout << "Frame: width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x
              << ", " << frame.pos.y << ")\n";
  }

  void scaleShapes(volkova::Shape** shapes, size_t count, const volkova::point_t& point, double coefficient)
  {
    for (size_t i = 0; i < count; ++i)
    {
      volkova::rectangle_t frame = shapes[i]->getFrameRect();
      volkova::point_t center = frame.pos;

      shapes[i]->move(point);
      shapes[i]->scale(coefficient);

      double dx = (center.x - point.x) * coefficient;
      double dy = (center.y - point.y) * coefficient;
      shapes[i]->move(dx, dy);
    }
  }
}

int main()
{
  try
  {
    volkova::Rectangle rect({0.0, 0.0}, 4.0, 2.0);
    volkova::Ring ring({5.0, 5.0}, 3.0, 1.5);
    volkova::Ellipse ellipse({-3.0, 2.0}, 2.0, 1.0);

    volkova::Shape* shapes[] = {&rect, &ring, &ellipse};
    const size_t count = 3;

    std::cout << "=== Before scaling ===\n";
    double totalArea = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      std::cout << "Shape " << i + 1 << ":\n";
      printShapeInfo(shapes[i]);
      totalArea += shapes[i]->getArea();
    }
    std::cout << "Total area: " << totalArea << "\n\n";

    double scaleX = 0.0;
    double scaleY = 0.0;
    double coefficient = 0.0;

    std::cout << "Enter scale point (x y) and coefficient: ";
    if (!(std::cin >> scaleX >> scaleY >> coefficient))
    {
      std::cerr << "Invalid input\n";
      return 1;
    }

    if (coefficient <= 0.0)
    {
      std::cerr << "Scale coefficient must be positive\n";
      return 1;
    }

    volkova::point_t scalePoint = {scaleX, scaleY};
    scaleShapes(shapes, count, scalePoint, coefficient);

    std::cout << "\n=== After scaling ===\n";
    totalArea = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      std::cout << "Shape " << i + 1 << ":\n";
      printShapeInfo(shapes[i]);
      totalArea += shapes[i]->getArea();
    }
    std::cout << "Total area: " << totalArea << "\n";

    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
