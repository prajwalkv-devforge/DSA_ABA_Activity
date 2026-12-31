/* Activity 7: Hashing with Linear Probing and Leftist Heap */
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10
#define EMPTY -1

int table[SIZE];
void initHash(void) { for (int i = 0; i < SIZE; i++) table[i] = EMPTY; }
int hashInsert(int key) {
    int index = key % SIZE;
    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;
        if (table[pos] == EMPTY) { table[pos] = key; return pos; }
    }
    return -1;
}
int hashSearch(int key) {
    int index = key % SIZE;
    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;
        if (table[pos] == EMPTY) return -1;
        if (table[pos] == key) return pos;
    }
    return -1;
}
void showHash(void) {
    printf("Hash table (index:value): ");
    for (int i = 0; i < SIZE; i++)
        if (table[i] != EMPTY) printf("%d:%d ", i, table[i]);
    printf("\n");
}

/* Leftist heap: null-path length of NULL is -1 */
typedef struct HeapNode {
    int key, npl;
    struct HeapNode *left, *right;
} HeapNode;
HeapNode *meld(HeapNode *a, HeapNode *b) {
    if (!a) return b;
    if (!b) return a;
    if (a->key > b->key) { HeapNode *tmp = a; a = b; b = tmp; }
    a->right = meld(a->right, b);
    int leftNpl = a->left ? a->left->npl : -1;
    int rightNpl = a->right ? a->right->npl : -1;
    if (leftNpl < rightNpl) {
        HeapNode *tmp = a->left; a->left = a->right; a->right = tmp;
    }
    a->npl = (a->right ? a->right->npl : -1) + 1;
    return a;
}
HeapNode *heapInsert(HeapNode *root, int key) {
    HeapNode *n = (HeapNode *)malloc(sizeof(HeapNode));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->key = key; n->npl = 0; n->left = n->right = NULL;
    return meld(root, n);
}
HeapNode *deleteMin(HeapNode *root) {
    if (!root) return NULL;
    HeapNode *next = meld(root->left, root->right);
    free(root); return next;
}
void heapPreorder(HeapNode *root) {
    if (!root) return;
    printf("%d ", root->key);
    heapPreorder(root->left); heapPreorder(root->right);
}
void freeHeap(HeapNode *root) {
    if (!root) return;
    freeHeap(root->left); freeHeap(root->right); free(root);
}
int main(void) {
    int keys[] = {23, 43, 13, 27, 33};
    initHash();
    for (int i = 0; i < 5; i++) hashInsert(keys[i]);
    showHash();
    printf("Search 33: index %d\n", hashSearch(33));

    HeapNode *heap = NULL;
    int heapKeys[] = {10, 4, 18, 2, 7, 15};
    for (int i = 0; i < 6; i++) heap = heapInsert(heap, heapKeys[i]);
    printf("Leftist heap preorder: "); heapPreorder(heap); printf("\n");
    if (heap) {
        printf("Delete-min: %d\n", heap->key);
        heap = deleteMin(heap);
    }
    printf("Heap after delete-min (preorder): "); heapPreorder(heap); printf("\n");
    freeHeap(heap);
    return 0;
}