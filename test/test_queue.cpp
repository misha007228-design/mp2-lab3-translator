#include "translator.h"
#include <gtest.h>

template <typename Q>
void checkOrder()
{
  Q q;
  int next = 0, expected = 0;
  // чередуем добавление и извлечение, чтобы буфер прошёл по кругу и вырос
  for (int step = 0; step < 20; step++)
  {
    for (int i = 0; i < 3; i++) q.push(next++);
    for (int i = 0; i < 2; i++) EXPECT_EQ(expected++, q.pop());
  }
  EXPECT_EQ(20u, q.size());
  while (!q.empty()) EXPECT_EQ(expected++, q.pop());
  EXPECT_EQ(next, expected);
  EXPECT_ANY_THROW(q.pop());
}

TEST(Queue, circular_buffer_keeps_order) { checkOrder<Queue<int>>(); }
TEST(Queue, two_stacks_keep_order) { checkOrder<TwoStackQueue<int>>(); }
