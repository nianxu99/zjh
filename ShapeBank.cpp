#include "ShapeBank.hpp"
#include "ShapeQuestion.hpp"
#include <bits/stdc++.h>
using namespace std;
// -------- ShapeBank 实现 --------
Shape* ShapeBank::makeRandomShape()
{
    int type = rand() % 6;
    Shape* s = nullptr;
    double val;
    // 根据随机类型创建不同的形状对象
    switch (type)
    {
    case 0:
    {
        Triangle* t;
        do
        {
            double a = rand() % 10 + 1;
            double b = rand() % 10 + 1;
            double c = rand() % 10 + 1;
            t = new Triangle(a, b, c);
            if (!t->isValid()) { delete t; t = nullptr; }
        } while (t == nullptr);
        s = t;
        break;
    }
    case 1:
        val = rand() % 10 + 1;
        s = new Circle(val);
        break;
    case 2:
        val = rand() % 10 + 1;
        s = new Square(val);
        break;
    case 3:
    {
        double a = rand() % 10 + 1;
        double b = rand() % 10 + 1;
        s = new Rectangle(a, b);
        break;
    }
    case 4:
    {
        double a = rand() % 10 + 1;
        double b = rand() % 10 + 1;
        double h = rand() % 10 + 1;
        s = new Trapezoid(a, b, h);
        break;
    }
    case 5:
    {
        double a = rand() % 10 + 1;
        double b = rand() % 10 + 1;
        s = new Ellipse(a, b);
        break;
    }
    }
    return s;
}
// 加载错题本
void ShapeBank::loadWrongBook()
{
    ifstream fin(wrongFile);
    if (!fin.is_open()) return;
    string line;
    while (getline(fin, line))
    {
        if (line.empty()) continue;
        Shape* sp = createShapeFromLine(line);
        if (sp != nullptr)
        {
            wrongBook.push_back(new Question(sp));
        }
    }
    fin.close();
}
// 加载正确题目本
void ShapeBank::loadCorrectBook()
{
    ifstream fin(correctFile);
    if (!fin.is_open()) return;
    string line;
    while (getline(fin, line))
    {
        if (line.empty()) continue;
        Shape* sp = createShapeFromLine(line);
        if (sp != nullptr)
        {
            correctBook.push_back(new Question(sp));
        }
    }
    fin.close();
}
// 保存错题本
void ShapeBank::saveWrongBook()
{
    ofstream fout(wrongFile);
    if (!fout.is_open()) return;
    for (auto q : wrongBook)
    {
        fout << q->shape->saveTostring() << endl;
    }
    fout.close();
}
// 保存正确题目本
void ShapeBank::saveCorrectBook()
{
    ofstream fout(correctFile);
    if (!fout.is_open()) return;
    for (auto q : correctBook)
    {
        fout << q->shape->saveTostring() << endl;
    }
    fout.close();
}
// -------- Question 实现 --------
ShapeBank::ShapeBank(string userName)
{
    this->userName = userName;
    wrongFile = "wrong_" + userName + ".txt";
    correctFile = "correct_" + userName + ".txt";
    totalScore = 0;
    loadWrongBook();
    loadCorrectBook();
}
// 析构函数，释放题目列表、错题本和正确题目本的内存
ShapeBank::~ShapeBank()
{
    saveWrongBook();
    saveCorrectBook();
    for (auto q : questions) delete q;
    for (auto q : wrongBook) delete q;
    for (auto q : correctBook) delete q;
}
// 创建随机题目并加入题目列表
void ShapeBank::createRandomQuestions()
{
    Shape* s = makeRandomShape();
    Question* q = new Question(s);
    questions.push_back(q);
}
// 开始答题，生成指定数量的随机题目并获取用户答案
void ShapeBank::startExam(int num)
{
    for (auto q : questions) delete q;
    questions.clear();
    totalScore = 0;
    cout << "答题开始！请回答以下问题：" << endl;
    for (int i = 0; i < num; i++)
    {
        cout << "第" << i + 1 << "题：" << endl;
        createRandomQuestions();
        questions.back()->showQuestion();
        if (questions.back()->isCorrect)
        {
            totalScore += 10;
            correctBook.push_back(new Question(*questions.back()));
        }
        else
        {
            wrongBook.push_back(new Question(*questions.back()));
        }
    }
    cout << "答题结束！你的总分为：" << totalScore << endl;
}
// 回顾答题，显示每道题的用户答案和正确答案
void ShapeBank::reviewExam()
{
    cout << "答题回顾：" << endl;
    for (int i = 0; i < questions.size(); i++)
    {
        cout << "第" << i + 1 << "题：" << endl;
        questions[i]->review();
    }
}
// 显示错题本
void ShapeBank::showWrongBook()
{
    if (wrongBook.empty())
    {
        cout << "错题本为空！" << endl;
        return;
    }
    cout << "错题本：(共有" << wrongBook.size() << "道题)" << endl;
    for (int i = 0; i < wrongBook.size(); i++)
    {
        cout << "第" << i + 1 << "题：" << wrongBook[i]->shape->getQuesStr() << endl;
    }
}
// 显示正确题目本
void ShapeBank::showCorrectBook()
{
    if (correctBook.empty())
    {
        cout << "正确题目本为空！" << endl;
        return;
    }
    cout << "正确题目本：(共有" << correctBook.size() << "道题)" << endl;
    for (int i = 0; i < correctBook.size(); i++)
    {
        cout << "第" << i + 1 << "题：" << correctBook[i]->shape->getQuesStr() << endl;
    }
}
// 重做错题本，用户可以选择重做全部或部分错题
void ShapeBank::redoWrong()
{
    if (wrongBook.empty())
    {
        cout << "错题本为空！" << endl;
        return;
    }
    cout << "开始重做错题本：" << endl;
    showWrongBook();
    cout << "请输入你想要重做的题目编号(多个编号用空格分隔，0代表全部重做)：";
    string buf;
    cin.ignore();
    getline(cin, buf);// 获取用户输入的题目编号
    istringstream iss(buf);// 使用istringstream解析用户输入的题目编号
    vector<int> indices;// 存储用户选择的题目编号
    int idx;
    // 将用户输入的题目编号存入indices向量中
    while (iss >> idx)
    {
        indices.push_back(idx);
    }
    vector<Question*> remain;// 存储未重做或仍然错误的题目
    if (indices.size() == 1 && indices[0] == 0)
    {
        for (auto q : wrongBook)
        {
            q->showQuestion();
            if (!q->isCorrect)
            {
                remain.push_back(q);
            }
            else
            {
                correctBook.push_back(new Question(*q));
                delete q;
            }
        }
    }
    else
    {
        vector<bool> toRedo(wrongBook.size(), false);
        for (int i : indices)
        {
            if (i >= 1 && i <= wrongBook.size())
            {
                toRedo[i - 1] = true;
            }
            else
            {
                cout << "题目编号" << i << "无效，已忽略。" << endl;
            }
        }
        for (int i = 0; i < wrongBook.size(); i++)
        {
            if (toRedo[i])
            {
                wrongBook[i]->showQuestion();
                if (!wrongBook[i]->isCorrect)
                {
                    remain.push_back(wrongBook[i]);
                }
                else
                {
                    correctBook.push_back(new Question(*wrongBook[i]));
                    delete wrongBook[i];
                }
            }
            else
            {
                remain.push_back(wrongBook[i]);
            }
        }
    }
    wrongBook.swap(remain);// 更新错题本为未重做或仍然错误的题目
    cout << "重做结束！当前错题本剩余" << wrongBook.size() << "道题。" << endl;
}