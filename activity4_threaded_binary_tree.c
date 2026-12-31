/* Activity 4: Inorder Threaded Binary Tree */
#include <stdio.h>
#include <stdlib.h>

typedef struct TNode {
    int data;
    struct TNode *left, *right;
    int ltag, rtag; /* 0 = child link, 1 = thread */
} TNode;

TNode *newNode(int value) {
    TNode *n = (TNode *)malloc(sizeof(TNode));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->data = value; n->left = n->right = NULL;
    n->ltag = n->rtag = 0;
    return n;
}
void makeThreads(TNode *root, TNode **previous) {
    if (!root) return;
    makeThreads(root->left, previous);
    if (root->left == NULL) {
        root->left = *previous;
        root->ltag = 1;
    }
    if (*previous != NULL && (*previous)->right == NULL) {
        (*previous)->right = root;
        (*previous)->rtag = 1;
    }
    *previous = root;
    makeThreads(root->right, previous);
}
TNode *leftMost(TNode *node) {
    if (!node) return NULL;
    while (node->ltag == 0 && node->left != NULL) node = node->left;
    return node;
}
void inorderThreaded(TNode *root) {
    TNode *cur = leftMost(root);
    while (cur != NULL) {
        printf("%d ", cur->data);
        if (cur->rtag == 1) cur = cur->right;
        else cur = leftMost(cur->right);
    }
}
void freeOriginalTree(TNode *root) {
    if (!root) return;
    if (root->ltag == 0) freeOriginalTree(root->left);
    if (root->rtag == 0) freeOriginalTree(root->right);
    free(root);
}
int main(void) {
    /* Example tree:       10
                         /    \\
                        5      15
                       / \\       \\
                      2   7       20
    */
    TNode *root = newNode(10);
    root->left = newNode(5); root->right = newNode(15);
    root->left->left = newNode(2); root->left->right = newNode(7);
    root->right->right = newNode(20);
    TNode *previous = NULL;
    makeThreads(root, &previous);
    if (previous) { previous->right = NULL; previous->rtag = 1; }
    printf("Inorder traversal using threads: ");
    inorderThreaded(root);
    printf("\n");
    freeOriginalTree(root);
    return 0;
}