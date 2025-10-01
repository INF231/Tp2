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

struct Node* insertAtHead(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
    if (head == NULL) {
        newNode->next = newNode; 
        return newNode;
    }
    struct Node* last = head;
    while (last->next != head) {
        last = last->next;
    }
    newNode->next = head;
    last->next = newNode;
    return newNode; 
}

struct Node* insertAtTail(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
    if (head == NULL) {
        newNode->next = newNode;
        return newNode;
    }
    struct Node* last = head;
    while (last->next != head) {
        last = last->next;
    }
    newNode->next = head;
    last->next = newNode;
    return head; 
}

void printList(struct Node* head) {
    if (head == NULL) {
        printf("Liste vide\n");
        return;
    }
    struct Node* temp = head;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(tête)\n");
}

void freeList(struct Node* head) {
    if (head == NULL) return;
    struct Node* current = head;
    struct Node* last = head;
    while (last->next != head) {
        last = last->next;
    }
    last->next = NULL; 
    while (current != NULL) {
        struct Node* temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    struct Node* head = NULL;
    int n, value, choice;

    printf("Nombre d'éléments à insérer : ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Valeur à insérer : ");
        scanf("%d", &value);
        printf("1 pour tête, 2 pour queue : ");
        scanf("%d", &choice);

        if (choice == 1) {
            head = insertAtHead(head, value);
        } else if (choice == 2) {
            head = insertAtTail(head, value);
        } else {
            printf("Choix invalide, insertion en queue.\n");
            head = insertAtTail(head, value);
        }

        printf("Liste : ");
        printList(head);
    }

    freeList(head);
    return 0;
}