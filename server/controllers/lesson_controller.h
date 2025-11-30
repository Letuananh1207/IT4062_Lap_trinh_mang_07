#ifndef LESSON_CONTROLLER_H
#define LESSON_CONTROLLER_H

#include "../../common/protocol.h"

void handleSetLevel(Request *req, Response *resp);
void handleGetLessons(Request *req, Response *resp);
void handleGetLesson(Request *req, Response *resp);

#endif
