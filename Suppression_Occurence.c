#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

struct Node* insertEnd(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
    if (!newNode)
    {
        printf("Echec d'allocation memoire ");
        exit(1);
    }
    
    if (head == NULL) {
        return newNode;
    }
    struct Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

struct Node* deleteOccurrences(struct Node* head, int key) {
    // Gestion du cas où la liste est vide
    if (head == NULL) {
        return NULL;
    }

    while (head != NULL && head->data == key) {
        struct Node* temp = head;
        head = head->next;
        free(temp);
    }

    struct Node* current = head;
    struct Node* prev = NULL;

    while (current != NULL) {
        if (current->data == key) {
            prev->next = current->next;
            free(current);
            current = prev->next;
        } else {
            prev = current;
            current = current->next;
        }
    }
    return head;
}

void printList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head = NULL;
    int n, value, key;

    printf("Entrez le nombre d'éléments de la liste : ");
    scanf("%d", &n);

    printf("Entrez les %d éléments : \n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        head = insertEnd(head, value);
    }

    printf("Liste initiale : ");
    printList(head);

    printf("Entrez l'élément à supprimer : ");
    scanf("%d", &key);

    head = deleteOccurrences(head, key);

    printf("Liste après suppression de %d : ", key);
    printList(head);

    struct Node* current = head;
    while (current != NULL) {
        struct Node* temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}