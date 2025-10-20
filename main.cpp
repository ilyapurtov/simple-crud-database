#include <iostream>

#include "user_database.h"

/**
 * example usage of Database module
 */
int main() {
  UserDatabase db("users.txt");
  std::cout << db.list() << std::endl;

  db.create(User{
    .firstName = "Makar",
    .lastName = "Semenov",
    .age = 21
  });

  std::cout << db.update([](auto& user) {
    if (user.firstName == "Makar") {
      user.firstName = "Makan";
      return true;
    }
    return false;
  }) << std::endl;

  db.remove([](const User& user) {
    return user.age == 19;
  });

  db.save();

  std::cout << db.list() << std::endl;
  return 0;
}
