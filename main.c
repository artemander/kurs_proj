#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define BUFFER_SIZE 100
#define ARCHIVE_SIZE 1000
#define NODE_SIZE 50
#define ARCHIVE_THRESHOLD 0.9

typedef struct {
    int h;
    int m;
    char node[NODE_SIZE];
    int builds;
    int failures;
} Event;

typedef struct {
    int received;
    int duplicates;
    int archived;
} Statistics;

int inputEvent(Event *event);
int isDuplicate(Event buffer[], int bufferCount,
                Event archive[], int archiveCount, Event newEvent);
int addEvent(Event buffer[], int *count,
             Event archive[], int archiveCount, Event event);
void archiveEvents(Event buffer[], int *bufferCount,
                   Event archive[], int *archiveCount);
int findMaxBuilds(Event events[], int count);
void sortEvents(Event events[], int count);
void printStatistics(Statistics stats);
void flushBuffer(Event buffer[], int *bufferCount,
                 Event archive[], int *archiveCount);
void printEvents(Event events[], int count);



int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Event buffer[BUFFER_SIZE];
    Event archive[ARCHIVE_SIZE];

    int bufferCount = 0;
    int archiveCount = 0;

    Statistics stats = {0, 0, 0};

    Event event;

    printf("Введите события в формате час:минута node builds failures.\n");
    printf("Для завершения ввода введите exit.\n\n");

    while (1) {
        printf("Введите событие: ");

        int inputResult = inputEvent(&event);

        if (inputResult == -1) {
            break;
        }

        if (inputResult == 0) {
            printf("Ошибка ввода. Проверьте формат и значения события.\n");
            continue;
        }

        stats.received++;

        int result = addEvent(buffer, &bufferCount, archive, archiveCount, event);

        if (result == 0) {
            stats.duplicates++;
            printf("Событие отклонено: обнаружен дубликат.\n");
            continue;
        }

        if (result == -1) {
            printf("Ошибка: буфер заполнен.\n");
            break;
        }

        printf("Событие успешно добавлено.\n");

        int previousArchiveCount = archiveCount;

        archiveEvents(buffer, &bufferCount, archive, &archiveCount);

        stats.archived += archiveCount - previousArchiveCount;

        if (archiveCount == ARCHIVE_SIZE) {
            printf("Архив заполнен. Дальнейшая обработка остановлена.\n");
            break;
        }
    }

    int previousArchiveCount = archiveCount;

    flushBuffer(buffer, &bufferCount, archive, &archiveCount);

    stats.archived += archiveCount - previousArchiveCount;

    printStatistics(stats);

    printf("\nТекущее состояние хранилища:\n");
    printf("Событий в буфере: %d\n", bufferCount);
    printf("Событий в архиве: %d\n", archiveCount);

    if (archiveCount > 0) {
        int maxIndex = findMaxBuilds(archive, archiveCount);

        printf("\nСобытие с максимальным количеством сборок:\n");
        printEvents(&archive[maxIndex], 1);

        sortEvents(archive, archiveCount);

        printf("\nАрхив после сортировки по количеству сборок:\n");
        printEvents(archive, archiveCount);
    }

    return 0;
}у

int inputEvent(Event *event) {
    char line[256];
    char extra;

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }

    if (strcmp(line, "exit\n") == 0 || strcmp(line, "exit") == 0) {
        return -1;
    }

    int result = sscanf(line, "%d:%d %49s %d %d %c",
                        &event->h,
                        &event->m,
                        event->node,
                        &event->builds,
                        &event->failures,
                        &extra);

    if (result != 5) {
        return 0;
    }

    if (event->h < 0 || event->h > 23 ||
        event->m < 0 || event->m > 59 ||
        event->builds < 0 ||
        event->failures < 0) {
        return 0;
        }

    return 1;
}

int isDuplicate(Event buffer[], int bufferCount,
                Event archive[], int archiveCount, Event newEvent) {
    for (int i = 0; i < bufferCount; i++) {
        if (strcmp(buffer[i].node, newEvent.node) == 0 &&
            buffer[i].builds == newEvent.builds) {
            return 1;
            }
    }

    for (int i = 0; i < archiveCount; i++) {
        if (strcmp(archive[i].node, newEvent.node) == 0 &&
            archive[i].builds == newEvent.builds) {
            return 1;
            }
    }

    return 0;
}

int addEvent(Event buffer[], int *count,
             Event archive[], int archiveCount, Event event) {
    if (isDuplicate(buffer, *count, archive, archiveCount, event)) {
        return 0;
    }

    if (*count >= BUFFER_SIZE) {
        return -1;
    }

    buffer[*count] = event;
    (*count)++;

    return 1;
}

void archiveEvents(Event buffer[], int *bufferCount,
                   Event archive[], int *archiveCount) {
    int threshold = (int)(BUFFER_SIZE * ARCHIVE_THRESHOLD);

    if (*bufferCount < threshold) {
        return;
    }

    int available = ARCHIVE_SIZE - *archiveCount;

    if (available <= 0) {
        return;
    }

    int transferCount = *bufferCount;

    if (transferCount > available) {
        transferCount = available;
    }

    memcpy(&archive[*archiveCount], buffer,
           transferCount * sizeof(Event));

    *archiveCount += transferCount;

    *bufferCount -= transferCount;

    memmove(buffer, &buffer[transferCount],
            *bufferCount * sizeof(Event));
}

void flushBuffer(Event buffer[], int *bufferCount,
                 Event archive[], int *archiveCount) {
    if (*bufferCount == 0) {
        return;
    }

    int available = ARCHIVE_SIZE - *archiveCount;

    if (available <= 0) {
        return;
    }

    int transferCount = *bufferCount;

    if (transferCount > available) {
        transferCount = available;
    }

    memcpy(&archive[*archiveCount], buffer,
           transferCount * sizeof(Event));

    *archiveCount += transferCount;

    *bufferCount -= transferCount;

    memmove(buffer, &buffer[transferCount],
            *bufferCount * sizeof(Event));
}

int findMaxBuilds(Event events[], int count) {
    if (count == 0) {
        return -1;
    }

    int maxIndex = 0;

    for (int i = 1; i < count; i++) {
        if (events[i].builds > events[maxIndex].builds) {
            maxIndex = i;
        }
    }

    return maxIndex;
}

void sortEvents(Event events[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (events[j].builds > events[j + 1].builds) {
                Event temp = events[j];
                events[j] = events[j + 1];
                events[j + 1] = temp;
            }
        }
    }
}

void printEvents(Event events[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%02d:%02d | %s | Сборки: %d | Ошибки: %d\n",
               events[i].h,
               events[i].m,
               events[i].node,
               events[i].builds,
               events[i].failures);
    }
}

void printStatistics(Statistics stats) {
    printf("\nСтатистика событий:\n");
    printf("Получено событий: %d\n", stats.received);
    printf("Отброшено дубликатов: %d\n", stats.duplicates);
    printf("Записано в архив: %d\n", stats.archived);
}

