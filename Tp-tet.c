#include <stdio.h>
#include <stdlib.h>

// Définition de la structure d'un nœud
typedef struct Node {
    int data;
    struct Node *prev; 
    struct Node *next; 
} Node;

Node* CreationDeNoeud(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void ListeCirculaire(Node* head) {
    if (head == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    Node* current = head;
    printf("Liste circulaire: ");
    do {
        printf("%d ", current->data);
        current = current->next;
    } while (current != head);
    printf("(-> Tête)\n");
}

void InsereALaTeteListe(Node** head_ref, int new_data) {
    Node* newNode = CreationDeNoeud(new_data);

    if (*head_ref == NULL) {
        newNode->next = newNode; // Pointe sur lui-même
        newNode->prev = newNode; // Pointe sur lui-même
    } else {
        Node* tail = (*head_ref)->prev; 

        newNode->next = *head_ref;
        newNode->prev = tail;

        (*head_ref)->prev = newNode; 
        tail->next = newNode;        
    }
    
    *head_ref = newNode;
    printf("Insertion de %d en tête.\n", new_data);
}

void InsereALaQueueListe(Node** head_ref, int new_data) {
    Node* newNode = CreationDeNoeud(new_data);

    if (*head_ref == NULL) {
        newNode->next = newNode; // Pointe sur lui-même
        newNode->prev = newNode; // Pointe sur lui-même
        *head_ref = newNode;
        printf("Insertion de %d en queue (liste vide).\n", new_data);
        return;
    }

    Node* tail = (*head_ref)->prev; 

    newNode->next = *head_ref;
    newNode->prev = tail;

    (*head_ref)->prev = newNode; 
    tail->next = newNode;        
    
    printf("Insertion de %d en queue.\n", new_data);
}


int main() {
    Node* head = NULL;

    printf("--- Démonstration: Insertion dans une Liste Doublement Chaînée Circulaire ---\n");

    // 1. Insertion en tête dans une liste vide
    InsereALaTeteListe(&head, 10);
    ListeCirculaire(head); 

    // 2. Insertion en queue
    InsereALaQueueListe(&head, 30);
    ListeCirculaire(head); 

    // 3. Insertion en tête
    InsereALaTeteListe(&head, 5);
    ListeCirculaire(head); 

    // 4. Insertion en queue
    InsereALaQueueListe(&head, 40);
    ListeCirculaire(head); 
    
    printf("Tête (%d). Précédent de la Tête (Queue) : %d\n", head->data, head->prev->data);

    if (head != NULL) {
        Node *current = head->next;
        Node *temp;
        head->prev->next = NULL; 
        head->prev = NULL;

        while(current != NULL) {
            temp = current;
            current = current->next;
            free(temp);
        }
        free(head);
        head = NULL;
    }

    return 0;
}