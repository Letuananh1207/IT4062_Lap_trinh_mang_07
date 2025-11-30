#include "lesson_model.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

Lesson lessons[MAX_LESSONS];
int lessonCount = 0;

void initLessons() {
    // Beginner lessons
    Lesson l1 = {
        .id = 1,
        .title = "Greetings and Introductions",
        .level = LEVEL_BEGINNER,
        .videoLink = "https://example.com/video/lesson1.mp4",
        .audioLink = "https://example.com/audio/lesson1.mp3",
        .passage = "Hello! My name is John. Nice to meet you. How are you?",
        .wordLink = "https://example.com/words/lesson1",
        .grammarLink = "https://example.com/grammar/lesson1"
    };
    lessons[lessonCount++] = l1;

    Lesson l2 = {
        .id = 2,
        .title = "Daily Routines",
        .level = LEVEL_BEGINNER,
        .videoLink = "https://example.com/video/lesson2.mp4",
        .audioLink = "https://example.com/audio/lesson2.mp3",
        .passage = "I wake up at 7 AM. I brush my teeth and eat breakfast.",
        .wordLink = "https://example.com/words/lesson2",
        .grammarLink = "https://example.com/grammar/lesson2"
    };
    lessons[lessonCount++] = l2;

    // Intermediate lessons
    Lesson l3 = {
        .id = 3,
        .title = "Travel and Tourism",
        .level = LEVEL_INTERMEDIATE,
        .videoLink = "https://example.com/video/lesson3.mp4",
        .audioLink = "https://example.com/audio/lesson3.mp3",
        .passage = "Traveling abroad requires careful planning and preparation.",
        .wordLink = "https://example.com/words/lesson3",
        .grammarLink = "https://example.com/grammar/lesson3"
    };
    lessons[lessonCount++] = l3;

    Lesson l4 = {
        .id = 4,
        .title = "Work and Career",
        .level = LEVEL_INTERMEDIATE,
        .videoLink = "https://example.com/video/lesson4.mp4",
        .audioLink = "https://example.com/audio/lesson4.mp3",
        .passage = "Professional development is essential for career advancement.",
        .wordLink = "https://example.com/words/lesson4",
        .grammarLink = "https://example.com/grammar/lesson4"
    };
    lessons[lessonCount++] = l4;

    // Advanced lessons
    Lesson l5 = {
        .id = 5,
        .title = "Business Negotiations",
        .level = LEVEL_ADVANCED,
        .videoLink = "https://example.com/video/lesson5.mp4",
        .audioLink = "https://example.com/audio/lesson5.mp3",
        .passage = "Effective negotiation strategies require understanding both parties' interests.",
        .wordLink = "https://example.com/words/lesson5",
        .grammarLink = "https://example.com/grammar/lesson5"
    };
    lessons[lessonCount++] = l5;

    Lesson l6 = {
        .id = 6,
        .title = "Academic Writing",
        .level = LEVEL_ADVANCED,
        .videoLink = "https://example.com/video/lesson6.mp4",
        .audioLink = "https://example.com/audio/lesson6.mp3",
        .passage = "Scholarly writing demands precision, clarity, and critical analysis.",
        .wordLink = "https://example.com/words/lesson6",
        .grammarLink = "https://example.com/grammar/lesson6"
    };
    lessons[lessonCount++] = l6;
}

Lesson* getLessonById(int lessonId) {
    for (int i = 0; i < lessonCount; i++) {
        if (lessons[i].id == lessonId) {
            return &lessons[i];
        }
    }
    return NULL;
}

char* getLessonsJSON(int level) {
    static char json[BUFFER_SIZE];
    json[0] = '\0';
    strcat(json, "[");

    int first = 1;
    for (int i = 0; i < lessonCount; i++) {
        if (lessons[i].level == level) {
            if (!first) strcat(json, ",");
            first = 0;

            char temp[500];
            snprintf(temp, sizeof(temp),
                "{\"id\":%d,\"title\":\"%s\",\"level\":%d}",
                lessons[i].id, lessons[i].title, lessons[i].level);
            strcat(json, temp);
        }
    }
    strcat(json, "]");
    return json;
}

char* getLessonJSON(int lessonId) {
    static char json[BUFFER_SIZE];
    Lesson *lesson = getLessonById(lessonId);

    if (lesson == NULL) {
        strcpy(json, "{\"error\":\"Lesson not found\"}");
        return json;
    }

    snprintf(json, BUFFER_SIZE,
        "{\"id\":%d,\"title\":\"%s\",\"level\":%d,"
        "\"video_link\":\"%s\",\"audio_link\":\"%s\","
        "\"passage\":\"%s\",\"word_link\":\"%s\",\"grammar_link\":\"%s\"}",
        lesson->id, lesson->title, lesson->level,
        lesson->videoLink, lesson->audioLink,
        lesson->passage, lesson->wordLink, lesson->grammarLink);

    return json;
}
