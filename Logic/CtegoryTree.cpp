#include "CategoryTree.h"
#include "Utils.h"

CategoryTree::CategoryTree() : root_(nullptr) { resetToDefaults(); }
CategoryTree::~CategoryTree() { destroy(root_); }

void CategoryTree::destroy(Node* n) {
    if (!n) return; 
    for (int i = 0; i < n->children.size(); ++i) destroy(n->children[i]);
    delete n;
}

void CategoryTree::clearToRoot() {
    destroy(root_);
    root_ = new Node;
    root_->name = "All";
}

void CategoryTree::resetToDefaults() {
    clearToRoot();
    const char* tops[] = {"Food", "Transport", "Bills", "Education", "Entertainment", "Health", "Shopping", "Other"};
    for (const char* t : tops) add("All", t);
    add("Food", "Groceries");
    add("Food", "Dining Out");
    add("Transport", "Fuel");
    add("Transport", "Public Transport");
    add("Bills", "Electricity");
    add("Bills", "Internet");
    add("Bills", "Rent");
}

CategoryTree::Node* CategoryTree::find(Node* n, const std::string& name) {
    if (util::toLower(n->name) == util::toLower(name)) return n;
    for (int i = 0; i < n->children.size(); ++i) {
        Node* r = find(n->children[i], name);
        if (r) return r;
    }
    return nullptr;
}

bool CategoryTree::add(const std::string& parent, const std::string& name) {
    Node* p = find(root_, parent);
    if (!p || find(root_, name)) return false;   // unknown parent or duplicate name
    Node* c = new Node;
    c->name = name;
    p->children.push(c);
    return true;
}

bool CategoryTree::contains(const std::string& name) const { return find(root_, name) != nullptr; }

void CategoryTree::flattenRec(Node* n, int depth, DynamicArray<ReportRow>& out) {
    ReportRow r;
    r.name = n->name;
    r.depth = depth;
    out.push(r);
    for (int i = 0; i < n->children.size(); ++i) flattenRec(n->children[i], depth + 1, out);
}
void CategoryTree::flatten(DynamicArray<ReportRow>& out) const { flattenRec(root_, 0, out); }

void CategoryTree::collectRec(Node* n, DynamicArray<std::string>& out) {
    out.push(n->name);
    for (int i = 0; i < n->children.size(); ++i) collectRec(n->children[i], out);
}
void CategoryTree::subtreeNames(const std::string& name, DynamicArray<std::string>& out) const {
    Node* n = find(root_, name);
    if (n) collectRec(n, out);
}

double CategoryTree::rollupRec(Node* n, int depth, const HashMap<double>& totals, DynamicArray<ReportRow>& out) {
    int idx = out.size();
    ReportRow r;
    r.name = n->name;
    r.depth = depth;
    out.push(r);
    double sum = 0;
    const double* own = totals.get(n->name);
    if (own) sum += *own;
    for (int i = 0; i < n->children.size(); ++i) sum += rollupRec(n->children[i], depth + 1, totals, out);
    out[idx].amount = sum;
    return sum;
}
double CategoryTree::rollup(const HashMap<double>& totals, DynamicArray<ReportRow>& out) const {
    return rollupRec(root_, 0, totals, out);
}

void CategoryTree::linesRec(Node* n, DynamicArray<std::string>& out) {
    for (int i = 0; i < n->children.size(); ++i) {
        out.push(n->name + "|" + n->children[i]->name);
        linesRec(n->children[i], out);
    }
}
void CategoryTree::toLines(DynamicArray<std::string>& out) const { linesRec(root_, out); }
