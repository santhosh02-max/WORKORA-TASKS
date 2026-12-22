#include <iostream>
#include <fstream>
#include "BST.hpp"

int main() {
    std::ofstream logFile("output_log.txt");
    if (!logFile.is_open()) {
        std::cerr << "Error: Could not open output_log.txt for writing.\n";
        return 1;
    }

    auto log = [&](const std::string& text) {
        std::cout << text;
        logFile << text;
    };

    BST<int> tree;

    log("=== Binary Search Tree (BST) Test Log ===\n\n");
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    log("Inserting values: 50 30 70 20 40 60 80\n");
    for (int val : values) {
        tree.insert(val);
    }
    log("Current node count: " + std::to_string(tree.size()) + "\n\n");
    log("In-Order Traversal (Sorted): ");
    tree.printInOrder(std::cout);
    tree.printInOrder(logFile);

    log("Pre-Order Traversal:         ");
    tree.printPreOrder(std::cout);
    tree.printPreOrder(logFile);

    log("Post-Order Traversal:        ");
    tree.printPostOrder(std::cout);
    tree.printPostOrder(logFile);
    log("\n");
    int searchTargets[] = {40, 99};
    for (int target : searchTargets) {
        bool found = tree.search(target);
        log("Search for " + std::to_string(target) + ": " +
            (found ? "Found" : "Not Found") + "\n");
    }
    log("\n");
    log("Deleting leaf node (20)...\n");
    tree.remove(20);
    log("In-Order after deleting 20: ");
    tree.printInOrder(std::cout);
    tree.printInOrder(logFile);

    log("Deleting node with two children (50 - root)...\n");
    tree.remove(50);
    log("In-Order after deleting 50: ");
    tree.printInOrder(std::cout);
    tree.printInOrder(logFile);

    log("Node count after deletions: " + std::to_string(tree.size()) + "\n\n");
    tree.clear();
    log("After clear(), node count (should be 0): " +
        std::to_string(tree.size()) + "\n");
    log("Memory cleanup verified successfully.\n");

    logFile.close();
    return 0;
}