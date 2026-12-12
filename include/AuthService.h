#pragma once

#include <memory>

#include "UserRepository.h"
class AuthService {
 private:
  UserRepository& repository;
  std::unique_ptr<User> user;
  bool validate(const QString& username, const QString& password) const;

 public:
  AuthService(UserRepository& repository) : repository(repository) {}

  const User* currentUser() const { return user.get(); }
  bool isAuthenticated() const { return user != nullptr; }

  bool login(const QString& username, const QString& password);
  void logout();

  bool registerPersonalGuest(const QString& username, const QString& password, const QString& name,
                             const QString& surname, const QString& address);

  bool registerCompanyGuest(const QString& username, const QString& password, const QString& name,
                            const QString& surname, const QString& address,
                            const QString& companyName, bool isVat);

  bool registerReceptionist(const QString& username, const QString& password);
};
