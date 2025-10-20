#pragma once
struct User {
  std::string firstName, lastName;
  unsigned int age = 0;
};

inline std::istream& operator >> (std::istream& stream, User& user) {
  stream >> user.firstName;
  stream >> user.lastName;
  stream >> user.age;
  return stream;
}

inline std::ostream& operator << (std::ostream& stream, const User& user) {
  stream << user.firstName << " ";
  stream << user.lastName << " ";
  stream << user.age << "\n";
  return stream;
}

inline std::ostream& operator << (std::ostream& stream, const std::vector<User>& users) {
  for (auto& user : users) {
    stream << user;
  }
  return stream;
}
