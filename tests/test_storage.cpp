
#include <cstdio>
#include <filesystem>
#include <fstream>
#include "ExpenseManager.h"

static int failed = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++failed; } } while (0)

static bool contains(const char* path, const char* text) {
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) if (line.find(text) != std::string::npos) return true;
    return false;
}

int main() {
    std::filesystem::remove_all("test_data_storage");
    std::filesystem::create_directories("test_data_storage");
    {
        ExpenseManager m("test_data_storage/");        // first run: nothing to load
        m.save();
    }
    CHECK(contains("test_data_storage/users.txt", "admin|"));          // default admin account
    CHECK(contains("test_data_storage/categories.txt", "All|Food"));   // default categories
    {
        ExpenseManager again("test_data_storage/");    // second run: loads the files
        CHECK(again.categories().contains("Groceries"));
        CHECK(!again.loggedIn());
    }
    std::printf(failed ? "%d check(s) FAILED\n" : "test_storage: ALL PASSED\n", failed);
    return failed ? 1 : 0;
}
