//1. Визначте абстрактний клас трикутників і дві його реалізації : за трьома вершинами і за трьома сторонами.
//2. Доповніть клас трикутників конструктором за основами його трьох
//медіан.Реалізуйте метод обчислення довільної медіани трикутника.
//3. За довільною стороною трикутника знайдіть паралельну їй середню
//лінію.
//4. Визначте ієрархію трикутник - прямокутний трикутник.Реалізуйте
//функції обчислення довжин радіусів вписаного і описаного кіл.

#include <iostream>
#include <cmath>

using namespace std;
//--------------------------------------------------------
class Triangle {
public:
	virtual double area() const = 0;
	virtual double perimeter() const = 0;
	virtual double medianLength(int side) const = 0;

	virtual ~Triangle() {}

};
//--------------------------------------------------------
class TriangleBySides : public Triangle {
protected:
	double a, b, c;
public:
	TriangleBySides(double sideA, double sideB, double sideC) : a(sideA), b(sideB), c(sideC) {}

	double area() const override {
		double s = perimeter() / 2;
		return sqrt(s * (s - a) * (s - b) * (s - c));
	}
	double perimeter() const override {
		return a + b + c;
	}
	double medianLength(int side) const override {
		switch (side) {
		case 1:
			return 0.5 * sqrt(2 * b * b + 2 * c * c - a * a);
		case 2:
			return 0.5 * sqrt(2 * a * a + 2 * c * c - b * b);
		case 3:
			return 0.5 * sqrt(2 * a * a + 2 * b * b - c * c);
		default:
			throw invalid_argument("Side must be 1, 2, or 3");
		}
	}

	double midlineLength(int side) const {
		switch (side) {
		case 1:
			return 0.5 * a;
		case 2:
			return 0.5 * b;
		case 3:
			return 0.5 * c;
		default:
			throw invalid_argument("Side must be 1, 2, or 3");
		}
	}

};
//--------------------------------------------------------
class TriangleByPoints : public Triangle {
public:
	struct Point {
		double x, y;
	};
	Point A, B, C;
	TriangleByPoints(Point p1, Point p2, Point p3) : A(p1), B(p2), C(p3) {}

	double sideAB() const {
		return sqrt(pow(B.x - A.x, 2) + pow(B.y - A.y, 2));
	}
	double sideBC() const {
		return sqrt(pow(C.x - B.x, 2) + pow(C.y - B.y, 2));
	}
	double sideCA() const {
		return sqrt(pow(A.x - C.x, 2) + pow(A.y - C.y, 2));
	}

	double area() const override {
		return fabs((A.x * (B.y - C.y) + B.x * (C.y - A.y) + C.x * (A.y - B.y)) / 2.0);
	}
	double perimeter() const override {
		return sideAB() + sideBC() + sideCA();
	}
	double medianLength(int side) const override {
		double a = sideBC();
		double b = sideCA();
		double c = sideAB();
		switch (side) {
		case 1:
			return 0.5 * sqrt(2 * b * b + 2 * c * c - a * a);
		case 2:
			return 0.5 * sqrt(2 * a * a + 2 * c * c - b * b);
		case 3:
			return 0.5 * sqrt(2 * a * a + 2 * b * b - c * c);
		default:
			throw invalid_argument("Side must be 1, 2, or 3");
		}
	}
};
	//--------------------------------------------------------
class RightTriangle : public TriangleBySides {
public: 
	RightTriangle(double sideA, double sideB, double sideC) : TriangleBySides(sideA, sideB, sideC) {
		if (!isRight()) {
			throw invalid_argument("The sides do not form a right triangle");
		}
	}


	double inradius() const {
		return area() / (perimeter() / 2);
		}

	double circumradius() const {
		double hypo = std::max({ a, b, c });
		return hypo;
	}

	bool isRight() const {
		double hypo = std::max({ a, b, c });
		double sumSq = a * a + b * b + c * c - hypo * hypo;
		return fabs(hypo*hypo - sumSq) < 1e-6;
	}
};
//--------------------------------------------------------
int main() {
	TriangleBySides t1(3, 4, 5);
	cout << "Triangle by sides area: " << t1.area() << endl;
	cout << "Triangle by sides perimeter: " << t1.perimeter() << endl;
	cout << "Median to side 1: " << t1.medianLength(1) << endl;
	cout << "Midline parallel to side 1: " << t1.midlineLength(1) << endl;

	TriangleByPoints::Point p1 = { 0, 0 };
	TriangleByPoints::Point p2 = { 3, 0 };
	TriangleByPoints::Point p3 = { 0, 4 };
	TriangleByPoints t2(p1, p2, p3);

	cout << "Triangle by points area: " << t2.area() << endl;
	cout << "Triangle by points perimeter: " << t2.perimeter() << endl;
	cout << "Median to side 1: " << t2.medianLength(1) << endl;

	RightTriangle rt(3, 4, 5);
	cout << "Right triangle inradius: " << rt.inradius() << endl;
	cout << "Right triangle circumradius: " << rt.circumradius() << endl;
	return 0;
};