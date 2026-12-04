#include <stdio.h>
#include <stdlib.h>

struct Node {
    int info;
    struct Node *link;
};

struct Node *last = NULL;

// (a) Insert a node at the end of the circular linked list
void insertEnd(int val) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->info = val;
    if (last == NULL) {
        last = newNode;
        last->link = last;
    } else {
        newNode->link = last->link;
        last->link = newNode;
        last = newNode;
    }
    printf("Inserted %d at the end.\n", val);
}

// (b) Insert a node before a specified position (1-based)
void insertBeforePos(int val, int pos) {
    if (last == NULL && pos != 1) {
        printf("List is empty. Cannot insert before position %d.\n", pos);
        return;
    }
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->info = val;

    if (last == NULL && pos == 1) {
        last = newNode;
        last->link = last;
        printf("Inserted %d at position 1.\n", val);
        return;
    }
    if (pos == 1) {
        newNode->link = last->link;
        last->link = newNode;
        printf("Inserted %d before position 1.\n", val);
        return;
    }

    struct Node *temp = last->link;
    int count = 1;
    while (count < pos - 1 && temp != last) {
        temp = temp->link;
        count++;
    }

    if (count != pos - 1) {
        printf("Position out of range.\n");
        free(newNode);
    } else {
        newNode->link = temp->link;
        temp->link = newNode;
        printf("Inserted %d before position %d.\n", val, pos);
    }
}

// (c) Delete the first node of the circular linked list
void deleteFirst() {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node *temp = last->link;
    if (last->link == last) {
        last = NULL;
    } else {
        last->link = temp->link;
    }
    printf("Deleted first node: %d\n", temp->info);
    free(temp);
}

// (d) Delete a node after a specified position (1-based)
void deleteAfterPos(int pos) {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node *temp = last->link;
    int count = 1;
    while (count < pos && temp != last) {
        temp = temp->link;
        count++;
    }

    if (count != pos || temp == last) {
        printf("No node exists after position %d.\n", pos);
        return;
    }

    struct Node *delNode = temp->link;
    temp->link = delNode->link;
    if (delNode == last) {
        last = temp;
    }
    printf("Deleted node after position %d: %d\n", pos, delNode->info);
    free(delNode);
}

void display() {
    if (last == NULL) {
        printf("Circular List is empty.\n");
        return;
    }
    struct Node *temp = last->link;
    printf("Circular Linked List: ");
    do {
        printf("%d -> ", temp->info);
        temp = temp->link;
    } while (temp != last->link);
    printf("(back to %d)\n", last->link->info);
}

int main() {
    int choice, val, pos;
    while (1) {
        printf("\n1. Insert End\n2. Insert Before Pos\n3. Delete First\n4. Delete After Pos\n5. Display\n6. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: printf("Value: "); scanf("%d", &val); insertEnd(val); break;
            case 2: printf("Value & Pos: "); scanf("%d %d", &val, &pos); insertBeforePos(val, pos); break;
            case 3: deleteFirst(); break;
            case 4: printf("Pos: "); scanf("%d", &pos); deleteAfterPos(pos); break;
            case 5: display(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
