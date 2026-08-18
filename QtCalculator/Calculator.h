#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>

// 将中缀表达式转为后缀表达式（逆波兰式）
std::string toPostfix(const std::string& expression);

// 计算后缀表达式的值
double calculatePostfix(const std::string& postfix);

#endif // CALCULATOR_H
