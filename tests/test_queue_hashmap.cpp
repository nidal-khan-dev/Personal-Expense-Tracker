
#include <cstdio>
#include <string>
#include "Queue.h"
#include "HashMap.h"

static int failed = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failed; } } while (0)

int main() {
    Queue<int> q;
    for (int i = 1; i <= 20; ++i) q.enqueue(i);         // more than the start capacity: it grows
    CHECK(q.size() == 20 && q.at(0) == 1 && q.at(19) == 20);
    int v = 0;
    CHECK(q.dequeue(v) && v == 1);                      // first in, first out
    CHECK(q.dequeue(v) && v == 2);
    q.enqueue(21);                                      // wraps around the circular array
    CHECK(q.size() == 19 && q.at(18) == 21);
    q.clear();
    CHECK(q.empty() && !q.dequeue(v));

    HashMap<double> m;
    m.put("Food", 100);
    m.put("Fuel", 50);
    m.add("Food", 25);                                  // value += 25
    m.add("Rent", 10);                                  // creates the key
    CHECK(m.size() == 3);
    CHECK(m.get("Food") && *m.get("Food") == 125);
    CHECK(m.contains("Rent") && !m.contains("Gym"));
    CHECK(m.remove("Fuel") && !m.remove("Fuel"));
    CHECK(m.size() == 2);
    for (int i = 0; i < 500; ++i) m.put("key" + std::to_string(i), i);   // forces rehashing
    CHECK(m.size() == 502);
    CHECK(*m.get("key499") == 499 && *m.get("Food") == 125);
    CHECK(m.keys().size() == 502);
    m.clear();
    CHECK(m.size() == 0);

    std::printf(failed ? "%d check(s) FAILED\n" : "test_queue_hashmap: ALL PASSED\n", failed);
    return failed ? 1 : 0;
}
