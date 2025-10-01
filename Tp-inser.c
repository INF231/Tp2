#include <stdio.h>
#include <stdlib.h>

// Définition de la structure d'un nœud
typedef struct Node {
    int data;
    struct Node *prev; // Pointeur vers le nœud précédent
    struct Node *next; // Pointeur vers le nœud suivant
} Node;

Node* CreationNoeud(int data) {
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

void insersionDansLaListe(Node** head_ref, int new_data) {
    Node* newNode = CreationNoeud(new_data);
    Node* current = *head_ref;

    // Cas 1: La liste est vide ou le nouvel élément est le plus petit
    if (*head_ref == NULL || (*head_ref)->data >= new_data) {
        newNode->next = *head_ref;
        if (*head_ref != NULL) {
            (*head_ref)->prev = newNode;
        }
        *head_ref = newNode;
        printf("Insertion de %d en tête.\n", new_data);
        return;
    }

    // Cas 2: Trouver la position correcte
    while (current->next != NULL && current->next->data < new_data) {
        current = current->next;
    }

    // Cas 3: Insertion au milieu ou à la queue
    newNode->next = current->next;
    
    if (current->next != NULL) {
        current->next->prev = newNode;
    }
    
    // Mise à jour des pointeurs du nœud actuel 
    newNode->prev = current;
    current->next = newNode;

    printf("Insertion de %d après %d.\n", new_data, current->data);
}

void AfficherListe(Node* head) {
    if (head == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    printf("Liste (tête -> queue): ");
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main() {
    Node* head = NULL;
    int nombre;

    printf("--- Démonstration: Insertion dans une Liste Doublement Chaînée Triée ---\n");

    // 1. Insertion dans une liste vide
    insersionDansLaListe(&head, 20); 
    AfficherListe(head);

    // 2. Insertion avant la tête
    insersionDansLaListe(&head, 10); 
    AfficherListe(head);

    // 3. Insertion à la queue
    insersionDansLaListe(&head, 40);
    AfficherListe(head);

    // 4. Insertion au milieu
    insersionDansLaListe(&head, 30); 
    AfficherListe(head);

    // 5. Insertion d'un doublon (ajouté après l'élément existant s'il est égal)
    insersionDansLaListe(&head, 20); 
    AfficherListe(head);
    
    printf("entrez un nombre : ");
    scanf("%d", &nombre);
    insersionDansLaListe(&head, nombre);

    AfficherListe(head);

    // Libération de la mémoire 
    Node *temp;
    while(head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
