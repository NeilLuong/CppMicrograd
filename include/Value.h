#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <memory>

class Value {
    struct Node {
        double data;
        // double grad = 0.0;
        std::vector<Value> children;
        std::string op;
        std::string label;
    };

    std::shared_ptr<Node> m_node;
public:
    Value(double d=0.0, std::vector<Value> children={}, std::string op="", std::string label="") : 
        m_node(std::make_shared<Node>(Node{d, std::move(children), std::move(op), std::move(label)}))
        {
    }

    Value(double d, std::string label) : Value(d, {}, "", std::move(label)){

    }

    friend std::ostream& operator<<(std::ostream& os, const Value& v) {
        os << "Value(value=" << v.data() << ")" << ":" << "\n";
        os << "|";
        for (auto value : v.prev()) {
            os << value.data() << "|";
        }
        return os; 
    }

    friend Value operator+(const Value& lhs, const Value& rhs) {
        return Value(lhs.data() + rhs.data(), {lhs, rhs}, "+");
    }

    friend Value operator*(const Value& lhs, const Value& rhs) {
        return Value(lhs.data() * rhs.data(), {lhs, rhs}, "*");
    }

    bool operator<(const Value& other) const {
        return m_node < other.m_node;
    }

    const std::vector<Value>& prev() const {return m_node->children; }
    double data() const {return m_node->data; }
    const std::string& op() const {return m_node->op; }
    const void* id() const { return m_node.get(); }
    const std::string& label() const { return m_node->label; }
    void set_label(std::string l) { m_node->label = std::move(l); }
};