#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// Объявления функций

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
    return 0;
}

// Определения функций
