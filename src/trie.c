#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/trie.h"

TrieNode* trie_create_node() {
    TrieNode* node = (TrieNode*)malloc(sizeof(TrieNode));
    node->is_end_of_word = false;
    node->ref_id = -1;
    for (int i = 0; i < ALPHABET_SIZE; i++) node->children[i] = NULL;
    return node;
}

void trie_insert(TrieNode* root, const char* key, int ref_id) {
    TrieNode* curr = root;
    for (int i = 0; key[i] != '\0'; i++) {
        unsigned char idx = (unsigned char)tolower(key[i]);
        if (idx >= ALPHABET_SIZE) continue;
        if (!curr->children[idx]) curr->children[idx] = trie_create_node();
        curr = curr->children[idx];
    }
    curr->is_end_of_word = true;
    curr->ref_id = ref_id;
}

static void trie_dfs_print(TrieNode* node, char* buffer, int depth) {
    if (!node) return;
    if (node->is_end_of_word) {
        buffer[depth] = '\0';
        printf("  -> %s (ID: %d)\n", buffer, node->ref_id);
    }
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i]) {
            buffer[depth] = (char)i;
            trie_dfs_print(node->children[i], buffer, depth + 1);
        }
    }
}

void trie_autocomplete(TrieNode* root, const char* prefix) {
    TrieNode* curr = root;
    char buffer[128];
    int len = strlen(prefix);
    for (int i = 0; i < len; i++) {
        unsigned char idx = (unsigned char)tolower(prefix[i]);
        if (idx >= ALPHABET_SIZE || !curr->children[idx]) {
            printf("Eslesen kayit bulunamadi.\n");
            return;
        }
        buffer[i] = (char)idx;
        curr = curr->children[idx];
    }
    trie_dfs_print(curr, buffer, len);
}

void trie_free(TrieNode* root) {
    if (!root) return;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (root->children[i]) trie_free(root->children[i]);
    }
    free(root);
}