#include <iostream>
#include <vector>
#include <set>

#include "Value.h"
#include <matplot/matplot.h>

double f(double x) {
    return (3 * x * x) - (4 * x) + 5;
}

using NodePtr = const void*;

void trace(const Value& root, std::set<Value>& nodes, std::set<std::pair<Value, Value>>& edges) {
    if (nodes.find(root) == nodes.end()) {
        nodes.insert(root);
        for (const auto& child : root.prev()) {
            edges.insert({child, root});
            trace(child, nodes, edges);
        }
    }
}

void draw_dot(const Value& root, const std::string& filename = "graph") {
    std::set<Value> nodes;
    std::set<std::pair<Value, Value>> edges;
    trace(root, nodes, edges);

    std::ofstream dot(filename + ".dot");
    dot << "digraph G {\n  rankdir=LR;\n";

    auto uid = [](const Value& v) {
        return std::to_string(reinterpret_cast<uintptr_t>(v.id()));
    };

    for (const auto& n : nodes) {
        std::string id = uid(n);
        dot << "  \"" << id << "\" [label=\"{ "
            << n.label() << " | data "
            << std::fixed << std::setprecision(4) << n.data()
            << " }\", shape=record];\n";

        if (!n.op().empty()) {
            std::string op_id = id + n.op();
            dot << "  \"" << op_id << "\" [label=\"" << n.op() << "\"];\n";
            dot << "  \"" << op_id << "\" -> \"" << id << "\";\n";
        }
    }

    for (const auto& [n1, n2] : edges) {
        dot << "  \"" << uid(n1) << "\" -> \"" << uid(n2) + n2.op() << "\";\n";
    }

    dot << "}\n";
    dot.close();

    // Render SVG and open it automatically on macOS
    std::string cmd = "dot -Tsvg " + filename + ".dot -o " + filename + ".svg && open " + filename + ".svg";
    std::system(cmd.c_str());
}

using namespace std;
int main() {
    // cout << f(3.5) << endl;

    // vector<double> xs = matplot::iota(-5.0, 0.25, 4.75);
    // vector<double> ys = matplot::transform(xs, f);

    // matplot::plot(xs, ys);
    // matplot::show();

    // double h {0.001};
    // double x {3.0};
    // cout << f(x) << endl;
    // cout << f(x + h) << endl;
    // cout << f(x + h) - f(x) << endl;
    // cout << (f(x + h) - f(x)) / h << endl;

    Value a(2.0, "a"); 
    Value b(-3.0, "b");
    Value c(10.0, "c");
    Value e = a * b;
    e.set_label("e");
    Value d = e + c;
    d.set_label("d");
    draw_dot(d);
    Value f(-2.0, "f");
    Value L = d * f;
    L.set_label("L");
    cout << L << endl;

    draw_dot(L);
    return 0;
}