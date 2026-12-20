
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

// Delete all Trie nodes.
void Trie::clear(Node* node) {
    if (node == nullptr) {
        return;
    }

    for (int i = 0; i < 26; i++) {
        clear(node->children[i]);
    }

    delete node;
}

// Insert a word.
void Trie::insert(string word) {
    if (word.empty()) {
        return;
    }

    // Convert uppercase and reject invalid letters.
    for (int i = 0; i < word.size(); i++) {

        if (word[i] >= 'A' && word[i] <= 'Z') {
            word[i] = word[i] - 'A' + 'a';
        }

        if (word[i] < 'a' || word[i] > 'z') {
            return;
        }
    }

    Node* current = root;

    for (int i = 0; i < word.size(); i++) {

        int index = word[i] - 'a';

        if (current->children[index] == nullptr) {
            current->children[index] = new Node();
        }

        current = current->children[index];
    }

    current->isEnd = true;
}

// Read words from the file.
bool Trie::loadWords(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    string word;

    while (file >> word) {
        insert(word);
    }

    file.close();
    return true;
}
