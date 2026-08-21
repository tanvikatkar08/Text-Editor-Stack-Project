
 * ======================================================
 * PROJECT: Simple Text Editor - Undo/Redo using Stack
 * AUTHOR: [Tanvi Katkar] - IT Student, sangli MH09
 * DATE: 21-Aug-2026
 * CONCEPT: Real-life application of Stack (LIFO)
 * ======================================================
 * WHY I BUILT THIS:
 * I understood stack theory but wanted to know its real
 * use. I noticed how Ctrl+Z and Ctrl+Y works in Notepad,
 * so I implemented the same logic using 2 stacks.
 *
 * LOGIC:
 * 1. undoStack -> stores previous states
 * 2. redoStack -> stores undone states
 * When new text is typed, redoStack is cleared - this is
 * how actual editors work.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 50

// Custom stack structure for professional code
struct TextStack {
    char data[MAX_SIZE][100];
    int top;
};

void initStack(struct TextStack *s) {
    s->top = -1;
}

int isEmpty(struct TextStack *s) {
    return s->top == -1;
}

int isFull(struct TextStack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(struct TextStack *s, char *text) {
    if(isFull(s)) {
        printf("Memory Full! Can't save more history.\n");
        return;
    }
    s->top++;
    strcpy(s->data[s->top], text);
}

char* pop(struct TextStack *s) {
    if(isEmpty(s)) return NULL;
    return s->data[s->top--];
}

int main() {
    struct TextStack undoStack, redoStack;
    initStack(&undoStack);
    initStack(&redoStack);

    char currentText[100] = "";
    char input[100];
    int choice;

    printf("=== My Text Editor (Built using Stack) ===\n");

    while(1) {
        printf("\n1. Write Text\n2. Undo\n3. Redo\n4. Show Current Text\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // clear buffer

        if(choice == 1) {
            if(strlen(currentText) > 0) {
                push(&undoStack, currentText);
            }
            printf("Enter your text: ");
            fgets(input, 100, stdin);
            input[strcspn(input, "\n")] = 0;
            strcpy(currentText, input);

            initStack(&redoStack); // Clear redo on new input
            printf("Text Saved -> %s\n", currentText);
        }
        else if(choice == 2) {
            char *lastState = pop(&undoStack);
            if(lastState == NULL) {
                printf("Nothing to Undo!\n");
            } else {
                push(&redoStack, currentText);
                strcpy(currentText, lastState);
                printf("Undo Successful: %s\n", currentText);
            }
        }
        else if(choice == 3) {
            char *nextState = pop(&redoStack);
            if(nextState == NULL) {
                printf("Nothing to Red
