
#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>

class Trie {
private:
    struct Node {
        Node* children[26];
        bool isEnd;
        Node();
    };

    Node* root;

    void clear(Node* node);

public:
    Trie();
    ~Trie();

    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void insert(std::string word);
    bool loadWords(const std::string& filename);
    std::vector<std::string> patternSearch(std::string pattern) const;
};

#endif
#pragma once
