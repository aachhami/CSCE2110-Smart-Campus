// General department tree with ordered children. Author: Anup, Connor.
#pragma once
#include "Input.h"
#include <queue>

class DepartmentTree {
    struct Node {
        std::string name;
        std::size_t parent, depth;
        std::vector<std::size_t> children;
    };
    std::vector<Node> nodes;
    // Match department names without changing displayed spelling.
    std::size_t find(const std::string& name) const {
        auto wanted = key(name);
        for (std::size_t i = 0; i < nodes.size(); ++i)
            if (key(nodes[i].name) == wanted) return i;
        return nodes.size();
    }
public:
    // Determine whether the next addition creates the root.
    bool empty() const { return nodes.empty(); }
    // Check interactive names before asking for a parent.
    bool contains(const std::string& name) const { return find(name) != nodes.size(); }
    // Insert only after the specified parent has been accepted.
    std::string add(const std::string& name, const std::string& parent) {
        if (trim(name).empty()) return "blank department name";
        if (contains(name)) return "duplicate department";
        if (empty()) {
            if (key(parent) != "NONE") return "first department must use NONE as parent";
            nodes.push_back({trim(name), 0, 0, {}});
        } else {
            auto p = find(parent);
            if (p == nodes.size()) return "unknown parent " + parent;
            auto child = nodes.size();
            nodes.push_back({trim(name), p, nodes[p].depth + 1, {}});
            nodes[p].children.push_back(child);
        }
        return "";
    }
    // Show parent, direct child count, and depth.
    void search(const std::string& name) const {
        if (empty()) { std::cout << "No departments.\n"; return; }
        auto i = find(name);
        if (i == nodes.size()) { std::cout << "Department not found: " << name << '\n'; return; }
        const auto& n = nodes[i];
        std::cout << "Name: " << n.name << "\nParent: " << (i ? nodes[n.parent].name : "None")
                  << "\nChildren: " << n.children.size() << "\nDepth: " << n.depth << '\n';
    }
    // Push children in reverse so the first child is processed first.
    void preorder(bool indent) const {
        if (empty()) { std::cout << "No departments.\n"; return; }
        std::vector<std::size_t> stack{0};
        while (!stack.empty()) {
            const auto& n = nodes[stack.back()];
            stack.pop_back();
            if (indent) std::cout << std::string(4 * n.depth, ' ');
            std::cout << n.name << '\n';
            stack.insert(stack.end(), n.children.rbegin(), n.children.rend());
        }
    }
        // Visit children in insertion order before printing their parent.
    void postorder() const {
        if (empty()) {
            std::cout << "No departments.\n";
            return;
        }

        struct Frame {
            std::size_t node;
            std::size_t nextChild;
        };

        std::vector<Frame> stack{{0, 0}};
        while (!stack.empty()) {
            const auto index = stack.back().node;
            const auto next = stack.back().nextChild;

            if (next < nodes[index].children.size()) {
                ++stack.back().nextChild;
                stack.push_back({nodes[index].children[next], 0});
            } else {
                std::cout << nodes[index].name << '\n';
                stack.pop_back();
            }
        }
    }

    // Use a queue to visit departments one level at a time.
    void levelorder() const {
        if (empty()) {
            std::cout << "No departments.\n";
            return;
        }

        std::queue<std::size_t> pending;
        pending.push(0);

        while (!pending.empty()) {
            const auto index = pending.front();
            pending.pop();

            std::cout << nodes[index].name << '\n';
            for (const auto child : nodes[index].children) {
                pending.push(child);
            }
        }
    }

    // Count departments and leaves; height is the maximum edge depth.
    void statistics() const {
                if (empty()) {
            std::cout << "No departments.\n";
        }
        std::size_t leaves = 0;
        std::size_t height = 0;

        for (const auto& node : nodes) {
            if (node.children.empty()) {
                ++leaves;
            }
            if (node.depth > height) {
                height = node.depth;
            }
        }

        std::cout << "Total departments: " << nodes.size() << '\n';
        std::cout << "Leaf departments: " << leaves << '\n';
        if (empty()) {
            std::cout << "Height: N/A\n";
        } else {
            std::cout << "Height: " << height << '\n';
        }
    }
};
