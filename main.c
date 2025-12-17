#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_PLAYERS 5
#define MAX_NAME_LEN 20
#define MAX_SIZE 1000


// === Deque ===

typedef struct Deque {
    int array[MAX_SIZE];
    int head;
    int tail;
    int size;
} Deque;

void createDeque(Deque *queue) {
    queue->head = 0;
    queue->tail = 0;
    queue->size = 0;
}

bool deque_isEmpty(Deque *queue) {
    return queue->size == 0 ? true : false;
}

bool deque_isFull(Deque *queue) {
    return queue->size == MAX_SIZE ? true : false;
}

void addFront(Deque *queue, int data) {
    if (deque_isFull(queue)) {
        printf("Deque is full\n");
        return;
    }
    for (int i = queue->size; i >= 1; i--) {
        queue->array[i] = queue->array[i - 1];
    }
    queue->array[0] = data;
    queue->head = 0;
    queue->size++;
}

void addBack(Deque *queue, int data) {
    if (deque_isFull(queue)) {
        printf("Deque Overflow\n");
        return;
    }
    queue->array[queue->tail] = data;
    queue->tail++;
    queue->size++;
}

int removeFront(Deque *queue) {
    if (deque_isEmpty(queue)) {
        printf("Deque Underflow\n");
        return -1;
    }

    int data = queue->array[queue->head];
    queue->head++;
    queue->size--;
    return data;
}

int removeBack(Deque *queue) {
    if (deque_isEmpty(queue)) {
        printf("Deque Underflow\n");
        return -1;
    }
    int removed = queue->array[queue->tail];
    queue->tail--;
    queue->size--;
    return removed;
}

int peekFront(Deque *queue) {
    if (deque_isEmpty(queue)) {
        printf("Deque Underflow\n");
        return -1;
    }
    return queue->array[queue->head];
}

int peekBack(Deque *queue) {
    if (deque_isEmpty(queue)) {
        printf("Deque Underflow\n");
        return -1;
    }
    return queue->array[queue->tail - 1];
}

void deque_clear(Deque *queue) {
    if (deque_isEmpty(queue)) {
        printf("Deque is empty\n");
        return;
    }
    queue->head = 0;
    queue->tail = 0;
    queue->size = 0;
}

void printDeque(Deque *queue) {
    if (deque_isEmpty(queue)) {
        printf("Deque is empty\n");
        return;
    }
    for (int i = queue->head; i < queue->tail; i++) {
        printf("%d ", queue->array[i]);
    }
    printf("\n");
}


// === HOT POTATO GAME ===

void hotPotato(char *players[], int num_players, int passes) {
    Deque queue;
    createDeque(&queue);

    for (int i = 0; i < num_players; i++)
        addBack(&queue, i);

    printf("=== HOT POTATO GAME ===\n");
    printf("Passing %d times...\n\n", passes);

    int eliminated[MAX_PLAYERS], eliminated_count = 0;

    while (!deque_isEmpty(&queue)) {
        for (int i = 0; i < passes; i++) {
            int player = removeFront(&queue);
            addBack(&queue, player);
        }

        int eliminated_player = removeFront(&queue);
        eliminated[eliminated_count++] = eliminated_player;

        printf("%s was eliminated from the game.\n", players[eliminated_player]);

        if (deque_isEmpty(&queue))
            break;
    }

    printf("The winner is: %s!\n", players[eliminated[eliminated_count - 1]]);
}

int main() {
    char *players[MAX_PLAYERS] = {
        "Carl", "Ingrid", "Camila", "Jack", "John"
    };

    srand(time(NULL));

    int passes = rand() % 25;

    hotPotato(players, MAX_PLAYERS, passes);

    return 0;
}
