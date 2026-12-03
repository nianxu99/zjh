#ifndef SHAPEUSER_HPP
#define SHAPEUSER_HPP
#include <string>
using namespace std;
class User {
private:
    string username;          // 当前用户名
    string password;          // 当前密码
    static const string USER_FILE; // 用户信息文件 users.dat
    // 内部辅助：判断用户名是否已存在
    bool isNameExist(const string& name) const;// 内部辅助：验证用户名和密码是否匹配

public:
    // 构造函数
    User();
    // 注册：用户名不重复则写入文件，返回是否成功
    bool userRegister(const string& name, const string& pwd);
    // 登录：用户名密码匹配则成功，返回是否成功
    bool userLogin(const string& name, const string& pwd);
    // 获取当前登录用户名
    string getUsername() const;
};
#endif