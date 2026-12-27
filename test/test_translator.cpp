#include "translator.h"
#include <gtest.h>

TEST(Translator, converts_to_postfix)
{
  EXPECT_EQ("1 2 3 * +", Translator::toPostfix("1+2*3"));
  EXPECT_EQ("1 2 + 3 *", Translator::toPostfix("(1+2)*3"));
}

TEST(Translator, respects_priority_and_order)
{
  EXPECT_DOUBLE_EQ(7, Translator::calculate("1 + 2 * 3"));
  EXPECT_DOUBLE_EQ(3, Translator::calculate("10-4-3"));
  EXPECT_DOUBLE_EQ(2, Translator::calculate("16/4/2"));
}

TEST(Translator, supports_unary_minus_and_fractions)
{
  EXPECT_DOUBLE_EQ(-6, Translator::calculate("-2*3"));
  EXPECT_DOUBLE_EQ(5, Translator::calculate("2-(-3)"));
  EXPECT_DOUBLE_EQ(4, Translator::calculate("1.5+2.5"));
}

TEST(Translator, throws_on_wrong_expression)
{
  const char* bad[] = { "", "1+", "*2", "(1+2", "1+2)", "2 3", "1..2", ".", "a+1", "()" };
  for (const char* s : bad)
    EXPECT_THROW(Translator::calculate(s), std::invalid_argument) << s;
}

TEST(Translator, throws_on_division_by_zero)
{
  EXPECT_THROW(Translator::calculate("1/(2-2)"), std::domain_error);
}
