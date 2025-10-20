#pragma once
#include <iostream>

#include "database.h"
#include "user.h"

class UserDatabase final : public Database<User> {
public:
  explicit UserDatabase(const char* path) : Database(path) {
    std::cout << "everything is ok" << std::endl;
  }

  ~UserDatabase() override = default;
};