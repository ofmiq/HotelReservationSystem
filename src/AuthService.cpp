#include "AuthService.h"

#include <memory>

#include "PasswordHasher.h"
#include "User.h"
#include "UserRepository.h"

AuthResult AuthService::validate(const QString& username, const QString& password) const {
  QString trimmedUsername = username.trimmed();
  if (trimmedUsername.isEmpty()) {
    return {false, AUTH_ERRORS::LOGIN_PASSWORD_INCORECT_ERROR};
  }
  if (password.size() < 6) {
    return {false, AUTH_ERRORS::SHORT_PASSWORD_ERROR};
  }
  return {true, {}};
}

AuthResult AuthService::login(const QString& username, const QString& password) {
  QString trimmedUsername = username.trimmed();
  if (trimmedUsername.isEmpty() || password.isEmpty()) {
    return {false, AUTH_ERRORS::LOGIN_PASSWORD_EMPTY_ERROR};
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

AuthResult AuthService::registerPersonalGuest(const QString& username, const QString& password,
                                              const QString& name, const QString& surname,
                                              const QString& address) {
  QString trimmedUsername = username.trimmed();
  if (trimmedUsername.isEmpty() || password.isEmpty()) {
    return {false, AUTH_ERRORS::LOGIN_PASSWORD_EMPTY_ERROR};
  }

  AuthResult validation = validate(username, password);
  if (!validation.ok) {
    return validation;
  }

  QString trimmedName = name.trimmed();
  QString trimmedSurname = surname.trimmed();
  QString trimmedAddress = address.trimmed();

  if (trimmedName.isEmpty() || trimmedSurname.isEmpty() || trimmedAddress.isEmpty()) {
    return {false, AUTH_ERRORS::DETAILS_EMPTY_ERROR};
  }

  if (repository.isUsernameTakenInCsv(trimmedUsername)) {
    return {false, AUTH_ERRORS::LOGIN_TAKEN_ERROR};
  }

  QByteArray salt;
  QByteArray hashedPassword = hashPassword(password, salt);

  std::unique_ptr<User> user = std::make_unique<PersonalGuest>(
      0, trimmedUsername, salt, hashedPassword, trimmedName, trimmedSurname, trimmedAddress);

  if (!repository.addUser(std::move(user))) {
    return {false, AUTH_ERRORS::SAVE_ERROR};
  }

  return {true, {}};
}

AuthResult AuthService::registerCompanyGuest(const QString& username, const QString& password,
                                             const QString& name, const QString& surname,
                                             const QString& address, const QString& companyName,
                                             bool isVat) {
  QString trimmedUsername = username.trimmed();
  if (trimmedUsername.isEmpty() || password.isEmpty()) {
    return {false, AUTH_ERRORS::LOGIN_PASSWORD_EMPTY_ERROR};
  }

  AuthResult validation = validate(username, password);
  if (!validation.ok) {
    return validation;
  }

  QString trimmedName = name.trimmed();
  QString trimmedSurname = surname.trimmed();
  QString trimmedAddress = address.trimmed();
  QString trimmedCompanyName = companyName.trimmed();

  if (trimmedName.isEmpty() || trimmedSurname.isEmpty() || trimmedAddress.isEmpty() ||
      trimmedCompanyName.isEmpty()) {
    return {false, AUTH_ERRORS::DETAILS_EMPTY_ERROR};
  }

  if (repository.isUsernameTakenInCsv(trimmedUsername)) {
    return {false, AUTH_ERRORS::LOGIN_TAKEN_ERROR};
  }

  QByteArray salt;
  QByteArray hashedPassword = hashPassword(password, salt);

  std::unique_ptr<User> user =
      std::make_unique<CompanyGuest>(0, trimmedUsername, salt, hashedPassword, trimmedName,
                                     trimmedSurname, trimmedAddress, trimmedCompanyName, isVat);

  if (!repository.addUser(std::move(user))) {
    return {false, AUTH_ERRORS::SAVE_ERROR};
  }

  return {true, {}};
}

AuthResult AuthService::registerReceptionist(const QString& username, const QString& password) {
  QString trimmedUsername = username.trimmed();
  if (trimmedUsername.isEmpty() || password.isEmpty()) {
    return {false, AUTH_ERRORS::LOGIN_PASSWORD_EMPTY_ERROR};
  }

  AuthResult validation = validate(username, password);
  if (!validation.ok) {
    return validation;
  }

  if (repository.isUsernameTakenInCsv(trimmedUsername)) {
    return {false, AUTH_ERRORS::LOGIN_TAKEN_ERROR};
  }

  QByteArray salt;
  QByteArray hashedPassword = hashPassword(password, salt);

  std::unique_ptr<User> user =
      std::make_unique<Receptionist>(0, trimmedUsername, salt, hashedPassword);

  if (!repository.addUser(std::move(user))) {
    return {false, AUTH_ERRORS::SAVE_ERROR};
  }

  return {true, {}};
}

QString AuthService::parseError(const AUTH_ERRORS& error) const {
  switch (error) {
    case AUTH_ERRORS::USER_NOT_FOUND_ERROR:
      return "User not found";
    case AUTH_ERRORS::LOGIN_PASSWORD_EMPTY_ERROR:
      return "Login or password field is empty";
    case AUTH_ERRORS::LOGIN_PASSWORD_INCORECT_ERROR:
      return "Login or password is incorrect";
    case AUTH_ERRORS::LOGIN_TAKEN_ERROR:
      return "This login is already taken";
    case AUTH_ERRORS::SHORT_PASSWORD_ERROR:
      return "Password is too short";
    case AUTH_ERRORS::DETAILS_EMPTY_ERROR:
      return "Details are empty";
    case AUTH_ERRORS::SAVE_ERROR:
      return "Save error";
    case AUTH_ERRORS::ADMIN_ACCESS_ERROR:
      return "Action denied";
    default:
      return "Not definded error";
  }
}
