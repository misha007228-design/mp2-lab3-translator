#include <iostream>
#include "translator.h"

int main()
{
  std::string expr;
  std::cout << "Enter expression (empty line to exit)" << std::endl;
  while (std::cout << "> " && std::getline(std::cin, expr) && !expr.empty())
  {
    try
    {
      std::cout << "Postfix: " << Translator::toPostfix(expr) << std::endl;
      double result = Translator::calculate(expr);
      std::cout << "Result: " << result << std::endl;
    }
    catch (const std::exception& e)
    {
      std::cout << "Error: " << e.what() << std::endl;
    }
  }
  return 0;
}
