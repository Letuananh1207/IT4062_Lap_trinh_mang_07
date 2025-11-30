#include "menu.h"
#include <stdio.h>
#include <stdlib.h>

void clearScreen() {
    // Disabled clearScreen to avoid terminal blocking issues
    // Just print newlines instead
    printf("\n\n\n");
}

void waitForEnter() {
    printf("\nPress Enter to continue...");
    int c;
    // Clear any leftover characters in buffer
    while ((c = getchar()) != '\n' && c != EOF);
}

void displayMainMenu() {
    printf("\n");
    printf("================================\n");
    printf("   ENGLISH LEARNING SYSTEM\n");
    printf("================================\n");
    printf("1. Register\n");
    printf("2. Login\n");
    printf("3. Exit\n");
    printf("================================\n");
    printf("Choose option: ");
}

void displayLevelMenu() {
    printf("\n");
    printf("================================\n");
    printf("   SELECT ENGLISH LEVEL\n");
    printf("================================\n");
    printf("1. Beginner\n");
    printf("2. Intermediate\n");
    printf("3. Advanced\n");
    printf("================================\n");
    printf("Choose level: ");
}

void displayLessonsList(const char *lessonsJSON) {
    printf("\n");
    printf("================================\n");
    printf("   YOUR LESSONS\n");
    printf("================================\n");
    printf("Data: %s\n", lessonsJSON);
    printf("================================\n");
}

void displayLesson(const char *lessonJSON) {
    printf("\n");
    printf("================================\n");
    printf("   LESSON DETAILS\n");
    printf("================================\n");
    printf("%s\n", lessonJSON);
    printf("================================\n");
}
