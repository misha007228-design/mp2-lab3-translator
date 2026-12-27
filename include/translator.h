#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>

// Динамический массив с запасом памяти
template <typename T>
class Vector
{
  T* data;
  size_t sz, cap;
public:
  explicit Vector(size_t n = 0) : data(new T[n ? n : 1]()), sz(n), cap(n ? n : 1) {}
  Vector(const Vector& v) : data(new T[v.cap]()), sz(v.sz), cap(v.cap)
  {
    for (size_t i = 0; i < sz; i++) data[i] = v.data[i];
  }
  Vector& operator=(Vector v) // копия уже сделана, остаётся поменяться
  {
    std::swap(data, v.data);
    std::swap(sz, v.sz);
    std::swap(cap, v.cap);
    return *this;
  }
  ~Vector() { delete[] data; }

  size_t size() const { return sz; }
  bool empty() const { return sz == 0; }
  T& operator[](size_t i) { return data[i]; }
  const T& operator[](size_t i) const { return data[i]; }
  T& at(size_t i)
  {
    if (i >= sz) throw std::out_of_range("Vector: bad index");
    return data[i];
  }
  void push_back(const T& value)
  {
    T copy = value; // value может ссылаться на элемент этого же вектора
    if (sz == cap)
    {
      T* bigger = new T[cap * 2]();
      for (size_t i = 0; i < sz; i++) bigger[i] = data[i];
      delete[] data;
      data = bigger;
      cap *= 2;
    }
    data[sz++] = copy;
  }
  void pop_back()
  {
    if (empty()) throw std::out_of_range("Vector is empty");
    sz--;
  }
};

template <typename T>
class Stack
{
  Vector<T> items;
public:
  bool empty() const { return items.empty(); }
  size_t size() const { return items.size(); }
  void push(const T& value) { items.push_back(value); }
  const T& top() const
  {
    if (empty()) throw std::out_of_range("Stack is empty");
    return items[items.size() - 1];
  }
  T pop()
  {
    T value = top();
    items.pop_back();
    return value;
  }
};

// Очередь на циклическом буфере
template <typename T>
class Queue
{
  Vector<T> buf;
  size_t head, count;
public:
  Queue() : buf(4), head(0), count(0) {}
  bool empty() const { return count == 0; }
  size_t size() const { return count; }
  void push(const T& value)
  {
    T copy = value;
    if (count == buf.size()) // буфер полон: увеличиваем и выпрямляем
    {
      Vector<T> bigger(count * 2);
      for (size_t i = 0; i < count; i++) bigger[i] = buf[(head + i) % count];
      buf = bigger;
      head = 0;
    }
    buf[(head + count) % buf.size()] = copy;
    count++;
  }
  T pop()
  {
    if (empty()) throw std::out_of_range("Queue is empty");
    T value = buf[head];
    head = (head + 1) % buf.size();
    count--;
    return value;
  }
};

// Очередь на двух стеках
template <typename T>
class TwoStackQueue
{
  Stack<T> in, out;
public:
  bool empty() const { return in.empty() && out.empty(); }
  size_t size() const { return in.size() + out.size(); }
  void push(const T& value) { in.push(value); }
  T pop()
  {
    if (out.empty())
      while (!in.empty()) out.push(in.pop()); // порядок переворачивается
    return out.pop();
  }
};

// Перевод в постфиксную форму и вычисление
class Translator
{
  // '~' обозначает унарный минус
  static int priority(char op)
  {
    if (op == '~') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0; // открывающая скобка
  }

  static Queue<std::string> parse(const std::string& s)
  {
    Queue<std::string> result;
    Stack<char> ops;
    bool needOperand = true; // ждём число, скобку или унарный минус
    size_t i = 0;
    while (i < s.size())
    {
      char c = s[i];
      if (std::isspace(static_cast<unsigned char>(c))) { i++; continue; }
      if (std::isdigit(static_cast<unsigned char>(c)) || c == '.')
      {
        if (!needOperand) throw std::invalid_argument("Missing operator");
        std::string num;
        int dots = 0, digits = 0;
        while (i < s.size() && (std::isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.'))
        {
          if (s[i] == '.') dots++;
          else digits++;
          num += s[i++];
        }
        if (dots > 1 || digits == 0) throw std::invalid_argument("Bad number");
        result.push(num);
        needOperand = false;
        continue;
      }
      if (c == '(')
      {
        if (!needOperand) throw std::invalid_argument("Missing operator");
        ops.push(c);
      }
      else if (c == ')')
      {
        if (needOperand) throw std::invalid_argument("Missing operand");
        while (!ops.empty() && ops.top() != '(') result.push(std::string(1, ops.pop()));
        if (ops.empty()) throw std::invalid_argument("Unpaired bracket");
        ops.pop();
      }
      else if (c == '-' && needOperand) ops.push('~');
      else if (c == '+' || c == '-' || c == '*' || c == '/')
      {
        if (needOperand) throw std::invalid_argument("Missing operand");
        while (!ops.empty() && priority(ops.top()) >= priority(c))
          result.push(std::string(1, ops.pop()));
        ops.push(c);
        needOperand = true;
      }
      else throw std::invalid_argument("Unknown symbol");
      i++;
    }
    if (needOperand) throw std::invalid_argument("Missing operand");
    while (!ops.empty())
    {
      if (ops.top() == '(') throw std::invalid_argument("Unpaired bracket");
      result.push(std::string(1, ops.pop()));
    }
    return result;
  }

public:
  static std::string toPostfix(const std::string& infix)
  {
    Queue<std::string> q = parse(infix);
    std::string res;
    while (!q.empty())
    {
      if (!res.empty()) res += ' ';
      res += q.pop();
    }
    return res;
  }

  static double calculate(const std::string& infix)
  {
    Queue<std::string> q = parse(infix);
    Stack<double> st;
    while (!q.empty())
    {
      std::string t = q.pop();
      if (t == "~") st.push(-st.pop());
      else if (t == "+" || t == "-" || t == "*" || t == "/")
      {
        double b = st.pop(), a = st.pop();
        if (t == "+") st.push(a + b);
        else if (t == "-") st.push(a - b);
        else if (t == "*") st.push(a * b);
        else
        {
          if (b == 0) throw std::domain_error("Division by zero");
          st.push(a / b);
        }
      }
      else st.push(std::stod(t));
    }
    return st.pop();
  }
};

#endif
