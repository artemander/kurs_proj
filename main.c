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

int inputEvent(Event *event);
int isDuplicate(Event events[], int count, Event newEvent);
int addEvent(Event buffer[], int *count, Event event);
void archiveEvents(Event buffer[], int *bufferCount,
                   Event archive[], int *archiveCount);
int findMaxBuilds(Event archive[], int count);
void sortArchive(Event archive[], int count);
void printEvents(Event events[], int count);
void printStatistics(int received, int duplicates, int archived);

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
