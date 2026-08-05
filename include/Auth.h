#ifndef AUTH_H
#define AUTH_H

#include <vector>
#include "User.h"

void createDefaultAdminIfNeeded(std::vector<User>& users);

int login(const std::vector<User>& users);

#endif