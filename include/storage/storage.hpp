#pragma once
#include <string>
#include <vector>
#include <optional>

namespace bolt::storage {
struct User { int id; std::string name; std::string email; std::string password_hash; };
struct Message { int id; int from_id; int to_id; std::string body; long long ts_ms; };

class Storage {
public:
  explicit Storage(const std::string& sqlite_path);

  void init();

  // Users
  int  create_user(const std::string& name, const std::string& email, const std::string& password_hash);
  std::optional<User> find_user_by_email(const std::string& email);
  std::optional<User> find_user_by_id(int id);

  // Messages
  int  save_message(int from, int to, const std::string& body, long long ts_ms);
  std::vector<Message> recent_dm(int a, int b, int limit = 50);

private:
  struct Impl; 
  Impl* impl_{};
};
} // namespace bolt::storage