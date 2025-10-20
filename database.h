#pragma once
#include <algorithm>
#include <format>
#include <fstream>
#include <functional>
#include <memory>

template<typename T>
concept Streamable = requires(std::istream& is, std::ostream& os, T a)
{
  { is >> a } -> std::same_as<std::istream &>;
  { os << a } -> std::same_as<std::ostream &>;
};

class DatabaseFileError final : public std::exception {
public:
  explicit DatabaseFileError(const std::string& filename) noexcept : message(
    std::format("cannot open file {}", filename)) {
  };

  [[nodiscard]] const char* what() const noexcept override {
    return message.c_str();
  }

private:
  std::string message;
};

template<Streamable T>
class Database {
public:
  /**
   * @throws DatabaseFileError
   */
  explicit Database(const std::string& path);

  virtual void create(const T& item);

  virtual size_t remove(const std::function<bool(const T& item)>& remover);

  virtual size_t update(const std::function<bool(T& item)>& updater);

  virtual void save();

  virtual const std::vector<T>& list() const;

  virtual ~Database();

private:;
  std::string path;
  std::vector<T> data;

  void load();
};

template<Streamable T>
Database<T>::Database(const std::string& path) : path(path) {
  // checking file availability
  std::ofstream stream(path, std::ios_base::app);
  if (!stream.is_open()) {
    throw DatabaseFileError(path);
  }
  stream.close();
  load();
}

template<Streamable T>
void Database<T>::load() {
  std::ifstream stream(path);
  if (!stream.is_open()) {
    throw DatabaseFileError(path);
  }
  T item;
  while (stream >> item) {
    data.push_back(item);
  }
  stream.close();
}


template<Streamable T>
Database<T>::~Database() = default;

template<Streamable T>
void Database<T>::create(const T& item) {
  data.push_back(item);
}

template<Streamable T>
const std::vector<T>& Database<T>::list() const {
  return data;
}

template<Streamable T>
void Database<T>::save() {
  std::ofstream stream(path, std::ios_base::out | std::ios_base::trunc);
  if (!stream.is_open()) {
    throw DatabaseFileError(path);
  }
  for (auto& item: data) {
    stream << item;
  }
  stream.close();
}

template<Streamable T>
size_t Database<T>::remove(const std::function<bool(const T& item)>& remover) {
  auto [begin, end] = std::ranges::remove_if(data, remover);
  const size_t count = end - begin;
  data.erase(begin, end);
  return count;
}

template<Streamable T>
size_t Database<T>::update(const std::function<bool(T& item)>& updater) {
  return std::ranges::count_if(data, [&](T& i) { return updater(i); });
}
