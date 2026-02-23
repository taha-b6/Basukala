#ifndef TRIE_HPP
#define TRIE_HPP


#include <iostream>
#include <map>
#include <vector>
#include <string>

//=========================================================================================================//
//                                                STRUCTURE                                                //
//=========================================================================================================//


struct TrieNode{

    std::map<char, TrieNode*> children;
    bool isEndOfWord;

    TrieNode() : isEndOfWord(false) {}
};

//=========================================================================================================//
//                                               CLASS TRIE                                                //
//=========================================================================================================//

class Trie{

private:

    TrieNode* root;

public:

    Trie(){ root = new TrieNode(); }

//========================================================================================//
//                                                                                        //
//========================================================================================//

    void insert(std::string key){
        TrieNode* current = root;
        for (char c : key) {
            if (current->children.find(c) == current->children.end()) {
                current->children[c] = new TrieNode();
            }
            current = current->children[c];
        }
        current->isEndOfWord = true;
    }




};


#endif