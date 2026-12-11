
#include <cstdio>
#include <string>
#include "DynamicArray.h"
#include "HashMap.h"
#include "Sorting.h"
#include "CategoryTree.h"

static int failed = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failed; } } while (0)

int main() {
    DynamicArray<int> a;
    int values[] = {5, 3, 9, 1, 7, 3, 8, 2};
    for (int v : values) a.push(v);
    DynamicArray<int> b = a;
    mergeSort(a, [](int x, int y) { return x < y; });
    insertionSort(b, [](int x, int y) { return x > y; });
    CHECK(a[0] == 1 && a[7] == 9);
    CHECK(b[0] == 9 && b[7] == 1);
    bool sorted = true;
    for (int i = 1; i < a.size(); ++i) if (a[i - 1] > a[i]) sorted = false;
    CHECK(sorted);

    CategoryTree tree;                                  // default categories
    CHECK(tree.contains("Food") && tree.contains("groceries"));    // not case sensitive
    CHECK(!tree.contains("Pets"));
    CHECK(tree.add("Food", "Snacks"));
    CHECK(!tree.add("Food", "Snacks"));                 // duplicate
    CHECK(!tree.add("Nope", "X"));                      // unknown parent

    DynamicArray<std::string> names;
    tree.subtreeNames("Food", names);                   // Food + its sub-categories
    CHECK(names.size() == 4);                           // Food, Groceries, Dining Out, Snacks

    DynamicArray<ReportRow> rows;
    tree.flatten(rows);
    CHECK(rows[0].name == "All" && rows[0].depth == 0);
    CHECK(rows[1].depth == 1);

    HashMap<double> totals;
    totals.put("Groceries", 100);
    totals.put("Dining Out", 50);
    totals.put("Fuel", 30);
    DynamicArray<ReportRow> report;
    double all = tree.rollup(totals, report);
    CHECK(all == 180);
    double food = 0;
    for (int i = 0; i < report.size(); ++i) if (report[i].name == "Food") food = report[i].amount;
    CHECK(food == 150);                                 // children rolled up into the parent

    DynamicArray<std::string> lines;
    tree.toLines(lines);
    CHECK(lines.size() > 10 && lines[0] == "All|Food");

    std::printf(failed ? "%d check(s) FAILED\n" : "test_sorting_tree: ALL PASSED\n", failed);
    return failed ? 1 : 0;
}
