
#include <cstdio>
#include "linkedlist.h"
#include "Stack.h"

static int failed = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failed; } } while (0)

int main() {
    DoublyLinkedList<int> list;
    list.pushBack(2);
    list.pushBack(3);
    list.pushFront(1);                                  // 1 2 3
    CHECK(list.size() == 3);
    CHECK(list.head()->data == 1 && list.tail()->data == 3);
    CHECK(list.head()->next->data == 2 && list.tail()->prev->data == 2);
    int forward = 0, backward = 0;
    for (auto* n = list.head(); n; n = n->next) forward = forward * 10 + n->data;
    for (auto* n = list.tail(); n; n = n->prev) backward = backward * 10 + n->data;
    CHECK(forward == 123 && backward == 321);
    list.clear();
    CHECK(list.size() == 0 && list.head() == nullptr);

    Stack<int> s;
    CHECK(s.empty());   
    s.push(10); s.push(20); s.push(30);
    int v = 0;
    CHECK(s.pop(v) && v == 30);                         // last in, first out
    CHECK(s.pop(v) && v == 20);
    CHECK(s.size() == 1);
    s.clear();
    CHECK(s.empty() && !s.pop(v));

    std::printf(failed ? "%d check(s) FAILED\n" : "test_list_stack: ALL PASSED\n", failed);
    return failed ? 1 : 0;
}
