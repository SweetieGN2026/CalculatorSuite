#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>

// 中缀表达式转后缀表达式
std::string toPostfix(const std::string& expression);
// 计算后缀表达式，返回结果
double calculatePostfix(const std::string& postfix);

#endif