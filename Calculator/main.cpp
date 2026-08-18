#include <iostream>
#include <string>
#include <exception>
#include "Calculator.h"
using namespace std;

int main()
{
    string expr;
    cout << "四则计算器（输入 exit 退出程序）" << endl;
    while (true)
    {
        cout << "请输入算式 > ";
        getline(cin, expr);

        if (expr == "exit"||expr == "quit")
        {
            cout << "程序即将退出，再见！" << endl;
            break;
        }

        // 过滤空行（直接回车情况）
        if (expr.empty())
        {
            cout << "请输入有效的算式！" << endl;
            continue;
        }

        try
        {
            string postfix = toPostfix(expr);
            double result = calculatePostfix(postfix);
            cout << "计算结果 = " << result << endl;
        }
        catch (exception& e)
        {
            cout << "错误：" << e.what() << endl;
        }
    }
    return 0;
}