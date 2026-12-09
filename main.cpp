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
#include <cmath>
#include <ctime>//时间
#include <fstream>//文件读写，保存成绩
#include <iomanip>//格式化输出
#include <limits>//类型极限值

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
static Shape* makeQuestion() {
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
        int l = rand() % 20 + 1;             // 长 1~20
        int w = rand() % 20 + 1;             // 宽 1~20
        return new Rectangle(l, w);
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
    cout << "请输入练习题目数量";
    cin >> qc;   

    vector<Shape*>questions;//题目
    for (int i = 0; i < qc; ++i) {    
        questions.push_back(makeQuestion());
    }
    questions.reserve(qc);
    int correctCount = 0;//总分

    cout << "\n========== 开始答题 ==========" << endl;
   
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
            ofstream file("score.txt", ios::app);      // 题目回看；追加
            if (file) {
                file << "===== 第 " << i + 1 << " 题 =====" << endl;
                file << topic << endl;
                file << "正确答案：面积 " << (int)cA << "，周长 " << (int)cc
                    << "，类型 " << gt << endl;
                file << "你的答案：面积 " << userArea << "，周长 " << userPerimeter
                    << "，类型 " << userType << endl;
                file << "结果："
                    << (areaCorrect && perimeterCorrect && typeCorrect ? "正确" : "错误") << endl;//三目运算符
                file << endl;
            }
        }//让 file 在每题写完立刻析构、自动关文件
        
    }

    // 输出最终成绩
    cout << "\n========== 答题结束 ==========" << endl;
    cout << "答对题数：" << correctCount << " / " << qc << endl;
    cout << "总分：" << correctCount << " 分（每题1分）" << endl;
    saveScore("score.txt", correctCount, qc);

    for (Shape* p : questions) delete p;
    return 0;
    for (Shape* p : questions) delete p;

    return 0;
}
