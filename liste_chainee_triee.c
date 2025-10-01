#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* InsersionListeTriee(Node* head, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode)
    {
        printf("Echec d'allocation memoire ");
        exit(1);
    }
    

    newNode->data = value;
    newNode->next = NULL;

    if (!head || head->data >= value) {
       newNode->next = head;
        return newNode;
    }

    Node* current = head;
    while (current->next && current->next->data < value) {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
    return head;
}

void AfficherListe(Node* head) {
    while (head) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    Node* head = NULL;
    int nombre;
    head = InsersionListeTriee(head, 10);
    head = InsersionListeTriee(head, 5);
    head = InsersionListeTriee(head, 20);
    head = InsersionListeTriee(head, 15);
   head = InsersionListeTriee(head, 1);
    printf("Liste initiale : ");

    AfficherListe(head);

    printf("entrez un nombre : ");
    scanf("%d", &nombre);
    head = InsersionListeTriee(head, nombre);

    AfficherListe(head);

    Node* current = head;
    while (current != NULL) {
        struct Node* temp = current;
        current = current->next;
        free(temp);
    }
    return 0;
}
