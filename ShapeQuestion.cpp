#include "ShapeQuestion.hpp"
#include <bits/stdc++.h>
using namespace std;

Shape* createShapeFromLine(const string& type)
{
    istringstream iss(type);
    string shapeType;
    iss >> shapeType;
    if (shapeType == "TRI")
    {
        double a, b, c;
        iss >> a >> b >> c;
        return new Triangle(a, b, c);
    }
    else if (shapeType == "CIR")
    {
        double r;
        iss >> r;
        return new Circle(r);
    }
    else if (shapeType == "SQU")
    {
        double a;
        iss >> a;
        return new Square(a);
    }
    else if (shapeType == "REC")
    {
        double a, b;
        iss >> a >> b;
        return new Rectangle(a, b);
    }
    else if (shapeType == "TRA")
    {
        double a, b, h;
        iss >> a >> b >> h;
        return new Trapezoid(a, b, h);
    }
    else if (shapeType == "ELL")
    {
        double a, b;
        iss >> a >> b;
        return new Ellipse(a, b);
    }
    return nullptr;
}

// 下面才是 Question 的成员函数实现，不要 class 包裹
Question::Question(Shape* shape)
{
    this->shape = shape;
    ansArea = shape->getArea();
    ansPerimeter = shape->getPerimeter();
    userArea = 0;
    userPerimeter = 0;
    isCorrect = false;
}

Question::Question(const Question& other)
{
    Shape* shape = nullptr;
    auto* tri = dynamic_cast<Triangle*>(other.shape);
    if (tri) shape = new Triangle(*tri);
    auto* cir = dynamic_cast<Circle*>(other.shape);
    if (cir) shape = new Circle(*cir);
    auto* squ = dynamic_cast<Square*>(other.shape);
    if (squ) shape = new Square(*squ);
    auto* rec = dynamic_cast<Rectangle*>(other.shape);
    if (rec) shape = new Rectangle(*rec);
    auto* tra = dynamic_cast<Trapezoid*>(other.shape);
    if (tra) shape = new Trapezoid(*tra);
    auto* ell = dynamic_cast<Ellipse*>(other.shape);
    if (ell) shape = new Ellipse(*ell);

    this->shape = shape;
    ansArea = other.ansArea;
    ansPerimeter = other.ansPerimeter;
    userArea = other.userArea;
    userPerimeter = other.userPerimeter;
    isCorrect = other.isCorrect;
}

Question::~Question()
{
    delete shape;
}

void Question::showQuestion()
{
    cout << shape->getQuesStr() << endl;
    cout << "请输入你算出的面积和周长的答案：" << endl;
    cin >> userArea >> userPerimeter;
    if (abs(userArea - ansArea) < 0.1 && abs(userPerimeter - ansPerimeter) < 0.1)
    {
        isCorrect = true;
        cout << "恭喜你，回答正确！" << endl;
    }
    else
    {
        isCorrect = false;
        cout << "很遗憾，回答错误！" << endl;
        cout << "正确答案为：面积= " << ansArea << ", 周长= " << ansPerimeter << endl;
    }
}

void Question::review()
{
    cout << shape->getQuesStr() << endl;
    cout << "你的答案：面积= " << userArea << ", 周长= " << userPerimeter << endl;
    cout << "正确答案：面积= " << ansArea << ", 周长= " << ansPerimeter << endl;
    if (isCorrect)
    {
        cout << "你回答正确！" << endl;
    }
    else
    {
        cout << "你回答错误！" << endl;
    }
}