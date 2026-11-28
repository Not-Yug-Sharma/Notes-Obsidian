#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node* createList(int n) {
    struct node *head = NULL, *temp = NULL, *newNode;
    int i;

    for (i = 0; i < n; i++) {
        newNode = (struct node*)malloc(sizeof(struct node));

        printf("Enter data: ");
        scanf("%d", &newNode->data);

        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            temp = newNode;
        } else {
            temp->next = newNode;
            temp = newNode;
        }
    }

    return head;
}

struct node* mergeLists(struct node *head1, struct node *head2) {
    struct node *temp;

    if (head1 == NULL)
        return head2;

    if (head2 == NULL)
        return head1;

    temp = head1;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = head2;

    return head1;
}

void display(struct node *head) {
    struct node *temp = head;

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main() {
    struct node *head1, *head2, *merged;
    int n1, n2;

    printf("Enter number of nodes in List 1: ");
    scanf("%d", &n1);

    head1 = createList(n1);

    printf("Enter number of nodes in List 2: ");
    scanf("%d", &n2);

    head2 = createList(n2);

    printf("\nList 1: ");
    display(head1);

    printf("List 2: ");
    display(head2);

    merged = mergeLists(head1, head2);

    printf("Merged List: ");
    display(merged);

    return 0;
}