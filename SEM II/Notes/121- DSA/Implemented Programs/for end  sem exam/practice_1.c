#include <stdio.h>
#include <stdlib.h>

typedef enum { STATIC, DYNAMIC } StackType;

// Unified Stack Structure
typedef struct {
    int *arr;          // Pointer to array memory
    int top;            // Top index (-1 when empty)
    int capacity;       // Maximum elements allocated
    StackType type;     // STATIC or DYNAMIC
} Stack;

// Function Declarations
Stack* create_stack(StackType type, int capacity);
void push(Stack *s, int val);
int pop(Stack *s);
int peek(Stack *s);
void display(Stack *s);
void free_stack(Stack *s);

// Initialize a Stack (Allocates memory based on type)
Stack* create_stack(StackType type, int capacity) {
    Stack *s = (Stack *)malloc(sizeof(Stack));
    s->type = type;
    s->top = -1;
    s->capacity = capacity;
    s->arr = (int *)malloc(capacity * sizeof(int));
    return s;
}

// Unified Push Function
void push(Stack *s, int val) {
    if (s->top == s->capacity - 1) {
        if (s->type == STATIC) {
            printf("[Overflow] Static stack full! Cannot push %d.\n", val);
            return;
        } else {
            // Automatically double capacity for DYNAMIC stack
            s->capacity *= 2;
            s->arr = (int *)realloc(s->arr, s->capacity * sizeof(int));
            printf("[Resize] Dynamic stack expanded to capacity %d.\n", s->capacity);
        }
    }
    s->arr[++(s->top)] = val;
    printf("Pushed %d to stack.\n", val);
}

// Unified Pop Function
int pop(Stack *s) {
    if (s->top == -1) {
        printf("[Underflow] Stack is empty!\n");
        return -1;
    }
    int val = s->arr[(s->top)--];
    printf("Popped %d from stack.\n", val);
    return val;
}

// Unified Peek Function
int peek(Stack *s) {
    if (s->top == -1) {
        printf("Stack is empty.\n");
        return -1;
    }
    return s->arr[s->top];
}

// Unified Display Function
void display(Stack *s) {
    if (s->top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack (top to bottom): ");
    for (int i = s->top; i >= 0; i--) {
        printf("%d ", s->arr[i]);
    }
    printf("\n");
}

// Clean up memory
void free_stack(Stack *s) {
    if (s != NULL) {
        free(s->arr);
        free(s);
        printf("Stack destroyed and memory freed.\n");
    }
}

// Interactive Menu
int main() {
    Stack *myStack = NULL;
    int choice, stackChoice, val;

    printf("Choose Stack Type:\n1. Static Stack (Fixed size: 3)\n2. Dynamic Stack (Starts at size: 2)\nEnter choice: ");
    scanf("%d", &stackChoice);

    if (stackChoice == 1) {
        myStack = create_stack(STATIC, 3);
    } else {
        myStack = create_stack(DYNAMIC, 2);
    }

    while (1) {
        printf("\n--- MENU ---");
        printf("\n1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &val);
                push(myStack, val);
                break;
            case 2:
                pop(myStack);
                break;
            case 3:
                val = peek(myStack);
                if (val != -1) printf("Top element: %d\n", val);
                break;
            case 4:
                display(myStack);
                break;
            case 5:
                free_stack(myStack);
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}