#include <iostream>
#include <cstddef>

//No Fake / No Loop

template< class T >
struct BiList
{
  T val;
  BiList< T > * next;
  BiList< T > * prev;
};

/*
ЗАДАЧА № 1
НЕЯВНЫЙ ИНТЕРФЕЙС ДЛЯ T:
-Конструктор копирования
-Оператор присваивания
-Деструктор
*/

/*
ЗАДАЧА № 2
*/

template< class T >
BiList< T > * makeNode(const T & value);

template< class T >
BiList< T > * pushBack(BiList< T > * & head, BiList< T > * tail, const T & value);

template< class T >
BiList< T > * pushFront(BiList< T > * & tail, BiList< T > * head, const T & value);

template< class T >
BiList< T > * popFront(BiList< T > * head) noexcept;

template< class T >
BiList< T > * popBack(BiList< T > * tail) noexcept;

template< class T >
BiList< T > * eraseAfter(BiList< T > * pos, BiList< T > * tail) noexcept;

template< class T >
BiList< T > * insertAfter(BiList< T > * pos, BiList< T > * tail, const T & value);

template< class T, class F >
F traverse(BiList< T > * head, BiList< T > * tail, F f);

template< class T, class F >
F traverseBack(BiList< T > * tail, BiList< T > * head, F f);

template< class T >
void clearList(BiList< T > * head) noexcept;

template< class T >
void convert(const T * arr, size_t size, BiList< T > * & head, BiList< T > * & tail);

/*
ЗАДАЧА № 3
*/

template< class T >
BiList< T > * makeNode(const T & value)
{
  BiList< T > * node = new BiList< T >;
  node->val = value;
  node->next = nullptr;
  node->prev = nullptr;
  return node;
}

template< class T >
BiList< T > * pushBack(BiList< T > * & head, BiList< T > * tail, const T & value)
{
  BiList< T > * node = makeNode(value);
  if (tail == nullptr)
  {
    head = node;
    return node;
  }
  tail->next = node;
  node->prev = tail;
  return node;
}

template< class T >
BiList< T > * pushFront(BiList< T > * & tail, BiList< T > * head, const T & value)
{
  BiList< T > * node = makeNode(value);
  if (head == nullptr)
  {
    tail = node;
    return node;
  }
  node->next = head;
  head->prev = node;
  return node;
}

template< class T >
BiList< T > * insertAfter(BiList< T > * pos, BiList< T > * tail, const T & value)
{
  if (pos == nullptr)
  {
    return tail;
  }
  BiList< T > * node = makeNode(value);
  node->next = pos->next;
  node->prev = pos;
  if (pos->next != nullptr)
  {
    pos->next->prev = node;
  }
  pos->next = node;
  if (pos == tail)
  {
    return node;
  }
  return tail;
}

template< class T >
BiList< T > * popFront(BiList< T > * head) noexcept
{
  if (head == nullptr)
  {
    return nullptr;
  }
  BiList< T > * newHead = head->next;
  if (newHead != nullptr)
  {
    newHead->prev = nullptr;
  }
  delete head;
  return newHead;
}

template< class T >
BiList< T > * popBack(BiList< T > * tail) noexcept
{
  if (tail == nullptr)
  {
    return nullptr;
  }
  BiList< T > * newTail = tail->prev;
  if (newTail != nullptr)
  {
    newTail->next = nullptr;
  }
  delete tail;
  return newTail;
}

template< class T >
BiList< T > * eraseAfter(BiList< T > * pos, BiList< T > * tail) noexcept
{
  if (pos == nullptr || pos->next == nullptr)
  {
    return tail;
  }
  BiList< T > * toDelete = pos->next;
  pos->next = toDelete->next;
  if (toDelete->next != nullptr)
  {
    toDelete->next->prev = pos;
  }
  BiList< T > * newTail = (toDelete == tail) ? pos : tail;
  delete toDelete;
  return newTail;
}

template< class T >
void clearList(BiList< T > * head) noexcept
{
  while (head != nullptr)
  {
    BiList< T > * next = head->next;
    delete head;
    head = next;
  }
}

template< class T, class F >
F traverse(BiList< T > * head, BiList< T > * const tail, F f)
{
  BiList< T > * curr = head;
  while (curr != nullptr)
  {
    f(curr->val);
    if (curr == tail)
    {
      break;
    }
    curr = curr->next;
  }
  return f;
}

template< class T, class F >
F traverseBack(BiList< T > * tail, BiList< T > * const head, F f)
{
  BiList< T > * curr = tail;
  while (curr != nullptr)
  {
    f(curr->val);
    if (curr == head)
    {
      break;
    }
    curr = curr->prev;
  }
  return f;
}

/*
ЗАДАЧА № 4
*/

template< class T >
void convert(const T * arr, const size_t size, BiList< T > * & head, BiList< T > * & tail)
{
  head = nullptr;
  tail = nullptr;
  try
  {
    for (size_t i = 0; i < size; ++i)
    {
      tail = pushBack(head, tail, arr[i]);
    }
  }
  catch (...)
  {
    clearList(head);
    head = nullptr;
    tail = nullptr;
    throw;
  }
}

/*
Демонстрационная программа
*/

int main()
{
  const size_t size = 4;
  const char arr[size] = {'A', 'B', 'C', 'D'};

  BiList< char > * head = nullptr;
  BiList< char > * tail = nullptr;

  convert(arr, size, head, tail);

  auto print = [](const char c)
  {
    std::cout << "'" << c << "' ";
  };

  std::cout << "head->prev == nullptr: "
            << (head->prev == nullptr ? "YES" : "NO") << '\n';
  std::cout << "tail->next == nullptr: "
            << (tail->next == nullptr ? "YES" : "NO") << '\n';

  std::cout << "Прямой обход:   ";
  traverse(head, tail, print);
  std::cout << '\n';

  std::cout << "Обратный обход: ";
  traverseBack(tail, head, print);
  std::cout << '\n';

  tail = insertAfter(head->next, tail, 'X');
  std::cout << "После вставки X после B: ";
  traverse(head, tail, print);
  std::cout << '\n';

  tail = eraseAfter(head->next, tail);
  std::cout << "После удаления X: ";
  traverse(head, tail, print);
  std::cout << '\n';

  head = popFront(head);
  std::cout << "После popFront: ";
  traverse(head, tail, print);
  std::cout << '\n';

  tail = popBack(tail);
  std::cout << "После popBack:  ";
  traverse(head, tail, print);
  std::cout << '\n';

  clearList(head);
  head = nullptr;
  tail = nullptr;
  std::cout << "Память освобождена.\n";

  return 0;
}
