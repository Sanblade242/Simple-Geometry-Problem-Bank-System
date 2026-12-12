#define _CRT_SECURE_NO_WARNINGS
#include "Triangle.h"  
#include "Square.h"
#include "Circle.h"
#include "Rectangle.h"
#include "Trapezoid.h"
#include <iostream>
#include<stdio.h>//生成伪随机
#include <string>
#include <vector>//存储
#include <cmath> //取整；绝对值
#include <ctime>//时间
#include <fstream>//文件读写，保存成绩
#include <sstream>     
#include <cstdlib>

struct Record {
    string block;       // 一整块文本：题面+正确答案+答案+结果
};                      
   int random(int min, int max) {//全局辅助函数
        return min + rand() % (max - min + 1);
    }
Triangle gentri() {//生成随机三角形
    double a, b, c;
    do {  
        a = random(1, 20);
        b = random(1, 20);
        double lower = fabs(a - b);//绝对值
        double upper = a + b;
        if (lower >= upper) continue;
        c = random(lower, upper);
    } while (c <= 0 || a + b <= c || b + c <= a || a + c <= b);
    return Triangle(a, b, c);
    }
static Shape* makeQuestion() {//依赖
    switch (rand() % 5) {
    case 0:  return new Triangle(gentri());
    case 1:  return new Square(rand() % 20 + 1);
    case 2:  return new Circle(rand() % 20 + 1);
    case 3: {
        int t = rand() % 10 + 1;           
        int b = t + rand() % 10 + 1;      
        int h = rand() % 10 + 1;         
        return new Trapezoid(t, b, h);
      }
    default: {
        int l = rand() % 20 + 1;             
        int w = rand() % 20 + 1;             
        return new Rectangle(l, w);
    }
    }
}
static vector<Record> loadHistory(const string& filename) {//回读历史记录
    vector<Record> recs;//存放记录
    ifstream file(filename);         
    string line, block;
    bool inBlock = false;//是否处于一条记录内部

    while (getline(file, line)) {//启动时把 score.txt 按「===== 开头分块」读回内存
        if (line.rfind("=====", 0) == 0) {
            if (inBlock && !block.empty()) recs.push_back({ block });
            block = line + "\n";
            inBlock = true;
        }
        else if (inBlock) {
            
            if (line.rfind("正确:", 0) == 0 || line.rfind("时间:", 0) == 0 ||
                line.find("------------------------") == 0) continue;
            block += line + "\n";
        }
    }
    if (inBlock && !block.empty()) recs.push_back({ block });
    return recs;
}

static void browseRecords(const vector<Record>& records) {//翻页
    if (records.empty()) { cout << "暂无做题记录。" << endl; return; }
    int cur = 0;
    string cmd;                      
    cout << "\n===== 查看已做题目（n 下一题 / p 上一题 / 题号 / 0 返回）=====" << endl;
    while (true) {
        cout << "\n--- 第 " << cur + 1 << " / " << records.size() << " 条 ---" << endl;
        cout << records[cur].block;
        cout << "请输入（n / p / 题号 / 0 返回）：";
        if (!(cin >> cmd) || cmd == "0") break;
        if (cmd == "n")      cur = (cur + 1) % (int)records.size();
        else if (cmd == "p") cur = (cur - 1 + (int)records.size()) % (int)records.size();
        else {
            int k = atoi(cmd.c_str());
            if (k >= 1 && k <= (int)records.size()) cur = k - 1;
            else cout << "无效输入，请重新输入。" << endl;
        }
    }
}
void saveScore(const string& filename, int correct, int total) {//保存成绩
    ofstream file(filename, ios::app);//文件写入
    if (!file) {// 检查文件是否成功打开
        cout << "无法打开成绩文件！" << endl;
        return;
    }
    time_t now = time(nullptr);//获取当前时间戳
    file << "时间：" << ctime(&now);
    file << "正确：" << correct << "/" << total << endl;
    file << "------------------------" << endl;
    file.close();                        // 关闭文件
    cout << "成绩已保存到文件 " << filename << endl;
}

int main() {
    srand((unsigned int)time(nullptr));
    int qc;//题目数量
    cout << "===== 几何图形练习系统 =====" << endl;//菜单
    cout << "正在读取历史做题记录..." << endl;
    vector<Record> records = loadHistory("score.txt");   // 读：旧题回内存
    cout << "已读取 " << records.size() << " 条历史记录" << endl;

    while (true) {
        cout << "\n1 开始答题（结果写入 score.txt）" << endl;
        cout << "2 查看已做题目（上一题 / 下一题）" << endl;
        cout << "0 退出系统" << endl;
        cout << "请选择：";
        string choice;
        if (!(cin >> choice)) return 1;
        if (choice == "0") return 0;
        if (choice == "2") { browseRecords(records); continue; }  // 系统内看
        if (choice == "1") break;
        cout << "无效输入，请重新选择。" << endl;
    }

    cout << "请输入练习题目数量：";
    
    if (!(cin >> qc) || qc <= 0) { cout << "题目数量必须是正整数。" << endl; return 1; }

    srand((unsigned int)time(nullptr));       

    vector<Shape*>questions;//题目;组合
    for (int i = 0; i < qc; ++i) {    
        questions.push_back(makeQuestion());
    }
    questions.reserve(qc);
    int correctCount = 0;//总分

    cout << "\n开始答题 :" << endl;
   
    for (int i = 0; i < qc; ++i) {
        //取出当前题目
        Shape* p = questions[i];
        string topic = p->describe();//先存进局部变量 topic用于.txt
        cout << topic << endl;

        //计算正确答案
        double cA= p->calare();//正确面积
        double cc = p->calcc();//正确周长
        string gt = p->gettype();

        // 获取用户输入的面积和周长,类型
        double userArea, userPerimeter;string userType;
        cout << "请输入面积：";
        cin >> userArea;
        cout << "请输入周长：";
        cin >> userPerimeter;
        cout << "请输入类型：";
        cin >> userType;

        //判断对错
        bool areaCorrect = (userArea == cA);
        bool perimeterCorrect = (userPerimeter == cc);
        bool typeCorrect = (userType == gt);

        if (areaCorrect && perimeterCorrect && typeCorrect) {
            cout << "正确！" << endl;
            correctCount++; 
        }
        else {
            cout << "错误！" << endl;
            if (!areaCorrect)
                cout << "面积错误，正确答案为：" << cA << endl;
            if (!perimeterCorrect)
                cout << "周长错误，正确答案为：" << cc << endl;
            if(!typeCorrect)
                cout << "类型错误，正确答案为：" << gt << endl;
        }
        
        {
            ostringstream os;                       // 拼一整块，ostringstream 格式独立
            os << "===== 题目记录 =====" << endl;
            os << topic << endl;
            os << "正确答案：面积 " << (int)cA << "，周长 " << (int)cc
                << "，类型 " << gt << endl;
            os << "你的答案：面积 " << userArea << "，周长 " << userPerimeter
                << "，类型 " << userType << endl;
            os << "结果："
                << (areaCorrect && perimeterCorrect && typeCorrect ? "正确" : "错误") << endl;

            Record rec; rec.block = os.str();
            records.push_back(rec);                 //立刻可翻

            ofstream file("score.txt", ios::app);   
            if (file) file << rec.block << endl;    // 作用域结束自动关，不抢 saveScore
        }
        
    }

    // 输出最终成绩
    cout << "\n答题结束 " << endl;
    cout << "答对题数：" << correctCount << " / " << qc << endl;
    cout << "总分：" << correctCount << " 分（每题1分）" << endl;
    saveScore("score.txt", correctCount, qc);

    cout << "\n本轮答题结束，是否查看已做题目？(y/n)：";
    char ch; cin >> ch;
    if (ch == 'y' || ch == 'Y') browseRecords(records);   // 系统内看

    for (Shape* p : questions) delete p;
    return 0;
}
