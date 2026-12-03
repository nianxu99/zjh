#include "ShapeBank.hpp"
#include "ShapeQuestion.hpp"
#include "ShapeUser.hpp"
#define NOGDI
#include <windows.h>
#include <bits/stdc++.h>
int  main(){
    User user;// 创建用户对象
    SetConsoleOutputCP(65001); 
    srand((unsigned int)time(0));// 设置随机数种子
    int mainOp;
    while(true){
        cout << "\n===== 几何题库系统 =====\n";
        cout << "1. 注册\n";
        cout << "2. 登录\n";
        cout << "0. 退出\n";
        cout << "请选择操作：";
        cin >> mainOp;
        if(mainOp == 0){
            cout << "感谢使用几何题库系统！" << endl;
            break;
        }else if(mainOp == 1){
            string username, password;
            cout << "请输入用户名：";
            cin >> username;
            cout << "请输入密码：";
            cin >> password;
            if(user.userRegister(username, password)){
                cout << "注册成功！" << endl;
            }else{
                cout << "用户名已存在，请重新注册！" << endl;
            }
        }else if(mainOp == 2){
            string username, password;
            cout << "请输入用户名：";
            cin >> username;
            cout << "请输入密码：";
            cin >> password;
            if(user.userLogin(username, password)){
                cout << "登录成功！" << endl;
                ShapeBank bank(user.getUsername());// 创建题库对象
                int op;
                while(true){
            cout << "\n===== 几何题库系统 ====="<<endl;
            cout << "1. 开始答题\n";
            cout << "2.查看错题本\n";
            cout << "3.重做错题\n";
            cout << "4.查看做对题目本\n";
            cout << "0. 退出\n";
            cout << "请选择操作：";
            cin >> op;
            if(op == 0){
                cout << "感谢使用几何题库系统！" << endl;
                break;
            }else if(op == 1){
                int num;
                cout << "请输入答题数量：";
                cin >> num;
                bank.startExam(num);
                bank.reviewExam();
            }else if(op == 2){
                bank.showWrongBook();
            }else if(op == 3){
                bank.redoWrong();
            }else if(op == 4){
                bank.showCorrectBook();
            }else{
                cout << "无效操作，请重新选择！" << endl;
            }
        } 
      }else{
                cout << "用户名或密码错误！" << endl;
            }
    }else{
            cout << "无效选项\n" << endl;
        }
    }
    return 0;
}