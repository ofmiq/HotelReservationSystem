#pragma once

#include <memory>

#include "UserRepository.h"

/*
 * only for debuging
 */
enum class AUTH_ERRORS {
  USER_NOT_FOUND_ERROR,
  LOGIN_PASSWORD_EMPTY_ERROR,
  LOGIN_PASSWORD_INCORECT_ERROR,
  LOGIN_TAKEN_ERROR,
  SHORT_PASSWORD_ERROR,
  DETAILS_EMPTY_ERROR,
  SAVE_ERROR,
  ADMIN_ACCESS_ERROR,
  OK
};

struct AuthResult {
  bool ok;
  AUTH_ERRORS error;
};

class AuthService {
 private:
  UserRepository& repository;
  std::unique_ptr<User> user;
  AuthResult validate(const QString& username, const QString& password) const;

 public:
  AuthService(UserRepository& repository) : repository(repository) {}

  const User* currentUser() const { return user.get(); }
  bool isAuthenticated() const { return user != nullptr; }

  AuthResult login(const QString& username, const QString& password);
  void logout() { user.reset(); }

  AuthResult registerPersonalGuest(const QString& username, const QString& password,
                                   const QString& name, const QString& surname,
                                   const QString& address);

  AuthResult registerCompanyGuest(const QString& username, const QString& password,
                                  const QString& name, const QString& surname,
                                  const QString& address, const QString& companyName, bool isVat);

  AuthResult registerReceptionist(const QString& username, const QString& password);

  QString parseError(const AUTH_ERRORS& error) const;
};
