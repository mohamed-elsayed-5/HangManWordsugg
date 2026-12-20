
#include "trie.h"
#include <iostream>
#include <fstream>

using namespace std;

// Initialize a node.
Trie::Node::Node() {
    isEnd = false;

    for (int i = 0; i < 26; i++) {
        children[i] = nullptr;
    }
}

// Constructor.
Trie::Trie() {
    root = new Node();
}

// Destructor.
Trie::~Trie() {
    clear(root);
}
