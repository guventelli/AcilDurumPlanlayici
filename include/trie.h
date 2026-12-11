#ifndef TRIE_H
#define TRIE_H

#include <stdbool.h>

#define ALPHABET_SIZE 128

typedef struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    bool is_end_of_word;
    int ref_id; // Kavşak veya Hastane ID'si
} TrieNode;

TrieNode* trie_create_node();
void trie_insert(TrieNode* root, const char* key, int ref_id);
void trie_autocomplete(TrieNode* root, const char* prefix);
void trie_free(TrieNode* root);

#endif