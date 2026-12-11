
#include <cstdio>
#include "DynamicArray.h"
#include "Utils.h"

static int failed = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failed; } } while (0)

int main() {
    // ---- DynamicArray ----
    DynamicArray<int> a;
    for (int i = 0; i < 100; ++i) a.push(i);          // forces several resizes
    CHECK(a.size() == 100 && a[0] == 0 && a[99] == 99);
    a.insertAt(0, -1);
    CHECK(a.size() == 101 && a[0] == -1 && a[1] == 0);
    a.removeAt(0);
    CHECK(a.size() == 100 && a[0] == 0);
    DynamicArray<int> b = a;                            // copy constructor
    b[0] = 42;
    CHECK(a[0] == 0 && b[0] == 42);
    a.clear();
    CHECK(a.empty());

    // ---- Utils ----
    CHECK(util::isValidDate("2026-02-28"));
    CHECK(!util::isValidDate("2026-02-30"));
    CHECK(util::isValidDate("2028-02-29"));             // leap year
    CHECK(!util::isValidDate("2026-13-01"));
    CHECK(!util::isValidDate("26-1-1"));
    CHECK(util::containsNoCase("Weekly Groceries", "groc"));
    CHECK(!util::containsNoCase("Fuel", "rent"));
    CHECK(util::monthOf("2026-11-05") == "2026-11");
    CHECK(util::hashPassword("abc") == util::hashPassword("abc"));
    CHECK(util::hashPassword("abc") != util::hashPassword("abd"));
    CHECK(util::sanitize("a|b\nc") == "a/b c");
    CHECK(util::trim("  hi  ") == "hi");
    DynamicArray<std::string> parts = util::split("1|sara||x", '|');
    CHECK(parts.size() == 4 && parts[2].empty() && parts[3] == "x");
    CHECK(util::money(12.5) == "12.50");

    std::printf(failed ? "%d check(s) FAILED\n" : "test_foundation: ALL PASSED\n", failed);
    return failed ? 1 : 0;
}
