#include <iostream>
#include <cmath>
#include <vector>

struct Point {
    double x, y;
};

class Triangle {
public:
    virtual ~Triangle() {}

    virtual double getA() const = 0;
    virtual double getB() const = 0;
    virtual double getC() const = 0;

    virtual void printInfo() const {
        std::cout << "Сторони трикутника: a=" << getA()
            << ", b=" << getB() << ", c=" << getC() << std::endl;
    }

    double getMedianA() const {
        double a = getA();
        double b = getB();
        double c = getC();
        return 0.5 * std::sqrt(2 * b * b + 2 * c * c - a * a);
    }

    double getMidLineA() const {
        return getA() / 2.0;
    }
};

class TriangleBySides : public Triangle {
protected:
    double a, b, c;

public:
    TriangleBySides(double sideA, double sideB, double sideC)
        : a(sideA), b(sideB), c(sideC) {
    }

    TriangleBySides(double ma, double mb, double mc, bool isMedians) {
        if (isMedians) {
            a = (2.0 / 3.0) * std::sqrt(2 * mb * mb + 2 * mc * mc - ma * ma);
            b = (2.0 / 3.0) * std::sqrt(2 * ma * ma + 2 * mc * mc - mb * mb);
            c = (2.0 / 3.0) * std::sqrt(2 * ma * ma + 2 * mb * mb - mc * mc);
        }
        else {
            a = ma; b = mb; c = mc;
        }
    }

    double getA() const override { return a; }
    double getB() const override { return b; }
    double getC() const override { return c; }
};

class TriangleByVertices : public Triangle {
private:
    Point p1, p2, p3;

    double distance(Point p1, Point p2) const {
        return std::sqrt(std::pow(p2.x - p1.x, 2) + std::pow(p2.y - p1.y, 2));
    }

public:
    TriangleByVertices(Point _p1, Point _p2, Point _p3)
        : p1(_p1), p2(_p2), p3(_p3) {
    }

    double getA() const override { return distance(p2, p3); }
    double getB() const override { return distance(p1, p3); }
    double getC() const override { return distance(p1, p2); }
};

class RightTriangle : public TriangleBySides {
public:
    RightTriangle(double leg1, double leg2)
        : TriangleBySides(leg1, leg2, std::sqrt(leg1* leg1 + leg2 * leg2)) {
    }

    double getInRadius() const {
        return (a + b - c) / 2.0;
    }

    double getCircumRadius() const {
        return c / 2.0;
    }

    void printInfo() const override {
        std::cout << "[Прямокутний трикутник] ";
        Triangle::printInfo();
    }
};

int main() {
    system("chcp 65001 > nul");

    std::cout << "     Трикутник за сторонами (3, 4, 5):" << std::endl;
    Triangle* t1 = new TriangleBySides(3, 4, 5);
    t1->printInfo();
    std::cout << "Медіана до сторони a: " << t1->getMedianA() << std::endl;
    std::cout << "Середня лінія паралельна a: " << t1->getMidLineA() << std::endl;
    std::cout << std::endl;

    std::cout << "     Трикутник за вершинами (0,0), (0,3), (4,0):" << std::endl;
    Triangle* t2 = new TriangleByVertices({ 0, 0 }, { 0, 3 }, { 4, 0 });
    t2->printInfo();
    std::cout << std::endl;

    std::cout << "     Трикутник створений за медіанами:" << std::endl;
    Triangle* t3 = new TriangleBySides(4.272, 3.605, 2.5, true);
    std::cout << "Відновлені сторони: ";
    t3->printInfo();
    std::cout << std::endl;

    std::cout << "     Прямокутний трикутник (катети 6 та 8):" << std::endl;
    RightTriangle* tr = new RightTriangle(6, 8);
    tr->printInfo();
    std::cout << "Радіус вписаного кола: " << tr->getInRadius() << std::endl;
    std::cout << "Радіус описаного кола: " << tr->getCircumRadius() << std::endl;

    delete t1;
    delete t2;
    delete t3;
    delete tr;

    return 0;
}