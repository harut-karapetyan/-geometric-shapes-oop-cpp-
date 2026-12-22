#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

void validatePositive(double value, const std::string& fieldName) {
    if (!std::isfinite(value) || value <= 0) {
        throw std::invalid_argument(fieldName + " must be a positive number.");
    }
}

class Shape {
public:
    virtual std::string name() const = 0;
    virtual double area() const = 0;
    virtual double perimeter() const = 0;

    virtual ~Shape() = default;
};

class Circle : public Shape {
private:
    double radius_;

public:
    explicit Circle(double radius) : radius_(radius) {
        validatePositive(radius_, "Radius");
    }

    std::string name() const override {
        return "Circle";
    }

    double area() const override {
        constexpr double pi = 3.14159265358979323846;
        return pi * radius_ * radius_;
    }

    double perimeter() const override {
        constexpr double pi = 3.14159265358979323846;
        return 2 * pi * radius_;
    }
};

class Rectangle : public Shape {
private:
    double width_;
    double height_;

public:
    Rectangle(double width, double height)
        : width_(width), height_(height) {
        validatePositive(width_, "Width");
        validatePositive(height_, "Height");
    }

    std::string name() const override {
        return "Rectangle";
    }

    double area() const override {
        return width_ * height_;
    }

    double perimeter() const override {
        return 2 * (width_ + height_);
    }
};

class Triangle : public Shape {
private:
    double a_;
    double b_;
    double c_;

public:
    Triangle(double a, double b, double c)
        : a_(a), b_(b), c_(c) {
        validatePositive(a_, "Side a");
        validatePositive(b_, "Side b");
        validatePositive(c_, "Side c");

        if (a_ + b_ <= c_ || a_ + c_ <= b_ || b_ + c_ <= a_) {
            throw std::invalid_argument(
                "The given sides cannot form a triangle."
            );
        }
    }

    std::string name() const override {
        return "Triangle";
    }

    double area() const override {
        const double halfPerimeter = perimeter() / 2;
        return std::sqrt(
            halfPerimeter *
            (halfPerimeter - a_) *
            (halfPerimeter - b_) *
            (halfPerimeter - c_)
        );
    }

    double perimeter() const override {
        return a_ + b_ + c_;
    }
};

class ShapeManager {
private:
    std::vector<std::unique_ptr<Shape>> shapes_;

public:
    void addShape(std::unique_ptr<Shape> shape) {
        if (!shape) {
            throw std::invalid_argument("Cannot add an empty shape.");
        }
        shapes_.push_back(std::move(shape));
    }

    void printAll() const {
        std::cout << std::fixed << std::setprecision(2);

        for (const auto& shape : shapes_) {
            std::cout << shape->name()
                      << ": area = " << shape->area()
                      << ", perimeter = " << shape->perimeter()
                      << '\n';
        }
    }
};

int main() {
    try {
        ShapeManager manager;

        manager.addShape(std::make_unique<Circle>(3));
        manager.addShape(std::make_unique<Rectangle>(4, 5));
        manager.addShape(std::make_unique<Triangle>(3, 4, 5));

        try {
            manager.addShape(std::make_unique<Circle>(-2));
        } catch (const std::invalid_argument& error) {
            std::cout << "Invalid shape: " << error.what() << "\n\n";
        }

        manager.printAll();
    } catch (const std::exception& error) {
        std::cerr << "Program error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
