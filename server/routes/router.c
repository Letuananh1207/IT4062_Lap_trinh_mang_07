#include "router.h"
#include "../controllers/auth_controller.h"
#include "../controllers/lesson_controller.h"
#include <string.h>

void routeRequest(Request *req, Response *resp) {
    switch (req->type) {
        case REQ_REGISTER:
            handleRegister(req, resp);
            break;

        case REQ_LOGIN:
            handleLogin(req, resp);
            break;

        case REQ_SET_LEVEL:
            handleSetLevel(req, resp);
            break;

        case REQ_GET_LESSONS:
            handleGetLessons(req, resp);
            break;

        case REQ_GET_LESSON:
            handleGetLesson(req, resp);
            break;

        case REQ_LOGOUT:
            handleLogout(req, resp);
            break;

        default:
            resp->code = RESP_BAD_REQUEST;
            strcpy(resp->message, "Unknown request type");
            strcpy(resp->data, "");
            break;
    }
}
