#include "translator.h"
#include <gtest.h>

TEST(Stack, returns_elements_in_reverse_order)
{
  Stack<int> s;
  s.push(1);
  s.push(2);
  EXPECT_EQ(2, s.pop());
  EXPECT_EQ(1, s.pop());
  EXPECT_TRUE(s.empty());
}

TEST(Stack, top_does_not_remove_element)
{
  Stack<int> s;
  s.push(7);
  EXPECT_EQ(7, s.top());
  EXPECT_EQ(1u, s.size());
}

TEST(Stack, throws_when_empty)
{
  Stack<int> s;
  EXPECT_ANY_THROW(s.pop());
}
