#ifndef MENU_H
#define MENU_H

void displayMainMenu();
void displayLevelMenu();
void displayLessonsList(const char *lessonsJSON);
void displayLesson(const char *lessonJSON);
void clearScreen();
void waitForEnter();

#endif
