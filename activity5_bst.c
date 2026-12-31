/* Activity 5: Binary Search Tree - Insert, Search, Delete, Inorder */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;
Node *newNode(int key) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->key = key; n->left = n->right = NULL; return n;
}
Node *insert(Node *root, int key) {
    if (!root) return newNode(key);
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    return root; /* duplicate keys are ignored */
}
Node *search(Node *root, int key) {
    if (!root || root->key == key) return root;
    return key < root->key ? search(root->left, key) : search(root->right, key);
}
Node *minimum(Node *root) {
    while (root && root->left) root = root->left;
    return root;
}
Node *deleteKey(Node *root, int key) {
    if (!root) return NULL;
    if (key < root->key) root->left = deleteKey(root->left, key);
    else if (key > root->key) root->right = deleteKey(root->right, key);
    else {
        if (!root->left) {
            Node *r = root->right; free(root); return r;
        }
        if (!root->right) {
            Node *l = root->left; free(root); return l;
        }
        Node *succ = minimum(root->right);
        root->key = succ->key;
        root->right = deleteKey(root->right, succ->key);
    }
    return root;
}
void inorder(Node *root) {
    if (!root) return;
    inorder(root->left); printf("%d ", root->key); inorder(root->right);
}
void destroy(Node *root) {
    if (!root) return;
    destroy(root->left); destroy(root->right); free(root);
}
int main(void) {
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    Node *root = NULL;
    for (int i = 0; i < 7; i++) root = insert(root, values[i]);
    printf("Inorder: "); inorder(root); printf("\n");
    printf("Search 60: %s\n", search(root, 60) ? "Found" : "Not found");
    root = deleteKey(root, 30);
    printf("After deleting 30: "); inorder(root); printf("\n");
    destroy(root);
    return 0;
}