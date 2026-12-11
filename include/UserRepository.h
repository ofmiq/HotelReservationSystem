#pragma once

#include <QString>
#include <QStringList>
#include <memory>
#include <vector>

#include "User.h"

/*
 * assumed: csv looks like this
 * id,role,username,salt,hashedPassword,name,surname,address,companyName,isVat
 * role: person/company/receptionist/admin
 */

class UserRepository {
 private:
  QString filePath;
  std::vector<std::unique_ptr<User>> allUsers;
  bool allUsersLoaded = false;

  // Helpers
  QStringList readAllLinesFromCsv() const;
  QStringList parseCsvLine(const QString& line) const;
  QString preprocessCsvField(const QString& field) const;
  QString serializeUserToRow(const User& user) const;

  void ensureFileExists();
  void seedDefaultAdmin();

  bool writeAllLines(const QStringList& lines) const;
  bool saveAllUsersToCsv() const;

  std::unique_ptr<User> createUserFromFields(const QStringList& fields) const;

  unsigned int nextUserIdFromCsv() const;

 public:
  explicit UserRepository(const QString& filePath) : filePath(filePath) { ensureFileExists(); }

  // Find
  std::unique_ptr<User> findUserByUsername(const QString& username) const;
  bool isUsernameTakenInCsv(const QString& username) const;

  // Working with a whole file
  bool loadAllUsers();
  void clearAllUsers();
  bool isAllUsersLoaded() const { return allUsersLoaded; }
  const std::vector<std::unique_ptr<User>>& getAllUsers() const { return allUsers; }

  // CRUD
  bool addUser(std::unique_ptr<User> user);
  bool updateUser(const User& updatedUser);
  bool removeUserById(unsigned int id);
};
