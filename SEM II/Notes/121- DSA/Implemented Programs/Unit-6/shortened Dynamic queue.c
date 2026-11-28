#include <stdio.h>
#include <stdlib.h>
struct Node {
    int data;
    struct Node *next;
};
struct Node *front = NULL, *rear = NULL;
void enqueue(int x) {
    struct Node *n = malloc(sizeof(struct Node));
    if (!n) return;
    n->data = x;
    n->next = NULL;
    if (!rear) front = rear = n;
    else rear = rear->next = n;
}
void dequeue() {
    if (!front) {
        printf("Queue Empty!\n");
        return;
    }
    struct Node *t = front;
    printf("Deleted: %d\n", t->data);
    front = front->next;
    if (!front) rear = NULL;
    free(t);
}
void display() {
    struct Node *t = front;
    if (!t) printf("Queue Empty!\n");
    while (t) {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}
int main() {
    int ch, x;
    while (1) {
        printf("\n1.Enqueue  2.Dequeue  3.Display  4.Exit\n");
        scanf("%d", &ch);
        switch (ch) {
            case 1:
                scanf("%d", &x);
                enqueue(x);
                break;
            case 2: dequeue(); break;
            case 3: display(); break;
            case 4: return 0;
            default: printf("Invalid Choice!\n");
        }
    }
} 