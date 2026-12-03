#ifndef SHAPEQUESTION_HPP
#define SHAPEQUESTION_HPP
#include "ShapeBank.hpp"
class Question {
public:
    Shape* shape;
    double ansArea, ansPerimeter;
    double userArea, userPerimeter;
    bool isCorrect;

    Question(Shape* shape);
    Question(const Question& other);
    ~Question();
    void showQuestion();
    void review();
};
#endif