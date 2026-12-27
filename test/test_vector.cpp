#include "translator.h"
#include <gtest.h>

TEST(Vector, push_back_keeps_elements)
{
  Vector<int> v;
  for (int i = 0; i < 100; i++) v.push_back(i);
  EXPECT_EQ(100u, v.size());
  EXPECT_EQ(99, v[99]);
}

TEST(Vector, copy_has_own_memory)
{
  Vector<int> a(3);
  Vector<int> b(a);
  b[0] = 5;
  EXPECT_EQ(0, a[0]);
}

TEST(Vector, assignment_changes_size)
{
  Vector<int> a(2), b(5);
  a = b;
  EXPECT_EQ(5u, a.size());
}

TEST(Vector, throws_on_bad_access)
{
  Vector<int> v;
  EXPECT_ANY_THROW(v.at(0));
  EXPECT_ANY_THROW(v.pop_back());
}
