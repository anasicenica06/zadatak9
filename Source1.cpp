#define _CRT_SECURE_NO_WARNINGS 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

Node* create_node(int value) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) {
        perror("Greska pri alokaciji memorije");
        exit(EXIT_FAILURE);
    }
    n->data = value;
    n->left = NULL;
    n->right = NULL;
    return n;
}

/* a) Umetanje po razinama (BFS) tako da se dobije stablo kao na Slici 1 */
Node* insert(Node* root, int value) {
    Node* new_node = create_node(value);
    if (root == NULL) {
        return new_node;
    }

    Node** queue = NULL;
    int front = 0, rear = 0, capacity = 0;

    capacity = 16;
    queue = (Node**)malloc(capacity * sizeof(Node*));
    queue[rear++] = root;

    while (front < rear) {
        Node* curr = queue[front++];

        if (curr->left == NULL) {
            curr->left = new_node;
            break;
        }
        else {
            if (rear == capacity) {
                capacity *= 2;
                queue = (Node**)realloc(queue, capacity * sizeof(Node*));
            }
            queue[rear++] = curr->left;
        }

        if (curr->right == NULL) {
            curr->right = new_node;
            break;
        }
        else {
            if (rear == capacity) {
                capacity *= 2;
                queue = (Node**)realloc(queue, capacity * sizeof(Node*));
            }
            queue[rear++] = curr->right;
        }
    }

    free(queue);
    return root;
}

/* b) Zamjenjuje svaki cvor sumom svih njegovih potomaka (prije zamjene)
      i vraca ukupnu sumu podstabla (ukljucujuci staru vrijednost cvora). */
int replace(Node* root) {
    if (root == NULL) {
        return 0;
    }

    int old_value = root->data;
    int left_sum = replace(root->left);
    int right_sum = replace(root->right);

    root->data = left_sum + right_sum;
    return old_value + root->data;
}

/* Inorder ispis u datoteku */
void inorder_to_file(Node* root, FILE* fp) {
    if (root == NULL) {
        return;
    }
    inorder_to_file(root->left, fp);
    fprintf(fp, "%d ", root->data);
    inorder_to_file(root->right, fp);
}

/* Oslobadanje memorije */
void free_tree(Node* root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    const int n = 10;
    Node* root = NULL;

    /* c) Generiranje slucajnih brojeva u otvorenom rasponu (10, 90) -> [11, 89] */
    srand((unsigned int)time(NULL));

    FILE* fp = fopen("rezultati.txt", "w");
    if (!fp) {
        perror("Ne mogu otvoriti datoteku");
        return EXIT_FAILURE;
    }

    fprintf(fp, "Generirani brojevi: ");
    for (int i = 0; i < n; i++) {
        int val = (rand() % (89 - 11 + 1)) + 11;
        fprintf(fp, "%d ", val);
        root = insert(root, val);
    }
    fprintf(fp, "\n");

    /* Inorder nakon a) */
    fprintf(fp, "Inorder nakon insert (a): ");
    inorder_to_file(root, fp);
    fprintf(fp, "\n");

    /* b) Zamjena */
    replace(root);

    /* Inorder nakon b) */
    fprintf(fp, "Inorder nakon replace (b): ");
    inorder_to_file(root, fp);
    fprintf(fp, "\n");

    fclose(fp);
    free_tree(root);

    printf("Gotovo. Rezultati su spremljeni u 'rezultati.txt'.\n");
    return 0;
}