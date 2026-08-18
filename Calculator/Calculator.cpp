#include "Calculator.h"
#include <stack>
#include <map>
#include <cctype>
#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <stdexcept>

using namespace std;
string toPostfix(const string& expression)
{
    // 运算符优先级映射：数值越大优先级越高
    map<char, int> priority = {
        {'+', 1},
        {'-', 1},
        {'*', 2},
        {'/', 2}
    };

    stack<char> opStack;    // 运算符栈：存放 + - * / (
    string postfix;         // 存储生成的后缀表达式
    string numBuf;          // 数字缓冲区：拼接多位数、小数

    int len = expression.size();
    // 逐个遍历表达式中每一个字符
    for (int i = 0; i < len; ++i)
    {
        char ch = expression[i];

        // 跳过空格字符
        if (isspace(ch))
        {
            continue;
        }

        // 情况1：当前字符为数字或小数点，继续拼接数字
        if (isdigit(ch) || ch == '.')
        {
            numBuf += ch;
        }
        else
        {
            // 情况2：读到运算符/括号，先把缓冲区中完整数字写入后缀表达式
            if (!numBuf.empty())
            {
                postfix += numBuf;
                postfix += ' ';     // 添加空格，用于后续stringstream分割
                numBuf.clear();     // 清空缓冲区，准备接收下一组数字
            }

            if (ch == '(')
            {
                // 左括号：直接压入运算符栈，充当优先级屏障
                opStack.push(ch);
            }
            else if (ch == ')')
            {
                // 右括号：持续弹出运算符直到遇见左括号
                while (!opStack.empty() && opStack.top() != '(')
                {
                    postfix += opStack.top();
                    postfix += ' ';
                    opStack.pop();
                }
                opStack.pop();  // 弹出匹配的左括号，括号不进入后缀表达式，直接丢弃
            }
            else
            {
                // 情况3：当前字符为 + - * / 四则运算符
                // 规则：栈不为空、栈顶不是左括号、栈顶运算符优先级 >= 当前运算符，则持续弹出
                while (!opStack.empty() && opStack.top() != '('
                    && priority[opStack.top()] >= priority[ch])
                {
                    postfix += opStack.top();
                    postfix += ' ';
                    opStack.pop();
                }
                // 将当前运算符压入栈中等待后续处理
                opStack.push(ch);
            }
        }
    }

    // 【兜底处理】遍历结束，缓冲区可能还保存最后一组数字
    if (!numBuf.empty())
    {
        postfix += numBuf;
        postfix += ' ';
    }

    // 【兜底处理】将栈中剩余所有运算符依次弹出到后缀表达式
    while (!opStack.empty())
    {
        postfix += opStack.top();
        postfix += ' ';
        opStack.pop();
    }

    return postfix;
}
double calculatePostfix(const string& postfix)
{
    stack<double> numStack;    // 操作数栈：存放参与运算的数字
    stringstream ss(postfix);  // 字符串流，以空格分割各个token
    string token;              // 每次读取的片段：数字字符串 或 单个运算符

    // 循环读取每一个token
    while (ss >> token)
    {
        // 判断当前片段是数字（首字符为数字或小数点）
        if (isdigit(token[0]) || token[0] == '.')
        {
            double val = stod(token);  // string转double浮点数
            numStack.push(val);
        }
        else
        {
            // 当前是运算符，弹出两个操作数进行运算
            // 注意栈先进后出：先弹出的是右操作数b，后弹出的是左操作数a
            double b = numStack.top();
            numStack.pop();
            double a = numStack.top();
            numStack.pop();

            double res;
            switch (token[0])
            {
                case '+': res = a + b; break;
                case '-': res = a - b; break;
                case '*': res = a * b; break;
                case '/':
                    if (fabs(b) < 1e-12)
                    {
                        throw runtime_error("除数不能为0！");
                    }
                    res = a / b;
                    break;
                default:  res = 0;    // 非法运算符默认结果0
            }
            numStack.push(res); // 运算结果重新压回操作数栈
        }
    }

    // 遍历结束，栈中仅剩最后一个元素，即为表达式最终结果
    return numStack.top();
}