#include <iostream>
using namespace std;
#include "contestManager.h"

int main(int argc, char const *argv[])
{
    // 创建比赛管理类对象，调用构造函数
    contestManager cm;
    while (true)
    {
        cm.show_Menu();     // 菜单
        cout << "请输入你的选择:" << endl;
        int choice;
        cin >> choice;
        switch (choice)
        {
        case 1: // 开始比赛
            cm.startcontest();
            break;
        case 2: // 查看往届获奖者信息
            cm.load();
            break;
        case 3: // 清空比赛数据
            cm.clearRecord();
            break;
        case 0: // 退出
            cm.exit_System();
            break;

        default:
            cout << "输入错误，请重新输入" << endl;
            break;
        }
    }
    return 0;
}
