#include "AuthService.h"

#include "PasswordHasher.h"
#include "UserRepository.h"

AuthResult AuthService::login(const QString& username, const QString& password) {
  QString trimmedUsername = username.trimmed();
  if (trimmedUsername.isEmpty() || password.isEmpty()) {
    return {false, AUTH_ERRORS::LOGIN_EMPTY_ERROR};
  }

  std::unique_ptr<User> user = repository.findUserByUsername(username);
  if (user == nullptr) {
    return {false, AUTH_ERRORS::USER_NOT_FOUND_ERROR};
  }

  if (!verifyPassword(password, user->getSalt(), user->getHashedPassword())) {
    return {false, AUTH_ERRORS::LOGIN_PASSWORD_INCORECT_ERROR};
  }

  this->user = std::move(user);
  return {true, AUTH_ERRORS::OK};
}
