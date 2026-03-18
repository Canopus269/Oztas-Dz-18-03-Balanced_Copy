#include <cstddef>

template< class T >
struct List
{
  T val;
  List< T >* next;
};

template< class T >
struct Vec
{
  T* data;
  size_t s;
  size_t cap;
};

template< class T >
void clear_list(List< T >* head)
{
  while (head) {
    List< T >* next = head->next;
    delete head;
    head = next;
  }
}

template< class T >
void clear_vec(Vec< List< T >* >& v)
{
  for (size_t i = 0; i < v.s; ++i) {
    clear_list(v.data[i]);
  }
  delete[] v.data;
  v.data = nullptr;
  v.s = 0;
  v.cap = 0;
}

template< class T >
Vec< List< T >* > balanced_copy(Vec< List< T >* > v, size_t k)
{
  size_t total = 0;
  for (size_t i = 0; i < v.s; ++i) {
    List< T >* curr = v.data[i];
    while (curr) {
      ++total;
      curr = curr->next;
    }
  }

  size_t new_s = 0;
  if ((total > 0) && (k > 0)) {
    new_s = (total + k - 1) / k;
  }

  Vec< List< T >* > res{ nullptr, new_s, new_s };
  res.data = new List< T >*[new_s];
  for (size_t i = 0; i < new_s; ++i) {
    res.data[i] = nullptr;
  }

  if ((total == 0) || (k == 0)) {
    return res;
  }

  size_t list_idx = 0;
  size_t elem_count = 0;
  List< T >* current_tail = nullptr;

  try {
    for (size_t i = 0; i < v.s; ++i) {
      List< T >* curr = v.data[i];
      while (curr) {
        List< T >* new_node = new List< T >;
        new_node->val = curr->val;
        new_node->next = nullptr;

        if (!res.data[list_idx]) {
          res.data[list_idx] = new_node;
          current_tail = new_node;
        }
        else {
          current_tail->next = new_node;
          current_tail = new_node;
        }

        ++elem_count;
        if (elem_count == k) {
          ++list_idx;
          elem_count = 0;
          current_tail = nullptr;
        }

        curr = curr->next;
      }
    }
  }
  catch (...) {
    clear_vec(res);
    throw;
  }

  return res;
}
