#include <stdio.h>
#include <stdlib.h>

struct Node {
    int info;
    struct Node *link;
};

struct Node *first = NULL;

// Helper function to create a new node
struct Node* createNode(int val) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->info = val;
    newNode->link = NULL;
    return newNode;
}

// (a) Insert a node at the front
void insertFront(int val) {
    struct Node *newNode = createNode(val);
    newNode->link = first;
    first = newNode;
    printf("Inserted %d at the front.\n", val);
}

// (b) Insert a node at the end
void insertEnd(int val) {
    struct Node *newNode = createNode(val);
    if (first == NULL) {
        first = newNode;
    } else {
        struct Node *temp = first;
        while (temp->link != NULL) {
            temp = temp->link;
        }
        temp->link = newNode;
    }
    printf("Inserted %d at the end.\n", val);
}

// (c) Insert a node in ascending order (according to INFO field)
void insertOrdered(int val) {
    struct Node *newNode = createNode(val);
    if (first == NULL || val < first->info) {
        newNode->link = first;
        first = newNode;
    } else {
        struct Node *temp = first;
        while (temp->link != NULL && temp->link->info <= val) {
            temp = temp->link;
        }
        newNode->link = temp->link;
        temp->link = newNode;
    }
    printf("Inserted %d in ascending order.\n", val);
}

// (d) Delete the first node
void deleteFirst() {
    if (first == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return;
    }
    struct Node *temp = first;
    first = first->link;
    printf("Deleted first node with value: %d\n", temp->info);
    free(temp);
}

// (e) Delete a node before a specified position (1-based indexing)
void deleteBeforePos(int pos) {
    if (first == NULL || pos <= 1) {
        printf("Deletion not possible before position %d.\n", pos);
        return;
    }
    if (pos == 2) {
        deleteFirst();
        return;
    }
    struct Node *temp = first;
    struct Node *prev = NULL;
    int count = 1;

    while (temp != NULL && count < pos - 1) {
        prev = temp;
        temp = temp->link;
        count++;
    }

    if (temp == NULL) {
        printf("Position out of range.\n");
    } else {
        prev->link = temp->link;
        printf("Deleted node before position %d (value: %d)\n", pos, temp->info);
        free(temp);
    }
}

// (f) Delete a node after a specified position (1-based indexing)
void deleteAfterPos(int pos) {
    if (first == NULL || pos < 1) {
        printf("Deletion not possible.\n");
        return;
    }
    struct Node *temp = first;
    int count = 1;

    while (temp != NULL && count < pos) {
        temp = temp->link;
        count++;
    }

    if (temp == NULL || temp->link == NULL) {
        printf("No node exists after position %d.\n", pos);
    } else {
        struct Node *delNode = temp->link;
        temp->link = delNode->link;
        printf("Deleted node after position %d (value: %d)\n", pos, delNode->info);
        free(delNode);
    }
}

// Display the linked list
void display() {
    if (first == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node *temp = first;
    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->info);
        temp = temp->link;
    }
    printf("NULL\n");
}

int main() {
    int choice, val, pos;
    while (1) {
        printf("\n--- SINGLY LINKED LIST MENU ---\n");
        printf("1. Insert at Front\n2. Insert at End\n3. Insert in Ascending Order\n");
        printf("4. Delete First Node\n5. Delete Before Position\n6. Delete After Position\n");
        printf("7. Display List\n8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insertFront(val);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insertEnd(val);
                break;
            case 3:
                printf("Enter value: ");
                scanf("%d", &val);
                insertOrdered(val);
                break;
            case 4:
                deleteFirst();
                break;
            case 5:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteBeforePos(pos);
                break;
            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteAfterPos(pos);
                break;
            case 7:
                display();
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
