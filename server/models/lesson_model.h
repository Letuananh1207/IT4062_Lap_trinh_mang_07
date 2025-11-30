#ifndef LESSON_MODEL_H
#define LESSON_MODEL_H

#include "../../common/protocol.h"

#define MAX_TITLE 100
#define MAX_CONTENT 2000
#define MAX_LESSONS 50

typedef struct {
    int id;
    char title[MAX_TITLE];
    int level;
    char videoLink[MAX_MESSAGE];
    char audioLink[MAX_MESSAGE];
    char passage[MAX_CONTENT];
    char wordLink[MAX_MESSAGE];
    char grammarLink[MAX_MESSAGE];
} Lesson;

// Mock lesson database
extern Lesson lessons[MAX_LESSONS];
extern int lessonCount;

// Lesson operations
void initLessons();
Lesson* getLessonsByLevel(int level, int *count);
Lesson* getLessonById(int lessonId);
char* getLessonsJSON(int level);
char* getLessonJSON(int lessonId);

#endif
