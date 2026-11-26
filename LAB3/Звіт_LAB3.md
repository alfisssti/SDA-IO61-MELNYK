#### Міністерство освіти і науки Україн
и
#### Національний технічний університет України
#### «Київський політехнічний інститут імені Ігоря Сікорського»
#### Факультет інформатики та обчислювальної техніки
####  Кафедра обчислювальної техніки
---
# Лабороторна робота №3
## з дисципліни «Структури даних і алгоритми»



#### Виконав
Студент групи: ІО-61\
Мельник Дмитро Віталійович\
номер у списку групи: 15

#### Перевірив
Русінов Володимир Володимирович


#### Київ 2026

---

## Постановка задачі

1. Кожен варіант завдання визначає прикладну задачу (наприклад, перевірку збалансованості дужок, обчислення постфіксного виразу тощо) та структуру(и) даних, потрібну для її розв'язання (стек, чергу, або обидві).
2. Для розв'язання задачі написати **дві програми**, що реалізують ту саму структуру даних двома способами:
    1. на основі **одновимірного масиву фіксованого розміру** (з окремими змінними/індексами для вершини стека або голови й хвоста черги);
    2. на основі **однозв'язного списку** (динамічне виділення пам'яті: вузол зі значенням і вказівником на наступний вузол).

   Прикладна логіка (сама задача варіанта) в обох програмах має бути однаковою — відрізнятися має лише внутрішня реалізація стека/черги.
3. Обидві реалізації мають надавати єдиний узгоджений набір функцій, наприклад для стека: `push`, `pop`, `peek`, `is_empty`, `is_full`; для черги: `enqueue`, `dequeue`, `peek_front`, `is_empty`, `is_full`. Прикладна логіка (`main` і функції задачі) має викликати ці функції однаково незалежно від того, яка реалізація підключена — тобто дві програми відрізняються лише файлом/блоком, де реалізовані самі функції структури даних.
4. Розмір масиву для масивної реалізації взяти самостійно, достатнім для тестових прикладів (наприклад, 50–100 елементів), і оформити як іменовану константу.
5. **Масивна реалізація черги обов'язково має бути кільцевою (циклічною):** після заповнення останньої комірки масиву черга повинна продовжувати використовувати комірки, звільнені операціями `dequeue`, починаючи знову з початку масиву, а не вважати масив вичерпаним.

### Завдання для варіанту 15
| № | Завдання |
| --- | --- |
| 15 | Чергою змоделювати обробку викликів у call-центрі: виклики надходять у чергу з відомою тривалістю розмови; визначити **максимальну довжину черги**, що спостерігалася протягом симуляції, і час завершення обробки останнього виклику. |

## Код програм
#### Перший Спосіб
sposib1.c
```c
#include <stdbool.h>
#include <stdio.h>

#define MAX_QUEUE_SIZE 50

typedef struct {
    int id;
    int arrival_time;
    int duration;
} Call;

typedef struct {
    Call data[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int count;
} Queue;

void queue_init(Queue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

bool is_empty(const Queue *q) {
    return q->count == 0;
}

bool is_full(const Queue *q) {
    return q->count == MAX_QUEUE_SIZE;
}

int queue_size(const Queue *q) {
    return q->count;
}

bool enqueue(Queue *q, Call item) {
    if (is_full(q)) {
        printf("[Queue Error] Queue is full (limit %d). Call #%d was not added.\n",
               MAX_QUEUE_SIZE, item.id);
        return false;
    }

    q->data[q->rear] = item;
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->count++;
    return true;
}

bool dequeue(Queue *q, Call *out_item) {
    if (is_empty(q)) {
        printf("[Queue Error] Attempted to dequeue from an empty queue.\n");
        return false;
    }

    if (out_item != NULL) {
        *out_item = q->data[q->front];
    }

    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    q->count--;
    return true;
}

bool peek_front(const Queue *q, Call *out_item) {
    if (is_empty(q)) {
        printf("[Queue Error] Attempted to peek_front an empty queue.\n");
        return false;
    }

    if (out_item != NULL) {
        *out_item = q->data[q->front];
    }
    return true;
}

void queue_destroy(Queue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

void sort_calls_by_arrival(Call calls[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (calls[j].arrival_time > calls[j + 1].arrival_time) {
                Call temp = calls[j];
                calls[j] = calls[j + 1];
                calls[j + 1] = temp;
            }
        }
    }
}

void simulate_call_center(Call calls[], int n) {
    sort_calls_by_arrival(calls, n);

    Queue q;
    queue_init(&q);

    int current_time = 0;
    bool operator_busy = false;
    int busy_until = 0;
    Call active_call = {0, 0, 0};

    int next_call_idx = 0;
    int max_queue_len = 0;
    int last_finish_time = 0;

    printf("=== CALL CENTER SIMULATION (Number of calls: %d) ===\n", n);

    while (next_call_idx < n || !is_empty(&q) || operator_busy) {
        int next_event_time;

        if (operator_busy && next_call_idx < n) {
            next_event_time = (busy_until < calls[next_call_idx].arrival_time)
                                  ? busy_until
                                  : calls[next_call_idx].arrival_time;
        } else if (operator_busy) {
            next_event_time = busy_until;
        } else {
            next_event_time = calls[next_call_idx].arrival_time;
        }

        current_time = next_event_time;

        if (operator_busy && busy_until == current_time) {
            printf("[t = %2d min] Call #%d completed.\n", current_time, active_call.id);
            operator_busy = false;
            last_finish_time = current_time;
        }

        while (next_call_idx < n && calls[next_call_idx].arrival_time == current_time) {
            Call incoming = calls[next_call_idx];
            if (enqueue(&q, incoming)) {
                printf("[t = %2d min] Call #%d arrived (duration: %d min) -> queued.\n",
                       current_time, incoming.id, incoming.duration);
            }
            next_call_idx++;
        }

        if (!operator_busy && !is_empty(&q)) {
            Call next_in_line;
            if (peek_front(&q, &next_in_line) && dequeue(&q, &active_call)) {
                operator_busy = true;
                busy_until = current_time + active_call.duration;
                printf("[t = %2d min] Operator answered call #%d (until t = %d min). Waiting in queue: %d.\n",
                       current_time, active_call.id, busy_until, queue_size(&q));
            }
        }

        int current_len = queue_size(&q);
        if (current_len > max_queue_len) {
            max_queue_len = current_len;
        }
    }

    printf("\n--- SIMULATION RESULTS ---\n");
    printf("Maximum queue length: %d\n", max_queue_len);
    printf("Last call completion time: %d min\n\n", last_finish_time);

    queue_destroy(&q);
}

void test_boundary_conditions(void) {
    printf("=== TESTING QUEUE BOUNDARY CONDITIONS ===\n");

    Queue q;
    queue_init(&q);
    Call temp;

    printf("1) Checking empty queue:\n");
    peek_front(&q, &temp);
    dequeue(&q, &temp);

    printf("\n2) Adding %d elements (checking capacity limit):\n", MAX_QUEUE_SIZE + 2);
    int added = 0;
    for (int i = 1; i <= MAX_QUEUE_SIZE + 2; i++) {
        Call c = {100 + i, i, 2};
        if (enqueue(&q, c)) {
            added++;
        }
    }
    printf("Successfully added elements: %d (current queue size: %d).\n", added, queue_size(&q));

    printf("\n3) Removing 5 elements and adding 3 new ones (checking circular buffer):\n");
    for (int i = 0; i < 5; i++) {
        dequeue(&q, &temp);
    }
    for (int i = 1; i <= 3; i++) {
        Call c = {200 + i, 60 + i, 3};
        if (enqueue(&q, c)) {
            printf("Added call #%d after freeing space (queue size: %d).\n",
                   c.id, queue_size(&q));
        }
    }

    printf("\n4) Completely emptying queue and retrying dequeue:\n");
    while (!is_empty(&q)) {
        dequeue(&q, &temp);
    }
    dequeue(&q, &temp);

    queue_destroy(&q);
}

int main(void) {
    Call sample_calls[] = {
        {1,  0, 4},
        {2,  1, 5},
        {3,  2, 3},
        {4,  3, 2},
        {5,  3, 6},
        {6,  7, 4},
        {7, 10, 3},
        {8, 30, 5},
        {9, 31, 4},
        {10, 33, 2}
    };

    int n = (int)(sizeof(sample_calls) / sizeof(sample_calls[0]));

    simulate_call_center(sample_calls, n);
    test_boundary_conditions();

    return 0;
}
```

#### Другий Спосіб
sposib2.c
```c
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE 50

typedef struct {
    int id;
    int arrival_time;
    int duration;
} Call;

typedef struct Node {
    Call data;
    struct Node *next;
} Node;

typedef struct {
    Node *front;
    Node *rear;
    int count;
} Queue;

void queue_init(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
    q->count = 0;
}

bool is_empty(const Queue *q) {
    return q->front == NULL;
}

bool is_full(const Queue *q) {
    (void)q;
    return false;
}

int queue_size(const Queue *q) {
    return q->count;
}

bool enqueue(Queue *q, Call item) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("[Memory Error] Failed to allocate memory for call #%d.\n", item.id);
        return false;
    }
    new_node->data = item;
    new_node->next = NULL;

    if (is_empty(q)) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
    q->count++;
    return true;
}

bool dequeue(Queue *q, Call *out_item) {
    if (is_empty(q)) {
        printf("[Queue Error] Attempted to dequeue from an empty queue.\n");
        return false;
    }
    Node *temp = q->front;
    if (out_item != NULL) {
        *out_item = temp->data;
    }
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    q->count--;
    return true;
}

bool peek_front(const Queue *q, Call *out_item) {
    if (is_empty(q)) {
        printf("[Queue Error] Attempted to peek_front an empty queue.\n");
        return false;
    }
    if (out_item != NULL) {
        *out_item = q->front->data;
    }
    return true;
}

void queue_destroy(Queue *q) {
    while (!is_empty(q)) {
        Node *temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    q->rear = NULL;
    q->count = 0;
}

void sort_calls_by_arrival(Call calls[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (calls[j].arrival_time > calls[j + 1].arrival_time) {
                Call temp = calls[j];
                calls[j] = calls[j + 1];
                calls[j + 1] = temp;
            }
        }
    }
}

void simulate_call_center(Call calls[], int n) {
    sort_calls_by_arrival(calls, n);

    Queue q;
    queue_init(&q);

    int current_time = 0;
    bool operator_busy = false;
    int busy_until = 0;
    Call active_call = {0, 0, 0};

    int next_call_idx = 0;
    int max_queue_len = 0;
    int last_finish_time = 0;

    printf("=== CALL CENTER SIMULATION (Number of calls: %d) ===\n", n);

    while (next_call_idx < n || !is_empty(&q) || operator_busy) {
        int next_event_time;
        if (operator_busy && next_call_idx < n) {
            next_event_time = (busy_until < calls[next_call_idx].arrival_time)
                                  ? busy_until
                                  : calls[next_call_idx].arrival_time;
        } else if (operator_busy) {
            next_event_time = busy_until;
        } else {
            next_event_time = calls[next_call_idx].arrival_time;
        }

        current_time = next_event_time;

        if (operator_busy && busy_until == current_time) {
            printf("[t = %2d min] Call #%d completed.\n", current_time, active_call.id);
            operator_busy = false;
            last_finish_time = current_time;
        }

        while (next_call_idx < n && calls[next_call_idx].arrival_time == current_time) {
            Call incoming = calls[next_call_idx];
            if (enqueue(&q, incoming)) {
                printf("[t = %2d min] Call #%d arrived (duration: %d min) -> queued.\n",
                       current_time, incoming.id, incoming.duration);
            }
            next_call_idx++;
        }

        if (!operator_busy && !is_empty(&q)) {
            Call next_in_line;
            if (peek_front(&q, &next_in_line) && dequeue(&q, &active_call)) {
                operator_busy = true;
                busy_until = current_time + active_call.duration;
                printf("[t = %2d min] Operator answered call #%d (until t = %d min). Waiting in queue: %d.\n",
                       current_time, active_call.id, busy_until, queue_size(&q));
            }
        }

        int current_len = queue_size(&q);
        if (current_len > max_queue_len) {
            max_queue_len = current_len;
        }
    }

    printf("\n--- SIMULATION RESULTS ---\n");
    printf("Maximum queue length: %d\n", max_queue_len);
    printf("Last call completion time: %d min\n\n", last_finish_time);

    queue_destroy(&q);
}

void test_boundary_conditions(void) {
    printf("=== TESTING QUEUE BOUNDARY CONDITIONS ===\n");

    Queue q;
    queue_init(&q);
    Call temp;

    printf("1) Checking empty queue:\n");
    peek_front(&q, &temp);
    dequeue(&q, &temp);

    printf("\n2) Adding %d elements (checking capacity limit):\n", MAX_QUEUE_SIZE + 2);
    int added = 0;
    for (int i = 1; i <= MAX_QUEUE_SIZE + 2; i++) {
        Call c = {100 + i, i, 2};
        if (enqueue(&q, c)) {
            added++;
        }
    }
    printf("Successfully added elements: %d (current queue size: %d).\n", added, queue_size(&q));

    printf("\n3) Removing 5 elements and adding 3 new ones (checking circular buffer):\n");
    for (int i = 0; i < 5; i++) {
        dequeue(&q, &temp);
    }
    for (int i = 1; i <= 3; i++) {
        Call c = {200 + i, 60 + i, 3};
        if (enqueue(&q, c)) {
            printf("Added call #%d after freeing space (queue size: %d).\n",
                   c.id, queue_size(&q));
        }
    }

    printf("\n4) Completely emptying queue and retrying dequeue:\n");
    while (!is_empty(&q)) {
        dequeue(&q, &temp);
    }
    dequeue(&q, &temp);

    queue_destroy(&q);
}

int main(void) {
    Call sample_calls[] = {
        {1,  0, 4},
        {2,  1, 5},
        {3,  2, 3},
        {4,  3, 2},
        {5,  3, 6},
        {6,  7, 4},
        {7, 10, 3},
        {8, 30, 5},
        {9, 31, 4},
        {10, 33, 2}
    };
    int n = (int)(sizeof(sample_calls) / sizeof(sample_calls[0]));

    simulate_call_center(sample_calls, n);
    test_boundary_conditions();

    return 0;
}
```
## Скріншоти тестування обох програм
#### Перший Спосіб
![sposib1.png](screenshots/sposib1.png)
![sposib1t.png](screenshots/sposib1t.png)

#### Другий Спосіб
![sposib2.png](screenshots/sposib2.png)
![sposib2t.png](screenshots/sposib2t.png)

Порівнюючи дві реалізації черги, на кільцевому масиві та однозв'язному списку видно, що при 10 викликах обидві програми дали однаковий результат (максимальна черга 4, завершення о 41 хв).
На порожній черзі обидва варіанти коректно повідомляють про помилку без збою.
Проте масив обмежений 50 елементами й одразу резервує пам'ять, працюючи циклічно при звільненні комірок, тоді як список динамічно виділяє пам'ять під будь-яку кількість елементів із витратами на вказівники. Отже масив доцільніший для фіксованих навантажень, а список для непередбачуваного потоку викликів.

