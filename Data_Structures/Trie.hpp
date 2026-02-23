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

//========================================================================================//
//                                                                                        //
//========================================================================================//

    void suggestHelper(TrieNode* current, std::string prefix, std::vector<std::string>& results){
        if (current->isEndOfWord) {
            results.push_back(prefix);
        }
        for (auto const& [ch, node] : current->children) {
            suggestHelper(node, prefix + ch, results);
        }
    }

//========================================================================================//
//                                                                                        //
//========================================================================================//

    std::vector<std::string> getSuggestions(std::string prefix){
        std::vector<std::string> results;
        TrieNode* current = root;
        for (char c : prefix) {
            if (current->children.find(c) == current->children.end()) {
                return results; // هیچ پیشنهادی پیدا نشد
            }
            current = current->children[c];
        }
        suggestHelper(current, prefix, results);
        return results;
    }

};


#endif