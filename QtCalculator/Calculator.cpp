#include "Calculator.h"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <vector>

namespace {

// 左结合优先,空格处理
int precedence(char op)
{
    switch (op)
    {
    case '+':
    case '-':
        return 1;
    case '*':
    case '/':
        return 2;
    default:
        return 0;
    }
}

} // namespace

std::string toPostfix(const std::string& expression)
{
    std::string out;
    std::stack<char> ops;
    bool pendingUnaryNeg = false; // 待输出的一元负号
    bool expectOperand = true;    // 期待下一个 token 是操作数(用于识别一元 + / -)

    // 将待处理的一元负号输出到 out(若有)
    auto emitPendingUnary = [&]() {
        if (pendingUnaryNeg)
        {
            out += "~ ";
            pendingUnaryNeg = false;
        }
    };

    for (std::size_t i = 0; i < expression.size(); ++i)
    {
        char ch = expression[i];
        if (std::isspace(static_cast<unsigned char>(ch)))
        {
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(ch)) || ch == '.')
        {
            std::string num;
            while (i < expression.size() &&
                   (std::isdigit(static_cast<unsigned char>(expression[i])) ||
                    expression[i] == '.'))
            {
                num.push_back(expression[i]);
                ++i;
            }
            --i;
            // 校验数字中不存在第二个小数点
            std::size_t firstDot = num.find('.');
            if (firstDot != std::string::npos && num.find('.', firstDot + 1) != std::string::npos)
            {
                throw std::runtime_error("非法数字: " + num);
            }
            // 数字先输出,一元负号紧随其后(-5 -> "5 ~ ")
            out += num;
            out.push_back(' ');
            emitPendingUnary();
            expectOperand = false;
        }
        else if (ch == '(')
        {
            // -( ... ) 形式:用 @ 标记括起待输出的一元负号
            if (pendingUnaryNeg)
            {
                ops.push('@');
                pendingUnaryNeg = false;
            }
            ops.push(ch);
            expectOperand = true;
        }
        else if (ch == ')')
        {
            while (!ops.empty() && ops.top() != '(')
            {
                out.push_back(ops.top());
                out.push_back(' ');
                ops.pop();
            }
            if (ops.empty())
            {
                throw std::runtime_error("括号不匹配");
            }
            ops.pop();
            // 若括号内有待输出的一元负号(@),现在输出
            if (!ops.empty() && ops.top() == '@')
            {
                out += "~ ";
                ops.pop();
            }
            expectOperand = false;
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/')
        {
            // 处理一元 + / - (如 "-5+3")
            if ((ch == '-' || ch == '+') && expectOperand)
            {
                if (ch == '-')
                    pendingUnaryNeg = true; // 一元减
                // 一元加(+5 就是 5)无需处理
                continue; // expectOperand 仍为 true
            }
            // 二元运算符
            while (!ops.empty() && ops.top() != '(' && ops.top() != '@' &&
                   precedence(ops.top()) >= precedence(ch))
            {
                out.push_back(ops.top());
                out.push_back(' ');
                ops.pop();
            }
            ops.push(ch);
            expectOperand = true;
        }
        else
        {
            throw std::runtime_error(std::string("无法识别的字符: ") + ch);
        }
    }

    // 结尾还有未输出(unbalanced)的一元负号是异常情况,忽略(中缀末尾不应出现)
    while (!ops.empty())
    {
        if (ops.top() == '(' || ops.top() == '@')
        {
            throw std::runtime_error("括号不匹配");
        }
        out.push_back(ops.top());
        out.push_back(' ');
        ops.pop();
    }
    return out;
}

double calculatePostfix(const std::string& postfix)
{
    std::stack<double> values;
    std::istringstream iss(postfix);
    std::string token;
    while (iss >> token)
    {
        // 一元负号(由 toPostfix 输出 ~)
        if (token == "~")
        {
            if (values.empty())
            {
                throw std::runtime_error("表达式不完整");
            }
            double a = values.top();
            values.pop();
            values.push(-a);
            continue;
        }
        if (token.size() == 1 &&
            (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/'))
        {
            if (values.size() < 2)
            {
                throw std::runtime_error("表达式不完整");
            }
            double b = values.top();
            values.pop();
            double a = values.top();
            values.pop();
            switch (token[0])
            {
            case '+':
                values.push(a + b);
                break;
            case '-':
                values.push(a - b);
                break;
            case '*':
                values.push(a * b);
                break;
            case '/':
                if (b == 0.0)
                {
                    throw std::runtime_error("除数为 0");
                }
                values.push(a / b);
                break;
            default:
                break;
            }
        }
        else
        {
            const char* start = token.c_str();
            char* end = nullptr;
            double val = std::strtod(start, &end);
            if (end == start)
            {
                throw std::runtime_error("非法操作数: " + token);
            }
            values.push(val);
        }
    }
    if (values.size() != 1)
    {
        throw std::runtime_error("表达式不完整");
    }
    return values.top();
}
