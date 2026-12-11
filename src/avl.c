#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/avl.h"

static int max_int(int a, int b) { return (a > b) ? a : b; }
static int height(AVLNode* n) { return n ? n->height : 0; }

static AVLNode* new_avl_node(Hospital h) {
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    node->data = h;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

static AVLNode* right_rotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max_int(height(y->left), height(y->right)) + 1;
    x->height = max_int(height(x->left), height(x->right)) + 1;
    return x;
}

static AVLNode* left_rotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max_int(height(x->left), height(x->right)) + 1;
    y->height = max_int(height(y->left), height(y->right)) + 1;
    return y;
}

static int get_balance(AVLNode* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

AVLNode* avl_insert(AVLNode* node, Hospital h) {
    if (!node) return new_avl_node(h);
    if (h.id < node->data.id)
        node->left = avl_insert(node->left, h);
    else if (h.id > node->data.id)
        node->right = avl_insert(node->right, h);
    else {
        node->data = h;
        return node;
    }

    node->height = 1 + max_int(height(node->left), height(node->right));
    int balance = get_balance(node);

    if (balance > 1 && h.id < node->left->data.id) return right_rotate(node);
    if (balance < -1 && h.id > node->right->data.id) return left_rotate(node);
    if (balance > 1 && h.id > node->left->data.id) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }
    if (balance < -1 && h.id < node->right->data.id) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }
    return node;
}

AVLNode* avl_search(AVLNode* root, int id) {
    if (!root || root->data.id == id) return root;
    if (id < root->data.id) return avl_search(root->left, id);
    return avl_search(root->right, id);
}

static AVLNode* min_value_node(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != NULL) current = current->left;
    return current;
}

AVLNode* avl_delete(AVLNode* root, int id) {
    if (!root) return root;
    if (id < root->data.id) root->left = avl_delete(root->left, id);
    else if (id > root->data.id) root->right = avl_delete(root->right, id);
    else {
        if (!root->left || !root->right) {
            AVLNode* temp = root->left ? root->left : root->right;
            if (!temp) { temp = root; root = NULL; }
            else *root = *temp;
            free(temp);
        } else {
            AVLNode* temp = min_value_node(root->right);
            root->data = temp->data;
            root->right = avl_delete(root->right, temp->data.id);
        }
    }
    if (!root) return root;

    root->height = 1 + max_int(height(root->left), height(root->right));
    int balance = get_balance(root);

    if (balance > 1 && get_balance(root->left) >= 0) return right_rotate(root);
    if (balance > 1 && get_balance(root->left) < 0) {
        root->left = left_rotate(root->left);
        return right_rotate(root);
    }
    if (balance < -1 && get_balance(root->right) <= 0) return left_rotate(root);
    if (balance < -1 && get_balance(root->right) > 0) {
        root->right = right_rotate(root->right);
        return left_rotate(root);
    }
    return root;
}

void avl_print_inorder(AVLNode* root) {
    if (!root) return;
    avl_print_inorder(root->left);
    printf("ID: %d | %-30s | Kavsak: %d | Bos Yatak: %d\n",
           root->data.id, root->data.name, root->data.node_id, root->data.available_beds);
    avl_print_inorder(root->right);
}

void avl_free(AVLNode* root) {
    if (!root) return;
    avl_free(root->left);
    avl_free(root->right);
    free(root);
}