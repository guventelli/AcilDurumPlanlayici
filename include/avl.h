#ifndef AVL_H
#define AVL_H

#include <stdbool.h>

typedef struct Hospital {
    int id;
    char name[64];
    int node_id;
    int available_beds;
} Hospital;

typedef struct AVLNode {
    Hospital data;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
} AVLNode;

AVLNode* avl_insert(AVLNode* node, Hospital h);
AVLNode* avl_search(AVLNode* root, int id);
AVLNode* avl_delete(AVLNode* root, int id);
void avl_find_best_hospital(AVLNode* root, int* best_node_id, int* best_hosp_id, char* best_name);
void avl_print_inorder(AVLNode* root);
void avl_free(AVLNode* root);

#endif