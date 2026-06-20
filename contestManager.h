#pragma once
#include <iostream>
using namespace std;
#include "Player.h"
#include <vector>
#include <map>
#include <deque>
#include <functional>
#include <algorithm>
#include <random>       // std::shuffle(v1.begin(), v1.end(), g);
#include <numeric>      // accumulate(d.begin(),d.end(),0.0);
#include <ctime>
#include <fstream>


// 比赛管理类
class contestManager
{
public:
    // 构造函数
    contestManager();
    // 展示菜单
    void show_Menu();
    // 初始化比赛
    void contest_Init();
    // 退出系统
    void exit_System();
    // 创建选手
    void create_player();
    // 开始比赛
    void startcontest();
    // 抽签,分组
    void draw();
    // 比赛
    void contest();
    // 展示分数
    void showScore();
    // 保存到文件
    void save();

    // 读文件，加载往届数据
    void load();
    bool file_is_empty;     // 判断文件为空的标志位
    map<int,vector<string>>m_record;        // 用来存当前比赛的前三名数据

    // 清空文件
    void clearRecord();

    // 成员属性
    vector<int>v1;      // 存初始参赛选手的编号
    vector<int>v2;      // 存第一轮晋级的选手的编号
    vector<int>v3;      // 存决赛胜出的选手编号
    // 编号与选手 
    map<int,Player> m_player;
    int index;
};
