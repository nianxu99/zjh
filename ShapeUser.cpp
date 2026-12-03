#include "ShapeUser.hpp"
#include <fstream>
#include <iostream>
using namespace std;
// 静态成员初始化：用户信息文件
const string User::USER_FILE = "users.dat";
// 构造函数
User::User() {
    username = "";
    password = "";
}
// 判断用户名是否已存在
bool User::isNameExist(const string& name) const {
    ifstream fin(USER_FILE);
    string n, p;
    while (fin >> n >> p) {
        if (n == name) {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}
// 注册
bool User::userRegister(const string& name, const string& pwd) {
    if (isNameExist(name)) {
        return false; // 用户名已存在
    }
    ofstream fout(USER_FILE, ios::app);// 以追加模式写入文件
    fout << name << " " << pwd << endl;
    fout.close();
    return true; // 注册成功
}
// 登录
bool User::userLogin(const string& name, const string& pwd) {
    ifstream fin(USER_FILE);// 以读取模式打开文件
    string n, p;
    while (fin >> n >> p) {
        if (n == name && p == pwd) {
            fin.close();
            username = name;
            password = pwd;
            return true; // 登录成功
        }
    }
    fin.close();
    return false; // 用户名或密码错误
}
// 获取当前用户名
string User::getUsername() const {
    return username;
}