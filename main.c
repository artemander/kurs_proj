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
int isDuplicate(Event events[], int count, Event newEvent);
int addEvent(Event buffer[], int *count, Event event);
void archiveEvents(Event buffer[], int *bufferCount,
                   Event archive[], int *archiveCount);
int findMaxBuilds(Event archive[], int count);
void sortArchive(Event archive[], int count);
void printEvents(Event events[], int count);
int findMaxBuilds(Event events[], int count);
void sortEvents(Event events[], int count);
void printStatistics(Statistics stats);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Event event;

    printf("Введите событие в формате час:минута node builds failures:\n");

    if (inputEvent(&event)) {
        printf("\nСобытие успешно принято:\n");
        printf("Время: %02d:%02d\n", event.h, event.m);
        printf("Узел: %s\n", event.node);
        printf("Сборки: %d\n", event.builds);
        printf("Ошибки: %d\n", event.failures);
    } else {
        printf("Ошибка ввода события.\n");
    }

    return 0;
}

int inputEvent(Event *event) {
    char line[256];
    char extra;

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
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

int isDuplicate(Event events[], int count, Event newEvent) {
    for (int i = 0; i < count; i++) {
        if (strcmp(events[i].node, newEvent.node) == 0 &&
            events[i].builds == newEvent.builds) {
            return 1;
            }
    }

    return 0;
}

int addEvent(Event buffer[], int *count, Event event) {
    if (isDuplicate(buffer, *count, event)) {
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

    if (*archiveCount + *bufferCount > ARCHIVE_SIZE) {
        return;
    }

    memcpy(&archive[*archiveCount], buffer,
           *bufferCount * sizeof(Event));

    *archiveCount += *bufferCount;
    *bufferCount = 0;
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

void printStatistics(Statistics stats) {
    printf("\nСтатистика событий:\n");
    printf("Получено событий: %d\n", stats.received);
    printf("Отброшено дубликатов: %d\n", stats.duplicates);
    printf("Записано в архив: %d\n", stats.archived);
}

