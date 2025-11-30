#ifndef AUTH_CONTROLLER_H
#define AUTH_CONTROLLER_H

#include "../../common/protocol.h"

void handleRegister(Request *req, Response *resp);
void handleLogin(Request *req, Response *resp);
void handleLogout(Request *req, Response *resp);

#endif
