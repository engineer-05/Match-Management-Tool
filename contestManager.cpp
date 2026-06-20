#include "contestManager.h"
contestManager::contestManager()
{
    this->contest_Init();   // 初始化
    this->create_player();  // 创建比赛选手
}

void contestManager::show_Menu()
{
    cout << "***************************************" << endl;
    cout << "************* 欢迎参加比赛 *************" << endl;
    cout << "************* 1.开始比赛 *************" << endl;
    cout << "************* 2.查看记录 *************" << endl;
    cout << "************* 3.清空记录 *************" << endl;
    cout << "************* 0.退出程序 *************" << endl;
    cout << "*************************************" << endl;

    cout << endl;
}

void contestManager::exit_System()
{
    cout << "欢迎下次使用" << endl;
    exit(0);
}

void contestManager::contest_Init()
{
    this->v1.clear();
    this->v2.clear();
    this->v3.clear();
    this->m_player.clear();
    this->index = 1;    // 将比赛轮数初始化为 1
    this->m_record.clear();
}

void contestManager::create_player()
{
    string nameSeed = "ABCDEFGHIJKL";
    for (int i = 0; i < nameSeed.size(); i++)
    {
        string name = "选手";
        name += nameSeed[i];
        Player player;
        player.name = name;
        player.score = 0;

        this->v1.push_back(i + 1);      // 将参赛者编号存入 v1

        this->m_player.insert(make_pair(i + 1, player));    // 参赛者信息存入 m_player 容器
    }
}

void contestManager::startcontest()
{
    // 开始第一轮比赛
    // 抽签
    this->draw();
    // 比赛
    this->contest();
    // 显示结果
    this->showScore();

    this->index++;
    // 开始第二轮比赛
    // 抽签
    this->draw();
    // 比赛
    this->contest();
    // 显示结果
    this->showScore();

    // 保存记录
    this->save();

    // 重置比赛
    this->contest_Init();
    this->create_player();

    cout << "---------------本届比赛结束--------------------" << endl;
}

void contestManager::draw()
{
    srand((unsigned int)time(NULL));
    cout << "第 <<" << this->index << ">> 轮比赛选手正在抽签" << endl;
    cout << "抽签后比赛顺序如下" << endl;
    if (this->index == 1)
    {
        // 打乱顺序
        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(v1.begin(), v1.end(), g);
        for (vector<int>::iterator it = v1.begin(); it != v1.end(); it++)
        {
            cout << *it << " ";
        }
        cout << endl;
    }
    else
    {
        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(v2.begin(), v2.end(), g);
        for (vector<int>::iterator it = v2.begin(); it != v2.end(); it++)
        {
            cout << *it << " ";
        }
        cout << endl;
    }
    cout << "----------------------------------------------" << endl;
}

void contestManager::contest()
{
    cout << "--------第 <<" << this->index << ">> 轮比赛正式开始--------" << endl;

    multimap<double, int, greater<double>> groupScore;
    int num = 0;

    vector<int> v_src;    // 创建临时vector容器
    if (this->index == 1) // 判断比赛轮数，用等号给临时容器赋值
    {
        v_src = v1;
    }
    else
    {
        v_src = v2;
    }
    // 遍历所有比赛选手，打分，然后存入临时键值对容器（方便排序）
    for (vector<int>::iterator it = v_src.begin(); it != v_src.end(); it++)
    {
        num++;
        // 打分
        deque<double> d;
        for (int i = 0; i < 10; i++) // 10个评委打分
        {
            double score = (rand() % 201 + 800) / 10.f; // 80.0~100.0
            d.push_back(score);                         // 存入deque
        }
        sort(d.begin(), d.end(), greater<double>()); // 降序排序
        d.pop_front();
        d.pop_back();
        double sum = accumulate(d.begin(), d.end(), 0.0); // 求和
        double avg = sum / (double)d.size();              // 平均分
        // 将平均分存入map，通过[]访问(key)
        this->m_player[*it].score = avg;
        // 将平均分存入临时容器
        groupScore.insert(make_pair(avg, *it)); // key是得分，value是选手编号
        // 每6人取出前3
        if (num % 6 == 0)
        {
            cout << "第" << num / 6 << "小组比赛名次如下：" << endl;
            for (multimap<double, int, greater<double>>::iterator it = groupScore.begin(); it != groupScore.end(); it++)
            {
                cout << "选手编号：" << it->second << "\t姓名：" << this->m_player[it->second].name << "\t成绩" << it->first << endl;
            }
            cout << endl;
            // 取走前三名
            int count = 0;
            for (multimap<double, int, greater<double>>::iterator it = groupScore.begin(); it != groupScore.end() && count < 3; it++, count++)
            {
                if (this->index == 1)
                {
                    v2.push_back(it->second); // 把已经排好的前三名选手的编号存入v2
                }
                else
                {
                    v3.push_back(it->second); // 把已经排好的前三名选手的编号存入v3
                }
            }
            groupScore.clear();
        }
    }
    cout << "-----------------第" << this->index << "轮比赛结束--------------" << endl;
}

void contestManager::showScore()
{
    cout << "--------------第" << this->index << "轮比赛晋级选手如下--------------" << endl;

    vector<int> v;
    if (this->index == 1)
    {
        v = v2;
    }
    else
    {
        v = v3;
    }
    for (vector<int>::iterator it = v.begin(); it != v.end(); it++)
    {
        cout << "选手编号：" << *it << "\t姓名：" << this->m_player[*it].name << "\t得分：" << this->m_player[*it].score << endl;
    }
    cout << "-------------------------------------------------------" << endl;
    cout << endl;
}

void contestManager::save()
{
    ofstream ofs;
    ofs.open("data.csv", ios::out | ios::app);
    // 将冠军亚军季军的数据写入文件
    for (vector<int>::iterator it = v3.begin(); it != v3.end(); it++)
    {
        ofs << *it << "," << this->m_player[*it].name << ","<< this->m_player[*it].score << ",";
    }
    ofs << endl;
    ofs.close();
    cout << "记录已保存" << endl;
}

void contestManager::load()
{
    ifstream ifs;
    ifs.open("data.csv", ios::in);
    if (!ifs.is_open())
    {
        this->file_is_empty = true;
        cout << "文件不存在，打开失败" << endl;
        ifs.close();
        return;
    }

    if (ifs.peek() == EOF)
    {
        cout << "无往届记录" << endl;
        this->file_is_empty = true;
        ifs.close();
        return;
    }

    this->file_is_empty =false;
    string data;
    int index = 1;
    while (ifs >> data)
    {
        vector<string>v;    // 存一届的信息
        int pos = -1;
        int start = 0;

        while (true)
        {
            pos = data.find(",",start);
            if(pos == -1)
            {
                break;
            }
            string temp = data.substr(start,pos - start);
            // cout << temp << endl;
            v.push_back(temp);
            start = pos + 1;
        }

        this->m_record.insert(make_pair(index,v));
        index++;
    }

    ifs.close();
    for (map<int,vector<string>>::iterator it = m_record.begin(); it!=m_record.end(); it++)
    {
        cout <<"第 "<<it->first<< " 届比赛信息：" << endl;
        cout <<"冠军编号："<<it->second[0]<<"\t姓名：" << it->second[1]<< "\t成绩："<< it->second[2]<<endl;
        cout <<"亚军编号："<<it->second[3]<<"\t姓名：" << it->second[4]<< "\t成绩："<< it->second[5]<<endl;
        cout <<"季军编号："<<it->second[6]<<"\t姓名：" << it->second[7]<< "\t成绩："<< it->second[8]<<endl;
        cout <<"-------------------------------------------" << endl;
    }
}

void contestManager::clearRecord()
{
    cout << "确认清空？" << endl;
    cout << "1、确认" << endl;
    cout << "2、返回" << endl;

    int select = 0;
    cin >> select;

    if (select == 1)
    {
        //打开模式 ios::trunc 如果存在删除文件并重新创建
        ofstream ofs("data.csv", ios::trunc);
        ofs.close();

        //初始化属性
        this->contest_Init();

        //创建选手
        this->create_player();
        cout << "清空成功！" << endl;
    }
}