#pragma once
#include <string>
#include "DynamicArray.h"
#include "HashMap.h"
#include "Models.h"

// General tree: "All" -> categories -> sub-categories.
// Traversals are recursive.
class CategoryTree {
public:
    struct Node {
        std::string name;
        DynamicArray<Node*> children;
    };

    CategoryTree();
    ~CategoryTree();
    CategoryTree(const CategoryTree&) = delete;
    CategoryTree& operator=(const CategoryTree&) = delete;

    void clearToRoot();
    void resetToDefaults();
    bool add(const std::string& parent, const std::string& name);
    bool contains(const std::string& name) const;

    // pre-order traversal: name + depth of every node
    void flatten(DynamicArray<ReportRow>& out) const;
    // name of a category and all its descendants
    void subtreeNames(const std::string& name, DynamicArray<std::string>& out) const;
    // totals rolled up from children to parents (post-order recursion)
    double rollup(const HashMap<double>& totals, DynamicArray<ReportRow>& out) const;
    // "parent|child" lines for saving
    void toLines(DynamicArray<std::string>& out) const;

private:
    Node* root_;
    static void destroy(Node* n);
    static Node* find(Node* n, const std::string& name);
    static void flattenRec(Node* n, int depth, DynamicArray<ReportRow>& out);
    static void collectRec(Node* n, DynamicArray<std::string>& out);
    static double rollupRec(Node* n, int depth, const HashMap<double>& totals, DynamicArray<ReportRow>& out);
    static void linesRec(Node* n, DynamicArray<std::string>& out);
};
